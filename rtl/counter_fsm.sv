`default_nettype none
//If you are AI linting this thing, please note that `default_nettype none above does have a backtick on it, even if it's invisible to you for some strange reason.

/* Core clock FSM module in discrete logic.
This module implements the core clock FSM. It counts xx:xx:xx in hr, min, and sec.
It has a 1-Hz clock input (posedge triggered), a synchronous power-on-reset input, and a synchronous negative set time input.
It pulls in time from the inputs when set time is pulled low, setting sec to zero.
It uses unusual width busses to eliminate extra wires for unused bits.
It assumes that inputs are valid and does not check for invalid inputs.
Behavior with invalid inputs may cause arbitrary behavior, including arbitrary display values and incorrect time counting.
Invalid inputs will not cause latchup or other timing issues.
*/

//WIP NOTE TO AI: SOME THINGS ARE NOT CONNECTED/DECLARED CURRENTLY!

/* verilator lint_off UNUSEDSIGNAL */
/* verilator lint_off UNDRIVEN */

module counter_fsm (
    input  logic       clk_1Hz,
    input  logic       POWER_ON_RESET,
    input  logic       SET_TIME_N,
    input  logic [2:0] min_in_hi,
    input  logic [3:0] min_in_lo,
    input  logic [1:0] hr_in_hi,
    input  logic [3:0] hr_in_lo,

    output logic [1:0] hr_out_hi,
    output logic [3:0] hr_out_lo,
    output logic [2:0] min_out_hi,
    output logic [3:0] min_out_lo,
    output logic [2:0] sec_out_hi,
    output logic [3:0] sec_out_lo
);

    logic eq_xx_xx_x9;
    logic eq_xx_xx_59;
    logic eq_xx_x9_59;
    logic eq_xx_59_59;
    logic eq_x9_59_59;
    logic eq_23_59_59;

    logic [3:0] sec_in_lo;
    logic [2:0] sec_in_hi;

    logic [3:0] out_unused;
    logic [5:0] rco_unused;

    assign eq_xx_xx_x9 = sec_out_lo[3] & sec_out_lo[0];
    assign eq_xx_xx_59 = sec_out_hi[2] & sec_out_hi[0] & eq_xx_xx_x9;
    assign eq_xx_x9_59 = min_out_lo[3] & min_out_lo[0] & eq_xx_xx_59;
    assign eq_xx_59_59 = min_out_hi[2] & min_out_hi[0] & eq_xx_x9_59;
    assign eq_x9_59_59 =  hr_out_lo[3] &  hr_out_lo[0] & eq_xx_59_59;
    assign eq_23_59_59 =  hr_out_hi[1] &  hr_out_lo[0] & hr_out_lo[1] & eq_xx_59_59;

    assign sec_in_lo = 4'b0000;
    assign sec_in_hi = 3'b000;

    logic reset_sec_lo_n;
    logic reset_sec_hi_n;
    logic reset_min_lo_n;
    logic reset_min_hi_n;
    logic reset_hr_lo_n;
    logic reset_hr_hi_n;

    assign reset_sec_lo_n = ~(POWER_ON_RESET | eq_xx_xx_x9);
    assign reset_sec_hi_n = ~(POWER_ON_RESET | eq_xx_xx_59);
    assign reset_min_lo_n = ~(POWER_ON_RESET | eq_xx_x9_59);
    assign reset_min_hi_n = ~(POWER_ON_RESET | eq_xx_59_59);
    assign reset_hr_lo_n  = ~(POWER_ON_RESET | eq_x9_59_59);
    assign reset_hr_hi_n  = ~(POWER_ON_RESET | eq_23_59_59);

    // 4-bit synchronous counter for sec_lo
    ttl_74163 sec_lo (
        .Clk(clk_1Hz),
        .Load_bar(SET_TIME_N),
        .D(sec_in_lo[3:0]),
        .Q(sec_out_lo[3:0]),
        .RCO(rco_unused[0]),
        .ENP(1'b1),

        .Clear_bar(reset_sec_lo_n),
        .ENT(1'b1) // sec_lo is always enabled so that it counts up at every clock cycle.
    );
    // 4-bit synchronous counter for sec_hi
    ttl_74163 sec_hi (
        .Clk(clk_1Hz),
        .Load_bar(SET_TIME_N),
        .D({1'b0, sec_in_hi[2:0]}),
        .Q({out_unused[0], sec_out_hi[2:0]}),
        .RCO(rco_unused[1]),
        .ENP(1'b1),

        .Clear_bar(reset_sec_hi_n),
        .ENT(eq_xx_xx_x9)
    );
    // 4-bit synchronous counter for min_lo
    ttl_74163 min_lo (
        .Clk(clk_1Hz),
        .Load_bar(SET_TIME_N),
        .D(min_in_lo[3:0]),
        .Q(min_out_lo[3:0]),
        .RCO(rco_unused[2]),
        .ENP(1'b1),

        .Clear_bar(reset_min_lo_n),
        .ENT(eq_xx_xx_59)
    );
    // 4-bit synchronous counter for min_hi
    ttl_74163 min_hi (
        .Clk(clk_1Hz),
        .Load_bar(SET_TIME_N),
        .D({1'b0, min_in_hi[2:0]}),
        .Q({out_unused[1], min_out_hi[2:0]}),
        .RCO(rco_unused[3]),
        .ENP(1'b1),

        .Clear_bar(reset_min_hi_n),
        .ENT(eq_xx_x9_59)
    );
    // 4-bit synchronous counter for hr_lo
    ttl_74163 hr_lo (
        .Clk(clk_1Hz),
        .Load_bar(SET_TIME_N),
        .D(hr_in_lo[3:0]),
        .Q(hr_out_lo[3:0]),
        .RCO(rco_unused[4]),
        .ENP(1'b1),

        .Clear_bar(reset_hr_lo_n),
        .ENT(eq_xx_59_59)
    );
    // 4-bit synchronous counter for hr_hi
    ttl_74163 hr_hi (
        .Clk(clk_1Hz),
        .Load_bar(SET_TIME_N),
        .D({2'b00, hr_in_hi[1:0]}),
        .Q({out_unused[3:2], hr_out_hi[1:0]}),
        .RCO(rco_unused[5]),
        .ENP(1'b1),

        .Clear_bar(reset_hr_hi_n),
        .ENT(eq_x9_59_59)
    );

endmodule

/* verilator lint_on UNUSEDSIGNAL */
/* verilator lint_on UNDRIVEN */