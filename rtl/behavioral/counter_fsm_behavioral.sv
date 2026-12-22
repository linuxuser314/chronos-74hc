`default_nettype none

/* verilator lint_off UNUSEDSIGNAL */
/* verilator lint_off UNDRIVEN */

module counter_fsm_behavioral (
    input  logic      clk_1Hz,
    input  logic       POWER_ON_RESET_N,
    input  logic       SET_TIME_N,
    input  logic [3:0] minutes_in_high,
    input  logic [3:0] minutes_in_low,
    input  logic [3:0] hours_in_high,
    input  logic [3:0] hours_in_low,

    output logic [3:0] hours_out_high,
    output logic [3:0] hours_out_low,
    output logic [3:0] minutes_out_high,
    output logic [3:0] minutes_out_low,
    output logic [3:0] seconds_out_high,
    output logic [3:0] seconds_out_low
);

endmodule

/* verilator lint_on UNUSEDSIGNAL */
/* verilator lint_on UNDRIVEN */
