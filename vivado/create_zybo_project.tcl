# Create a Vivado project for the original Zybo Rev B / XC7Z010-1CLG400.
# Usage: vivado -mode batch -source vivado/create_zybo_project.tcl -tclargs life

set valid_apps {life weighted_min pid_controller}
set app [expr {$argc ? [lindex $argv 0] : "life"}]
if {[lsearch -exact $valid_apps $app] < 0} {
    error "Unknown APP '$app'. Choose one of: $valid_apps"
}

set root [file normalize [file join [file dirname [info script]] ..]]
set firmware [file normalize [file join $root build zybo "${app}.hex"]]
if {![file exists $firmware]} {
    error "Missing $firmware. Build first with: make -f Makefile.zybo APP=$app"
}

create_project -force nend_zybo [file join $root vivado nend_zybo] -part xc7z010clg400-1
set_property target_language Verilog [current_project]

set core [list \
    src/cpu_sv_package.sv src/alu.sv src/alu_in_muxes.sv src/bcu.sv src/ctrl.sv \
    src/decoder.sv src/csr_file.sv src/trap_ctrl.sv src/lau.sv src/next_pc_logic.sv \
    src/pc_plus_4.sv src/pc_reg.sv src/reg_file.sv src/rf_wb_mux.sv src/sau.sv \
    src/NEND_top/NEND_cpu_core.sv]
set board [list \
    src/fpga/vga_timing.sv \
    src/fpga/hdmi/vendor/audio_clock_regeneration_packet.sv \
    src/fpga/hdmi/vendor/audio_info_frame.sv \
    src/fpga/hdmi/vendor/audio_sample_packet.sv \
    src/fpga/hdmi/vendor/auxiliary_video_information_info_frame.sv \
    src/fpga/hdmi/vendor/packet_assembler.sv \
    src/fpga/hdmi/vendor/packet_picker.sv \
    src/fpga/hdmi/vendor/source_product_description_info_frame.sv \
    src/fpga/hdmi/vendor/tmds_channel.sv \
    src/fpga/hdmi/hdmi_parallel.sv \
    src/fpga/hdmi/zybo_hdmi_phy.sv \
    src/fpga/nend_zybo_soc.sv src/fpga/zybo_game_top.sv]

foreach rel [concat $core $board] {
    add_files -norecurse [file join $root $rel]
}
add_files -fileset constrs_1 -norecurse [file join $root constraints zybo_hdmi.xdc]
add_files -norecurse $firmware
set_property file_type {Memory Initialization Files} [get_files $firmware]

# Ensure $readmemh sees a normalized path even when the project is opened
# from a different working directory.
set fw_generic [string map {\\ /} $firmware]
set_property generic [list [format {FIRMWARE="%s"} $fw_generic]] [current_fileset]
set_property top zybo_game_top [current_fileset]
update_compile_order -fileset sources_1
puts "Created [file join $root vivado nend_zybo nend_zybo.xpr] for APP=$app"
puts "Top: zybo_game_top | Part: xc7z010clg400-1 | Firmware: $firmware"
puts "Run Synthesis, Implementation, timing/DRC checks, then Generate Bitstream."
