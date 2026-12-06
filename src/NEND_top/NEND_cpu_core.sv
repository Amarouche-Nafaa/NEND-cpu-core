`timescale 1ns/1ps

module NEND_cpu_core
    import cpu_sv_package::*;
#(
    parameter logic [31:0] RESET_ADDR  = 32'h0000_0000,
    parameter logic [31:0] RESET_MTVEC = 32'h0000_0000,
    parameter logic [31:0] HART_ID     = 32'h0000_0000
)(
    input  logic        clk_i,
    input  logic        rst_ni,

    // =========================================================================
    // Instruction Memory Interface (OUT to Wrapper)
    // =========================================================================
    output logic [31:0] pc_o,
    output logic [31:0] pc_next_o,
    input  logic [31:0] instr_i,

    // =========================================================================
    // Data Memory / MMIO Interface (OUT to Wrapper / Address Decoder)
    // =========================================================================
    output logic        dmem_re_o,
    output logic [3:0]  dmem_we_o,
    output logic [31:0] dmem_addr_o,
    output logic [31:0] dmem_wdata_o,
    input  logic [31:0] dmem_rdata_i,

    // =========================================================================
    // Interrupt & Debug Interface
    // =========================================================================
    input  logic        irq_soft_i,
    input  logic        irq_timer_i,
    input  logic        irq_ext_i,
    output logic        ebreak_o
);

    // =========================================================================
    // INTERNAL BUSES & WIRES
    // =========================================================================
    logic [31:0] pc_curr, pc_next, pc_plus_4, normal_pc_next;
    assign pc_o = pc_curr;
    assign pc_next_o = pc_next;

    // Decoded Instruction Fields
    opcode_e     op;
    logic [4:0]  rd, rs1, rs2;
    logic [2:0]  f3;
    logic [6:0]  f7;
    logic [11:0] csr_addr;
    logic [31:0] imm;

    // Datapath Control Signals
    sel_alu_a_e  s1_sel;
    sel_alu_b_e  s2_sel;
    alu_op_e     alu_op;
    wb_sel_e     d2r;
    pc_src_e     pc_src;
    logic        is_br, is_jal, is_jalr;
    logic        mem_re, master_mem_we;
    logic        rf_we, rf_we_gated;

    // Zicsr & Trap Signals
    logic        csr_re, csr_we, csr_illegal;
    csr_op_e     csr_op;
    csr_src_e    csr_src_sel;
    logic [31:0] csr_rdata;
    logic        is_ecall, is_ebreak, is_mret;
    logic        mstatus_mie, mie_msie, mie_mtie, mie_meie;
    logic [31:0] trap_target, mepc;
    logic        trap_taken;
    logic [31:0] trap_cause, trap_val;

    // Datapath
    logic [31:0] rs1_val, rs2_val, rf_wd;
    logic [31:0] alu_a, alu_b, alu_res;
    logic        z_flag, s_flag, ov_flag, carry_flag;

    // Memory Alignment & Exception Flags
    logic [31:0] aligned_wdata, lau_res;
    logic [3:0]  sau_strobe;
    logic        adrs_1, adrs_0;
    logic        illegal_instr;
    logic        instr_misaligned;
    logic        load_misaligned;
    logic        store_misaligned;

    // =========================================================================
    // 0. THE CLOCK EDGE (PC Register Update)
    // =========================================================================
    pc_reg #(
        .RESET_ADDR (RESET_ADDR)
    ) u_pc_reg (
        .clk_i   (clk_i),
        .rst_ni  (rst_ni),
        .pc_d_i  (pc_next),
        .pc_q_o  (pc_curr)
    );

    // =========================================================================
    // 1. FETCH (Instruction Tier)
    // =========================================================================
    pc_plus_4 u_pc_plus_4 (
        .pc_curr_i   (pc_curr),
        .pc_plus_4_o (pc_plus_4)
    );

    // =========================================================================
    // 2. DECODE & CONTROL (Control Tier)
    // =========================================================================
    decoder u_decoder (
        .instr_i    (instr_i),
        .op_o       (op),
        .rd_o       (rd),
        .f3_o       (f3),
        .rs1_o      (rs1),
        .rs2_o      (rs2),
        .f7_o       (f7),
        .csr_addr_o (csr_addr),
        .imm_o      (imm)
    );

    ctrl u_ctrl (
        .opcode_i         (op),
        .funct3_i         (f3),
        .funct7_i         (f7),
        .rd_i             (rd),
        .rs1_i            (rs1),
        .csr_addr_i       (csr_addr),
        .is_cond_branch_o (is_br),
        .is_jal_o         (is_jal),
        .is_jalr_o        (is_jalr),
        .alu_src1_ctrl_o  (s1_sel),
        .alu_src2_ctrl_o  (s2_sel),
        .alu_ctrl_o       (alu_op),
        .datamem_re_o     (mem_re),
        .datamem_we_o     (master_mem_we),
        .dataMem2Reg_o    (d2r),
        .regfile_we_o     (rf_we),
        .csr_re_o         (csr_re),
        .csr_we_o         (csr_we),
        .csr_op_o         (csr_op),
        .csr_src_sel_o    (csr_src_sel),
        .is_ecall_o       (is_ecall),
        .is_ebreak_o      (is_ebreak),
        .is_mret_o        (is_mret),
        .illegal_instr_o  (illegal_instr)
    );

    // =========================================================================
    // 3. REGISTER FILE READ & TRAP-GATED WRITE
    // =========================================================================
    assign rf_we_gated = rf_we & ~trap_taken;

    reg_file u_reg_file (
        .clk_i   (clk_i),
        .we_i    (rf_we_gated),
        .rs1_i   (rs1),
        .rs2_i   (rs2),
        .rd_i    (rd),
        .wd_i    (rf_wd),
        .rd1_o   (rs1_val),
        .rd2_o   (rs2_val)
    );

    // =========================================================================
    // 4. EXECUTION (ALU Tier)
    // =========================================================================
    alu_in_muxes u_alu_muxes (
        .pc_curr_i (pc_curr),
        .rs1_val_i (rs1_val),
        .rs2_val_i (rs2_val),
        .imm_i     (imm),
        .s1_sel_i  (s1_sel),
        .s2_sel_i  (s2_sel),
        .alu_a_o   (alu_a),
        .alu_b_o   (alu_b)
    );

    alu u_alu (
        .src1_i    (alu_a),
        .src2_i    (alu_b),
        .alu_op_i  (alu_op),
        .res_o     (alu_res),
        .z_o       (z_flag),
        .s_o       (s_flag),
        .ovfl_o    (ov_flag),
        .carry_o   (carry_flag)
    );

    // =========================================================================
    // 5. DATA MEMORY TIER (Memory Sub-system)
    // =========================================================================
    assign adrs_1       = alu_res[1];
    assign adrs_0       = alu_res[0];
    assign dmem_addr_o  = alu_res;
    assign dmem_wdata_o = aligned_wdata;

    sau u_sau (
        .mem_we_i           (master_mem_we),
        .rs2_val_i          (rs2_val),
        .adrs_1_i           (adrs_1),
        .adrs_0_i           (adrs_0),
        .f3_i               (f3),
        .wdata_o            (aligned_wdata),
        .strobe_o           (sau_strobe),
        .store_misaligned_o (store_misaligned)
    );

    lau u_lau (
        .mem_re_i          (mem_re),
        .mem_data_i        (dmem_rdata_i),
        .adrs_1_i          (adrs_1),
        .adrs_0_i          (adrs_0),
        .f3_i              (f3),
        .aligned_data_o    (lau_res),
        .load_misaligned_o (load_misaligned)
    );

    // Suppress external RAM/MMIO writes & reads on any trap (exceptions or interrupts)
    assign dmem_we_o = trap_taken ? 4'b0000 : sau_strobe;
    assign dmem_re_o = mem_re & ~trap_taken;

    // =========================================================================
    // 6. CSR REGISTER FILE & TRAP CONTROLLER (Zicsr + M-Mode)
    // =========================================================================
    csr_file #(
        .RESET_MTVEC (RESET_MTVEC),
        .HART_ID     (HART_ID)
    ) u_csr_file (
        .clk_i         (clk_i),
        .rst_ni        (rst_ni),
        .csr_addr_i    (csr_addr),
        .csr_re_i      (csr_re),
        .csr_we_i      (csr_we),
        .csr_op_i      (csr_op),
        .csr_src_sel_i (csr_src_sel),
        .rs1_val_i     (rs1_val),
        .uimm_i        (rs1),
        .trap_taken_i  (trap_taken),
        .is_mret_i     (is_mret),
        .pc_curr_i     (pc_curr),
        .trap_cause_i  (trap_cause),
        .trap_val_i    (trap_val),
        .irq_soft_i    (irq_soft_i),
        .irq_timer_i   (irq_timer_i),
        .irq_ext_i     (irq_ext_i),
        .csr_rdata_o   (csr_rdata),
        .csr_illegal_o (csr_illegal),
        .mstatus_mie_o (mstatus_mie),
        .mie_msie_o    (mie_msie),
        .mie_mtie_o    (mie_mtie),
        .mie_meie_o    (mie_meie),
        .trap_target_o (trap_target),
        .mepc_o        (mepc)
    );

    trap_ctrl u_trap_ctrl (
        .mstatus_mie_i      (mstatus_mie),
        .mie_msie_i         (mie_msie),
        .mie_mtie_i         (mie_mtie),
        .mie_meie_i         (mie_meie),
        .irq_soft_i         (irq_soft_i),
        .irq_timer_i        (irq_timer_i),
        .irq_ext_i          (irq_ext_i),
        .illegal_instr_i    (illegal_instr),
        .csr_illegal_i      (csr_illegal),
        .is_ecall_i         (is_ecall),
        .is_ebreak_i        (is_ebreak),
        .instr_misaligned_i (instr_misaligned),
        .load_misaligned_i  (load_misaligned),
        .store_misaligned_i (store_misaligned),
        .pc_curr_i          (pc_curr),
        .instr_i            (instr_i),
        .bad_pc_target_i    (normal_pc_next),
        .dmem_addr_i        (alu_res),
        .trap_taken_o       (trap_taken),
        .trap_cause_o       (trap_cause),
        .trap_val_o         (trap_val)
    );

    assign ebreak_o = trap_taken && (trap_cause == MCAUSE_BREAKPOINT);

    // =========================================================================
    // 7. WRITE-BACK SELECTION (Yellow Box)
    // =========================================================================
    rf_wb_mux u_rf_wb_mux (
        .alu_res_i   (alu_res),
        .lau_res_i   (lau_res),
        .pc_plus_4_i (pc_plus_4),
        .csr_rdata_i (csr_rdata),
        .d2r_sel_i   (d2r),
        .rf_wd_o     (rf_wd)
    );

    // =========================================================================
    // 8. NEXT PC CALCULATION (Branch / Jump / Trap / MRET)
    // =========================================================================
    bcu u_bcu (
        .f3_i             (f3),
        .z_i              (z_flag),
        .s_i              (s_flag),
        .ovfl_i           (ov_flag),
        .carry_i          (carry_flag),
        .is_cond_branch_i (is_br),
        .is_jal_i         (is_jal),
        .is_jalr_i        (is_jalr),
        .pc_src_o         (pc_src)
    );

    next_pc_logic u_next_pc_logic (
        .pc_curr_i          (pc_curr),
        .pc_plus_4_i        (pc_plus_4),
        .imm_i              (imm),
        .alu_res_i          (alu_res),
        .pc_src_i           (pc_src),
        .trap_taken_i       (trap_taken),
        .is_mret_i          (is_mret),
        .trap_target_i      (trap_target),
        .mepc_i             (mepc),
        .pc_next_o          (pc_next),
        .normal_pc_next_o   (normal_pc_next),
        .instr_misaligned_o (instr_misaligned)
    );

endmodule
