# ZedBoard OLED Display with AXI & Pushbutton Navigation

Interfacing the ZedBoard's onboard OLED display from the Zynq Processing System (PS) over AXI, with real-time 5-button navigation via AXI GPIO. Built for ECE 311 using Vivado 2019.1 and Xilinx SDK.

> Full project report (block designs, physical OLED output photo, and utilization summary): [docs/Wolff_ECE311_proj2.pdf](docs/Wolff_ECE311_proj2.pdf)

## Features

- Drives the ZedBoard PL-connected OLED display via an AXI-wrapped SPI controller IP (`ZedboardOLED_v1_0`).
- Reads the 5 onboard pushbuttons (`btns_5bits_tri_i`) via an `axi_gpio` block.
- Interactive controls in `sw/src/oled_test.c` with rising-edge detection and debounce (`usleep(200000)`):
  - **Center (`1`):** Cycle through 4 text pages (`message_state % 4`)
  - **Right (`8`) / Left (`4`):** Pan text horizontally
  - **Down (`2`) / Up (`16`):** Scroll vertically with wrap-around

## Repository Structure

```text
.
├── bd/
│   ├── design_1.bd             # Vivado IP Integrator block design
│   ├── design_1_bd.tcl         # Tcl script to recreate the block design
│   └── design_1_wrapper.v      # Generated top-level HDL wrapper
├── constraints/
│   └── oled_contrs.xdc         # ZedBoard OLED pin constraints (LVCMOS33)
├── docs/
│   └── Wolff_ECE311_proj2.pdf  # Project report with block designs and hardware output
├── sw/
│   └── src/
│       ├── lscript.ld          # Linker script
│       └── oled_test.c         # Bare-metal C application
└── vivado/
    └── oled.xpr                # Vivado 2019.1 project file
```

## Pin Mapping (`constraints/oled_contrs.xdc`)

| Port | ZedBoard Pin | Standard |
|---|---|---|
| `DC_0` | `U10` | `LVCMOS33` |
| `RES_0` | `U9` | `LVCMOS33` |
| `SCLK_0` | `AB12` | `LVCMOS33` |
| `SDIN_0` | `AA12` | `LVCMOS33` |
| `VBAT_0` | `U11` | `LVCMOS33` |
| `VDD_0` | `U12` | `LVCMOS33` |

## External IP Dependency

`vivado/oled.xpr` references the external `ZedboardOLED` v1.0 IP repository at `$PPRDIR/../tamu.edu_user_ZedboardOLED_1.0` (from the `ZedboardOLED` IP / Quick Start Guide). Place that IP directory alongside the project (or add it under **Tools → Settings → IP → Repository**) before regenerating the block design or bitstream.

## Build & Run Notes

1. Open `vivado/oled.xpr` in Vivado 2019.1 (or recreate `design_1` using `bd/design_1_bd.tcl`) with the `ZedboardOLED_v1_0` IP repo available.
2. Add `constraints/oled_contrs.xdc`, generate the bitstream, and export hardware (including bitstream) to Xilinx SDK.
3. Create a standalone application project targeting `ps7_cortexa9_0` and add `sw/src/oled_test.c` and `sw/src/lscript.ld`.
4. Ensure the `ZedboardOLED` driver files from the IP package are included in the BSP so `clear()` and `print_message()` resolve.

## Target & Utilization

- **Target board:** Avnet ZedBoard (`xc7z020clg484-1`, `em.avnet.com:zed:part0:1.4`)
- **Utilization:** 2,675 Slice LUTs (2,613 logic, 62 memory), 2,146 Slice Registers, 0.5 BRAM tiles, 145 multiplexers, 921 Slices

## References

- ZedboardOLED IP (`tamu.edu_user_ZedboardOLED_1.0`)
- Vipin Kizheppatt — ZedBoard OLED interfacing tutorial
