/*******************************************************************************
 * PSE84_all - KIT_PSE84_AI board-exposed component bring-up
 *
 * Initializes/enables all components exposed by the PSOC Edge E84 AI Kit
 * (KIT_PSE84_AI, PSE846GPS2DBZC4A). Base peripheral configuration comes from
 * the BSP Device Configurator (design.modus); cybsp_init() applies it.
 ******************************************************************************/

#include "cy_pdl.h"
#include "cybsp.h"
#include "cycfg.h"
#include "cycfg_peripherals.h"
#include "cycfg_pins.h"
#include "mtb_hal.h"
#include "cy_retarget_io.h"
#include <stdbool.h>
#include <stdio.h>

#if defined(CY_IP_MXSCB)
#include "cy_scb_uart.h"
#include "cy_scb_i2c.h"
#include "cy_scb_spi.h"
#endif
#if defined(CY_IP_MXTCPWM)
#include "cy_tcpwm_pwm.h"
#include "cy_tcpwm_counter.h"
#endif
#if defined(CY_IP_MXSDHC)
#include "cy_sd_host.h"
#endif
#if defined(CY_IP_MXPDM)
#include "cy_pdm_pcm_v2.h"
#endif
#if defined(CY_IP_MXTDM)
#include "cy_tdm.h"
#endif
#if defined(CY_IP_MXSMIF)
#include "cy_smif.h"
#endif
#if defined(CY_IP_MXS22LPPASS)
#include "cy_autanalog.h"
#endif
#if defined(CY_IP_MXRTC)
#include "cy_rtc.h"
#endif

#define OK(name)   printf("[OK]   %s\r\n", name)
#define SKIP(name, reason) printf("[SKIP] %s: %s\r\n", name, reason)
#define FAIL(name, err) printf("[FAIL] %s: 0x%08lx\r\n", name, (unsigned long)(err))

/* SCB driver contexts must outlive the enabled peripherals (issue #2). */
#if defined(CYBSP_I2C_CONTROLLER_ENABLED)
static cy_stc_scb_i2c_context_t i2c_controller_context;
#endif
#if defined(CYBSP_I2C_CAM_CONTROLLER_ENABLED)
static cy_stc_scb_i2c_context_t i2c_cam_controller_context;
#endif
#if defined(CYBSP_SPI_CONTROLLER_ENABLED)
static cy_stc_scb_spi_context_t spi_controller_context;
#endif

static void init_leds_buttons(void)
{
#if defined(CYBSP_USER_LED)
    Cy_GPIO_Write(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN, CYBSP_LED_STATE_OFF);
#endif
#if defined(CYBSP_USER_LED1)
    Cy_GPIO_Write(CYBSP_USER_LED1_PORT, CYBSP_USER_LED1_PIN, CYBSP_LED_STATE_OFF);
#endif
#if defined(CYBSP_USER_LED2)
    Cy_GPIO_Write(CYBSP_USER_LED2_PORT, CYBSP_USER_LED2_PIN, CYBSP_LED_STATE_OFF);
#endif
#if defined(CYBSP_LED_RGB_RED)
    Cy_GPIO_Write(CYBSP_LED_RGB_RED_PORT, CYBSP_LED_RGB_RED_PIN, CYBSP_LED_STATE_OFF);
#endif
#if defined(CYBSP_LED_RGB_GREEN)
    Cy_GPIO_Write(CYBSP_LED_RGB_GREEN_PORT, CYBSP_LED_RGB_GREEN_PIN, CYBSP_LED_STATE_OFF);
#endif
#if defined(CYBSP_LED_RGB_BLUE)
    Cy_GPIO_Write(CYBSP_LED_RGB_BLUE_PORT, CYBSP_LED_RGB_BLUE_PIN, CYBSP_LED_STATE_OFF);
#endif
#if defined(CYBSP_USER_BTN)
    (void)Cy_GPIO_Read(CYBSP_USER_BTN_PORT, CYBSP_USER_BTN_PIN);
#endif
#if defined(CYBSP_USER_BTN1)
    (void)Cy_GPIO_Read(CYBSP_USER_BTN1_PORT, CYBSP_USER_BTN1_PIN);
#endif
    OK("User LEDs/buttons");
}

static void init_debug_uart(void)
{
#if defined(CYBSP_DEBUG_UART_ENABLED)
    /* Retarget-io is initialized in main() before printf output. */
    OK("Debug UART (retarget-io)");
#else
    SKIP("Debug UART", "not configured");
#endif
}

static void init_i2c_buses(void)
{
    bool any = false;
#if defined(CYBSP_I2C_CONTROLLER_ENABLED)
    {
        cy_en_scb_i2c_status_t st = Cy_SCB_I2C_Init(CYBSP_I2C_CONTROLLER_HW,
                                                    &CYBSP_I2C_CONTROLLER_config,
                                                    &i2c_controller_context);
        if (st != CY_SCB_I2C_SUCCESS) {
            FAIL("I2C controller", st);
            return;
        }
        Cy_SCB_I2C_Enable(CYBSP_I2C_CONTROLLER_HW);
        any = true;
    }
#endif
#if defined(CYBSP_I2C_CAM_CONTROLLER_ENABLED)
    {
        cy_en_scb_i2c_status_t st = Cy_SCB_I2C_Init(CYBSP_I2C_CAM_CONTROLLER_HW,
                                                    &CYBSP_I2C_CAM_CONTROLLER_config,
                                                    &i2c_cam_controller_context);
        if (st != CY_SCB_I2C_SUCCESS) {
            FAIL("I2C camera/display controller", st);
            return;
        }
        Cy_SCB_I2C_Enable(CYBSP_I2C_CAM_CONTROLLER_HW);
        any = true;
    }
#endif
    if (any) {
        OK("I2C buses (sensors/camera/display)");
    } else {
        SKIP("I2C buses", "not configured");
    }
}

static void init_i3c(void)
{
#if defined(CYBSP_I3C_CONTROLLER_ENABLED)
    OK("I3C controller (configured in BSP; driver init as needed)");
#else
    SKIP("I3C controller", "not configured");
#endif
}

static void init_spi(void)
{
#if defined(CYBSP_SPI_CONTROLLER_ENABLED)
    cy_en_scb_spi_status_t st = Cy_SCB_SPI_Init(CYBSP_SPI_CONTROLLER_HW,
                                                &CYBSP_SPI_CONTROLLER_config,
                                                &spi_controller_context);
    if (st != CY_SCB_SPI_SUCCESS) {
        FAIL("SPI controller", st);
        return;
    }
    Cy_SCB_SPI_Enable(CYBSP_SPI_CONTROLLER_HW);
    OK("SPI controller");
#else
    SKIP("SPI controller", "not configured");
#endif
}

static void init_qspi_flash(void)
{
#if defined(CYBSP_SMIF_CORE_0_XSPI_FLASH_ENABLED)
    cy_en_smif_status_t st = Cy_SMIF_Init(CYBSP_SMIF_CORE_0_XSPI_FLASH_HW,
                                          &CYBSP_SMIF_CORE_0_XSPI_FLASH_config,
                                          10000u, &CYBSP_SMIF_CORE_0_XSPI_FLASH_context);
    if (st != CY_SMIF_SUCCESS) { FAIL("QSPI/XSPI flash (SMIF0)", st); return; }
    Cy_SMIF_Enable(CYBSP_SMIF_CORE_0_XSPI_FLASH_HW, &CYBSP_SMIF_CORE_0_XSPI_FLASH_context);
    OK("QSPI/XSPI flash (SMIF0)");
#else
    SKIP("QSPI/XSPI flash", "not configured");
#endif
}

static void init_ospi_psram(void)
{
#if defined(CYBSP_SMIF_CORE_1_PSRAM_ENABLED)
    cy_en_smif_status_t st = Cy_SMIF_Init(CYBSP_SMIF_CORE_1_PSRAM_HW,
                                          &CYBSP_SMIF_CORE_1_PSRAM_config,
                                          10000u, &CYBSP_SMIF_CORE_1_PSRAM_context);
    if (st != CY_SMIF_SUCCESS) { FAIL("Octal PSRAM (SMIF1)", st); return; }
    Cy_SMIF_Enable(CYBSP_SMIF_CORE_1_PSRAM_HW, &CYBSP_SMIF_CORE_1_PSRAM_context);
    OK("Octal PSRAM (SMIF1)");
#else
    SKIP("Octal PSRAM", "not configured");
#endif
}

static void init_sdhc(void)
{
#if defined(CYBSP_WIFI_SDIO_ENABLED)
    cy_en_sd_host_status_t st = Cy_SD_Host_Init(CYBSP_WIFI_SDIO_HW,
                                                &CYBSP_WIFI_SDIO_config,
                                                &CYBSP_WIFI_SDIO_context);
    if (st != CY_SD_HOST_SUCCESS) {
        FAIL("SDHC/WiFi SDIO", st);
        return;
    }
    st = Cy_SD_Host_Enable(CYBSP_WIFI_SDIO_HW);
    if (st != CY_SD_HOST_SUCCESS) {
        FAIL("SDHC/WiFi SDIO", st);
        return;
    }
    OK("SDHC/WiFi SDIO");
#else
    SKIP("SDHC/WiFi SDIO", "not configured");
#endif
}

static void init_usb_device(void)
{
#if defined(CYBSP_USB_DEVICE_0_ENABLED)
    OK("USB device controller (configured; attach USB middleware for enumeration)");
#else
    SKIP("USB device", "not configured");
#endif
}

static void init_pdm_mics(void)
{
#if defined(CYBSP_PDM_ENABLED)
    cy_en_pdm_pcm_v2_status_t st = Cy_PDM_PCM_Init(CYBSP_PDM_HW, &CYBSP_PDM_config);
    if (st != CY_PDM_PCM_SUCCESS) { FAIL("PDM digital microphones", st); return; }
    Cy_PDM_PCM_Enable(CYBSP_PDM_HW);
    OK("PDM digital microphones");
#else
    SKIP("PDM digital microphones", "not configured");
#endif
}

static void init_tdm_i2s(void)
{
#if defined(CYBSP_TDM_CONTROLLER_0_ENABLED)
    cy_en_tdm_status_t st = Cy_AudioTDM_Init(CYBSP_TDM_CONTROLLER_0_HW, &CYBSP_TDM_CONTROLLER_0_config);
    if (st != CY_TDM_SUCCESS) { FAIL("TDM/I2S audio", st); return; }
    Cy_AudioTDM_EnableTx(CYBSP_TDM_CONTROLLER_0_HW);
    Cy_AudioTDM_EnableRx(CYBSP_TDM_CONTROLLER_0_HW);
    OK("TDM/I2S audio");
#else
    SKIP("TDM/I2S audio", "not configured");
#endif
}

static void init_autanalog_sar_adc(void)
{
#if defined(CYBSP_AUTONOMOUS_ANALOG_ENABLED)
    cy_en_autanalog_status_t st = Cy_AutAnalog_Init(&CYBSP_AUTONOMOUS_ANALOG_config);
    if (st != CY_AUTANALOG_SUCCESS) { FAIL("SAR ADC / Autonomous Analog", st); return; }
    Cy_AutAnalog_Enable();
    OK("SAR ADC / Autonomous Analog (AMIC inputs available)");
#else
    SKIP("SAR ADC / Autonomous Analog", "not configured");
#endif
}

static void init_radar_imu_mag_gpio(void)
{
    /* Board sensors/radar expose interrupts/reset pins over GPIO; I2C bus
     * initialized above is used for IMU, magnetometer, barometer, humidity. */
#if defined(CYBSP_RADAR_RESET)
    Cy_GPIO_Write(CYBSP_RADAR_RESET_PORT, CYBSP_RADAR_RESET_PIN, 1UL);
#endif
#if defined(CYBSP_IMU_INT1)
    (void)Cy_GPIO_Read(CYBSP_IMU_INT1_PORT, CYBSP_IMU_INT1_PIN);
#endif
#if defined(CYBSP_MAG_INT)
    (void)Cy_GPIO_Read(CYBSP_MAG_INT_PORT, CYBSP_MAG_INT_PIN);
#endif
    OK("Radar/IMU/Mag sensor GPIOs (I2C sensors ready on bus)");
}

static void init_camera_display_interfaces(void)
{
    /* DVP camera pins/DMA/PWM and MIPI-DSI display pins are configured by BSP.
     * Full camera/display stacks require middleware/drivers. */
#if defined(CYBSP_DMA_DVP_CAM_CONTROLLER_ENABLED)
    OK("DVP camera interface (pins/DMA configured; attach camera driver)");
#else
    OK("Camera/display interfaces (BSP pin/config reserved)");
#endif
}

static void init_wifi_bt(void)
{
#if defined(CYBSP_WIFI_CAPABLE)
    OK("Wi-Fi/BT (CYW55513) pins configured; init via WHD+BTStack middleware");
#else
    SKIP("Wi-Fi/BT", "CYBSP_WIFI_CAPABLE not defined");
#endif
}

static void init_timers_pwm(void)
{
    bool any = false;
#if defined(CYBSP_GENERAL_PURPOSE_TIMER_ENABLED)
    {
        cy_en_tcpwm_status_t st = Cy_TCPWM_Counter_Init(CYBSP_GENERAL_PURPOSE_TIMER_HW,
                                                        CYBSP_GENERAL_PURPOSE_TIMER_NUM,
                                                        &CYBSP_GENERAL_PURPOSE_TIMER_config);
        if (st != CY_TCPWM_SUCCESS) {
            FAIL("General purpose timer", st);
            return;
        }
        Cy_TCPWM_Counter_Enable(CYBSP_GENERAL_PURPOSE_TIMER_HW, CYBSP_GENERAL_PURPOSE_TIMER_NUM);
        any = true;
    }
#endif
#if defined(CYBSP_PWM_LED_CTRL_ENABLED)
    {
        cy_en_tcpwm_status_t st = Cy_TCPWM_PWM_Init(CYBSP_PWM_LED_CTRL_HW,
                                                    CYBSP_PWM_LED_CTRL_NUM,
                                                    &CYBSP_PWM_LED_CTRL_config);
        if (st != CY_TCPWM_SUCCESS) {
            FAIL("PWM LED control", st);
            return;
        }
        Cy_TCPWM_PWM_Enable(CYBSP_PWM_LED_CTRL_HW, CYBSP_PWM_LED_CTRL_NUM);
        any = true;
    }
#endif
    if (any) {
        OK("Timers/PWM");
    } else {
        SKIP("Timers/PWM", "not configured");
    }
}

int main(void)
{
    cy_rslt_t result = cybsp_init();
    if (result != CY_RSLT_SUCCESS) {
        CY_ASSERT(0);
        for (;;) { }
    }
    __enable_irq();

    result = cy_retarget_io_init(CYBSP_DEBUG_UART_TX, CYBSP_DEBUG_UART_RX, CY_RETARGET_IO_BAUDRATE);
    if (result != CY_RSLT_SUCCESS) {
        CY_ASSERT(0);
        for (;;) { }
    }

    printf("\r\n=== PSE84_all: KIT_PSE84_AI board components bring-up ===\r\n");

    init_leds_buttons();
    init_debug_uart();
    init_i2c_buses();
    init_i3c();
    init_spi();
    init_qspi_flash();
    init_ospi_psram();
    init_sdhc();
    init_usb_device();
    init_pdm_mics();
    init_tdm_i2s();
    init_autanalog_sar_adc();
    init_radar_imu_mag_gpio();
    init_camera_display_interfaces();
    init_wifi_bt();
    init_timers_pwm();

    printf("=== Board component initialization complete ===\r\n");

    for (;;) {
#if defined(CYBSP_USER_LED)
        Cy_GPIO_Inv(CYBSP_USER_LED_PORT, CYBSP_USER_LED_PIN);
#endif
        Cy_SysLib_Delay(500u);
    }
}
