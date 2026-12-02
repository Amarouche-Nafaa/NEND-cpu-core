## open environment :

ubuntu terminal >> code .  
file >> open folder >> /mnt/

### make sure your design1_tb.sv includes a dump block inside an initial block :

```
initial begin
    $dumpfile("build/design1_waves.vcd");      // Name of the output waveform file
    $dumpvars(0, design1_tb);     // 0 = dump all signals in design1_tb and its submodules
end
```

### Compile the design and testbench: (not readable)

```
iverilog -g2012 -Wall -o build/design1_sim.vvp src/cpu_sv_package.sv src/design1.sv tests/design1_tb.sv
```

### Run the simulation ( gives readable file)

```
vvp build/design1_sim.vvp
```

### Launch GTKWave with the generated .vcd file: ( shows waves)

```
gtkwave build/design1_waves.vcd &
```

"&" opens GTKWave in the background so terminal stays free to recompile and re-run simulations. When you re-run vvp, just hit Ctrl+Shift+R in GTKWave to reload the updated .vcd file.

## conventions:

- all files share the same name as the module they contain
- all testbenches are in the form `design1_tb`
- all dump files are in the form `design1_waves.vcd`

# NEND_top_tb

```
mkdir -p build && : > build/empty.hex

iverilog -g2012 -Wall -s NEND_top_tb -o build/NEND_top_sim.vvp \
  src/cpu_sv_package.sv \
  src/alu.sv src/alu_in_muxes.sv src/bcu.sv src/ctrl.sv src/decoder.sv \
  src/csr_file.sv src/trap_ctrl.sv \
  src/lau.sv src/next_pc_logic.sv src/pc_plus_4.sv src/pc_reg.sv \
  src/reg_file.sv src/rf_wb_mux.sv src/sau.sv \
  src/instr_mem_wrapper/instr_mem_behavioral.sv src/instr_mem_wrapper/instr_mem_wrapper.sv \
  src/data_mem_wrapper/data_mem_behavioral.sv src/data_mem_wrapper/data_mem_wrapper.sv \
  src/NEND_top/NEND_cpu_core.sv src/NEND_top/NEND_top.sv \
  tests/NEND_top_tb.sv

vvp build/NEND_top_sim.vvp
```

# Run the default C program (sw/programs/primes.c)

make run-prog

# Run the default trap test (sw/traps/traps.c)

make run-trap

# Switch to any new C file you add (without editing Makefile)

make run-prog PROG=my_other_test
make run-trap TRAP=my_other_trap

# Run with VCD waveform capture, then open in GTKWave

make run-trap WAVES=1
make waves

# Re-run your SystemVerilog golden suite or Verilator lint anytime

make run-golden
make lint
