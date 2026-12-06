`timescale 1ns/1ps

module NEND_top #(
    parameter int          IMEM_DEPTH  = 1024,
    parameter int          DMEM_DEPTH  = 1024,
    parameter logic [31:0] RESET_ADDR  = 32'h0000_0000,
    parameter logic [31:0] RESET_MTVEC = 32'h0000_0000,
    parameter logic [31:0] HART_ID     = 32'h0000_0000,
    parameter              INIT_FILE   = "firmware.hex"
)(
    input  logic clk_i,
    input  logic rst_ni,
    input  logic irq_soft_i,
    input  logic irq_timer_i,
    input  logic irq_ext_i,
    output logic ebreak_o
);

    logic [31:0] core_pc_to_imem;
    logic [31:0] core_pc_next_to_imem;
    logic [31:0] imem_instr_to_core;

    logic        core_dmem_re; // Ready for future MMIO address decoder
    logic [3:0]  core_dmem_we;
    logic [31:0] core_dmem_addr;
    logic [31:0] core_dmem_wdata;
    logic [31:0] dmem_rdata_to_core;

    NEND_cpu_core #(
        .RESET_ADDR  (RESET_ADDR),
        .RESET_MTVEC (RESET_MTVEC),
        .HART_ID     (HART_ID)
    ) u_cpu_core (
        .clk_i        (clk_i),
        .rst_ni       (rst_ni),
        .pc_o         (core_pc_to_imem),
        .pc_next_o    (core_pc_next_to_imem),
        .instr_i      (imem_instr_to_core),
        .dmem_re_o    (core_dmem_re),
        .dmem_we_o    (core_dmem_we),
        .dmem_addr_o  (core_dmem_addr),
        .dmem_wdata_o (core_dmem_wdata),
        .dmem_rdata_i (dmem_rdata_to_core),
        .irq_soft_i   (irq_soft_i),
        .irq_timer_i  (irq_timer_i),
        .irq_ext_i    (irq_ext_i),
        .ebreak_o     (ebreak_o)
    );

    instr_mem_wrapper #(
        .DEPTH     (IMEM_DEPTH),
        .INIT_FILE (INIT_FILE)
    ) u_instr_mem (
        .clk_i     (clk_i),
        .rst_ni    (rst_ni),
        .pc_i      (core_pc_to_imem),
        .pc_next_i (core_pc_next_to_imem),
        .instr_o   (imem_instr_to_core)
    );

    data_mem_wrapper #(
        .DEPTH (DMEM_DEPTH)
    ) u_data_mem (
        .clk_i  (clk_i),
        .we_i   (core_dmem_we),
        .addr_i (core_dmem_addr),
        .wd_i   (core_dmem_wdata),
        .rd_o   (dmem_rdata_to_core)
    );

endmodule
