`default_nettype none

module counter_60_behavioral (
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

    always_ff @(posedge clk_1Hz) begin
        carry_out_bit <= 1'b0;
        if(!POWER_ON_RESET_N) begin
            time_out_low <= 4'b0000;
            time_out_high <= 4'b0000;
        end
        else if(!SET_TIME_N) begin
            time_out_low <= time_in_low;
            time_out_high <= time_in_high;
        end
        else begin
            if (carry_in_bit) begin
                time_out_low <= time_out_low + 1;
                if (time_out_low == 4'b1001) begin
                    time_out_low <= 4'b0000;
                    time_out_high <= time_out_high + 1;
                    if(time_out_high == 4'b0101) begin
                        time_out_high <= 4'b0000;
                        carry_out_bit <= 1'b1;
                    end
                end
            end
        end
    end

endmodule
