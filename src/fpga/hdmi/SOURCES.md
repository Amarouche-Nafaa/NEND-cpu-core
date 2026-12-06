<!-- Written by Codex (GPT-6.2 Sol) for Peppermint. Adapted from eru-32 soc. -->
# HDMI source provenance

The parallel HDMI core and its packet and TMDS modules derive from
[hdl-util/hdmi](https://github.com/hdl-util/hdmi), by Sameer Puri and
contributors, commit `517e21413d90affef34584c535e366be85a6b4cb`.
These files use the MIT grant. Both upstream licence files are in `vendor/`.

This integration uses the parallel-output implementation from the repository's
standalone HDMI experiment. In `hdmi_parallel.sv`, the original serializer
was replaced with parallel symbol pins, and hsync and vsync were delayed to
match the existing video and guard pipeline. The audio clock regeneration
module uses a real cast for a Verilator constant-folding workaround. The other
seven protocol modules are unchanged upstream copies.

Peppermint imports that protocol from eru-32's local `soc` branch.
The Zybo clock and serializer are ported from eru-32's working tree at
`rtl/periph/zybo_hdmi_phy.sv`. Peppermint uses the board's 125 MHz clock
and Xilinx 7-series MMCM and OSERDES. The audio sample clock is held low.
