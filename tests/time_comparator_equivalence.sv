`default_nettype none

module time_comparator_golden (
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
    assign alarm_time_eq =
                    ( time_hr_lo ==  alarm_hr_lo) &
                    ( time_hr_hi ==  alarm_hr_hi) &
                    (time_min_lo == alarm_min_lo) &
                    (time_min_hi == alarm_min_hi) &
                    (time_sec_lo == '0          ) &
                    (time_sec_hi == '0           );
    endmodule

`default_nettype wire
