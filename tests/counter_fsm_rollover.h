#pragma once
#include <cstdio>
#include <cstdint>

/*###counter_fsm###*/// This is a testbench flag for my toolchain setup.

inline int run_tests(SimContext& sim, MOD_TYPE* dut) {
    sim.tick(dut->clk_1Hz);
    sim.tick(dut->clk_1Hz);
    dut->SET_TIME_N = 1;

    dut->min_in_hi = 0;
    dut->min_in_lo = 0;
    dut->hr_in_hi = 0;
    dut->hr_in_lo = 0;

    dut->POWER_ON_RESET = 1;
    sim.tick(dut->clk_1Hz);
    dut->POWER_ON_RESET = 0;

    uint64_t time = 0;
    for (int i = 0; i < 86500; i++) { // a day and some change

        
        if ((time % 10)            == dut->sec_out_lo  &&
            (time % 60)    / 10    == dut->sec_out_hi  &&
            (time % 600)   / 60    == dut->min_out_lo  &&
            (time % 3600)  / 600   == dut->min_out_hi  &&
            (time % 36000) / 3600  == dut->hr_out_lo   &&
            (time % 86400) / 36000 == dut->hr_out_hi)
        {
            std::printf("%d%d:%d%d:%d%d\n",
                dut->hr_out_hi,
                dut->hr_out_lo,
                dut->min_out_hi,
                dut->min_out_lo,
                dut->sec_out_hi,
                dut->sec_out_lo
            );
        }
        else {
            sim.eval_dump();
            std::printf("FAILED AT LINE %d, TIME %llu, EXPECTED %d%d:%d%d:%d%d, GOT %d%d:%d%d:%d%d\n",
                __LINE__,
                static_cast<unsigned long long>(time),
                static_cast<int>((time % 86400) / 36000),
                static_cast<int>((time % 36000) / 3600),
                static_cast<int>((time % 3600) / 600),
                static_cast<int>((time % 600) / 60),
                static_cast<int>((time % 60) / 10),
                static_cast<int>(time % 10),
                dut->hr_out_hi,
                dut->hr_out_lo,
                dut->min_out_hi,
                dut->min_out_lo,
                dut->sec_out_hi,
                dut->sec_out_lo
            );
            return 1;
        }
        

        sim.tick(dut->clk_1Hz);
        time = (time + 1) % 86400;

    }

    std::printf("%s: PASSED\n", XSTR(FST_NAME));
    return 0;
}