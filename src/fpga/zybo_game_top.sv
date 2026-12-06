`timescale 1ns/1ps

// Board top for the original Zybo Rev. B (Z-7010) with HDMI output.
// BTN0 holds reset; BTN1 is the debounced machine-external-interrupt input.
module zybo_game_top #(
    parameter FIRMWARE = "build/zybo/life.hex"
) (
    input  logic       clk,
    input  logic [3:0] btn,
    input  logic [3:0] sw,
    output logic [3:0] led,
    output logic       hdmi_clk_p,
    output logic       hdmi_clk_n,
    output logic [2:0] hdmi_d_p,
    output logic [2:0] hdmi_d_n,
    output logic       hdmi_out_en
);
    logic        clk_25;
    logic        pixel_rst;
    logic        clock_locked;
    logic        rst_ni;
    logic [11:0] hdmi_x, hdmi_y;
    logic        hdmi_active;
    logic [4:0]  vga_r;
    logic [5:0]  vga_g;
    logic [4:0]  vga_b;
    logic [23:0] rgb_q;

    assign rst_ni      = ~pixel_rst;
    assign hdmi_active = (hdmi_x < 12'd640) && (hdmi_y < 12'd480);

    zybo_hdmi_phy #(
        .VGA(1'b1)
    ) u_hdmi (
        .clk_125_i   (clk),
        .rst_i       (btn[0]),
        .rgb_i       (rgb_q),
        .pixel_clk_o (clk_25),
        .sample_clk_o(),
        .pixel_rst_o (pixel_rst),
        .x_o         (hdmi_x),
        .y_o         (hdmi_y),
        .hdmi_clk_p  (hdmi_clk_p),
        .hdmi_clk_n  (hdmi_clk_n),
        .hdmi_d_p    (hdmi_d_p),
        .hdmi_d_n    (hdmi_d_n),
        .locked_o    (clock_locked),
        .hdmi_out_en (hdmi_out_en)
    );

    // Align RGB565->RGB888 with hdmi_parallel's 1-cycle video_data_period pipeline.
    always_ff @(posedge clk_25 or posedge pixel_rst) begin
        if (pixel_rst) begin
            rgb_q <= 24'd0;
        end else begin
            rgb_q <= {
                vga_r, vga_r[4:2],
                vga_g, vga_g[5:4],
                vga_b, vga_b[4:2]
            };
        end
    end

    nend_zybo_soc #(
        .FIRMWARE(FIRMWARE),
        .USE_EXT_VIDEO_XY(1'b1)
    ) u_soc (
        .clk_i       (clk_25),
        .rst_ni      (rst_ni),
        .buttons_i   (btn),
        .switches_i  (sw),
        .ext_x_i     (hdmi_x[9:0]),
        .ext_y_i     (hdmi_y[9:0]),
        .ext_active_i(hdmi_active),
        .leds_o      (led),
        .vga_r_o     (vga_r),
        .vga_g_o     (vga_g),
        .vga_b_o     (vga_b),
        .vga_hs_o    (),
        .vga_vs_o    ()
    );
endmodule
