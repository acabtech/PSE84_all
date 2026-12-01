# PSE84_all

**PSE84_all** is a ModusToolbox application project for the **Infineon PSOC Edge E84 AI Kit (KIT_PSE84_AI, PSE846GPS2DBZC4A)** that brings up all components exposed by the EVK board.

## What this project does

- Initializes the board with `cybsp_init()` using the local KIT_PSE84_AI BSP configuration.
- Explicitly enables/initializes board-exposed interfaces and peripherals in `proj_cm33_ns/main.c`.
- Reports bring-up status over debug UART.
- Blinks the user LED as an alive indicator.

## Board components

See [Board Components](board-components.md) for the full mapping of EVK components, BSP aliases, interfaces, and initialization status.

## Getting started

See [Getting Started](getting-started.md) for build and flash instructions.

## Repository layout

```
PSE84_all/
  README.md
  Makefile
  deps/
  docs/                     # GitHub Pages docs
  proj_cm33_ns/
    main.c                  # Board component bring-up
  bsps/
    TARGET_KIT_PSE84_AI/    # Local BSP copy with design.modus/config
  .github/workflows/
    pages.yml               # GitHub Pages deployment
```

## Notes

Some board components require middleware or external drivers beyond base controller/pin initialization (Wi-Fi/BT stacks, USB device class, camera/display pipelines, sensor drivers). The project enables the underlying board interfaces and documents where middleware is required.
