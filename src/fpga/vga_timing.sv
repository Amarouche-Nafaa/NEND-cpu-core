`timescale 1ns/1ps

module vga_timing (
    input  logic       clk_i,
    input  logic       rst_ni,
    output logic [9:0] x_o,
    output logic [9:0] y_o,
    output logic       active_o,
    output logic       hsync_o,
    output logic       vsync_o
);
    logic [9:0] h_q;
    logic [9:0] v_q;

    always_ff @(posedge clk_i or negedge rst_ni) begin
        if (!rst_ni) begin
            h_q <= '0;
            v_q <= '0;
        end else if (h_q == 10'd799) begin
            h_q <= '0;
            v_q <= (v_q == 10'd524) ? '0 : v_q + 10'd1;
        end else begin
            h_q <= h_q + 10'd1;
        end
    end

    assign x_o      = h_q;
    assign y_o      = v_q;
    assign active_o = (h_q < 10'd640) && (v_q < 10'd480);
    assign hsync_o  = ~((h_q >= 10'd656) && (h_q < 10'd752));
    assign vsync_o  = ~((v_q >= 10'd490) && (v_q < 10'd492));
endmodule
