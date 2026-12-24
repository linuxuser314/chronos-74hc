`default_nettype none

module time_input_validity_check_gold (
    input  logic [3:0] sec_lo_in,
    input  logic [3:0] sec_hi_in,
    input  logic [3:0] min_lo_in,
    input  logic [3:0] min_hi_in,
    input  logic [3:0] hr_lo_in,
    input  logic [3:0] hr_hi_in,

    output logic       invalid_input
);

    logic [3:0] sec_lo_in_unused;
    logic [1:0] hr_lo_in_unused;

    // assumes that inputs are valid inputs from DIP BCD rotary switches
    `ifdef FORMAL
        always_comb begin
            assume (sec_lo_in <= 4'd9);
            assume (sec_hi_in <= 4'd9);
            assume (min_lo_in <= 4'd9);
            assume (min_hi_in <= 4'd9);
            assume (hr_lo_in  <= 4'd9);
            assume (hr_hi_in  <= 4'd9);
        end
    `endif

    assign sec_lo_in_unused = sec_lo_in;
    assign hr_lo_in_unused  = hr_lo_in[1:0];

    always_comb begin
        invalid_input = 1'b0;
        if (sec_hi_in > 4'd5) begin
            invalid_input = 1'b1;
        end
        if (min_hi_in > 4'd5) begin
            invalid_input = 1'b1;
        end
        if ((hr_hi_in * 4'd10 + hr_lo_in) > 8'd23) begin
            invalid_input = 1'b1;
        end
    end

endmodule

`default_nettype wire
