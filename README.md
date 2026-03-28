# Simple Coded Distributed Computing Framework

## Overview
This repository implements a simple coded distributed computing framework for simulation. Coded distributed computing mitigates stragglers by introducing redundant computation across distributed nodes. The framework relies on a master node and multiple computing helper nodes. 

Specifically:
- The **Master Node** accepts a generic matrix multiplication request, splits the original matrices into smaller matrix tasks, encodes them into a designated number of redundant coded tasks, and distributes them to multiple computing nodes.
- Upon receiving a predefined threshold of results (which is less than or equal to the total number of tasks), the Master Node decodes the original matrix product and returns the final response. 
- The **Computing Nodes** accept the encoded subtasks, perform the matrix operations in parallel, and return their partial results to the master. 

To accurately model "straggling" in computing environments (often caused by resource contention, garbage collection, network latency, or random failures), the latency of each computing node is not determined solely by computation time. An artificial latency penalty, following configurable probability distributions (e.g., Exponential, Pareto, Shifted-Exponential), acts as a straggling effect during processing.

## Master Node
* Provides an RPC interface to accept matrix multiplication requests, taking additional coding parameters $(n, k)$:
    * $n$: The total number of encoded parallel subtasks to generate.
    * $k$: The recovery threshold (the minimum number of completed subtasks required to reconstruct the final result).
* Capable of splitting large matrix multiplication tasks and encoding them according to the given coding parameters $(n, k)$.
* Coordinates a Directed Acyclic Graph (DAG) using **baidu/babylon** to dispatch parallel RPC calls to computing nodes and handle the asynchronous collection of results.
* Decodes the final matrix result once $k$ responses have been collected, instantly canceling or ignoring the remaining $n-k$ straggling tasks.

## Computing Nodes
* Provide an RPC interface to perform matrix computations (they do not need to be aware of the $(n, k)$ coding parameters).
* Perform the localized matrix multiplication of assigned encoded matrices.
* Model the straggling effect by intentionally introducing a randomized execution delay that follows tunable mathematical distributions.

## Benchmark
* A Python benchmarking tool to trigger simulations under varied $(n,k)$ coding parameters and different straggler models.
* Capable of collecting, aggregating, and analyzing metrics such as the Master Node's overall request latency, average completion times, and the empirical Probability Density Function (PDF) of latency across different nodes.

## Development Restrictions
* Built using the **Bazel** build system.
* Built on top of **brpc** (Baidu RPC) and **Protobuf** as the foundational communication framework.
* Incorporates the **baidu/babylon** graph processing framework to execute the Master Node's workflow as a DAG.


Phase 4 is the Benchmarking and Simulation phase!

Now that your C++ backend (the Master DAG, encoding/decoding, and Worker nodes) is mathematically sound and rock-solid, Phase 4 focuses on proving the value of your Coded Distributed Computing (CDC) system through data.

According to your architecture in the README.md, Phase 4 involves building a Python Benchmarking Tool that will do the following:

1. Automated Simulation Runner
Generate large matrices programmatically.
Fire repeated requests to the Master Node under various 
(
n
,
k
)
(n,k) coding parameters (e.g., comparing an uncoded 
(
5
,
5
)
(5,5) scheme against a coded 
(
5
,
3
)
(5,3) scheme).
Dynamically change the delay_distribution (None, Exponential, Pareto) and delay_seed to inject realistic system "stragglers".
2. Metric Collection
Measure the Master Node's overall request latency (End-to-End time).
Record the computational times versus the mathematical delay penalties.
3. Data Analysis & Visualization
Aggregate the latency data.
Generate charts showing the empirical Probability Density Function (PDF) or Cumulative Distribution Function (CDF) of latency.
Prove visually and statistically that your mathematical MDS coding mitigates the "tail latency" of straggling nodes (showing that 
k
<
n
k<n finishes much faster on average than waiting for all 
n
n nodes in a heavy-tail Pareto distribution).
How we will build it:
Since brpc inherently supports RESTful HTTP/JSON mapping or standard gRPC over the same port, we don't even need to write complex C++ drivers. We can use Python's requests library or grpcio to rapidly fire off tasks, collect the responses, and use matplotlib/pandas to plot the results in a local Jupyter environment or script.

Are you ready to move on to Phase 4? If so, I can generate the Python benchmarking script and set up the simulation loop!



