# Audio Board

![C23](https://img.shields.io/badge/C-23-blue)
![CMake](https://img.shields.io/badge/CMake-3.21+-blue)
[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

The Audio Board project provides embedded software for low‑level control of the
TLV320AIC310x codec and TPA6017A2 power amplifier on ARM Cortex‑M platforms.
It supports both quick audio I/O with minimal setup and advanced low‑level
access to the audio subsystem.

The project is written in C (C23 standard) and uses CMake for the build system.

## Core capabilities

* **Codec configuration:** register‑level access to the TLV320AIC310x
  via I²C for setting sample rates, routing audio paths, adjusting volume,
  and managing power states.
* **Amplifier control:** initialization and runtime management of the TPA6017A2
  via a dedicated I²C device, including mute control and basic power monitoring.

## Operational modes

* **Quick I/O mode:** enables audio input/output with minimal configuration —
  mode selection is handled via onboard switches, with audio data exchanged
  over I²S.
* **Passive (advanced) mode:** switches the firmware to a passive state,
  granting full low‑level access: direct I²C control of the codec and separate
  I²C access to the amplifier.

## Configuration and control features

* **Flexible configuration:** supports setup via onboard switches as well as
  through an I²C‑based configuration device; all settings are persisted in
  non‑volatile memory.
* **Input and output selection:** users can choose between external and internal
  audio sources, as well as between external and internal speakers,
  using dedicated pushbuttons.
* **Gain and volume control:** real‑time adjustment of volume and amplification
  levels via onboard buttons.
* **Automatic gain management:** switch‑selectable automatic gain control mode.
* **Output gain tuning:** manual adjustment of output amplification
  via switches.
* **Reference clock generation:** built‑in support for generating the reference
  clock required by the audio codec.
* **Power saving:** the I²C configuration device implements a standby mode
  to reduce overall system power consumption.

## Required Packages

To build and use the Audio Board project, the following software components
are required:

* **ARM GCC 13 or newer** — Arm GNU Toolchain, required for Cortex-M
  embedded targets.
* **CMake 3.21 or newer** — used for configuring and generating build systems
  across platforms.
* **Kconfiglib** or **kconfig-frontends** — tools for interactive Halm library
  configuration via `menuconfig`.

## Getting Started

Clone the repository and initialize submodules:

```sh
git clone https://github.com/stxent/audio-board.git
cd audio-board
git submodule update --init --recursive
```

## Build Firmwares

### Build release version

```sh
mkdir build
cd build
cmake .. -DPLATFORM=LPC11XX -DBOARD=audioboard_v1 -DCMAKE_TOOLCHAIN_FILE=libs/xcore/toolchains/cortex-m0.cmake -DCMAKE_BUILD_TYPE=Release -DUSE_LTO=OFF -DUSE_WDT=ON
make
```

### Build release version with fixed settings

```sh
mkdir build
cd build
cmake .. -DPLATFORM=LPC11XX -DBOARD=audioboard_v1 -DCMAKE_TOOLCHAIN_FILE=libs/xcore/toolchains/cortex-m0.cmake -DCMAKE_BUILD_TYPE=Release -DUSE_LTO=OFF -DUSE_WDT=ON -DOVERRIDE_SW=32
make
```

### Build Artifacts and Deployment

After successful compilation, the firmware files are organized as follows:

* All firmware files are stored in the board directory within
  the build directory.
* The main application firmware is located in `application.bin`.

### Flashing Instructions

The generated firmware can be flashed using various tools:

* **LPC-Link** programmer
* **J-Link** programmer

## Build Options

The following build options are available to customize your build:

* **CMAKE_BUILD_TYPE** — Specifies the build type. Possible values:
  empty, `Debug`, `Release`, `RelWithDebInfo`, `MinSizeRel`.
* **USE_DBG** — Enables debug messages.
* **USE_LTO** — Enables Link Time Optimization.
* **USE_WDT** — Activates Watchdog Timer functionality.
