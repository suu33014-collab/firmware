#include "CYD28_TouchscreenR.h"
#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include "hal/inputs/touch.h"
#include <interface.h>

#ifdef HAS_3_BUTTONS
#define UP_BTN 26
#define SEL_BTN 4
#define DW_BTN 3
#endif

#ifdef HAS_3_BUTTONS
static DeviceButtons buttonsCfg() { return DeviceButtons{UP_BTN, DW_BTN, SEL_BTN}; }
#endif

CYD28_TouchR touch(320, 240);

void _setup_gpio() {
    bruceConfigPins.i2c_bus = {(gpio_num_t)11, (gpio_num_t)12};
    bruceConfigPins.rfTx = GPIO_NUM_NC;
    bruceConfigPins.rfRx = GPIO_NUM_NC;
    bruceConfigPins.irTx = GPIO_NUM_NC;
    bruceConfigPins.irRx = GPIO_NUM_NC;
    bruceConfigPins.rotation = 1;
    bruceConfigPins.uart_bus = {(gpio_num_t)12, (gpio_num_t)11};
    bruceConfigPins.gps_bus = {(gpio_num_t)12, (gpio_num_t)11};
    bruceConfigPins.badusb_bus = {(gpio_num_t)12, (gpio_num_t)11};

    bruceConfigPins.outer_bus = {(gpio_num_t)10, (gpio_num_t)2, (gpio_num_t)7, GPIO_NUM_NC};
    bruceConfigPins.PN532_bus = {(gpio_num_t)10, (gpio_num_t)2, (gpio_num_t)7, GPIO_NUM_NC};
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)10, (gpio_num_t)2, (gpio_num_t)7, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC
    };
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)10, (gpio_num_t)2, (gpio_num_t)7, GPIO_NUM_NC, GPIO_NUM_NC
    };
    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)10, (gpio_num_t)2, (gpio_num_t)7, GPIO_NUM_NC
    };
#if !defined(LITE_VERSION)
    bruceConfigPins.W5500_bus = {
        (gpio_num_t)10, (gpio_num_t)2, (gpio_num_t)7, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC
    };
#endif

    pinMode(TFT_CS, OUTPUT);
    digitalWrite(TFT_CS, HIGH);
    pinMode(TFT_MOSI, OUTPUT);
    digitalWrite(TFT_MOSI, HIGH);
    pinMode(TFT_SCLK, OUTPUT);

    pinMode(TFT_DC, OUTPUT);
    digitalWrite(TFT_DC, HIGH);

#ifdef HAS_3_BUTTONS
    hal_buttons_init(buttonsCfg(), 3);
#endif

#ifdef ILI9341_DRIVER
    bruceConfig.colorInverted = 1;
#endif
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}

void _setBrightness(uint8_t brightval) { hal_bright_set(TFT_BL, brightval); }

void InputHandler(void) {
    static unsigned long tm = 0;
    if (millis() - tm < 200 && !LongPress) return;
    checkPowerSaveTime();
#ifdef HAS_3_BUTTONS
    hal_buttons_poll_3(buttonsCfg());
#endif
}

void powerOff() {}
void checkReboot() {}
