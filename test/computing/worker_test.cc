#include <gtest/gtest.h>
#include "src/computing/matrix_math.h"
#include "src/computing/delay_simulator.h"

TEST(MatrixMathTest, ValidMultiplication) {
    cdc::Matrix a;
    a.set_rows(2);
    a.set_cols(2);
    // [1 2]
    // [3 4]
    a.add_data(1); a.add_data(2);
    a.add_data(3); a.add_data(4);

    cdc::Matrix b;
    b.set_rows(2);
    b.set_cols(2);
    // [2 0]
    // [1 2]
    b.add_data(2); b.add_data(0);
    b.add_data(1); b.add_data(2);

    cdc::Matrix result;
    bool success = cdc::MatrixMath::Multiply(a, b, &result);
    
    EXPECT_TRUE(success);
    EXPECT_EQ(result.rows(), 2);
    EXPECT_EQ(result.cols(), 2);
    EXPECT_EQ(result.data_size(), 4);
    
    // Result should be:
    // [ (1*2 + 2*1) , (1*0 + 2*2) ] = [ 4, 4 ]
    // [ (3*2 + 4*1) , (3*0 + 4*2) ] = [ 10, 8 ]
    EXPECT_FLOAT_EQ(result.data(0), 4.0);
    EXPECT_FLOAT_EQ(result.data(1), 4.0);
    EXPECT_FLOAT_EQ(result.data(2), 10.0);
    EXPECT_FLOAT_EQ(result.data(3), 8.0);
}

TEST(MatrixMathTest, InvalidDimensions) {
    cdc::Matrix a;
    a.set_rows(2);
    a.set_cols(3);

    cdc::Matrix b;
    b.set_rows(2); // Mismatch: a.cols != b.rows
    b.set_cols(2);

    cdc::Matrix result;
    bool success = cdc::MatrixMath::Multiply(a, b, &result);
    EXPECT_FALSE(success);
}

TEST(DelaySimulatorTest, ExponentialDistribution) {
    long delay1 = cdc::DelaySimulator::CalculateDelayUs("exponential", 0.1, 42);
    long delay2 = cdc::DelaySimulator::CalculateDelayUs("exponential", 0.1, 42); // same seed
    long delay3 = cdc::DelaySimulator::CalculateDelayUs("exponential", 0.1, 43); // diff seed

    EXPECT_GT(delay1, 0);
    EXPECT_EQ(delay1, delay2);
    EXPECT_NE(delay1, delay3);
}

TEST(DelaySimulatorTest, NoneDistribution) {
    long delay = cdc::DelaySimulator::CalculateDelayUs("none", 0.1, 42);
    EXPECT_EQ(delay, 0);
}
