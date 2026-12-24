`default_nettype none

// A simple combinational module that determines if the two times are equal using 7485 comparator chips.
// It only fires when time_sec_lo and time_sec_hi are both zero, with no alarm_sec inputs.se

module time_comparator (
    input  logic [3:0] time_sec_lo,
    input  logic [2:0] time_sec_hi,
    input  logic [3:0] time_min_lo,
    input  logic [2:0] time_min_hi,
    input  logic [3:0] time_hr_lo,
    input  logic [1:0] time_hr_hi,

    input  logic [3:0] alarm_min_lo,
    input  logic [2:0] alarm_min_hi,
    input  logic [3:0] alarm_hr_lo,
    input  logic [1:0] alarm_hr_hi,

    output logic       alarm_time_eq
);

    logic sec_hi_eq_zero_n;
    logic sec_lo_eq_zero_n;
    logic eq_stage_0;
    logic eq_stage_1;
    logic eq_stage_2;

    logic [3:0] cmp_aless_unused;
    logic [3:0] cmp_agreater_unused;

    assign sec_hi_eq_zero_n = time_sec_hi[2] | time_sec_hi[1] | time_sec_hi[0];
    assign sec_lo_eq_zero_n = time_sec_lo[3] | time_sec_lo[2] | time_sec_lo[1] | time_sec_lo[0];

    // Comparator cascade
    ttl_7485 comparator_0 (
        .A            (alarm_min_lo),
        .B            ( time_min_lo),
        .Equal_in     (1'b1),
        .ALess_in     (1'b0),
        .AGreater_in  (1'b0),
        .Equal_out    (eq_stage_0),
        .ALess_out    (cmp_aless_unused[0]),
        .AGreater_out (cmp_agreater_unused[0])
    );

    ttl_7485 comparator_1 (
        .A            ({alarm_min_hi, 1'b0}),
        .B            ({ time_min_hi, 1'b0}),
        .Equal_in     (eq_stage_0),
        .ALess_in     (1'b0),
        .AGreater_in  (1'b0),
        .Equal_out    (eq_stage_1),
        .ALess_out    (cmp_aless_unused[1]),
        .AGreater_out (cmp_agreater_unused[1])
    );

    ttl_7485 comparator_2 (
        .A            (alarm_hr_lo),
        .B            ( time_hr_lo),
        .Equal_in     (eq_stage_1),
        .ALess_in     (1'b0),
        .AGreater_in  (1'b0),
        .Equal_out    (eq_stage_2),
        .ALess_out    (cmp_aless_unused[2]),
        .AGreater_out (cmp_agreater_unused[2])
    );

    ttl_7485 comparator_3 (
        .A            ({alarm_hr_hi, sec_hi_eq_zero_n, sec_lo_eq_zero_n}),
        .B            ({ time_hr_hi, 1'b0, 1'b0}),
        .Equal_in     (eq_stage_2),
        .ALess_in     (1'b0),
        .AGreater_in  (1'b0),
        .Equal_out    (alarm_time_eq),
        .ALess_out    (cmp_aless_unused[3]),
        .AGreater_out (cmp_agreater_unused[3])
    );

endmodule

`default_nettype wire
