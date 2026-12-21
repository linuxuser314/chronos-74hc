`default_nettype none

module counter_fsm (
    input  logic       clk_1Hz,
    input  logic       POWER_ON_RESET_N,
    input  logic       SET_TIME_N,

    input  logic       carry_in_bit,
    input  logic [3:0] time_in_high,
    input  logic [3:0] time_in_low,

    output logic       rollover_out,
    output logic [3:0] time_out_high,
    output logic [3:0] time_out_low
);

    logic Y_unused [1:0];

    logic rollover_low;

    ttl_74163 counter_low (
        .Clk(clk_1Hz),
        .Clear_bar(POWER_ON_RESET_N),
        .Load_bar(SET_TIME_N),
        .D(time_in_low[3:0]),
        .Q(time_out_low[3:0]),
    
        .ENP(1'b1),
        .ENT(carry_in_bit),
        .RCO()
    );
     ttl_74163 counter_high (
        .Clk(clk_1Hz),
        .Clear_bar(POWER_ON_RESET_N),
        .Load_bar(SET_TIME_N),
        .D(time_in_high[3:0]),
        .Q(time_out_high[3:0]),
    
        .ENP(1'b1),
        .ENT(rollover_low),
        .RCO()
    );
    ttl_7400 rollover_comparator (
        .A_2D({
            // Check for low == 9
            time_out_low[3],

            // Check for high == 5
            time_out_high[2],

            // unused bits
            1'b0,
            1'b0,

            // Check for low == 10
            time_out_low[1],

            // Check for high == 5
            time_out_low[0],

            // unused bits
            1'b0,
            1'b0
        }),
        .Y({
            // Check for low == 9
            rollover_low,

            // Check for high == 5
            rollover_out,

            //unused bits
            ,Y_unused
        })
    );

endmodule
