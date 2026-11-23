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
