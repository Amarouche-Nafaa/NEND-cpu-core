`timescale 1ns/1ps

// Application-level simulation for the FPGA SoC. Run from the repository root:
//   make -f Makefile.zybo sim APP=life
//   make -f Makefile.zybo sim APP=weighted_min
//   make -f Makefile.zybo sim APP=pid_controller
module nend_zybo_soc_tb #(
    parameter integer EXPECT_MODE = 0,
    parameter FIRMWARE_PATH = "build/zybo/sim.hex"
);
    localparam integer START_TIMEOUT = 1000000;
    localparam integer EVENT_TIMEOUT = 1000000;

    logic clk = 1'b0;
    logic rst_ni = 1'b0;
    logic [3:0] buttons = 4'b0000;
    logic [3:0] switches = 4'b0000;
    logic [3:0] leds;
    logic [4:0] vga_r;
    logic [5:0] vga_g;
    logic [4:0] vga_b;
    logic vga_hs;
    logic vga_vs;
    logic saw_hsync_low = 1'b0;

    logic [63:0] forced_time;
    integer cycles;

    // 25 MHz SoC clock (40 ns period).
    always #20 clk = ~clk;

    always @(posedge clk) begin
        if (rst_ni && !vga_hs) saw_hsync_low <= 1'b1;
        if (rst_ni && leds[3]) $fatal(1, "CPU entered an ebreak trap");
    end

    nend_zybo_soc #(
        .FIRMWARE(FIRMWARE_PATH),
        .BUTTON_DEBOUNCE_CYCLES(4)
    ) dut (
        .clk_i(clk), .rst_ni(rst_ni), .buttons_i(buttons), .switches_i(switches),
        .leds_o(leds), .vga_r_o(vga_r), .vga_g_o(vga_g), .vga_b_o(vga_b),
        .vga_hs_o(vga_hs), .vga_vs_o(vga_vs)
    );

    initial begin
        repeat (5) @(negedge clk);
        rst_ni = 1'b1;

        // Wait for crt0, main(), and the complete application initialization.
        // Do not stop at the first live cell: seed_board() writes the cells
        // sequentially, so the other patterns may not have reached MMIO yet.
        cycles = 0;
        if (EXPECT_MODE == 0) begin
            while (((dut.life_cells_q[82]  !== 1'b1) || // glider
                    (dut.life_cells_q[123] !== 1'b1) ||
                    (dut.life_cells_q[161] !== 1'b1) ||
                    (dut.life_cells_q[162] !== 1'b1) ||
                    (dut.life_cells_q[163] !== 1'b1) ||
                    (dut.life_cells_q[420] !== 1'b1) || // blinker
                    (dut.life_cells_q[460] !== 1'b1) ||
                    (dut.life_cells_q[500] !== 1'b1) ||
                    (dut.life_cells_q[830] !== 1'b1) || // stable block
                    (dut.life_cells_q[831] !== 1'b1) ||
                    (dut.life_cells_q[870] !== 1'b1) ||
                    (dut.life_cells_q[871] !== 1'b1) ||
                    (dut.video_text_q[0] !== 8'h47)) && // 'G' in GAME OF LIFE
                   (cycles < START_TIMEOUT)) begin
                @(negedge clk);
                cycles = cycles + 1;
            end
            if ((dut.life_cells_q[82]  !== 1'b1) ||
                (dut.life_cells_q[123] !== 1'b1) ||
                (dut.life_cells_q[161] !== 1'b1) ||
                (dut.life_cells_q[162] !== 1'b1) ||
                (dut.life_cells_q[163] !== 1'b1) ||
                (dut.life_cells_q[420] !== 1'b1) ||
                (dut.life_cells_q[460] !== 1'b1) ||
                (dut.life_cells_q[500] !== 1'b1) ||
                (dut.life_cells_q[830] !== 1'b1) ||
                (dut.life_cells_q[831] !== 1'b1) ||
                (dut.life_cells_q[870] !== 1'b1) ||
                (dut.life_cells_q[871] !== 1'b1))
                $fatal(1, "Game of Life seed patterns did not finish initializing");
            if (dut.video_text_q[0] !== 8'h47)
                $fatal(1, "Life generation header was not written to video MMIO");
        end else begin
            while ((leds[1:0] !== EXPECT_MODE[1:0]) && (cycles < START_TIMEOUT)) begin
                @(negedge clk);
                cycles = cycles + 1;
            end
            if (leds[1:0] !== EXPECT_MODE[1:0])
                $fatal(1, "App mode not initialized; expected %0d, got %0d",
                       EXPECT_MODE, leds[1:0]);
        end

        if (leds[3]) $fatal(1, "ebreak LED asserted during startup");

        case (EXPECT_MODE)
            0: begin
                // Header text is stored by software and rendered by the VGA text overlay.
                if (dut.video_text_q[0] !== "G")
                    $fatal(1, "Life generation header was not written to video MMIO");
            end
            1: begin
                cycles = 0;
                while (((dut.video_val0_q != 32'd120) ||
                        (dut.video_val1_q != 32'd120) ||
                        (dut.video_val2_q != 32'd216)) &&
                       (cycles < START_TIMEOUT)) begin
                    @(negedge clk);
                    cycles = cycles + 1;
                end
                if ((dut.video_val0_q != 32'd120) ||
                    (dut.video_val1_q != 32'd120) ||
                    (dut.video_val2_q != 32'd216))
                    $fatal(1, "Weighted-min result mismatch: xbar=%0d ybar=%0d costbar=%0d",
                           dut.video_val0_q, dut.video_val1_q, dut.video_val2_q);
            end
            2: begin
                cycles = 0;
                while (((dut.video_val0_q != 32'd75) ||
                        (dut.video_val1_q != 32'd180)) &&
                       (cycles < START_TIMEOUT)) begin
                    @(negedge clk);
                    cycles = cycles + 1;
                end
                if ((dut.video_val0_q != 32'd75) || (dut.video_val1_q != 32'd180))
                    $fatal(1, "PI controller initial display was not initialized");
            end
            default: $fatal(1, "Unsupported EXPECT_MODE=%0d", EXPECT_MODE);
        endcase

        // Press BTN1 long enough to pass the synchronizer and debounce filter.
        @(negedge clk);
        buttons[1] = 1'b1;
        repeat (24) @(negedge clk);
        buttons[1] = 1'b0;

        cycles = 0;
        while ((dut.u_cpu.u_csr_file.mcause_q !== 32'h8000000B) &&
               (cycles < EVENT_TIMEOUT)) begin
            @(negedge clk);
            cycles = cycles + 1;
        end
        if (dut.u_cpu.u_csr_file.mcause_q !== 32'h8000000B)
            $fatal(1, "BTN1 did not cause a machine external interrupt (MEI)");

        cycles = 0;
        while ((leds[2] !== 1'b0) && (cycles < EVENT_TIMEOUT)) begin
            @(negedge clk);
            cycles = cycles + 1;
        end
        if (leds[2] !== 1'b0)
            $fatal(1, "External interrupt pending flag was not acknowledged by software");

        case (EXPECT_MODE)
            0: begin
                // The vertical blinker at x=20 becomes horizontal on y=11.
                cycles = 0;
                while ((dut.life_cells_q[459] !== 1'b1) && (cycles < EVENT_TIMEOUT)) begin
                    @(negedge clk);
                    cycles = cycles + 1;
                end
                if (dut.life_cells_q[459] !== 1'b1)
                    $fatal(1, "Game of Life did not advance after BTN1 interrupt");
            end
            1: begin
                if ((dut.video_val0_q != 32'd120) ||
                    (dut.video_val1_q != 32'd120) ||
                    (dut.video_val2_q != 32'd216))
                    $fatal(1, "Weighted-min result changed after BTN1 refresh");
            end
            2: begin
                cycles = 0;
                while ((dut.video_val1_q != 32'd240) && (cycles < EVENT_TIMEOUT)) begin
                    @(negedge clk);
                    cycles = cycles + 1;
                end
                if (dut.video_val1_q != 32'd240)
                    $fatal(1, "BTN1 did not toggle the PI-controller setpoint to 80 C");
            end
        endcase

        // Force the free-running timer to its compare value to test the MTI
        // handler quickly. The ISR calculates its next deadline from the live
        // mtime, so do not assume an exact value based on the pre-ISR snapshot.
        if (EXPECT_MODE != 0) begin
            forced_time = dut.mtimecmp_q;
            force dut.mtime_q = forced_time;

            cycles = 0;
            while ((dut.u_cpu.u_csr_file.mcause_q !== 32'h80000007) &&
                   (cycles < EVENT_TIMEOUT)) begin
                @(negedge clk);
                cycles = cycles + 1;
            end
            if (dut.u_cpu.u_csr_file.mcause_q !== 32'h80000007)
                $fatal(1, "Machine timer interrupt (MTI) was not serviced");

            // The C helper writes mtimecmp in three stores. Wait for its final
            // high-word write, not the temporary all-ones value used mid-update.
            cycles = 0;
            while (((dut.mtimecmp_q[63:32] == 32'hFFFF_FFFF) ||
                    (dut.mtimecmp_q == forced_time)) &&
                   (cycles < EVENT_TIMEOUT)) begin
                @(negedge clk);
                cycles = cycles + 1;
            end
            if ((dut.mtimecmp_q[63:32] == 32'hFFFF_FFFF) ||
                (dut.mtimecmp_q == forced_time))
                $fatal(1, "Timer ISR did not finish updating mtimecmp");

            release dut.mtime_q;
            if (dut.mtimecmp_q <= dut.mtime_q)
                $fatal(1, "Timer ISR left mtimecmp at or behind mtime");
        end

        if (!saw_hsync_low)
            $fatal(1, "VGA horizontal sync did not run");

        $display("PASS: NEND Zybo SoC simulation, app mode %0d", EXPECT_MODE);
        $finish;
    end
endmodule
