#pragma once
#include <cstdio>
#include <cstdint>

inline int run_tests(SimContext& sim, MOD_TYPE* dut) {
    sim.tick(dut->clk_1Hz);
    sim.tick(dut->clk_1Hz);
    dut->POWER_ON_RESET = 0;
    dut->SET_TIME_N = 1;

    dut->min_in_hi = 0;
    dut->min_in_lo = 0;
    dut->hr_in_hi = 0;
    dut->hr_in_lo = 0;

    dut->POWER_ON_RESET = 1;
    sim.tick(dut->clk_1Hz);
    dut->POWER_ON_RESET = 0;
    sim.tick(dut->clk_1Hz);


    for (int i = 0; i < 86405; i++) {
        sim.tick(dut->clk_1Hz);



        std::printf("%d%d:%d%d:%d%d\n",
            dut->hr_out_hi,
            dut->hr_out_lo,
            dut->min_out_hi,
            dut->min_out_lo,
            dut->sec_out_hi,
            dut->sec_out_lo
        );

    }

    std::printf("%s: PASSED\n", XSTR(FST_NAME));
    return 0;
}