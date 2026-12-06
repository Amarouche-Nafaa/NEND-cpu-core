`timescale 1ns/1ps

module NEND_top_tb;
    import cpu_sv_package::*;

    // =========================================================================
    // 1. DUT SIGNALS & INSTANTIATION
    // =========================================================================
    localparam int          IMEM_DEPTH  = 1024;
    localparam int          DMEM_DEPTH  = 1024;
    localparam logic [31:0] RESET_ADDR  = 32'h0000_0000; 
    localparam logic [31:0] RESET_MTVEC = 32'h0000_0000;
    localparam logic [31:0] HART_ID     = 32'h0000_0000;

    localparam logic [31:0] INSTR_NOP    = 32'h0000_0013;
    localparam logic [31:0] INSTR_ECALL  = 32'h0000_0073;
    localparam logic [31:0] INSTR_EBREAK = 32'h0010_0073;
    localparam logic [31:0] INSTR_MRET   = 32'h3020_0073;
    localparam logic [31:0] INSTR_FENCE  = 32'h0FF0_000F; // fence iorw, iorw

    logic clk_i;
    logic rst_ni;
    logic irq_soft_i;
    logic irq_timer_i;
    logic irq_ext_i;
    logic ebreak_o;

    logic last_ebreak;
    int   check_count;
    int   error_count;

    NEND_top #(
        .IMEM_DEPTH  (IMEM_DEPTH),
        .DMEM_DEPTH  (DMEM_DEPTH),
        .RESET_ADDR  (RESET_ADDR),
        .RESET_MTVEC (RESET_MTVEC),
        .HART_ID     (HART_ID),
        .INIT_FILE   ("build/empty.hex")
    ) dut (
        .clk_i       (clk_i),
        .rst_ni      (rst_ni),
        .irq_soft_i  (irq_soft_i),
        .irq_timer_i (irq_timer_i),
        .irq_ext_i   (irq_ext_i),
        .ebreak_o    (ebreak_o)
    );

    // =========================================================================
    // 2. RV32I + Zicsr INSTRUCTION ENCODERS
    // =========================================================================
    function automatic logic [31:0] enc_r(
        input logic [6:0] f7, input logic [4:0] rs2, input logic [4:0] rs1,
        input logic [2:0] f3, input logic [4:0] rd
    );
        return {f7, rs2, rs1, f3, rd, 7'h33};
    endfunction

    function automatic logic [31:0] enc_i(
        input logic signed [11:0] imm, input logic [4:0] rs1,
        input logic [2:0] f3, input logic [4:0] rd, input logic [6:0] op
    );
        return {imm, rs1, f3, rd, op};
    endfunction

    function automatic logic [31:0] enc_sh(
        input logic [6:0] f7, input logic [4:0] shamt, input logic [4:0] rs1,
        input logic [2:0] f3, input logic [4:0] rd
    );
        return {f7, shamt, rs1, f3, rd, 7'h13};
    endfunction

    function automatic logic [31:0] enc_s(
        input logic signed [11:0] imm, input logic [4:0] rs2,
        input logic [4:0] rs1, input logic [2:0] f3
    );
        return {imm[11:5], rs2, rs1, f3, imm[4:0], 7'h23};
    endfunction

    function automatic logic [31:0] enc_b(
        input logic signed [12:0] imm, input logic [4:0] rs2,
        input logic [4:0] rs1, input logic [2:0] f3
    );
        return {imm[12], imm[10:5], rs2, rs1, f3, imm[4:1], imm[11], 7'h63};
    endfunction

    function automatic logic [31:0] enc_u(
        input logic [19:0] imm20, input logic [4:0] rd, input logic [6:0] op
    );
        return {imm20, rd, op};
    endfunction

    function automatic logic [31:0] enc_j(
        input logic signed [20:0] imm, input logic [4:0] rd
    );
        return {imm[20], imm[10:1], imm[11], imm[19:12], rd, 7'h6F};
    endfunction

    function automatic logic [31:0] enc_csr(
        input logic [11:0] csr, input logic [4:0] rs1_uimm,
        input logic [2:0] f3, input logic [4:0] rd
    );
        return {csr, rs1_uimm, f3, rd, 7'h73};
    endfunction

    // =========================================================================
    // 3. SIMULATION & CHECKING HELPERS
    // =========================================================================
    task automatic put_imem(input logic [31:0] byte_addr, input logic [31:0] instr);
        dut.u_instr_mem.u_behav_macro.memory_array[byte_addr[31:2]] = instr;
    endtask

    task automatic put_dmem(input logic [31:0] byte_addr, input logic [31:0] word);
        dut.u_data_mem.u_behav_macro.memory_array[byte_addr[31:2]] = word;
    endtask

    task automatic reset_cpu();
        int idx;
        irq_soft_i  = 1'b0;
        irq_timer_i = 1'b0;
        irq_ext_i   = 1'b0;
        last_ebreak = 1'b0;
        clk_i       = 1'b0;
        rst_ni      = 1'b0;

        for (idx = 0; idx < IMEM_DEPTH; idx = idx + 1) begin
            dut.u_instr_mem.u_behav_macro.memory_array[idx] = INSTR_NOP;
        end
        for (idx = 0; idx < DMEM_DEPTH; idx = idx + 1) begin
            dut.u_data_mem.u_behav_macro.memory_array[idx] = 32'h0000_0000;
        end
        // Keep registers[0] untouched (X) to prove hardware x0 hardwiring
        for (idx = 1; idx < 32; idx = idx + 1) begin
            dut.u_cpu_core.u_reg_file.registers[idx] = 32'h0000_0000;
        end

        #5;
        rst_ni = 1'b1;
        #1;
    endtask

    task automatic step_cycles(input int n);
        int k;
        for (k = 0; k < n; k = k + 1) begin
            #4;
            last_ebreak = ebreak_o;
            clk_i       = 1'b1;
            #5;
            clk_i       = 1'b0;
            #1;
        end
    endtask

    task automatic check_eq(
        input string       tag,
        input logic [31:0] got,
        input logic [31:0] exp
    );
        check_count = check_count + 1;
        if (got !== exp) begin
            $display("  [FAIL] %s | exp=0x%08h got=0x%08h (PC=0x%08h t=%0t)",
                     tag, exp, got, dut.u_cpu_core.u_pc_reg.pc_q_o, $time);
            error_count = error_count + 1;
        end
    endtask

    task automatic check_bit(
        input string tag,
        input logic  got,
        input logic  exp
    );
        check_count = check_count + 1;
        if (got !== exp) begin
            $display("  [FAIL] %s | exp=%b got=%b (PC=0x%08h t=%0t)",
                     tag, exp, got, dut.u_cpu_core.u_pc_reg.pc_q_o, $time);
            error_count = error_count + 1;
        end
    endtask

    task automatic check_reg(input string tag, input int r, input logic [31:0] exp);
        check_eq(tag, dut.u_cpu_core.u_reg_file.registers[r], exp);
    endtask

    task automatic check_pc(input string tag, input logic [31:0] exp);
        check_eq(tag, dut.u_cpu_core.u_pc_reg.pc_q_o, exp);
    endtask

    task automatic check_dmem(input string tag, input logic [31:0] byte_addr, input logic [31:0] exp);
        check_eq(tag, dut.u_data_mem.u_behav_macro.memory_array[byte_addr[31:2]], exp);
    endtask

    // =========================================================================
    // SUITE 1: x0 HARDWIRING & U-TYPE (LUI, AUIPC)
    // =========================================================================
    task automatic test_suite_1_x0_and_utype();
        $display("[Suite 01] x0 Hardwiring, LUI, AUIPC");
        reset_cpu();

        // Try corrupting x0 via ADDI, LUI, AUIPC, JAL, CSRRW
        put_imem(32'h00, enc_i(12'sd99,    5'd0, 3'b000, 5'd0, 7'h13)); // addi x0, x0, 99
        put_imem(32'h04, enc_u(20'hABCDE,  5'd0, 7'h37));               // lui  x0, 0xABCDE
        put_imem(32'h08, enc_u(20'h12345,  5'd0, 7'h17));               // auipc x0, 0x12345
        put_imem(32'h0C, enc_r(7'h00, 5'd0, 5'd0, 3'b000, 5'd1));       // add  x1, x0, x0 (reads x0)
        // LUI edge cases (zero, normal, MSB=1)
        put_imem(32'h10, enc_u(20'h00000,  5'd2, 7'h37));               // lui  x2, 0x00000
        put_imem(32'h14, enc_u(20'h12345,  5'd3, 7'h37));               // lui  x3, 0x12345
        put_imem(32'h18, enc_u(20'hFFFFF,  5'd4, 7'h37));               // lui  x4, 0xFFFFF
        // AUIPC at non-zero PCs (positive & negative wrap)
        put_imem(32'h1C, enc_u(20'h00001,  5'd5, 7'h17));               // auipc x5, 1 -> 0x101C
        put_imem(32'h20, enc_u(20'hFFFFF,  5'd6, 7'h17));               // auipc x6, -1 -> 0xFFFF_F020

        step_cycles(9);
        check_reg("x0 remains 0",       1, 32'h0000_0000);
        check_reg("LUI 0",              2, 32'h0000_0000);
        check_reg("LUI 0x12345",        3, 32'h1234_5000);
        check_reg("LUI 0xFFFFF",        4, 32'hFFFF_F000);
        check_reg("AUIPC +0x1000",      5, 32'h0000_101C);
        check_reg("AUIPC -0x1000 wrap", 6, 32'hFFFF_F020);
        check_pc ("Suite 1 end PC",        32'h0000_0024);
    endtask

    // =========================================================================
    // SUITE 2: ALL 9 I-TYPE ALU INSTRUCTIONS + BOUNDARY EDGE CASES
    // =========================================================================
    task automatic test_suite_2_itype_alu();
        $display("[Suite 02] I-Type ALU (ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI)");
        reset_cpu();

        // Setup boundary constants
        put_imem(32'h00, enc_i( 12'sd2047, 5'd0, 3'b000, 5'd1, 7'h13)); // x1 = +2047
        put_imem(32'h04, enc_i(-12'sd2048, 5'd0, 3'b000, 5'd2, 7'h13)); // x2 = -2048 (0xFFFF_F800)
        put_imem(32'h08, enc_u(20'h80000,  5'd3, 7'h37));               // x3 = 0x8000_0000 (INT_MIN)
        put_imem(32'h0C, enc_i(-12'sd1,    5'd3, 3'b000, 5'd4, 7'h13)); // x4 = 0x7FFF_FFFF (INT_MAX)
        put_imem(32'h10, enc_i( 12'sd1,    5'd4, 3'b000, 5'd5, 7'h13)); // x5 = 0x8000_0000 (signed ovf)
        put_imem(32'h14, enc_i(-12'sd1,    5'd0, 3'b000, 5'd6, 7'h13)); // x6 = 0xFFFF_FFFF (-1)
        put_imem(32'h18, enc_i( 12'sd1,    5'd6, 3'b000, 5'd7, 7'h13)); // x7 = 0 (unsigned wrap)

        // SLTI edge cases
        put_imem(32'h1C, enc_i( 12'sd0,    5'd6, 3'b010, 5'd8,  7'h13)); // -1 < 0 -> 1
        put_imem(32'h20, enc_i(-12'sd1,    5'd0, 3'b010, 5'd9,  7'h13)); // 0 < -1 -> 0
        put_imem(32'h24, enc_i(-12'sd1,    5'd3, 3'b010, 5'd10, 7'h13)); // INT_MIN < -1 -> 1
        put_imem(32'h28, enc_i( 12'sd2047, 5'd1, 3'b010, 5'd11, 7'h13)); // equal -> 0

        // SLTIU edge cases (sign-extended imm compared unsigned!)
        put_imem(32'h2C, enc_i(-12'sd1,    5'd0, 3'b011, 5'd12, 7'h13)); // 0 <u 0xFFFF_FFFF -> 1
        put_imem(32'h30, enc_i(-12'sd1,    5'd6, 3'b011, 5'd13, 7'h13)); // 0xFFFF_FFFF <u 0xFFFF_FFFF -> 0
        put_imem(32'h34, enc_i( 12'sd1,    5'd0, 3'b011, 5'd14, 7'h13)); // seqz(0) -> 1
        put_imem(32'h38, enc_i( 12'sd1,    5'd1, 3'b011, 5'd15, 7'h13)); // seqz(2047) -> 0

        // XORI, ORI, ANDI
        put_imem(32'h3C, enc_i(-12'sd1,    5'd4, 3'b100, 5'd16, 7'h13)); // ~0x7FFF_FFFF = 0x8000_0000
        put_imem(32'h40, enc_i( 12'h0F5,   5'd0, 3'b110, 5'd17, 7'h13)); // 0 | 0x0F5
        put_imem(32'h44, enc_i(-12'sd16,   5'd17,3'b111, 5'd18, 7'h13)); // 0x0F5 & 0xFFFF_FFF0 = 0x0F0

        // SLLI, SRLI, SRAI (shamt = 0, 1, 31)
        put_imem(32'h48, enc_sh(7'h00, 5'd0,  5'd17, 3'b001, 5'd19));   // SLLI 0 -> 0x0F5
        put_imem(32'h4C, enc_sh(7'h00, 5'd31, 5'd17, 3'b001, 5'd20));   // SLLI 31 -> 0x8000_0000
        put_imem(32'h50, enc_sh(7'h00, 5'd0,  5'd3,  3'b101, 5'd21));   // SRLI 0 -> 0x8000_0000
        put_imem(32'h54, enc_sh(7'h00, 5'd31, 5'd3,  3'b101, 5'd22));   // SRLI 31 -> 0x0000_0001
        put_imem(32'h58, enc_sh(7'h20, 5'd31, 5'd3,  3'b101, 5'd23));   // SRAI 31 on neg -> 0xFFFF_FFFF
        put_imem(32'h5C, enc_sh(7'h20, 5'd31, 5'd4,  3'b101, 5'd24));   // SRAI 31 on pos -> 0x0000_0000
        put_imem(32'h60, enc_sh(7'h20, 5'd4,  5'd3,  3'b101, 5'd25));   // SRAI 4 on INT_MIN -> 0xF800_0000

        step_cycles(25);
        check_reg("ADDI +2047",        1,  32'h0000_07FF);
        check_reg("ADDI -2048",        2,  32'hFFFF_F800);
        check_reg("ADDI INT_MIN-1",    4,  32'h7FFF_FFFF);
        check_reg("ADDI INT_MAX+1",    5,  32'h8000_0000);
        check_reg("ADDI -1+1 wrap",    7,  32'h0000_0000);
        check_reg("SLTI -1 < 0",       8,  32'd1);
        check_reg("SLTI 0 < -1",       9,  32'd0);
        check_reg("SLTI INT_MIN < -1", 10, 32'd1);
        check_reg("SLTI eq",           11, 32'd0);
        check_reg("SLTIU 0 <u -1",     12, 32'd1);
        check_reg("SLTIU -1 <u -1",    13, 32'd0);
        check_reg("SLTIU seqz(0)",     14, 32'd1);
        check_reg("SLTIU seqz(nz)",    15, 32'd0);
        check_reg("XORI NOT",          16, 32'h8000_0000);
        check_reg("ORI 0x0F5",         17, 32'h0000_00F5);
        check_reg("ANDI -16",          18, 32'h0000_00F0);
        check_reg("SLLI 0",            19, 32'h0000_00F5);
        check_reg("SLLI 31",           20, 32'h8000_0000);
        check_reg("SRLI 0",            21, 32'h8000_0000);
        check_reg("SRLI 31",           22, 32'h0000_0001);
        check_reg("SRAI 31 neg",       23, 32'hFFFF_FFFF);
        check_reg("SRAI 31 pos",       24, 32'h0000_0000);
        check_reg("SRAI 4 neg",        25, 32'hF800_0000);
    endtask

    // =========================================================================
    // SUITE 3: ALL 10 R-TYPE ALU INSTRUCTIONS + SHAMT MASKING & OVERFLOW
    // =========================================================================
    task automatic test_suite_3_rtype_alu();
        $display("[Suite 03] R-Type ALU (ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND)");
        reset_cpu();

        // Setup operands: x1=INT_MIN, x2=INT_MAX, x3=0xAAAA_5555, x4=0x0F0F_F0F0, x5=32, x6=33, x7=31
        put_imem(32'h00, enc_u(20'h80000, 5'd1, 7'h37));                // x1 = 0x8000_0000
        put_imem(32'h04, enc_i(-12'sd1,   5'd1, 3'b000, 5'd2, 7'h13));  // x2 = 0x7FFF_FFFF
        put_imem(32'h08, enc_u(20'hAAAA5, 5'd3, 7'h37));
        put_imem(32'h0C, enc_i( 12'h555,  5'd3, 3'b110, 5'd3, 7'h13));  // x3 = 0xAAAA_5555
       
        put_imem(32'h10, enc_u(20'h0F0F0, 5'd4, 7'h37));
        put_imem(32'h14, enc_i( 12'h0F0,  5'd4, 3'b110, 5'd4, 7'h13));  // x4 = 0x0F0F_00F0
        put_imem(32'h18, enc_i( 12'sd32,  5'd0, 3'b000, 5'd5, 7'h13));  // x5 = 32 (shamt[4:0] == 0!)
        put_imem(32'h1C, enc_i( 12'sd33,  5'd0, 3'b000, 5'd6, 7'h13));  // x6 = 33 (shamt[4:0] == 1!)
        put_imem(32'h20, enc_i(-12'sd1,   5'd0, 3'b000, 5'd7, 7'h13));  // x7 = 0xFFFF_FFFF (shamt == 31!)

        // ADD & SUB
        put_imem(32'h24, enc_r(7'h00, 5'd2, 5'd1, 3'b000, 5'd8));       // ADD INT_MIN+INT_MAX = 0xFFFF_FFFF
        put_imem(32'h28, enc_r(7'h20, 5'd2, 5'd1, 3'b000, 5'd9));       // SUB INT_MIN-INT_MAX = 0x0000_0001
        put_imem(32'h2C, enc_r(7'h20, 5'd1, 5'd1, 3'b000, 5'd10));      // SUB a-a = 0

        // SLT & SLTU (signed overflow stress!)
        put_imem(32'h30, enc_r(7'h00, 5'd2, 5'd1, 3'b010, 5'd11));      // SLT INT_MIN < INT_MAX -> 1
        put_imem(32'h34, enc_r(7'h00, 5'd1, 5'd2, 3'b010, 5'd12));      // SLT INT_MAX < INT_MIN -> 0
        put_imem(32'h38, enc_r(7'h00, 5'd1, 5'd1, 3'b010, 5'd13));      // SLT eq -> 0
        put_imem(32'h3C, enc_r(7'h00, 5'd1, 5'd2, 3'b011, 5'd14));      // SLTU 0x7FFFFFFF <u 0x80000000 -> 1
        put_imem(32'h40, enc_r(7'h00, 5'd2, 5'd1, 3'b011, 5'd15));      // SLTU 0x80000000 <u 0x7FFFFFFF -> 0

        // XOR, OR, AND
        put_imem(32'h44, enc_r(7'h00, 5'd4, 5'd3, 3'b100, 5'd16));      // XOR
        put_imem(32'h48, enc_r(7'h00, 5'd4, 5'd3, 3'b110, 5'd17));      // OR
        put_imem(32'h4C, enc_r(7'h00, 5'd4, 5'd3, 3'b111, 5'd18));      // AND

        // SLL, SRL, SRA with shamt masking (rs2 = 32 -> 0, 33 -> 1, -1 -> 31)
        put_imem(32'h50, enc_r(7'h00, 5'd5, 5'd3, 3'b001, 5'd19));      // SLL by 32 (mask->0)
        put_imem(32'h54, enc_r(7'h00, 5'd6, 5'd3, 3'b001, 5'd20));      // SLL by 33 (mask->1)
        put_imem(32'h58, enc_r(7'h00, 5'd5, 5'd1, 3'b101, 5'd21));      // SRL by 32 (mask->0)
        put_imem(32'h5C, enc_r(7'h00, 5'd7, 5'd1, 3'b101, 5'd22));      // SRL by -1 (mask->31) -> 1
        put_imem(32'h60, enc_r(7'h20, 5'd5, 5'd1, 3'b101, 5'd23));      // SRA by 32 (mask->0) -> INT_MIN
        put_imem(32'h64, enc_r(7'h20, 5'd7, 5'd1, 3'b101, 5'd24));      // SRA by -1 (mask->31) -> -1
        put_imem(32'h68, enc_r(7'h20, 5'd6, 5'd2, 3'b101, 5'd25));      // SRA pos by 1 -> 0x3FFF_FFFF

        step_cycles(27);
        check_reg("ADD INT_MIN+INT_MAX", 8,  32'hFFFF_FFFF);
        check_reg("SUB INT_MIN-INT_MAX", 9,  32'h0000_0001);
        check_reg("SUB self",            10, 32'h0000_0000);
        check_reg("SLT INT_MIN<INT_MAX", 11, 32'd1);
        check_reg("SLT INT_MAX<INT_MIN", 12, 32'd0);
        check_reg("SLT eq",              13, 32'd0);
        check_reg("SLTU pos<high",       14, 32'd1);
        check_reg("SLTU high<pos",       15, 32'd0);
        check_reg("XOR",                 16, 32'hAAAA_5555 ^ 32'h0F0F_00F0);
        check_reg("OR",                  17, 32'hAAAA_5555 | 32'h0F0F_00F0);
        check_reg("AND",                 18, 32'hAAAA_5555 & 32'h0F0F_00F0);
        check_reg("SLL mask 32->0",      19, 32'hAAAA_5555);
        check_reg("SLL mask 33->1",      20, 32'h5554_AAAA);
        check_reg("SRL mask 32->0",      21, 32'h8000_0000);
        check_reg("SRL mask -1->31",     22, 32'h0000_0001);
        check_reg("SRA mask 32->0",      23, 32'h8000_0000);
        check_reg("SRA mask -1->31",     24, 32'hFFFF_FFFF);
        check_reg("SRA pos by 1",        25, 32'h3FFF_FFFF);
    endtask

    // =========================================================================
    // SUITE 4: ALL 8 LOADS & STORES (SB, SH, SW, LB, LH, LW, LBU, LHU)
    // =========================================================================
    task automatic test_suite_4_loads_stores();
        $display("[Suite 04] Loads & Stores (SB, SH, SW, LB, LH, LW, LBU, LHU + all byte lanes)");
        reset_cpu();

        // Pre-seed two DMEM words with distinct sign-bit patterns
        put_dmem(32'h0FC, 32'h89AB_CDEF); // All 4 bytes & both halfwords have MSB=1
        put_dmem(32'h100, 32'h1234_5678); // All 4 bytes & both halfwords have MSB=0

        put_imem(32'h00, enc_i(12'h100, 5'd0,  3'b000, 5'd1,  7'h13)); // x1 = 0x100 (base)
        // LW positive & negative offset
        put_imem(32'h04, enc_i( 12'sd0, 5'd1,  F3_LW,  5'd2,  7'h03)); // x2 = 0x1234_5678
        put_imem(32'h08, enc_i(-12'sd4, 5'd1,  F3_LW,  5'd3,  7'h03)); // x3 = 0x89AB_CDEF

        // LB & LBU across all 4 byte offsets (MSB=1 word at -4..-1)
        put_imem(32'h0C, enc_i(-12'sd4, 5'd1,  F3_LB,  5'd4,  7'h03)); // 0xFFFF_FFEF
        put_imem(32'h10, enc_i(-12'sd3, 5'd1,  F3_LB,  5'd5,  7'h03)); // 0xFFFF_FFCD
        put_imem(32'h14, enc_i(-12'sd2, 5'd1,  F3_LB,  5'd6,  7'h03)); // 0xFFFF_FFAB
        put_imem(32'h18, enc_i(-12'sd1, 5'd1,  F3_LB,  5'd7,  7'h03)); // 0xFFFF_FF89
        put_imem(32'h1C, enc_i(-12'sd4, 5'd1,  F3_LBU, 5'd8,  7'h03)); // 0x0000_00EF
        put_imem(32'h20, enc_i(-12'sd1, 5'd1,  F3_LBU, 5'd9,  7'h03)); // 0x0000_0089
        put_imem(32'h24, enc_i( 12'sd0, 5'd1,  F3_LB,  5'd10, 7'h03)); // 0x0000_0078 (pos)
        put_imem(32'h28, enc_i( 12'sd3, 5'd1,  F3_LB,  5'd11, 7'h03)); // 0x0000_0012 (pos)

        // LH & LHU at +0 and +2 (both MSB=1 and MSB=0 words)
        put_imem(32'h2C, enc_i(-12'sd4, 5'd1,  F3_LH,  5'd12, 7'h03)); // 0xFFFF_CDEF
        put_imem(32'h30, enc_i(-12'sd2, 5'd1,  F3_LH,  5'd13, 7'h03)); // 0xFFFF_89AB
        put_imem(32'h34, enc_i(-12'sd4, 5'd1,  F3_LHU, 5'd14, 7'h03)); // 0x0000_CDEF
        put_imem(32'h38, enc_i(-12'sd2, 5'd1,  F3_LHU, 5'd15, 7'h03)); // 0x0000_89AB
        put_imem(32'h3C, enc_i( 12'sd0, 5'd1,  F3_LH,  5'd16, 7'h03)); // 0x0000_5678
        put_imem(32'h40, enc_i( 12'sd2, 5'd1,  F3_LH,  5'd17, 7'h03)); // 0x0000_1234

        // SB into all 4 byte lanes at 0x104 without clobbering neighbors
        put_imem(32'h44, enc_i(12'h0AA, 5'd0,  3'b000, 5'd18, 7'h13));
        put_imem(32'h48, enc_i(12'h0BB, 5'd0,  3'b000, 5'd19, 7'h13));
        put_imem(32'h4C, enc_i(12'h0CC, 5'd0,  3'b000, 5'd20, 7'h13));
        put_imem(32'h50, enc_i(12'h0DD, 5'd0,  3'b000, 5'd21, 7'h13));
        put_imem(32'h54, enc_s(12'sd4,  5'd18, 5'd1,   F3_SB));
        put_imem(32'h58, enc_s(12'sd5,  5'd19, 5'd1,   F3_SB));
        put_imem(32'h5C, enc_s(12'sd6,  5'd20, 5'd1,   F3_SB));
        put_imem(32'h60, enc_s(12'sd7,  5'd21, 5'd1,   F3_SB));

        // SW then SH into lower (+0) and upper (+2) halfwords of 0x108
        put_imem(32'h64, enc_s(12'sd8,  5'd2,  5'd1,   F3_SW));        // 0x108 = 0x1234_5678
        put_imem(32'h68, enc_s(12'sd8,  5'd3,  5'd1,   F3_SH));        // 0x108 = 0x1234_CDEF
        put_imem(32'h6C, enc_s(12'sd10, 5'd2,  5'd1,   F3_SH));        // 0x108 = 0x5678_CDEF

        // Same-register overwrite LW x22, 0(x22)
        put_imem(32'h70, enc_i(12'h108, 5'd0,  3'b000, 5'd22, 7'h13));
        put_imem(32'h74, enc_i(12'sd0,  5'd22, F3_LW,  5'd22, 7'h03));

        step_cycles(30);
        check_reg ("LW +0",          2,  32'h1234_5678);
        check_reg ("LW -4",          3,  32'h89AB_CDEF);
        check_reg ("LB lane 0 neg",  4,  32'hFFFF_FFEF);
        check_reg ("LB lane 1 neg",  5,  32'hFFFF_FFCD);
        check_reg ("LB lane 2 neg",  6,  32'hFFFF_FFAB);
        check_reg ("LB lane 3 neg",  7,  32'hFFFF_FF89);
        check_reg ("LBU lane 0",     8,  32'h0000_00EF);
        check_reg ("LBU lane 3",     9,  32'h0000_0089);
        check_reg ("LB lane 0 pos",  10, 32'h0000_0078);
        check_reg ("LB lane 3 pos",  11, 32'h0000_0012);
        check_reg ("LH +0 neg",      12, 32'hFFFF_CDEF);
        check_reg ("LH +2 neg",      13, 32'hFFFF_89AB);
        check_reg ("LHU +0",         14, 32'h0000_CDEF);
        check_reg ("LHU +2",         15, 32'h0000_89AB);
        check_reg ("LH +0 pos",      16, 32'h0000_5678);
        check_reg ("LH +2 pos",      17, 32'h0000_1234);
        check_dmem("SB 4 lanes",     32'h104, 32'hDDCC_BBAA);
        check_dmem("SW+SH 2 lanes",  32'h108, 32'h5678_CDEF);
        check_reg ("LW self-base",   22, 32'h5678_CDEF);
    endtask

    // =========================================================================
    // SUITE 5: ALL 6 BRANCHES (TAKEN/NOT-TAKEN/OVERFLOW/BACKWARD) & JAL/JALR
    // =========================================================================
    task automatic test_suite_5_branches_jumps();
        $display("[Suite 05] Branches (BEQ, BNE, BLT, BGE, BLTU, BGEU) & Jumps (JAL, JALR)");
        reset_cpu();

        // x1 = INT_MIN (0x8000_0000), x2 = INT_MAX (0x7FFF_FFFF), x3 = INT_MIN
        put_imem(32'h00, enc_u(20'h80000, 5'd1, 7'h37));
        put_imem(32'h04, enc_i(-12'sd1,   5'd1, 3'b000, 5'd2, 7'h13));
        put_imem(32'h08, enc_u(20'h80000, 5'd3, 7'h37));

        // Each taken branch jumps over a poison instruction (+8)
        // BEQ: not-taken then taken
        put_imem(32'h0C, enc_b(13'sd8, 5'd2, 5'd1, F3_BEQ));            // NT -> 0x10
        put_imem(32'h10, enc_b(13'sd8, 5'd3, 5'd1, F3_BEQ));            // T  -> 0x18
        // BNE: not-taken then taken
        put_imem(32'h18, enc_b(13'sd8, 5'd3, 5'd1, F3_BNE));            // NT -> 0x1C
        put_imem(32'h1C, enc_b(13'sd8, 5'd2, 5'd1, F3_BNE));            // T  -> 0x24
        // BLT: signed overflow + equal
        put_imem(32'h24, enc_b(13'sd8, 5'd1, 5'd2, F3_BLT));            // INT_MAX < INT_MIN -> NT
        put_imem(32'h28, enc_b(13'sd8, 5'd3, 5'd1, F3_BLT));            // eq -> NT
        put_imem(32'h2C, enc_b(13'sd8, 5'd2, 5'd1, F3_BLT));            // INT_MIN < INT_MAX -> T (0x34)
        // BGE: signed overflow + equal
        put_imem(32'h34, enc_b(13'sd8, 5'd2, 5'd1, F3_BGE));            // INT_MIN >= INT_MAX -> NT
        put_imem(32'h38, enc_b(13'sd8, 5'd3, 5'd1, F3_BGE));            // eq -> T (0x40)
        put_imem(32'h40, enc_b(13'sd8, 5'd1, 5'd2, F3_BGE));            // INT_MAX >= INT_MIN -> T (0x48)
        // BLTU: unsigned high-bit + equal
        put_imem(32'h48, enc_b(13'sd8, 5'd2, 5'd1, F3_BLTU));           // 0x80000000 <u 0x7FFFFFFF -> NT
        put_imem(32'h4C, enc_b(13'sd8, 5'd3, 5'd1, F3_BLTU));           // eq -> NT
        put_imem(32'h50, enc_b(13'sd8, 5'd1, 5'd2, F3_BLTU));           // 0x7FFFFFFF <u 0x80000000 -> T (0x58)
        // BGEU: unsigned high-bit + equal
        put_imem(32'h58, enc_b(13'sd8, 5'd1, 5'd2, F3_BGEU));           // 0x7FFFFFFF >=u 0x80000000 -> NT
        put_imem(32'h5C, enc_b(13'sd8, 5'd3, 5'd1, F3_BGEU));           // eq -> T (0x64)
        put_imem(32'h64, enc_b(13'sd8, 5'd2, 5'd1, F3_BGEU));           // 0x80000000 >=u 0x7FFFFFFF -> T (0x6C)
        // Backward branch (negative B-imm)
        put_imem(32'h6C, enc_b(-13'sd12, 5'd0, 5'd0, F3_BEQ));          // T -> 0x60

        step_cycles(20);
        check_pc("All 6 branches + backward", 32'h0000_0060);

        // JAL forward, JAL x0 backward, JALR LSB masking, JALR self-overwrite
        put_imem(32'h60, enc_j( 21'sd16, 5'd5));                        // 0x60 -> 0x70, x5 = 0x64
        put_imem(32'h70, enc_j(-21'sd4,  5'd0));                        // 0x70 -> 0x6C? Wait: use 0x70 -> 0x68
        put_imem(32'h70, enc_j(-21'sd8,  5'd0));                        // 0x70 -> 0x68, x0 stays 0
        put_imem(32'h68, enc_i(12'h080,  5'd0, 3'b000, 5'd6, 7'h13));   // x6 = 0x80
        put_imem(32'h6C, enc_i(12'sd1,   5'd6, 3'b000, 5'd7, 7'h67));   // JALR (0x80+1)&~1 = 0x80, x7 = 0x70
        put_imem(32'h80, enc_i(12'h0A4,  5'd0, 3'b000, 5'd8, 7'h13));   // x8 = 0xA4
        put_imem(32'h84, enc_i(-12'sd4,  5'd8, 3'b000, 5'd8, 7'h67));   // JALR self: PC=0xA0, x8=0x88

        step_cycles(6);
        check_reg("JAL link rd",         5, 32'h0000_0064);
        check_reg("JALR LSB-mask link",  7, 32'h0000_0070);
        check_reg("JALR self-overwrite", 8, 32'h0000_0088);
        check_pc ("JALR self target",       32'h0000_00A0);
    endtask

    // =========================================================================
    // SUITE 6: FENCE, ALL 6 Zicsr INSTRUCTIONS, WARL CSRs & COUNTERS
    // =========================================================================
    task automatic test_suite_6_zicsr_and_fence();
        $display("[Suite 06] FENCE, All 6 Zicsr Instructions, CSR WARL/RO Fields & 64-bit Counters");
        reset_cpu();

        // Check CSR reset defaults
        check_eq("Reset mstatus (MPP=11)", dut.u_cpu_core.u_csr_file.mstatus_val, 32'h0000_1800);
        check_eq("Reset mie",              dut.u_cpu_core.u_csr_file.mie_val,     32'h0000_0000);
        check_eq("Reset mtvec",            dut.u_cpu_core.u_csr_file.mtvec_val,   32'h0000_0000);

        // 0x00: FENCE (legal 1-cycle NOP)
        put_imem(32'h00, INSTR_FENCE);
        // 0x04..0x18: CSRRW, atomic swap, CSRRS, CSRRC, CSRRWI, CSRRSI, CSRRCI
        put_imem(32'h04, enc_i(12'h123, 5'd0, 3'b000, 5'd1, 7'h13));               // x1 = 0x123
        put_imem(32'h08, enc_csr(CSR_MSCRATCH, 5'd1, F3_CSRRW,  5'd0));            // csrw mscratch, x1 (rd=0 no read)
        put_imem(32'h0C, enc_i(12'h456, 5'd0, 3'b000, 5'd2, 7'h13));               // x2 = 0x456
        put_imem(32'h10, enc_csr(CSR_MSCRATCH, 5'd2, F3_CSRRW,  5'd2));            // ATOMIC SWAP: x2=0x123, mscratch=0x456
        put_imem(32'h14, enc_i(12'h00F, 5'd0, 3'b000, 5'd3, 7'h13));               // x3 = 0x00F
        put_imem(32'h18, enc_csr(CSR_MSCRATCH, 5'd3, F3_CSRRS,  5'd4));            // x4=0x456, mscratch=0x45F
        put_imem(32'h1C, enc_i(12'h055, 5'd0, 3'b000, 5'd5, 7'h13));               // x5 = 0x055
        put_imem(32'h20, enc_csr(CSR_MSCRATCH, 5'd5, F3_CSRRC,  5'd6));            // x6=0x45F, mscratch=0x40A
        put_imem(32'h24, enc_csr(CSR_MSCRATCH, 5'd31,F3_CSRRWI, 5'd7));            // x7=0x40A, mscratch=0x1F
        put_imem(32'h28, enc_csr(CSR_MSCRATCH, 5'd0, F3_CSRRWI, 5'd8));            // uimm=0 STILL WRITES! x8=0x1F, mscratch=0
        put_imem(32'h2C, enc_csr(CSR_MSCRATCH, 5'd21,F3_CSRRSI, 5'd9));            // x9=0, mscratch=0x15
        put_imem(32'h30, enc_csr(CSR_MSCRATCH, 5'd5, F3_CSRRCI, 5'd10));           // x10=0x15, mscratch=0x10

        // Read-only CSR reads via rs1=x0 / uimm=0 (MUST NOT TRAP!)
        put_imem(32'h34, enc_csr(CSR_MHARTID,  5'd0, F3_CSRRS,  5'd11));           // csrr x11, mhartid
        put_imem(32'h38, enc_csr(CSR_MIMPID,   5'd0, F3_CSRRC,  5'd12));           // csrrc rs1=x0 -> 1
        put_imem(32'h3C, enc_csr(CSR_MISA,     5'd0, F3_CSRRSI, 5'd13));           // uimm=0 -> 0x4000_0100
        put_imem(32'h40, enc_csr(CSR_MVENDORID,5'd0, F3_CSRRCI, 5'd14));           // uimm=0 -> 0

        // WARL bit masking checks (mstatus, mie, mtvec, mepc, misa/mstatush ignore writes)
        put_imem(32'h44, enc_i(-12'sd1, 5'd0, 3'b000, 5'd15, 7'h13));              // x15 = 0xFFFF_FFFF
        put_imem(32'h48, enc_csr(CSR_MSTATUS,  5'd15, F3_CSRRW, 5'd0));            // -> 0x0000_1888
        put_imem(32'h4C, enc_csr(CSR_MIE,      5'd15, F3_CSRRW, 5'd0));            // -> 0x0000_0888
        put_imem(32'h50, enc_csr(CSR_MTVEC,    5'd15, F3_CSRRW, 5'd0));            // -> 0xFFFF_FFFD (bit 1 = 0)
        put_imem(32'h54, enc_csr(CSR_MEPC,     5'd15, F3_CSRRW, 5'd0));            // -> 0xFFFF_FFFC ([1:0] = 0)
        put_imem(32'h58, enc_csr(CSR_MISA,     5'd15, F3_CSRRW, 5'd0));            // ignored cleanly
        put_imem(32'h5C, enc_csr(CSR_MSTATUSH, 5'd15, F3_CSRRW, 5'd0));            // ignored cleanly

        // 64-bit mcycle rollover & read-only cycle/instret shadow aliases
        put_imem(32'h60, enc_csr(CSR_MCYCLE,   5'd15, F3_CSRRW, 5'd0));            // mcycle = 0xFFFF_FFFF
        put_imem(32'h64, INSTR_NOP);                                               // rollover -> mcycleh = 1, mcycle = 0
        put_imem(32'h68, enc_csr(CSR_CYCLEH,   5'd0,  F3_CSRRS, 5'd16));           // RO alias cycleh == 1
        put_imem(32'h6C, enc_csr(CSR_INSTRET,  5'd0,  F3_CSRRS, 5'd17));           // RO alias instret == 27

        step_cycles(28);
        check_pc ("FENCE+Zicsr no stray trap", 32'h0000_0070);
        check_reg("CSRRW atomic swap rd",     2,  32'h0000_0123);
        check_reg("CSRRS old val",            4,  32'h0000_0456);
        check_reg("CSRRC old val",            6,  32'h0000_045F);
        check_reg("CSRRWI old val",           7,  32'h0000_040A);
        check_reg("CSRRWI uimm=0 old val",    8,  32'h0000_001F);
        check_reg("CSRRSI old val (after 0)", 9,  32'h0000_0000);
        check_reg("CSRRCI old val",           10, 32'h0000_0015);
        check_eq ("mscratch final",           dut.u_cpu_core.u_csr_file.mscratch_q, 32'h0000_0010);
        check_reg("RO mhartid",               11, HART_ID);
        check_reg("RO mimpid (CSRRC rs1=0)",  12, 32'h0000_0001);
        check_reg("misa (CSRRSI uimm=0)",     13, 32'h4000_0100);
        check_reg("RO mvendorid (uimm=0)",    14, 32'h0000_0000);
        check_eq ("WARL mstatus",             dut.u_cpu_core.u_csr_file.mstatus_val, 32'h0000_1888);
        check_eq ("WARL mie",                 dut.u_cpu_core.u_csr_file.mie_val,     32'h0000_0888);
        check_eq ("WARL mtvec (bit1=0)",      dut.u_cpu_core.u_csr_file.mtvec_val,   32'hFFFF_FFFD);
        check_eq ("WARL mepc ([1:0]=0)",      dut.u_cpu_core.u_csr_file.mepc_val,    32'hFFFF_FFFC);
        check_reg("64-bit mcycle->cycleh",    16, 32'd1);
        check_reg("RO instret count",         17, 32'd27);
    endtask

    // =========================================================================
    // SUITE 7: ECALL, EBREAK & MRET ROUND-TRIP + MINSTRET TRAP FREEZE
    // =========================================================================
    task automatic test_suite_7_ecall_ebreak_mret();
        $display("[Suite 07] ECALL, EBREAK, MRET Round-Trip & minstret Non-Increment on Trap");
        reset_cpu();

        // Main program
        put_imem(32'h00, enc_i(12'h200, 5'd0, 3'b000, 5'd1, 7'h13));     // x1 = 0x200
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));      // mtvec = 0x200 (Direct)
        put_imem(32'h08, enc_csr(CSR_MSTATUS, 5'd8, F3_CSRRSI, 5'd0));   // MIE = 1
        put_imem(32'h0C, INSTR_ECALL);                                   // ECALL at 0x0C
        put_imem(32'h10, enc_i(12'h077, 5'd0, 3'b000, 5'd5, 7'h13));     // resumed instr: x5 = 0x77
        put_imem(32'h14, INSTR_EBREAK);                                  // EBREAK at 0x14

        // Handler at 0x200: mepc += 4; mret
        put_imem(32'h200, enc_csr(CSR_MEPC, 5'd0, F3_CSRRS, 5'd2));
        put_imem(32'h204, enc_i(12'sd4, 5'd2, 3'b000, 5'd2, 7'h13));
        put_imem(32'h208, enc_csr(CSR_MEPC, 5'd2, F3_CSRRW, 5'd0));
        put_imem(32'h20C, INSTR_MRET);

        // Execute setup (3) + ECALL (1)
        step_cycles(4);
        check_pc ("ECALL jumps to mtvec",   32'h0000_0200);
        check_eq ("ECALL mepc",             dut.u_cpu_core.u_csr_file.mepc_val,    32'h0000_000C);
        check_eq ("ECALL mcause=11",        dut.u_cpu_core.u_csr_file.mcause_q,    MCAUSE_ECALL_M);
        check_eq ("ECALL mtval=0",          dut.u_cpu_core.u_csr_file.mtval_q,     32'h0000_0000);
        check_eq ("ECALL MIE->MPIE, MIE=0", dut.u_cpu_core.u_csr_file.mstatus_val, 32'h0000_1880);
        check_eq ("mcycle=4",               dut.u_cpu_core.u_csr_file.mcycle_q[31:0],   32'd4);
        check_eq ("minstret=3 (no trap++)", dut.u_cpu_core.u_csr_file.minstret_q[31:0], 32'd3);
        check_bit("ebreak_o low on ECALL",  last_ebreak, 1'b0);

        // Execute handler + MRET (4 cycles)
        step_cycles(4);
        check_pc ("MRET resumes PC+4",      32'h0000_0010);
        check_eq ("MRET restores MIE=1",    dut.u_cpu_core.u_csr_file.mstatus_val, 32'h0000_1888);

        // Execute resumed ADDI (1) + EBREAK (1)
        step_cycles(2);
        check_reg("Post-MRET ADDI ran",     5, 32'h0000_0077);
        check_bit("ebreak_o pulsed high",   last_ebreak, 1'b1);
        check_pc ("EBREAK jumps to mtvec",  32'h0000_0200);
        check_eq ("EBREAK mepc=0x14",       dut.u_cpu_core.u_csr_file.mepc_val,    32'h0000_0014);
        check_eq ("EBREAK mcause=3",        dut.u_cpu_core.u_csr_file.mcause_q,    MCAUSE_BREAKPOINT);
        check_eq ("EBREAK mtval=PC",        dut.u_cpu_core.u_csr_file.mtval_q,     32'h0000_0014);
    endtask

    // =========================================================================
    // SUITE 8: ALL 13 ILLEGAL INSTRUCTION ENCODINGS + PRECISE SUPPRESSION
    // =========================================================================
    task automatic check_illegal_case(input string tag, input logic [31:0] bad_instr);
        reset_cpu();
        put_dmem(32'h100, 32'hA5A5_5A5A); // Sentinel RAM word
        // 0x00: mtvec = 0x200; x5 = 0x100 (sentinel & base); x6 = 0 (runtime 0 for CSRRS check!)
        put_imem(32'h00, enc_i(12'h200, 5'd0, 3'b000, 5'd1, 7'h13));
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));
        put_imem(32'h08, enc_i(12'h100, 5'd0, 3'b000, 5'd5, 7'h13));
        put_imem(32'h0C, enc_i(12'sd0,  5'd0, 3'b000, 5'd6, 7'h13));
        put_imem(32'h10, bad_instr);

        step_cycles(5);
        check_pc  ({tag, " -> mtvec"},       32'h0000_0200);
        check_eq  ({tag, " -> mcause=2"},    dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_ILLEGAL_INSTR);
        check_eq  ({tag, " -> mepc=0x10"},   dut.u_cpu_core.u_csr_file.mepc_val, 32'h0000_0010);
        check_eq  ({tag, " -> mtval=instr"}, dut.u_cpu_core.u_csr_file.mtval_q,  bad_instr);
        check_reg ({tag, " -> x5 intact"},   5, 32'h0000_0100);
        check_dmem({tag, " -> RAM intact"},  32'h100, 32'hA5A5_5A5A);
    endtask

    task automatic test_suite_8_illegal_instructions();
        $display("[Suite 08] All 13 Illegal Instruction Encodings & RO/Unimplemented CSR Traps");
        check_illegal_case("All-zero opcode",        32'h0000_0000);
        check_illegal_case("All-ones opcode",        32'hFFFF_FFFF);
        check_illegal_case("R-type RV32M f7=1",      enc_r(7'h01, 5'd6, 5'd5, 3'b000, 5'd5));
        check_illegal_case("I-type SLLI bad f7",     enc_sh(7'h20, 5'd1, 5'd5, 3'b001, 5'd5));
        check_illegal_case("LOAD bad f3=011",        enc_i(12'sd0, 5'd5, 3'b011, 5'd5, 7'h03));
        check_illegal_case("STORE bad f3=011",       enc_s(12'sd0, 5'd1, 5'd5, 3'b011));
        check_illegal_case("BRANCH bad f3=010",      enc_b(13'sd8, 5'd6, 5'd5, 3'b010));
        check_illegal_case("JALR bad f3=001",        enc_i(12'sd0, 5'd5, 3'b001, 5'd5, 7'h67));
        check_illegal_case("MISC-MEM FENCE.I",       enc_i(12'sd0, 5'd0, 3'b001, 5'd0, 7'h0F));
        check_illegal_case("SYSTEM bad f3=100",      enc_csr(CSR_MSCRATCH, 5'd0, 3'b100, 5'd5));
        check_illegal_case("ECALL non-zero rd",      enc_csr(SYS_ECALL, 5'd0, F3_PRIV, 5'd5));
        check_illegal_case("Unimplemented CSR 0x3FF",enc_csr(12'h3FF, 5'd0, F3_CSRRS, 5'd5));
        check_illegal_case("CSRRW to RO mhartid",    enc_csr(CSR_MHARTID, 5'd6, F3_CSRRW, 5'd5));
        check_illegal_case("CSRRS RO rs1=x6(val=0)", enc_csr(CSR_MHARTID, 5'd6, F3_CSRRS, 5'd5));
        check_illegal_case("CSRRWI to RO uimm=0",    enc_csr(CSR_MHARTID, 5'd0, F3_CSRRWI, 5'd5));
    endtask

    // =========================================================================
    // SUITE 9: INSTRUCTION, LOAD & STORE MISALIGNED EXCEPTIONS
    // =========================================================================
    task automatic test_suite_9_misaligned_traps();
        $display("[Suite 09] Misaligned Exceptions (Instr mcause=0, Load mcause=4, Store mcause=6)");

        // --- 9A. JALR to 0x23 -> LSB mask gives 0x22 -> Instr Misaligned (rd intact!) ---
        reset_cpu();
        put_imem(32'h00, enc_i(12'h200, 5'd0, 3'b000, 5'd1, 7'h13));
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));
        put_imem(32'h08, enc_i(12'h023, 5'd0, 3'b000, 5'd5, 7'h13)); // x5 = 0x23
        put_imem(32'h0C, enc_i(12'sd0,  5'd5, 3'b000, 5'd5, 7'h67)); // jalr x5, 0(x5) -> 0x22!
        step_cycles(4);
        check_pc ("JALR misaligned -> mtvec", 32'h0000_0200);
        check_eq ("JALR mcause=0",            dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_INSTR_MISALIGNED);
        check_eq ("JALR mtval=0x22",          dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_0022);
        check_reg("JALR rd suppressed",       5, 32'h0000_0023);

        // --- 9B. Not-taken misaligned BEQ must NOT trap; Taken misaligned BEQ MUST trap ---
        reset_cpu();
        put_imem(32'h00, enc_i(12'h200, 5'd0, 3'b000, 5'd1, 7'h13));
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));
        put_imem(32'h08, enc_b(13'sd2, 5'd1, 5'd0, F3_BEQ));         // NT (0 != 0x200) -> no trap!
        put_imem(32'h0C, enc_b(13'sd2, 5'd0, 5'd0, F3_BEQ));         // Taken -> 0x0E -> traps!
        step_cycles(3);
        check_pc ("NT misaligned BEQ ok",     32'h0000_000C);
        step_cycles(1);
        check_pc ("Taken misaligned BEQ",     32'h0000_0200);
        check_eq ("BEQ mcause=0",             dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_INSTR_MISALIGNED);
        check_eq ("BEQ mtval=0x0E",           dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_000E);

        // --- 9C. Misaligned JAL (+2) -> traps, rd suppressed ---
        reset_cpu();
        put_imem(32'h00, enc_i(12'h200, 5'd0, 3'b000, 5'd1, 7'h13));
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));
        put_imem(32'h08, enc_j(21'sd2, 5'd5));                       // jal x5, +2 -> 0x0A
        step_cycles(3);
        check_pc ("JAL misaligned -> mtvec",  32'h0000_0200);
        check_eq ("JAL mcause=0",             dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_INSTR_MISALIGNED);
        check_eq ("JAL mtval=0x0A",           dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_000A);
        check_reg("JAL rd suppressed",        5, 32'h0000_0000);

        // --- 9D. Load Misaligned: LH (+1), LHU (+3), LW (+2) -> mcause=4, rd intact ---
        reset_cpu();
        put_dmem(32'h100, 32'hCAFE_BABE);
        put_imem(32'h00, enc_i(12'h200, 5'd0, 3'b000, 5'd1, 7'h13));
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));
        put_imem(32'h08, enc_i(12'h100, 5'd0, 3'b000, 5'd5, 7'h13)); // sentinel x5 = 0x100
        put_imem(32'h0C, enc_i(12'sd1,  5'd5, F3_LH,  5'd5, 7'h03)); // LH @ 0x101
        put_imem(32'h200, enc_i(12'sd3, 5'd5, F3_LHU, 5'd5, 7'h03)); // LHU @ 0x103
        step_cycles(4);
        check_pc ("LH misaligned -> mtvec",   32'h0000_0200);
        check_eq ("LH mcause=4",              dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_LOAD_MISALIGNED);
        check_eq ("LH mtval=0x101",           dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_0101);
        check_reg("LH rd suppressed",         5, 32'h0000_0100);

        step_cycles(1); // LHU @ 0x103
        check_eq ("LHU mtval=0x103",          dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_0103);
        check_reg("LHU rd suppressed",        5, 32'h0000_0100);

        put_imem(32'h200, enc_i(12'sd2, 5'd5, F3_LW,  5'd5, 7'h03)); // LW @ 0x102
        step_cycles(1);
        check_eq ("LW mcause=4",              dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_LOAD_MISALIGNED);
        check_eq ("LW mtval=0x102",           dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_0102);
        check_reg("LW rd suppressed",         5, 32'h0000_0100);

        // --- 9E. Store Misaligned: SH (+1), SW (+2) -> mcause=6, RAM intact ---
        reset_cpu();
        put_dmem(32'h100, 32'h1122_3344);
        put_imem(32'h00, enc_i(12'h200, 5'd0, 3'b000, 5'd1, 7'h13));
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));
        put_imem(32'h08, enc_i(12'h100, 5'd0, 3'b000, 5'd5, 7'h13));
        put_imem(32'h0C, enc_i(-12'sd1, 5'd0, 3'b000, 5'd6, 7'h13));
        put_imem(32'h10, enc_s(12'sd1,  5'd6, 5'd5,   F3_SH));       // SH @ 0x101
        put_imem(32'h200,enc_s(12'sd2,  5'd6, 5'd5,   F3_SW));       // SW @ 0x102
        step_cycles(5);
        check_pc  ("SH misaligned -> mtvec",  32'h0000_0200);
        check_eq  ("SH mcause=6",             dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_STORE_MISALIGNED);
        check_eq  ("SH mtval=0x101",          dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_0101);
        check_dmem("SH RAM untouched",        32'h100, 32'h1122_3344);

        step_cycles(1);
        check_eq  ("SW mcause=6",             dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_STORE_MISALIGNED);
        check_eq  ("SW mtval=0x102",          dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_0102);
        check_dmem("SW RAM untouched",        32'h100, 32'h1122_3344);
    endtask

    // =========================================================================
    // SUITE 10: INTERRUPT MASKING & PRECISE STORE SUPPRESSION ON IRQ
    // =========================================================================
    task automatic test_suite_10_irq_masking_and_precise_sw();
        $display("[Suite 10] Interrupt Masking (MIE/mie/mip) & Precise SW Suppression");
        reset_cpu();

        put_imem(32'h00, enc_i(12'h200, 5'd0, 3'b000, 5'd1, 7'h13));
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));   // mtvec = 0x200 (Direct)
        put_imem(32'h08, enc_i(12'h080, 5'd0, 3'b000, 5'd2, 7'h13));  // MTIE = bit 7
        put_imem(32'h0C, enc_csr(CSR_MIE,   5'd2, F3_CSRRW, 5'd0));   // mie.MTIE = 1, mstatus.MIE = 0
        put_imem(32'h10, enc_csr(CSR_MIP,   5'd0, F3_CSRRS, 5'd3));   // read mip while masked
        put_imem(32'h14, enc_csr(CSR_MSTATUS, 5'd8, F3_CSRRSI, 5'd0));// MIE = 1 (timer still low)
        put_imem(32'h18, enc_i(12'h100, 5'd0, 3'b000, 5'd4, 7'h13));  // x4 = 0x100
        put_imem(32'h1C, enc_i(12'h777, 5'd0, 3'b000, 5'd5, 7'h13));  // x5 = 0x777
        put_imem(32'h20, enc_s(12'sd0,  5'd5, 5'd4,   F3_SW));        // SW to be preempted!
        put_imem(32'h200, INSTR_MRET);                                // Handler simply returns

        // Run through mie setup
        step_cycles(4);
        // Assert timer IRQ while mstatus.MIE == 0 -> must show in mip, must NOT trap
        irq_timer_i = 1'b1;
        step_cycles(1);
        check_reg("mip.MTIP visible when masked", 3, 32'h0000_0080);
        check_pc ("Masked IRQ did not trap",         32'h0000_0014);

        // Drop IRQ, enable MIE=1, prepare SW operands (reaches PC=0x20)
        irq_timer_i = 1'b0;
        step_cycles(3);
        check_pc ("Ready at SW instruction",         32'h0000_0020);

        // Assert timer IRQ on exact SW cycle -> MUST suppress RAM write!
        irq_timer_i = 1'b1;
        step_cycles(1);
        check_pc  ("Timer IRQ jumped to mtvec",      32'h0000_0200);
        check_eq  ("Timer mcause=0x8000_0007",       dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_IRQ_M_TIMER);
        check_eq  ("Timer mepc=0x20 (SW PC)",        dut.u_cpu_core.u_csr_file.mepc_val, 32'h0000_0020);
        check_eq  ("Timer mtval=0",                  dut.u_cpu_core.u_csr_file.mtval_q,  32'h0000_0000);
        check_dmem("SW suppressed on IRQ cycle",     32'h100, 32'h0000_0000);

        // Clear IRQ and MRET back to 0x20
        irq_timer_i = 1'b0;
        step_cycles(1);
        check_pc  ("MRET returned to SW",            32'h0000_0020);
        check_eq  ("MRET re-enabled MIE=1",          dut.u_cpu_core.u_csr_file.mstatus_val, 32'h0000_1888);

        // Now execute SW cleanly
        step_cycles(1);
        check_pc  ("SW completed -> 0x24",           32'h0000_0024);
        check_dmem("SW committed after MRET",        32'h100, 32'h0000_0777);
    endtask

    // =========================================================================
    // SUITE 11: INTERRUPT PRIORITY (MEI > MSI > MTI > EBREAK) & VECTORED MTVEC
    // =========================================================================
    task automatic test_suite_11_priority_and_vectored();
        $display("[Suite 11] Interrupt Priority (MEI > MSI > MTI > Exception) & Vectored mtvec");
        reset_cpu();

        // Setup mtvec = 0x401 (BASE=0x400, MODE=Vectored), mie = 0x888 (all 3 IRQs), MIE = 1
        put_imem(32'h00, enc_i(12'h401, 5'd0, 3'b000, 5'd1, 7'h13));
        put_imem(32'h04, enc_csr(CSR_MTVEC, 5'd1, F3_CSRRW, 5'd0));
        put_imem(32'h08, enc_u(20'h00001, 5'd2, 7'h37));              // x2 = 0x1000
        put_imem(32'h0C, enc_i(-12'h778, 5'd2, 3'b000, 5'd2, 7'h13)); // 0x1000 - 0x778 = 0x0888
        put_imem(32'h10, enc_csr(CSR_MIE, 5'd2, F3_CSRRW, 5'd0));
        put_imem(32'h14, enc_csr(CSR_MSTATUS, 5'd8, F3_CSRRSI, 5'd0));
        put_imem(32'h18, INSTR_EBREAK);

        // Place MRET at each vectored interrupt slot (0x400 + 4*cause)
        put_imem(32'h42C, INSTR_MRET); // MEI (cause 11 -> +44)
        put_imem(32'h40C, INSTR_MRET); // MSI (cause 3  -> +12)
        put_imem(32'h41C, INSTR_MRET); // MTI (cause 7  -> +28)
        put_imem(32'h400, INSTR_NOP);  // Sync exception base

        step_cycles(6); // Now at PC = 0x18 (EBREAK)
        check_pc("At EBREAK before priority cascade", 32'h0000_0018);

        // 1. All 3 IRQs + EBREAK simultaneously -> MEI wins, jumps to 0x42C, ebreak_o == 0
        irq_ext_i   = 1'b1;
        irq_soft_i  = 1'b1;
        irq_timer_i = 1'b1;
        step_cycles(1);
        check_pc ("MEI vectored -> 0x42C",  32'h0000_042C);
        check_eq ("MEI wins priority",      dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_IRQ_M_EXT);
        check_bit("ebreak_o masked by MEI", last_ebreak, 1'b0);

        // Drop MEI, MRET back to 0x18 (MSI & MTI still high, masked during MRET since MIE=0)
        irq_ext_i = 1'b0;
        step_cycles(1);
        check_pc ("MRET from MEI -> 0x18",  32'h0000_0018);

        // 2. MSI + MTI + EBREAK -> MSI wins, jumps to 0x40C
        step_cycles(1);
        check_pc ("MSI vectored -> 0x40C",  32'h0000_040C);
        check_eq ("MSI wins over MTI",      dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_IRQ_M_SOFT);
        check_bit("ebreak_o masked by MSI", last_ebreak, 1'b0);

        // Drop MSI, MRET back to 0x18
        irq_soft_i = 1'b0;
        step_cycles(1);

        // 3. MTI + EBREAK -> MTI wins, jumps to 0x41C
        step_cycles(1);
        check_pc ("MTI vectored -> 0x41C",  32'h0000_041C);
        check_eq ("MTI wins over EBREAK",   dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_IRQ_M_TIMER);
        check_bit("ebreak_o masked by MTI", last_ebreak, 1'b0);

        // Drop MTI, MRET back to 0x18
        irq_timer_i = 1'b0;
        step_cycles(1);

        // 4. No IRQs -> synchronous EBREAK jumps to BASE (0x400), NOT vectored offset!
        step_cycles(1);
        check_pc ("Sync EBREAK -> base 0x400", 32'h0000_0400);
        check_eq ("EBREAK mcause=3",           dut.u_cpu_core.u_csr_file.mcause_q, MCAUSE_BREAKPOINT);
        check_bit("ebreak_o pulsed high",      last_ebreak, 1'b1);
    endtask

    // =========================================================================
    // SUITE 12: END-TO-END BARE-METAL PROGRAM (FIB(10) + STACK + MSCRATCH ISR)
    // =========================================================================
    task automatic test_suite_12_baremetal_program();
        int cyc;
        int halted;
        $display("[Suite 12] End-to-End Bare-Metal Program (Fibonacci(10) + Stack + mscratch ISR)");
        reset_cpu();

        // Main program at 0x000
        put_imem(32'h000, enc_i(12'h380, 5'd0, 3'b000, 5'd2,  7'h13)); // sp = 0x380
        put_imem(32'h004, enc_i(12'h300, 5'd0, 3'b000, 5'd5,  7'h13)); // t0 = 0x300
        put_imem(32'h008, enc_csr(CSR_MSCRATCH, 5'd5, F3_CSRRW, 5'd0));// mscratch = 0x300
        put_imem(32'h00C, enc_i(12'h200, 5'd0, 3'b000, 5'd5,  7'h13)); // t0 = 0x200
        put_imem(32'h010, enc_csr(CSR_MTVEC,    5'd5, F3_CSRRW, 5'd0));// mtvec = 0x200
        put_imem(32'h014, enc_i(12'h111, 5'd0, 3'b000, 5'd5,  7'h13)); // t0 = 0x111 (sentinel)
        put_imem(32'h018, enc_i(12'h222, 5'd0, 3'b000, 5'd6,  7'h13)); // t1 = 0x222 (sentinel)
        put_imem(32'h01C, enc_i(12'h333, 5'd0, 3'b000, 5'd7,  7'h13)); // t2 = 0x333 (sentinel)
        put_imem(32'h020, enc_csr(CSR_MSTATUS,  5'd8, F3_CSRRSI,5'd0));// MIE = 1
        put_imem(32'h024, enc_i(12'sd10, 5'd0, 3'b000, 5'd10, 7'h13)); // a0 = 10
        put_imem(32'h028, INSTR_ECALL);                                // software trap mid-program
        put_imem(32'h02C, enc_j(21'sd212, 5'd1));                      // jal ra, 0x100 (fib)
        put_imem(32'h030, enc_s(12'h340, 5'd10, 5'd0, F3_SW));         // sw a0, 0x340(x0)
        put_imem(32'h034, INSTR_EBREAK);                               // halt

        // Subroutine fib(a0) at 0x100 (saves ra, s0, s1 on stack)
        put_imem(32'h100, enc_i(-12'sd12, 5'd2,  3'b000, 5'd2,  7'h13)); // sp -= 12
        put_imem(32'h104, enc_s( 12'sd8,  5'd1,  5'd2,   F3_SW));        // sw ra, 8(sp)
        put_imem(32'h108, enc_s( 12'sd4,  5'd8,  5'd2,   F3_SW));        // sw s0, 4(sp)
        put_imem(32'h10C, enc_s( 12'sd0,  5'd9,  5'd2,   F3_SW));        // sw s1, 0(sp)
        put_imem(32'h110, enc_i( 12'sd0,  5'd0,  3'b000, 5'd8,  7'h13)); // s0 = 0
        put_imem(32'h114, enc_i( 12'sd1,  5'd0,  3'b000, 5'd9,  7'h13)); // s1 = 1
        put_imem(32'h118, enc_b( 13'sd24, 5'd0,  5'd10,  F3_BEQ));       // if a0==0 -> 0x130
        put_imem(32'h11C, enc_r( 7'h00,   5'd9,  5'd8,   3'b000, 5'd28));// t3 = s0 + s1
        put_imem(32'h120, enc_i( 12'sd0,  5'd9,  3'b000, 5'd8,  7'h13)); // s0 = s1
        put_imem(32'h124, enc_i( 12'sd0,  5'd28, 3'b000, 5'd9,  7'h13)); // s1 = t3
        put_imem(32'h128, enc_i(-12'sd1,  5'd10, 3'b000, 5'd10, 7'h13)); // a0 -= 1
        put_imem(32'h12C, enc_b(-13'sd16, 5'd0,  5'd10,  F3_BNE));       // if a0!=0 -> 0x11C
        put_imem(32'h130, enc_i( 12'sd0,  5'd8,  3'b000, 5'd10, 7'h13)); // a0 = s0
        put_imem(32'h134, enc_i( 12'sd0,  5'd2,  F3_LW,  5'd9,  7'h03)); // lw s1, 0(sp)
        put_imem(32'h138, enc_i( 12'sd4,  5'd2,  F3_LW,  5'd8,  7'h03)); // lw s0, 4(sp)
        put_imem(32'h13C, enc_i( 12'sd8,  5'd2,  F3_LW,  5'd1,  7'h03)); // lw ra, 8(sp)
        put_imem(32'h140, enc_i( 12'sd12, 5'd2,  3'b000, 5'd2,  7'h13)); // sp += 12
        put_imem(32'h144, enc_i( 12'sd0,  5'd1,  3'b000, 5'd0,  7'h67)); // ret (jalr x0, 0(ra))

        // Real mscratch Pointer-Swap Trap Handler at 0x200
        put_imem(32'h200, enc_csr(CSR_MSCRATCH, 5'd5, F3_CSRRW, 5'd5));  // swap t0, mscratch
        put_imem(32'h204, enc_s(12'sd0,  5'd6, 5'd5, F3_SW));            // sw t1, 0(t0)
        put_imem(32'h208, enc_s(12'sd4,  5'd7, 5'd5, F3_SW));            // sw t2, 4(t0)
        put_imem(32'h20C, enc_csr(CSR_MCAUSE, 5'd0, F3_CSRRS, 5'd6));    // t1 = mcause
        put_imem(32'h210, enc_s(12'h020, 5'd6, 5'd5, F3_SW));            // log mcause @ 0x320
        put_imem(32'h214, enc_csr(CSR_MEPC,   5'd0, F3_CSRRS, 5'd7));    // t2 = mepc
        put_imem(32'h218, enc_i(12'sd4,  5'd7, 3'b000, 5'd7, 7'h13));    // t2 += 4
        put_imem(32'h21C, enc_csr(CSR_MEPC,   5'd7, F3_CSRRW, 5'd0));    // mepc = t2
        put_imem(32'h220, enc_i(12'sd4,  5'd5, F3_LW,  5'd7, 7'h03));    // lw t2, 4(t0)
        put_imem(32'h224, enc_i(12'sd0,  5'd5, F3_LW,  5'd6, 7'h03));    // lw t1, 0(t0)
        put_imem(32'h228, enc_csr(CSR_MSCRATCH, 5'd5, F3_CSRRW, 5'd5));  // restore t0, mscratch
        put_imem(32'h22C, INSTR_MRET);

        // Run until EBREAK or timeout (200 cycles)
        halted = 0;
        for (cyc = 0; cyc < 200; cyc = cyc + 1) begin
            if (!halted) begin
                step_cycles(1);
                if (last_ebreak) begin
                    halted = 1;
                end
            end
        end

        check_eq  ("Program halted on EBREAK", halted, 32'd1);
        check_reg ("fib(10) in a0 == 55",      10, 32'd55);
        check_dmem("fib(10) stored @ 0x340",   32'h340, 32'd55);
        check_dmem("ISR logged ECALL @ 0x320", 32'h320, MCAUSE_ECALL_M);
        check_reg ("ISR preserved t0",         5,  32'h0000_0111);
        check_reg ("ISR preserved t1",         6,  32'h0000_0222);
        check_reg ("ISR preserved t2",         7,  32'h0000_0333);
        check_reg ("Stack pointer balanced",   2,  32'h0000_0380);
        check_eq  ("mscratch restored",        dut.u_cpu_core.u_csr_file.mscratch_q, 32'h0000_0300);
        check_eq  ("Final EBREAK mepc=0x34",   dut.u_cpu_core.u_csr_file.mepc_val,   32'h0000_0034);
    endtask

    // =========================================================================
    // 4. MASTER TEST RUNNER
    // =========================================================================
    initial begin
        $dumpfile("build/NEND_top_waves.vcd");
        $dumpvars(0, NEND_top_tb);

        check_count = 0;
        error_count = 0;

        $display("=====================================================================");
        $display("  NEND RV32I + Zicsr + M-Mode Traps Golden Verification Suite");
        $display("=====================================================================");

        test_suite_1_x0_and_utype();
        test_suite_2_itype_alu();
        test_suite_3_rtype_alu();
        test_suite_4_loads_stores();
        test_suite_5_branches_jumps();
        test_suite_6_zicsr_and_fence();
        test_suite_7_ecall_ebreak_mret();
        test_suite_8_illegal_instructions();
        test_suite_9_misaligned_traps();
        test_suite_10_irq_masking_and_precise_sw();
        test_suite_11_priority_and_vectored();
        test_suite_12_baremetal_program();

        $display("=====================================================================");
        if (error_count == 0) begin
            $display("  GOLDEN PASS: All %0d / %0d checks passed across 12 suites!",
                     check_count, check_count);
        end else begin
            $display("  GOLDEN FAIL: %0d / %0d checks failed.", error_count, check_count);
            $fatal(1);
        end
        $display("=====================================================================");
        $finish;
    end

endmodule
