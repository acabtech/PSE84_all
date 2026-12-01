# Getting Started

## Prerequisites

- [ModusToolbox](https://www.infineon.com/modustoolbox) 3.x with PSE84/PSOC Edge support
- KIT_PSE84_AI EVK connected via KitProg3 USB
- GNU Make / MTB build tools on PATH (as provided by ModusToolbox)

## Clone

```bash
git clone https://github.com/acabtech/PSE84_all.git
cd PSE84_all
```

## Build

```bash
make getlibs
make build
```

The project uses the local BSP in `bsps/TARGET_KIT_PSE84_AI`.

## Program / flash

Use the ModusToolbox flow for your selected core/configuration, for example:

```bash
make program
```

Or open the project in ModusToolbox IDE/Eclipse for VS Code and use the KitProg3 launch configurations.

## Expected runtime behavior

On boot, the application:

1. Calls `cybsp_init()` to apply BSP clock/pin/peripheral configuration.
2. Initializes board-exposed components (LEDs, I2C/SPI/I3C, SMIF, SDHC, PDM, TDM, ADC, etc.).
3. Prints status lines over debug UART.
4. Blinks a user LED in the main loop.

## Customizing

- Edit `bsps/TARGET_KIT_PSE84_AI/config/design.modus` in Device Configurator to change pin/peripheral configuration.
- Regenerate/configure sources through ModusToolbox.
- Extend `proj_cm33_ns/main.c` with middleware for Wi-Fi/BT, USB, camera, display, or sensor drivers.
