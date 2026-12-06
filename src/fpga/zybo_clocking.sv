`timescale 1ns/1ps

// Original Zybo Rev. B clock: 125 MHz board oscillator -> 25 MHz pixel/CPU.
module zybo_clocking (
    input  logic clk_125_i,
    input  logic rst_ni,
    output logic clk_25_o,
    output logic locked_o
);
`ifdef SYNTHESIS
    logic clkfb, clkfb_buf, clk25_unbuf;

    MMCME2_BASE #(
        .CLKIN1_PERIOD    (8.000),
        .DIVCLK_DIVIDE    (1),
        .CLKFBOUT_MULT_F  (8.000),
        .CLKOUT0_DIVIDE_F (40.000),
        .STARTUP_WAIT     ("FALSE")
    ) u_mmcm (
        .CLKIN1   (clk_125_i),
        .CLKFBIN  (clkfb_buf),
        .RST      (~rst_ni),
        .CLKFBOUT (clkfb),
        .CLKOUT0  (clk25_unbuf),
        .LOCKED   (locked_o),
        .PWRDWN   (1'b0)
    );

    BUFG u_fb_buf (.I(clkfb),      .O(clkfb_buf));
    BUFG u_25_buf (.I(clk25_unbuf),.O(clk_25_o));
`else
    // Simulation-only model: exact 40 ns period, matching the MMCM output.
    initial begin
        clk_25_o = 1'b0;
        locked_o = 1'b0;
    end
    always begin
        #20;
        if (!rst_ni) begin
            clk_25_o = 1'b0;
            locked_o = 1'b0;
        end else begin
            clk_25_o = ~clk_25_o;
            locked_o = 1'b1;
        end
    end
`endif
endmodule
