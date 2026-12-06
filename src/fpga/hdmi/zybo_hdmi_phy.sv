// Written by Codex (GPT-6.2 Sol) for Peppermint. Ported from eru-32 rtl/periph/zybo_hdmi_phy.sv.
// Agent-written. Parallel HDMI protocol from hdl-util (see hdmi/SOURCES.md).
module zybo_hdmi_phy #(
    parameter bit VGA = 1'b0,
    parameter int START_Y = 0,
    parameter bit SAMPLE_CLOCK = 1'b0
) (
    input  wire        clk_125_i,
    input  wire        rst_i,
    input  wire [23:0] rgb_i,
    output wire        pixel_clk_o,
    output wire        sample_clk_o,
    output wire        pixel_rst_o,
    output wire [11:0] x_o,
    output wire [11:0] y_o,
    output wire        hdmi_clk_p,
    output wire        hdmi_clk_n,
    output wire [2:0]  hdmi_d_p,
    output wire [2:0]  hdmi_d_n,
    output wire        locked_o,
    output wire        hdmi_out_en
);
    wire ref_clk;
    wire feedback_raw, feedback;
    wire pixel_clk_raw, serial_clk_raw, serial_clk, sample_clk_raw;
    wire locked;
    assign locked_o = locked;

    IBUF ref_buffer (.I(clk_125_i), .O(ref_clk));

    // VCO 742.1875 MHz in VIC4, 625 MHz in VIC1. Both output pairs are 5:1.
    MMCME2_BASE #(
        .CLKIN1_PERIOD(8.0),
        .DIVCLK_DIVIDE(VGA ? 5 : 4),
        .CLKFBOUT_MULT_F(VGA ? 25.0 : 23.75),
        .CLKOUT0_DIVIDE_F(VGA ? 25.0 : 10.0),
        .CLKOUT1_DIVIDE(VGA ? 5 : 2),
        .CLKOUT2_DIVIDE(5)
    ) video_mmcm (
        .CLKIN1(ref_clk), .CLKFBIN(feedback), .RST(rst_i), .PWRDWN(1'b0),
        .CLKFBOUT(feedback_raw), .CLKFBOUTB(), .LOCKED(locked),
        .CLKOUT0(pixel_clk_raw), .CLKOUT0B(), .CLKOUT1(serial_clk_raw), .CLKOUT1B(),
        .CLKOUT2(sample_clk_raw), .CLKOUT2B(), .CLKOUT3(), .CLKOUT3B(), .CLKOUT4(), .CLKOUT5(), .CLKOUT6()
    );

    BUFG feedback_buffer (.I(feedback_raw), .O(feedback));
    BUFG pixel_buffer (.I(pixel_clk_raw), .O(pixel_clk_o));
    BUFG serial_buffer (.I(serial_clk_raw), .O(serial_clk));

    if (SAMPLE_CLOCK) begin : gen_sample_clock
        BUFG sample_buffer (.I(sample_clk_raw), .O(sample_clk_o));
    end else assign sample_clk_o = pixel_clk_o;

    // Assert even if the pixel clock stops. Release in the OSERDES CLKDIV domain.
    wire reset_async = rst_i || !locked;
    (* ASYNC_REG = "TRUE" *) logic [3:0] reset_pipe = '1;

    always_ff @(posedge pixel_clk_o or posedge reset_async) begin
        if (reset_async) reset_pipe <= '1;
        else reset_pipe <= {reset_pipe[2:0], 1'b0};
    end

    assign pixel_rst_o = reset_pipe[3];
    assign hdmi_out_en = !pixel_rst_o;

    wire [10:0] x;
    wire [9:0] y;
    wire [9:0] pixel_symbols [2:0];
    wire [15:0] silence [1:0];
    assign x_o = 12'(x);
    assign y_o = 12'(y);
    assign silence[0] = 16'd0;
    assign silence[1] = 16'd0;

    hdmi_parallel #(
        .VIDEO_ID_CODE(VGA ? 1 : 4), .BIT_WIDTH(11), .BIT_HEIGHT(10),
        .DVI_OUTPUT(1'b0), .VIDEO_REFRESH_RATE(VGA ? 25e6 / (800 * 525) : 74.21875e6 / (1650 * 750)),
        .AUDIO_RATE(48000), .AUDIO_BIT_WIDTH(16), .START_Y(START_Y)
    ) protocol (
        .clk_pixel(pixel_clk_o), .clk_pixel_x5(serial_clk), .clk_audio(1'b0),
        .reset(pixel_rst_o), .rgb(rgb_i), .audio_sample_word(silence),
        .tmds(), .tmds_clock(), .tmds_parallel(pixel_symbols),
        .cx(x), .cy(y), .frame_width(), .frame_height(),
        .screen_width(), .screen_height()
    );

    wire [3:0] positive, negative;
    assign {hdmi_clk_p, hdmi_d_p} = positive;
    assign {hdmi_clk_n, hdmi_d_n} = negative;

    for (genvar lane = 0; lane < 4; lane++) begin : gen_tmds
        wire [9:0] symbol;
        wire shift1, shift2, serial;

        if (lane == 3) begin : gen_clock_lane
            assign symbol = 10'b1111100000;
        end else begin : gen_data_lane
            assign symbol = pixel_symbols[lane];
        end

        // D1 transmits first. The 10-bit cascade adds slave D3 and D4 after master D8.
        OSERDESE2 #(
            .DATA_RATE_OQ("DDR"), .DATA_WIDTH(10), .SERDES_MODE("MASTER"),
            .DATA_RATE_TQ("SDR"), .TRISTATE_WIDTH(1)
        ) serializer_master (
            .CLK(serial_clk), .CLKDIV(pixel_clk_o), .OCE(1'b1), .RST(pixel_rst_o),
            .D1(symbol[0]), .D2(symbol[1]), .D3(symbol[2]), .D4(symbol[3]),
            .D5(symbol[4]), .D6(symbol[5]), .D7(symbol[6]), .D8(symbol[7]),
            .SHIFTIN1(shift1), .SHIFTIN2(shift2), .SHIFTOUT1(), .SHIFTOUT2(),
            .T1(1'b0), .T2(1'b0), .T3(1'b0), .T4(1'b0), .TBYTEIN(1'b0), .TCE(1'b0),
            .OQ(serial), .OFB(), .TFB(), .TQ(), .TBYTEOUT()
        );

        OSERDESE2 #(
            .DATA_RATE_OQ("DDR"), .DATA_WIDTH(10), .SERDES_MODE("SLAVE"),
            .DATA_RATE_TQ("SDR"), .TRISTATE_WIDTH(1)
        ) serializer_slave (
            .CLK(serial_clk), .CLKDIV(pixel_clk_o), .OCE(1'b1), .RST(pixel_rst_o),
            .D1(1'b0), .D2(1'b0), .D3(symbol[8]), .D4(symbol[9]),
            .D5(1'b0), .D6(1'b0), .D7(1'b0), .D8(1'b0),
            .SHIFTIN1(1'b0), .SHIFTIN2(1'b0), .SHIFTOUT1(shift1), .SHIFTOUT2(shift2),
            .T1(1'b0), .T2(1'b0), .T3(1'b0), .T4(1'b0), .TBYTEIN(1'b0), .TCE(1'b0),
            .OQ(), .OFB(), .TFB(), .TQ(), .TBYTEOUT()
        );

        OBUFDS output_buffer (.I(serial), .O(positive[lane]), .OB(negative[lane]));
    end
endmodule
