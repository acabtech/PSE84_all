# Board Components

This document maps the **KIT_PSE84_AI** EVK board-exposed components to BSP aliases and the initialization performed by `proj_cm33_ns/main.c`.

> Scope: board-exposed components/interfaces, not every peripheral inside the PSE846GPS2DBZC4A MCU.

## Component map

| Board component | EVK feature | BSP alias / interface | Init in project | Notes |
|---|---|---|---|---|
| User LEDs | User LEDs, RGB LED | `CYBSP_USER_LED*`, `CYBSP_LED_RGB_*` | Yes | Driven off at boot; LED blinks in main loop |
| User buttons | User button / SW1 | `CYBSP_USER_BTN*`, `CYBSP_SW1` | Yes | Read at init; can be used for input events |
| KitProg3 debug UART | On-board programmer/debugger | `CYBSP_DEBUG_UART` | Yes | Configured by BSP; retarget-io compatible |
| I2C buses | Sensors/camera/display control | `CYBSP_I2C_CONTROLLER*`, `CYBSP_I2C_CAM_CONTROLLER`, `CYBSP_I2C_DISPLAY_CONTROLLER` | Yes | SCB I2C init/enable |
| I3C controller | I3C interface | `CYBSP_I3C_CONTROLLER` | Partial | BSP configured; driver init as needed |
| SPI controller | Expansion/SPI peripherals | `CYBSP_SPI_CONTROLLER` | Yes | SCB SPI init/enable |
| QSPI flash | 512-Mbit QSPI flash | `CYBSP_SMIF_CORE_0_XSPI_FLASH` | Yes | SMIF init/enable |
| Octal PSRAM | 128-Mbit Octal RAM | `CYBSP_SMIF_CORE_1_PSRAM` | Yes | SMIF init/enable |
| microSD / SDHC | SD interface / Wi-Fi SDIO shared bus | `CYBSP_WIFI_SDIO` | Yes | SD Host init/enable |
| USB Device Type-C | USB device connector | `CYBSP_USB_DEVICE_0` | Partial | USBHS configured; USB device middleware required |
| Wi-Fi + Bluetooth | LBEE5HY2FY (CYW55513) | `CYBSP_WIFI_*`, `CYBSP_BT_*` | Partial | Pins/control configured; WHD + BTStack required |
| Digital microphones | On-board digital mics | `CYBSP_PDM` | Yes | PDM-PCM init/enable |
| Analog microphones | On-board analog mics | `CYBSP_AMIC_*` | Partial | AMIC pins exposed through Autonomous Analog/ADC |
| TDM/I2S audio | Audio interface | `CYBSP_TDM_CONTROLLER_0` | Yes | TDM init/enable TX/RX |
| DVP camera | Camera interface | `CYBSP_DVP_CAM_*`, `CYBSP_DMA_DVP_CAM_CONTROLLER` | Partial | Pins/DMA/PWM configured; camera driver needed |
| MIPI-DSI display | R-Pi compatible MIPI-DSI | GFX/MIPI-DSI BSP config | Partial | BSP interface reserved; display stack needed |
| 6-axis IMU | IMU sensor | `CYBSP_IMU_INT1/2`, I2C | Partial | Interrupts configured; sensor driver over I2C |
| 3-axis magnetometer | Magnetometer sensor | `CYBSP_MAG_INT`, I2C | Partial | Interrupt configured; sensor driver over I2C |
| Barometric pressure sensor | Pressure sensor | I2C | Partial | Bus enabled; sensor driver over I2C |
| Humidity sensor | Humidity sensor | I2C | Partial | Bus enabled; sensor driver over I2C |
| Radar | Radar sensor | `CYBSP_RADAR_INT`, `CYBSP_RADAR_RESET` | Partial | GPIO control/interrupt configured; radar driver needed |
| SAR ADC / Autonomous Analog | Analog inputs/AMIC/autonomous control | `CYBSP_SAR_ADC`, `CYBSP_AUTONOMOUS_ANALOG` | Yes | AutAnalog init/enable |
| RTC / WCO / timers / PWM | Timing/control | `CYBSP_RTC`, `CYBSP_WCO_*`, TCPWM | Yes | Configured/enabled per BSP config |
| SWD/JTAG | Debug/programming | `CYBSP_SWD*`, `CYBSP_SWJ_*` | BSP | Reserved for KitProg3/debug |

## Design source

The authoritative peripheral/pin configuration is in the local BSP:

- `bsps/TARGET_KIT_PSE84_AI/config/design.modus`
- `bsps/TARGET_KIT_PSE84_AI/config/design.cyqspi`
- `bsps/TARGET_KIT_PSE84_AI/props.json`

`cybsp_init()` applies the generated configuration; `proj_cm33_ns/main.c` performs explicit component bring-up on top.
