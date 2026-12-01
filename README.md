# PSE84_all - KIT_PSE84_AI Board Components Enabled

This project directory is based on `PSE84_AI_BSP` and is set up to enable all
components exposed by the **PSOC Edge E84 AI Kit (KIT_PSE84_AI / PSE846GPS2DBZC4A)**
EVK board.

## Board-exposed components covered

| Board component | Interface / BSP alias | Status |
|---|---|---|
| User LEDs (LED1-LED5, RGB) | `CYBSP_USER_LED*`, `CYBSP_LED_RGB_*` | GPIO configured, initialized in `main.c` |
| User button / SW1 | `CYBSP_USER_BTN*`, `CYBSP_SW1` | GPIO configured, initialized in `main.c` |
| Debug UART (KitProg3) | `CYBSP_DEBUG_UART` | SCB UART configured |
| I2C controllers (1.8V/3.3V/cam/display) | `CYBSP_I2C_CONTROLLER*`, `CYBSP_I2C_CAM_CONTROLLER`, `CYBSP_I2C_DISPLAY_CONTROLLER` | SCB I2C configured |
| I3C controller | `CYBSP_I3C_CONTROLLER` | I3C configured |
| SPI controller | `CYBSP_SPI_CONTROLLER` | SCB SPI configured |
| QSPI flash (512-Mbit) | `CYBSP_SMIF_CORE_0_XSPI_FLASH` / QSPI pins | SMIF configured |
| Octal RAM (128-Mbit PSRAM) | `CYBSP_SMIF_CORE_1_PSRAM` / OSPI pins | SMIF configured |
| microSD / SDHC | `CYBSP_WIFI_SDIO` / SDHC | SDHC configured |
| Wi-Fi + Bluetooth (LBEE5HY2FY/CYW55513) | `CYBSP_WIFI_*`, `CYBSP_BT_*` | SDIO/UART/control pins configured; middleware required |
| USB Device Type-C | `CYBSP_USB_DEVICE_0` | USBHS configured; USB middleware required |
| Digital microphones (PDM) | `CYBSP_PDM` | PDM-PCM configured |
| Analog microphones (AMIC1/2) | `CYBSP_AMIC_*` | Autonomous analog pins configured |
| TDM/I2S audio | `CYBSP_TDM_CONTROLLER_0` | TDM configured |
| DVP camera interface | `CYBSP_DVP_CAM_*`, `CYBSP_DMA_DVP_CAM_CONTROLLER` | Pins/DMA/PWM configured |
| MIPI-DSI display interface | MIPI-DSI/GFX pins in BSP config | Interface pins reserved/configured in BSP |
| 6-axis IMU (interrupts) | `CYBSP_IMU_INT1/2` | Interrupt pins configured; sensor on I2C bus |
| 3-axis magnetometer (interrupt) | `CYBSP_MAG_INT` | Interrupt pin configured; sensor on I2C bus |
| Barometric pressure / humidity sensors | I2C bus | I2C bus configured; sensors probed over I2C |
| Radar | `CYBSP_RADAR_INT`, `CYBSP_RADAR_RESET` | GPIOs configured |
| SAR ADC / Autonomous Analog | `CYBSP_SAR_ADC`, `CYBSP_AUTONOMOUS_ANALOG` | LPPASS/ADC configured |
| RTC / WCO / timers / PWM | `CYBSP_RTC`, `CYBSP_WCO_*`, TCPWM | Configured by BSP |
| SWD/JTAG debug (KitProg3) | `CYBSP_SWD*`, `CYBSP_SWJ_*` | Debug pins reserved |

## Layout

```
PSE84_all/
  README.md
  Makefile                  - top-level application Makefile (MTB)
  deps/                     - MTB dependency lock/manifest location
  proj_cm33_ns/
    main.c                  - initializes all board-exposed components
  bsps/
    TARGET_KIT_PSE84_AI/    - local copy of KIT_PSE84_AI BSP (design.modus/config)
```

## Build (ModusToolbox)

This project is structured for ModusToolbox. From the project root:

```bash
make getlibs
make build
```

If you use a different BSP location, set `MBSPSEARCH` or install the BSP in the
ModusToolbox BSP search path.

## Notes

- `cybsp_init()` initializes clocks, pins, and peripheral routing from the BSP
  Device Configurator (`bsps/TARGET_KIT_PSE84_AI/config/design.modus`).
- Some components (Wi-Fi/BT, USB device class, camera/display stacks, sensor
  drivers) require middleware or external device drivers in addition to the base
  peripheral enable performed here.
- The included BSP is a local copy of `~/projects/PSE84_AI_BSP` for a
  self-contained project directory.
