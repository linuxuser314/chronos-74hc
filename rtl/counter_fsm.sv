`default_nettype none
/* Core clock FSM module in discrete logic.
This module implements the core clock FSM. It counts xx:xx:xx in hr, min, and sec.
It has a 1-Hz clock input (posedge triggered), a synchronous power-on-reset input, and a synchronous negative set time input.
It pulls in time from the inputs when set time is pulled low, setting sec to zero.
It uses unusual width busses to eliminate extra wires for unused bits.
It assumes that inputs are valid and does not check for invalid inputs.
Behavior with invalid inputs may cause arbitrary behavior, including arbitrary display values and incorrect time counting.
Invalid inputs will not cause latchup or other timing issues.
*/


/* verilator lint_off UNUSEDSIGNAL */
/* verilator lint_off UNDRIVEN */

module counter_fsm_behavioral (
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

    logic [3:0] out_unused;
    logic [5:0] rco_unused;

    ttl_74163 sec_lo (
        .Clk(clk_1Hz),
        .Load_bar(SET_TIME_N),
        .D(sec_in_lo[3:0]),
        .Q(sec_out_lo[3:0]),

        .RCO(rco_unused[0]),
        .ENP(1'b1),
        .ENT(),
        .Clear_bar()
    );
    ttl_74163 sec_hi (
        .Clk(clk_1Hz),
        .Load_bar(SET_TIME_N),
        .ENP(1'b1),
        .RCO(rco_unused[1]),
        .D({1'b0, sec_in_hi[2:0]}),
        .Q({out_unused[0], sec_out_hi[2:0]}),

        .ENT(),
        .Clear_bar()
    );
    ttl_74163 min_lo (
        .Clk(clk_1Hz),
        .Clear_bar(),
        .Load_bar(SET_TIME_N),
        .D(min_in_lo[3:0]),
        .Q(min_out_lo[3:0]),

        .ENP(1'b1),
        .ENT(),
        .RCO(rco_unused[2])
    );
    ttl_74163 min_hi (
        .Clk(clk_1Hz),
        .Clear_bar(),
        .Load_bar(SET_TIME_N),
        .D({1'b0, min_in_hi[2:0]}),
        .Q({out_unused[1], min_out_hi[2:0]}),

        .ENP(1'b1),
        .ENT(),
        .RCO(rco_unused[3])
    );
    ttl_74163 hr_lo (
        .Clk(clk_1Hz),
        .Clear_bar(),
        .Load_bar(SET_TIME_N),
        .D(hr_in_lo[3:0]),
        .Q(hr_out_lo[3:0]),

        .ENP(1'b1),
        .ENT(),
        .RCO(rco_unused[4])
    );
    ttl_74163 hr_hi (
        .Clk(clk_1Hz),
        .Clear_bar(),
        .Load_bar(SET_TIME_N),
        .D({2'b00, hr_in_hi[1:0]}),
        .Q({out_unused[3:2], hr_out_hi[1:0]}),

        .ENP(1'b1),
        .ENT(),
        .RCO(rco_unused[5])
    );

endmodule

/* verilator lint_on UNUSEDSIGNAL */
/* verilator lint_on UNDRIVEN */