`default_nettype none

module time_input_validity_check (
    input  logic [3:0] sec_lo_in,
    input  logic [3:0] sec_hi_in,
    input  logic [3:0] min_lo_in,
    input  logic [3:0] min_hi_in,
    input  logic [3:0] hr_lo_in,
    input  logic [3:0] hr_hi_in,

    output logic       invalid_input
);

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

    assign invalid_input =
        sec_hi_in[3] | (sec_hi_in[2] & sec_hi_in[1]) | // is 8+ or is 6/7
        min_hi_in[3] | (min_hi_in[2] & min_hi_in[1]) | // is 8+ or is 6/7
        ((hr_hi_in[0] & hr_hi_in[1]) | hr_hi_in[2] | hr_hi_in[3]) | // is hi 3 or 4+
        (hr_hi_in[1] & ~hr_hi_in[0] & (hr_lo_in[3] | hr_lo_in[2])); // is hi = 2 and lo is 4+

endmodule

`default_nettype wire