`timescale 1ns/1ps

module NEND_bram_tb;
    logic clk_i  = 1'b0;
    logic rst_ni = 1'b0;
    logic ebreak_o;

    always #20 clk_i = ~clk_i; // 25 MHz (40 ns period)

    NEND_top #(
        .IMEM_DEPTH (1024),
        .DMEM_DEPTH (1024),
        .INIT_FILE  ("build/empty.hex")
    ) dut (
        .clk_i       (clk_i),
        .rst_ni      (rst_ni),
        .irq_soft_i  (1'b0),
        .irq_timer_i (1'b0),
        .irq_ext_i   (1'b0),
        .ebreak_o    (ebreak_o)
    );

    initial begin
        $dumpfile("build/NEND_bram_waves.vcd");
        $dumpvars(0, NEND_bram_tb);

        // Wait 1 ns so instr_mem_wrapper's initial block finishes first
        #1;
        dut.u_instr_mem.bram[0] = 32'h1000_0093; // 0x00: addi x1, x0, 0x100
        dut.u_instr_mem.bram[1] = 32'h02A0_0113; // 0x04: addi x2, x0, 42
        dut.u_instr_mem.bram[2] = 32'h0020_A023; // 0x08: sw   x2, 0(x1)
        dut.u_instr_mem.bram[3] = 32'h0000_A183; // 0x0C: lw   x3, 0(x1)  (1-cycle BRAM read)
        dut.u_instr_mem.bram[4] = 32'h0081_8213; // 0x10: addi x4, x3, 8  (depends on lw)
        dut.u_instr_mem.bram[5] = 32'h0040_A223; // 0x14: sw   x4, 4(x1)
        dut.u_instr_mem.bram[6] = 32'h0010_0073; // 0x18: ebreak

        repeat (2) @(negedge clk_i);
        rst_ni = 1'b1;

        repeat (10) @(posedge clk_i);

        if (dut.u_data_mem.bram[64] === 32'd42 &&
            dut.u_data_mem.bram[65] === 32'd50) begin
            $display("BRAM PASS: DMEM[0x100]=%0d, DMEM[0x104]=%0d",
                     dut.u_data_mem.bram[64], dut.u_data_mem.bram[65]);
        end else begin
            $display("BRAM FAIL: DMEM[0x100]=0x%08h (exp 42), DMEM[0x104]=0x%08h (exp 50)",
                     dut.u_data_mem.bram[64], dut.u_data_mem.bram[65]);
            $fatal(1);
        end

        $finish;
    end
endmodule