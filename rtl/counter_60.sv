`default_nettype none

module counter_60 (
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

    logic [1:0] Y_unused;

    logic rollover_low;

    // 4-bit Counter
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
    // 4-bit Counter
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
    // Quad 2-input AND
    ttl_7408 rollover_comparator (
        .A_2D({
            // Check for low == 9
            {time_out_low[3], time_out_low[0]},
            // Check for high == 5
            {time_out_high[2], time_out_high[0]},
            // Unused bits
            2'b00, 2'b00
        }),
        .Y({
            // Check for low == 9
            rollover_low,

            // Check for high == 5
            rollover_out,

            //unused bits
            Y_unused
        })
    );

endmodule
