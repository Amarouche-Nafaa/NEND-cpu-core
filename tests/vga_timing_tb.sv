`timescale 1ns/1ps

// One complete 640x480 VGA frame check for the Zybo pixel-timing generator.
// Expected totals: 800 clocks/line, 525 lines/frame; HSYNC low for 96 clocks,
// VSYNC low for two complete lines, and 640x480 active pixels.
module vga_timing_tb;
    localparam integer H_ACTIVE = 640;
    localparam integer H_TOTAL  = 800;
    localparam integer H_SYNC_START = 656;
    localparam integer H_SYNC_END   = 752;
    localparam integer V_ACTIVE = 480;
    localparam integer V_TOTAL  = 525;
    localparam integer V_SYNC_START = 490;
    localparam integer V_SYNC_END   = 492;
    localparam integer FRAME_CLOCKS = H_TOTAL * V_TOTAL;

    logic clk = 1'b0;
    logic rst_ni = 1'b0;
    logic [9:0] x;
    logic [9:0] y;
    logic active;
    logic hsync;
    logic vsync;

    logic [9:0] expected_h;
    logic [9:0] expected_v;
    logic expected_active;
    integer cycle;
    integer active_count;
    integer hsync_low_count;
    integer vsync_low_count;

    always #20 clk = ~clk; // 25 MHz pixel clock

    vga_timing dut (
        .clk_i(clk),
        .rst_ni(rst_ni),
        .x_o(x),
        .y_o(y),
        .active_o(active),
        .hsync_o(hsync),
        .vsync_o(vsync)
    );

    initial begin
        active_count = 0;
        hsync_low_count = 0;
        vsync_low_count = 0;
        expected_h = 10'd0;
        expected_v = 10'd0;

        repeat (3) @(negedge clk);
        rst_ni = 1'b1;

        // Sample after each rising edge so nonblocking counter updates settle.
        // This visits every (x,y) coordinate exactly once over one frame.
        for (cycle = 0; cycle < FRAME_CLOCKS; cycle = cycle + 1) begin
            @(posedge clk);
            #1;

            expected_h = (cycle + 1) % H_TOTAL;
            expected_v = ((cycle + 1) / H_TOTAL) % V_TOTAL;
            expected_active = (expected_h < H_ACTIVE) && (expected_v < V_ACTIVE);

            if ((x !== expected_h) || (y !== expected_v)) begin
                $fatal(1,
                    "VGA coordinate mismatch at cycle %0d: expected (%0d,%0d), got (%0d,%0d)",
                    cycle + 1, expected_h, expected_v, x, y);
            end
            if (active !== expected_active) begin
                $fatal(1,
                    "VGA active mismatch at (%0d,%0d): expected %0b, got %0b",
                    x, y, expected_active, active);
            end
            if (hsync !== !((expected_h >= H_SYNC_START) &&
                            (expected_h < H_SYNC_END))) begin
                $fatal(1, "HSYNC polarity/window mismatch at x=%0d", expected_h);
            end
            if (vsync !== !((expected_v >= V_SYNC_START) &&
                            (expected_v < V_SYNC_END))) begin
                $fatal(1, "VSYNC polarity/window mismatch at y=%0d", expected_v);
            end

            if (active) active_count = active_count + 1;
            if (!hsync) hsync_low_count = hsync_low_count + 1;
            if (!vsync) vsync_low_count = vsync_low_count + 1;
        end

        if (active_count != H_ACTIVE * V_ACTIVE)
            $fatal(1, "Active-pixel count mismatch: expected %0d, got %0d",
                   H_ACTIVE * V_ACTIVE, active_count);
        if (hsync_low_count != (H_SYNC_END - H_SYNC_START) * V_TOTAL)
            $fatal(1, "HSYNC-low count mismatch: got %0d", hsync_low_count);
        if (vsync_low_count != (V_SYNC_END - V_SYNC_START) * H_TOTAL)
            $fatal(1, "VSYNC-low count mismatch: got %0d", vsync_low_count);

        $display("PASS: VGA one-frame timing (640x480 active, 800x525 total)");
        $display("      active=%0d, HSYNC-low=%0d, VSYNC-low=%0d clocks",
                 active_count, hsync_low_count, vsync_low_count);
        $finish;
    end
endmodule
