//Note: this module testbench has been abandond in favor of integrating the counter_60 logic directly into counter_fsm.


#pragma once
#include <cassert>
#include <cstdio>
#include <cstdint>
#include <random>

inline int run_tests(SimContext& sim, MOD_TYPE* dut) {
    std::mt19937_64 rng(42); // The Ultimate Answer to Life, the Universe, and Everything
    std::bernoulli_distribution stall_dist(0.10); // 10% chance to pull carry_in_bit low and hold

    sim.tick(dut->clk_1Hz);
    sim.tick(dut->clk_1Hz);
    dut->clk_1Hz = 0;
    dut->POWER_ON_RESET_N = 1;
    dut->SET_TIME_N = 1;

    dut->carry_in_bit = 1;

    dut->time_in_high = 0;
    dut->time_in_low = 0;
    sim.eval_dump();

    dut->POWER_ON_RESET_N = 0;
    sim.tick(dut->clk_1Hz);
    dut->POWER_ON_RESET_N = 1;

    int time = 0;

    for (int i = 0; i < 1000; i++) {
        if (dut->time_out_high != time / 10) {
            std::printf("***\n\nFAIL AT LINE: %d \n\n***\n time = %d\n", __LINE__, time);
            sim.eval_dump();
            return 1;
        }
        if (dut->time_out_low != time % 10) {
            std::printf("***\n\nFAIL AT LINE: %d \n\n***\n time = %d\n", __LINE__, time);
            sim.eval_dump();
            return 1;
        }

        const bool hold_cycle = stall_dist(rng);
        dut->carry_in_bit = hold_cycle ? 0 : 1;
        sim.eval_dump(); // settle combinational carry_out_bit before checking

        // When at 59 with carry_in_bit asserted, carry_out_bit must be high to wrap next tick.
        const uint8_t expected_carry_out = (!hold_cycle && time == 59) ? 1 : 0;
        if (time == 59 && !hold_cycle && dut->carry_out_bit != 1) {
            std::printf("***\n\nFAIL AT LINE: %d (expected carry_out_bit=1 at time=59)\n\n***", __LINE__);
            sim.eval_dump();
            return 1;
        }
        if (dut->carry_out_bit != expected_carry_out) {
            std::printf("***\n\nFAIL AT LINE: %d (carry_out_bit=%u, expected=%u, time=%d)\n\n***",
                        __LINE__, dut->carry_out_bit, expected_carry_out, time);
            sim.eval_dump();
            return 1;
        }

        sim.tick(dut->clk_1Hz);

        if (!hold_cycle) {
            time++;
            if (time == 60) {
                time = 0;
            }
        }
    }

    std::printf("%s: PASSED\n", XSTR(FST_NAME));
    return 0;
}