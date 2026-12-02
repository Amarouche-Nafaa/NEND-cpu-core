`timescale 1ns/1ps

module trap_ctrl
    import cpu_sv_package::*;
(
    // Interrupt Enable State (from csr_file)
    input  logic        mstatus_mie_i,
    input  logic        mie_msie_i,
    input  logic        mie_mtie_i,
    input  logic        mie_meie_i,

    // Raw Asynchronous Interrupt Lines
    input  logic        irq_soft_i,
    input  logic        irq_timer_i,
    input  logic        irq_ext_i,

    // Synchronous Exception Sources
    input  logic        illegal_instr_i,
    input  logic        csr_illegal_i,
    input  logic        is_ecall_i,
    input  logic        is_ebreak_i,
    input  logic        instr_misaligned_i,
    input  logic        load_misaligned_i,
    input  logic        store_misaligned_i,

    // Context Payloads for mtval
    input  logic [31:0] pc_curr_i,
    input  logic [31:0] instr_i,
    input  logic [31:0] bad_pc_target_i,
    input  logic [31:0] dmem_addr_i,

    // Trap Decision Outputs
    output logic        trap_taken_o,
    output logic [31:0] trap_cause_o,
    output logic [31:0] trap_val_o
);

    logic irq_ext_active;
    logic irq_soft_active;
    logic irq_timer_active;

    assign irq_ext_active   = mstatus_mie_i && mie_meie_i && irq_ext_i;
    assign irq_soft_active  = mstatus_mie_i && mie_msie_i && irq_soft_i;
    assign irq_timer_active = mstatus_mie_i && mie_mtie_i && irq_timer_i;

    // Priority Order (RISC-V Privileged Spec):
    //   1. Enabled Asynchronous Interrupts: MEI > MSI > MTI
    //   2. Synchronous Exceptions of Current Instruction
    always_comb begin
        trap_taken_o = 1'b0;
        trap_cause_o = '0;
        trap_val_o   = '0;

        if (irq_ext_active) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_IRQ_M_EXT;
            trap_val_o   = '0;
        end else if (irq_soft_active) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_IRQ_M_SOFT;
            trap_val_o   = '0;
        end else if (irq_timer_active) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_IRQ_M_TIMER;
            trap_val_o   = '0;
        end else if (illegal_instr_i || csr_illegal_i) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_ILLEGAL_INSTR;
            trap_val_o   = instr_i;
        end else if (is_ebreak_i) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_BREAKPOINT;
            trap_val_o   = pc_curr_i;
        end else if (is_ecall_i) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_ECALL_M;
            trap_val_o   = '0;
        end else if (instr_misaligned_i) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_INSTR_MISALIGNED;
            trap_val_o   = bad_pc_target_i;
        end else if (load_misaligned_i) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_LOAD_MISALIGNED;
            trap_val_o   = dmem_addr_i;
        end else if (store_misaligned_i) begin
            trap_taken_o = 1'b1;
            trap_cause_o = MCAUSE_STORE_MISALIGNED;
            trap_val_o   = dmem_addr_i;
        end
    end

endmodule
