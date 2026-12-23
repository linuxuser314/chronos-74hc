`default_nettype none

//Note: this module has been abandond in favor of integrating the counter_60 logic directly into counter_fsm.

module counter_60 (
    input  logic       clk_1Hz,
    input  logic       POWER_ON_RESET_N,
    input  logic       SET_TIME_N,

    input  logic       carry_in_bit, 
    input  logic [3:0] time_in_high,
    input  logic [3:0] time_in_low,

    output logic       carry_out_bit,
    output logic [3:0] time_out_high,
    output logic [3:0] time_out_low
);

  
    logic [2:0] Y_and_unused;
    logic [3:0] Y_not_unused;
    logic [1:0] RCO_unused;

    logic rollover_low;
    logic rollover_high;
    logic rollover_low_not;
    logic rollover_high_not;
    logic reset_low;
    logic reset_high;
    logic high_is_five;

    // 4-bit Counter
    ttl_74163 counter_low (
        .Clk(clk_1Hz),
        .Clear_bar(reset_low),
        .Load_bar(SET_TIME_N),
        .D(time_in_low[3:0]),
        .Q(time_out_low[3:0]),
    
        .ENP(1'b1),
        .ENT(carry_in_bit),
        .RCO(RCO_unused[0])
    );
    // 4-bit Counter
     ttl_74163 counter_high (
        .Clk(clk_1Hz),
        .Clear_bar(reset_high),
        .Load_bar(SET_TIME_N),
        .D(time_in_high[3:0]),
        .Q(time_out_high[3:0]),
    
        .ENP(1'b1),
        .ENT(rollover_low),
        .RCO(RCO_unused[1])
    );
    
    // Quad 2-input AND
    ttl_7408 rollover_reset_check (
        .A_2D({
            // Check for low == 9
            {time_out_low[3], time_out_low[0]},
            // Check for high == 5
            {time_out_high[2], time_out_high[0]},
            
            //Clear counters when they wrap around or when power turns on.
            {rollover_low_not, POWER_ON_RESET_N},
            {rollover_high_not, POWER_ON_RESET_N}
        }),
        .Y({
            // Check for low == 9
            rollover_low,

            // Check for high == 5
            high_is_five,

            // Clear counters when they wrap around or when power turns on.
            reset_low,
            reset_high
        })
    );
    // Quad 2-input AND
    ttl_7408 high_rollover_reset_check (
        .A_2D({
            // Check for low == 9 & high == 5
            {rollover_low, high_is_five},
            
            {2'b00},
            {2'b00},
            {2'b00}
        }),
        .Y({
            // Check for low == 9 & high == 5
            rollover_high,

            Y_and_unused
        })
    );
    // Hex inverter
    ttl_7404 reset_inverter (
        .A({
            rollover_low,
            rollover_high,
            // unused bits
            4'b0000
        }),
        .Y({
            rollover_low_not,
            rollover_high_not,
            // unused bits
            Y_not_unused
        })
    );
    assign carry_out_bit = rollover_high;
endmodule
