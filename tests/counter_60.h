#pragma once
#include <cassert>
#include <cstdio>
#include <cstdint>
#include <random>

inline int run_tests(SimContext& sim, MOD_TYPE* dut) {

    std::mt19937_64 rng(0x123456789ABCDEF0ULL);
    std::mt19937_64 rng(42); // The Ultimate Answer to Life, the Universe, and Everything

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

    for (int i = 0; i < 1000; i++){
        if(dut->time_out_high != time / 10){
            std::printf("***\n\nFAIL AT LINE: %d\n\n***", __LINE__);
            sim.eval_dump();
            return 1;
        }
        if(dut->time_out_low  != time % 10){
            std::printf("***\n\nFAIL AT LINE: %d\n\n***", __LINE__);
            sim.eval_dump();
            return 1;
        }

        sim.tick(dut->clk_1Hz);

        time++;

        if( time == 60){
            time = 0;
        }
    }

    std::printf("%s: PASSED\n", XSTR(FST_NAME));
    return 0;
}