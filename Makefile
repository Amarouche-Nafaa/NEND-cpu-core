# =============================================================================
# NEND RV32I + Zicsr Build & Verification Makefile
# All build artifacts (.o, .elf, .bin, .hex, .dump, .vvp, .vcd) go into build/
# =============================================================================

# --- User-Selectable Defaults (Edit here or override on command line) --------
PROG       ?= primes
TRAP       ?= traps
WAVES      ?= 0
MAX_CYCLES ?= 2000000

# --- Toolchain Configuration -------------------------------------------------
CROSS      ?= riscv64-unknown-elf-
CC          = $(CROSS)gcc
OBJCOPY     = $(CROSS)objcopy
OBJDUMP     = $(CROSS)objdump

IVERILOG    = iverilog
VVP         = vvp
VERILATOR   = verilator
GTKWAVE     = gtkwave

# --- Directories -------------------------------------------------------------
BUILD_DIR   = build
SRC_DIR     = src
TEST_DIR    = tests
SW_COM_DIR  = sw/com
SW_PROG_DIR = sw/programs
SW_TRAP_DIR = sw/traps

# --- Compiler Flags (Bare-Metal RV32I + Zicsr) -------------------------------
ARCH_FLAGS  = -march=rv32i_zicsr -mabi=ilp32
CFLAGS      = $(ARCH_FLAGS) -O2 -Wall -Wextra -ffreestanding -fno-builtin \
              -nostdlib -I$(SW_COM_DIR)
ASFLAGS     = $(ARCH_FLAGS) -I$(SW_COM_DIR)
LDFLAGS     = $(ARCH_FLAGS) -nostdlib -T $(SW_COM_DIR)/link.ld -Wl,--gc-sections

# --- RTL Source Lists (cpu_sv_package.sv MUST remain first) ------------------
CORE_RTL = \
	$(SRC_DIR)/cpu_sv_package.sv \
	$(SRC_DIR)/alu.sv \
	$(SRC_DIR)/alu_in_muxes.sv \
	$(SRC_DIR)/bcu.sv \
	$(SRC_DIR)/ctrl.sv \
	$(SRC_DIR)/decoder.sv \
	$(SRC_DIR)/csr_file.sv \
	$(SRC_DIR)/trap_ctrl.sv \
	$(SRC_DIR)/lau.sv \
	$(SRC_DIR)/next_pc_logic.sv \
	$(SRC_DIR)/pc_plus_4.sv \
	$(SRC_DIR)/pc_reg.sv \
	$(SRC_DIR)/reg_file.sv \
	$(SRC_DIR)/rf_wb_mux.sv \
	$(SRC_DIR)/sau.sv \
	$(SRC_DIR)/NEND_top/NEND_cpu_core.sv

TOP_RTL = \
	$(CORE_RTL) \
	$(SRC_DIR)/instr_mem_wrapper/instr_mem_behavioral.sv \
	$(SRC_DIR)/instr_mem_wrapper/instr_mem_wrapper.sv \
	$(SRC_DIR)/data_mem_wrapper/data_mem_behavioral.sv \
	$(SRC_DIR)/data_mem_wrapper/data_mem_wrapper.sv \
	$(SRC_DIR)/NEND_top/NEND_top.sv

C_SIM_VVP    = $(BUILD_DIR)/NEND_c_sim.vvp
GOLDEN_VVP   = $(BUILD_DIR)/NEND_top_sim.vvp
CRT0_OBJ     = $(BUILD_DIR)/crt0.o

# =============================================================================
# PHONY TARGETS
# =============================================================================
.PHONY: all help run-prog run-trap run-golden lint waves clean

all: help

help:
	@echo "NEND RV32I + Zicsr Verification Targets:"
	@echo "  make run-prog [PROG=primes] [WAVES=1]  - Compile & run sw/programs/<PROG>.c"
	@echo "  make run-trap [TRAP=traps]  [WAVES=1]  - Compile & run sw/traps/<TRAP>.c"
	@echo "  make run-golden                        - Run SV golden testbench (tests/NEND_top_tb.sv)"
	@echo "  make lint                              - Run Verilator strict lint on NEND_top"
	@echo "  make waves                             - Open build/NEND_c_sim_waves.vcd in GTKWave"
	@echo "  make clean                             - Remove all generated files in build/"

$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)

# --- Compile Shared Startup Assembly -----------------------------------------
$(CRT0_OBJ): $(SW_COM_DIR)/crt0.S | $(BUILD_DIR)
	$(CC) $(ASFLAGS) -c $< -o $@

# --- Generic Build Rules for sw/programs/*.c -> build/prog_*.{elf,bin,hex,dump}
$(BUILD_DIR)/prog_%.o: $(SW_PROG_DIR)/%.c $(SW_COM_DIR)/NEND.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/prog_%.elf: $(CRT0_OBJ) $(BUILD_DIR)/prog_%.o $(SW_COM_DIR)/link.ld
	$(CC) $(LDFLAGS) $(CRT0_OBJ) $(BUILD_DIR)/prog_$*.o -lgcc -o $@

# --- Generic Build Rules for sw/traps/*.c -> build/trap_*.{elf,bin,hex,dump} -
$(BUILD_DIR)/trap_%.o: $(SW_TRAP_DIR)/%.c $(SW_COM_DIR)/NEND.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/trap_%.elf: $(CRT0_OBJ) $(BUILD_DIR)/trap_%.o $(SW_COM_DIR)/link.ld
	$(CC) $(LDFLAGS) $(CRT0_OBJ) $(BUILD_DIR)/trap_$*.o -lgcc -o $@

# --- ELF -> BIN -> 32-bit Word-Addressed HEX + Disassembly Dump --------------
$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.bin
	python3 -c 'import sys, struct; d = open(sys.argv[1], "rb").read(); d += b"\x00" * ((4 - len(d) % 4) % 4); open(sys.argv[2], "w").write("\n".join(f"{w:08x}" for (w,) in struct.iter_unpack("<I", d)) + "\n")' $< $@

$(BUILD_DIR)/%.dump: $(BUILD_DIR)/%.elf
	$(OBJDUMP) -d -M numeric,no-aliases $< > $@

# --- Compile Simulation Binaries ---------------------------------------------
$(C_SIM_VVP): $(CORE_RTL) $(TEST_DIR)/NEND_c_sim_tb.sv | $(BUILD_DIR)
	$(IVERILOG) -g2012 -Wall -s NEND_c_sim_tb -o $@ $(CORE_RTL) $(TEST_DIR)/NEND_c_sim_tb.sv

$(GOLDEN_VVP): $(TOP_RTL) $(TEST_DIR)/NEND_top_tb.sv | $(BUILD_DIR)
	@: > $(BUILD_DIR)/empty.hex
	$(IVERILOG) -g2012 -Wall -s NEND_top_tb -o $@ $(TOP_RTL) $(TEST_DIR)/NEND_top_tb.sv

# --- Execution Targets -------------------------------------------------------
run-prog: $(C_SIM_VVP) $(BUILD_DIR)/prog_$(PROG).hex $(BUILD_DIR)/prog_$(PROG).dump
	$(VVP) $(C_SIM_VVP) +HEX=$(BUILD_DIR)/prog_$(PROG).hex +WAVES=$(WAVES) +MAX_CYCLES=$(MAX_CYCLES)

run-trap: $(C_SIM_VVP) $(BUILD_DIR)/trap_$(TRAP).hex $(BUILD_DIR)/trap_$(TRAP).dump
	$(VVP) $(C_SIM_VVP) +HEX=$(BUILD_DIR)/trap_$(TRAP).hex +WAVES=$(WAVES) +MAX_CYCLES=$(MAX_CYCLES)

run-golden: $(GOLDEN_VVP)
	$(VVP) $(GOLDEN_VVP)

lint:
	$(VERILATOR) --lint-only -Wall -Wno-UNUSEDSIGNAL --top-module NEND_top $(TOP_RTL)

waves:
	$(GTKWAVE) $(BUILD_DIR)/NEND_c_sim_waves.vcd &

clean:
	rm -rf $(BUILD_DIR)/*