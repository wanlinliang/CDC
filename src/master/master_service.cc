#include "src/master/master_service.h"
#include "src/master/coder_factory.h"
#include <brpc/channel.h>
#include <butil/logging.h>
#include "babylon/concurrent/transient_topic.h"

namespace cdc {

class WorkerClosure : public google::protobuf::Closure {
public:
    WorkerClosure(babylon::ConcurrentTransientTopic<DecodeInput>* topic,
                  std::atomic<int>* completed,
                  std::atomic<int>* failed,
                  int task_id,
                  brpc::Controller* cntl,
                  WorkerComputeResponse* response,
                  int k)
        : topic_(topic), completed_(completed), failed_(failed),
          task_id_(task_id), cntl_(cntl), response_(response), k_(k) {}

    void Run() override {
        std::unique_ptr<WorkerClosure> self_guard(this);
        if (!cntl_->Failed() && response_->success()) {
            int c = completed_->fetch_add(1);
            if (c < k_) {
                DecodeInput input;
                input.task_id = task_id_;
                input.result_matrix = response_->result_matrix();
                topic_->publish(input);
            }
        } else {
            failed_->fetch_add(1);
            LOG(WARNING) << "Task " << task_id_ << " failed or canceled.";
        }
    }

private:
    babylon::ConcurrentTransientTopic<DecodeInput>* topic_;
    std::atomic<int>* completed_;
    std::atomic<int>* failed_;
    int task_id_;
    brpc::Controller* cntl_;
    WorkerComputeResponse* response_;
    int k_;
};

void MasterNodeServiceImpl::ProcessTask(google::protobuf::RpcController* cntl_base,
                                        const MasterComputeRequest* request,
                                        MasterComputeResponse* response,
                                        google::protobuf::Closure* done) {
    brpc::ClosureGuard done_guard(done);
    brpc::Controller* cntl = static_cast<brpc::Controller*>(cntl_base);
    
    int n = request->n();
    int k = request->k();
    
    if (n <= 0 || k <= 0 || k > n) {
        cntl->SetFailed(brpc::EREQUEST, "Invalid n or k.");
        return;
    }

    auto coder = CoderFactory::Create("simpleMDS");
    if (!coder) {
        cntl->SetFailed(brpc::EINTERNAL, "Coder simpleMDS not found.");
        return;
    }

    // Phase 1: Encode Tasks
    std::vector<EncodeResult> subtasks = coder->Encode(request->matrix_a(), request->matrix_b(), n, k);

    // Topic to collect results asynchronously (multi-producer, single-consumer)
    babylon::ConcurrentTransientTopic<DecodeInput> result_topic;
    std::atomic<int> completed_count(0);
    std::atomic<int> failed_count(0);

    // Phase 2: Distribute Tasks to n nodes
    std::vector<brpc::Controller*> controllers(n);
    std::vector<WorkerComputeResponse*> responses(n);
    std::vector<brpc::CallId> call_ids(n);

    for (int i = 0; i < n; ++i) {
        controllers[i] = new brpc::Controller();
        responses[i] = new WorkerComputeResponse();
        
        brpc::Channel channel;
        brpc::ChannelOptions options;
        // In a real framework we map dynamically to worker_endpoints_[i]
        // But for simulation stability we can just connect to static addresses or mock endpoints
        // Here we mock the behavior for the DAG structural requirements.
        std::string target_endpoint = "0.0.0.0:8001"; // Placeholder
        if (i < (int)worker_endpoints_.size()) {
            target_endpoint = worker_endpoints_[i];
        }

        if (channel.Init(target_endpoint.c_str(), &options) != 0) {
             LOG(ERROR) << "Fail to initialize channel " << target_endpoint;
        }

        WorkerNodeService_Stub stub(&channel);
        WorkerComputeRequest w_req;
        *w_req.mutable_encoded_a() = subtasks[i].encoded_a;
        *w_req.mutable_encoded_b() = subtasks[i].encoded_b;

        call_ids[i] = controllers[i]->call_id();

        // Capture closure for async callback
        int task_id_capture = subtasks[i].task_id;
        brpc::Controller* ctrl_ptr = controllers[i];
        WorkerComputeResponse* resp_ptr = responses[i];

        google::protobuf::Closure* worker_done = new WorkerClosure(
            &result_topic, &completed_count, &failed_count, 
            task_id_capture, ctrl_ptr, resp_ptr, k);

        stub.ComputeSubtask(controllers[i], &w_req, responses[i], worker_done);
    }

    // Phase 3: Wait for k responses via DAG topic
    std::vector<DecodeInput> gathered_results;
    auto consumer = result_topic.subscribe();
    while (gathered_results.size() < (size_t)k) {
        if (failed_count.load() > (n - k)) {
            cntl->SetFailed(brpc::EINTERNAL, "Too many subtasks failed, unable to decode.");
            break; // Clean up below
        }

        DecodeInput* res_ptr = consumer.consume();
        if (res_ptr != nullptr) {
            gathered_results.push_back(*res_ptr);
        }
    }

    // Phase 4: Instantly cancel/release the remaining n-k nodes!
    for (int i = 0; i < n; ++i) {
        brpc::StartCancel(call_ids[i]); // Safe to call even if already finished
    }

    // Phase 5: Decode the actual matrix if we hit K
    if (gathered_results.size() == (size_t)k) {
        Matrix final_result = coder->Decode(gathered_results, n, k, 
                                            request->matrix_a().rows(), 
                                            request->matrix_b().cols());
        *response->mutable_result_matrix() = final_result;
        response->set_success(true);
    } else {
        response->set_success(false);
        response->set_error_message("Decoding failed due to missing tasks");
    }

    // Cleanup memory to prevent resource leak
    for (int i = 0; i < n; ++i) {
        brpc::Join(call_ids[i]); // Wait for cancel/finish completion to safely delete
        delete controllers[i];
        delete responses[i];
    }
}

} // namespace cdc
