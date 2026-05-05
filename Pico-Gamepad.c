#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "hardware/adc.h"
#include "hardware/uart.h"
#include "tusb.h"
#include "usb_descriptors.h"
#include "bsp/board_api.h"

#define UART_PORT uart0
#define UART_TX_PIN 0
#define UART_RX_PIN 1
#define ADC_GPIO 26
#define ADC_PIN 0
#define LED_PIN 25

#define GAMEPAD_X_PIN 18
#define GAMEPAD_A_PIN 19
#define GAMEPAD_Y_PIN 20
#define GAMEPAD_B_PIN 21
#define GAMEPAD_L3_PIN 22
#define GAMEPAD_R3_PIN 27
#define GAMEPAD_LB_PIN 5
#define GAMEPAD_SHARE_PIN 4
#define GAMEPAD_OPTIONS_PIN 3
#define GAMEPAD_RB_PIN 2
#define GAMEPAD_HAT_LEFT_PIN 13
#define GAMEPAD_HAT_DOWN_PIN 12
#define GAMEPAD_HAT_UP_PIN 11
#define GAMEPAD_HAT_RIGHT_PIN 10
#define GAMEPAD_MUX_S0_PIN 9
#define GAMEPAD_MUX_S1_PIN 8
#define GAMEPAD_MUX_S2_PIN 7

// Gamepad w TinyUSB ma taki wygląd

/*
typedef struct TU_ATTR_PACKED
{
  int8_t  x;         ///< Delta x  movement of left analog-stick
  int8_t  y;         ///< Delta y  movement of left analog-stick
  int8_t  z;         ///< Delta z  movement of right analog-joystick
  int8_t  rz;        ///< Delta Rz movement of right analog-joystick
  int8_t  rx;        ///< Delta Rx movement of analog left trigger
  int8_t  ry;        ///< Delta Ry movement of analog right trigger
  uint8_t hat;       ///< Buttons for currently pressed buttons in the DPad/hat
  uint32_t buttons;  ///< Buttons mask for currently pressed buttons
}hid_gamepad_report_t;
*/

/*
mapa buttons:

bit 0: A
bit 1: B
bit 2: X
bit 3: Y
bit 4: Left Bumper
bit 5: Right Bumper
bit 6: "Share"
bit 7: "Options"/"Start"
bit 8: "L3" (Joystick button left)
bit 9: "R3" (Joystick button right)
*/

/*
hat działa inaczej: dla 8 możliwych wartości każda wartość odpowiada kierunkowi idąc według wskazówek zegara (nie wiem dlaczego ma 8 bitów)

0: up
1: up && right
2: right
3: right && down
4: down
5: down && left
6: left
7: left && up
*/

uint16_t tud_hid_get_report_cb(
    uint8_t instance,
    uint8_t report_id,
    hid_report_type_t report_type,
    uint8_t* buffer,
    uint16_t reqlen)
{
    (void) instance;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) reqlen;

    return 0;
}

void tud_hid_set_report_cb(
    uint8_t instance,
    uint8_t report_id,
    hid_report_type_t report_type,
    uint8_t const* buffer,
    uint16_t bufsize)
{
    (void) instance;
    (void) report_id;
    (void) report_type;
    (void) buffer;
    (void) bufsize;

    // nothing needed for joystick-only device
}

// Invoked when device is mounted (configured)
void tud_mount_cb(void) {
    uart_puts(UART_PORT, "USB Mounted\n\r");
}

// Invoked when device is unmounted
void tud_umount_cb(void) {
    uart_puts(UART_PORT, "USB Unmounted\n\r");
}

// Invoked when usb bus is suspended
// remote_wakeup_en : if host allow us to perform remote wakeup
void tud_suspend_cb(bool remote_wakeup_en) {
    (void) remote_wakeup_en;
    uart_puts(UART_PORT, "USB Suspended\n\r");
}

// Invoked when usb bus is resumed
void tud_resume_cb(void) {
    uart_puts(UART_PORT, "USB Resumed\n\r");
}

int main()
{
    board_init();
    tud_init(BOARD_TUD_RHPORT);

    sleep_ms(100);

    stdio_init_all();
    adc_init();
    uart_init(UART_PORT, 115200);
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    adc_gpio_init(ADC_GPIO);

    gpio_init(GAMEPAD_X_PIN);
    gpio_init(GAMEPAD_A_PIN);
    gpio_init(GAMEPAD_Y_PIN);
    gpio_init(GAMEPAD_B_PIN);
    gpio_init(GAMEPAD_L3_PIN);
    gpio_init(GAMEPAD_R3_PIN);
    gpio_init(GAMEPAD_LB_PIN);
    gpio_init(GAMEPAD_SHARE_PIN);
    gpio_init(GAMEPAD_OPTIONS_PIN);
    gpio_init(GAMEPAD_RB_PIN);
    gpio_init(GAMEPAD_HAT_LEFT_PIN);
    gpio_init(GAMEPAD_HAT_DOWN_PIN);
    gpio_init(GAMEPAD_HAT_UP_PIN);
    gpio_init(GAMEPAD_HAT_RIGHT_PIN);
    gpio_init(GAMEPAD_MUX_S0_PIN);
    gpio_init(GAMEPAD_MUX_S1_PIN);
    gpio_init(GAMEPAD_MUX_S2_PIN);
    gpio_set_dir(GAMEPAD_X_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_A_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_Y_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_B_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_L3_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_R3_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_LB_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_SHARE_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_OPTIONS_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_RB_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_HAT_LEFT_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_HAT_DOWN_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_HAT_UP_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_HAT_RIGHT_PIN, GPIO_IN);
    gpio_set_dir(GAMEPAD_MUX_S0_PIN, GPIO_OUT);
    gpio_set_dir(GAMEPAD_MUX_S1_PIN, GPIO_OUT);
    gpio_set_dir(GAMEPAD_MUX_S2_PIN, GPIO_OUT);
    gpio_pull_up(GAMEPAD_X_PIN);
    gpio_pull_up(GAMEPAD_A_PIN);
    gpio_pull_up(GAMEPAD_Y_PIN);
    gpio_pull_up(GAMEPAD_B_PIN);
    gpio_pull_up(GAMEPAD_L3_PIN);
    gpio_pull_up(GAMEPAD_R3_PIN);
    gpio_pull_up(GAMEPAD_LB_PIN);
    gpio_pull_up(GAMEPAD_SHARE_PIN);
    gpio_pull_up(GAMEPAD_OPTIONS_PIN);
    gpio_pull_up(GAMEPAD_RB_PIN);
    gpio_pull_up(GAMEPAD_HAT_LEFT_PIN);
    gpio_pull_up(GAMEPAD_HAT_DOWN_PIN);
    gpio_pull_up(GAMEPAD_HAT_UP_PIN);
    gpio_pull_up(GAMEPAD_HAT_RIGHT_PIN);

    int16_t coord_Y;
    int16_t coord_X;
    int16_t coord_Yr;
    int16_t coord_Xr;
    int16_t left_tr;
    int16_t right_tr;

    char buf[128];

    uint32_t last_uart_time = 0;

    while (true) {
        tud_task();

        uint32_t now = to_ms_since_boot(get_absolute_time());
        
        if (now - last_uart_time >= 1000)  {
            if (tud_mounted()) {
                uart_puts(UART_PORT, "MOUNTED\n\r");
                gpio_put(LED_PIN, 1);
            } else {
                uart_puts(UART_PORT, "NOT MOUNTED\n\r");
                gpio_put(LED_PIN, 0);
            }
        }

        adc_select_input(ADC_PIN);

        // Reading from Y7
        gpio_put(GAMEPAD_MUX_S0_PIN, 1);
        gpio_put(GAMEPAD_MUX_S1_PIN, 1);
        gpio_put(GAMEPAD_MUX_S2_PIN, 1);
        
        coord_Y = adc_read() - 2048;

        // Reading from Y6
        gpio_put(GAMEPAD_MUX_S0_PIN, 0);
        gpio_put(GAMEPAD_MUX_S1_PIN, 1);
        gpio_put(GAMEPAD_MUX_S2_PIN, 1);

        coord_X = adc_read() - 2048;
        
        // Reading from Y5
        gpio_put(GAMEPAD_MUX_S0_PIN, 1);
        gpio_put(GAMEPAD_MUX_S1_PIN, 0);
        gpio_put(GAMEPAD_MUX_S2_PIN, 1);
        
        coord_Yr = adc_read() - 2048;

        // Reading from Y4
        gpio_put(GAMEPAD_MUX_S0_PIN, 0);
        gpio_put(GAMEPAD_MUX_S1_PIN, 0);
        gpio_put(GAMEPAD_MUX_S2_PIN, 1);

        coord_Xr = adc_read() - 2048;

        // Reading from Y3
        gpio_put(GAMEPAD_MUX_S0_PIN, 1);
        gpio_put(GAMEPAD_MUX_S1_PIN, 1);
        gpio_put(GAMEPAD_MUX_S2_PIN, 0);

        left_tr = adc_read() - 2048;

        // Reading from Y2
        gpio_put(GAMEPAD_MUX_S0_PIN, 0);
        gpio_put(GAMEPAD_MUX_S1_PIN, 1);
        gpio_put(GAMEPAD_MUX_S2_PIN, 0);

        right_tr = adc_read() - 2048;

        if (now - last_uart_time >= 1000)  {
            snprintf(buf, sizeof(buf), "RAW, X = %d, Y = %d, Xr = %d, Yr = %d\n\r", coord_X, coord_Y, coord_Xr, coord_Yr);
            uart_puts(UART_PORT, buf);
        }

        if (abs(coord_X) < 200) coord_X = 0;
        if (abs(coord_Y) < 200) coord_Y = 0;
        if (abs(coord_Xr) < 200) coord_Xr = 0;
        if (abs(coord_Yr) < 200) coord_Yr = 0;
        if (abs(left_tr) < 200) left_tr = 0;
        if (abs(right_tr) < 200) right_tr = 0;

        hid_gamepad_report_t report = {
            .x = (int8_t)(coord_X / 16),
            .y = (int8_t)(coord_Y / 16),
            .z = (int8_t)(coord_Xr / 16),
            .rz = (int8_t)(coord_Yr / 16),
            .rx = (int8_t)(left_tr / 16),
            .ry = (int8_t)(right_tr / 16),
            .hat = 8,
            .buttons = 0
        };

        
        if (!gpio_get(GAMEPAD_A_PIN)) report.buttons |= (1 << 0);
        if (!gpio_get(GAMEPAD_B_PIN)) report.buttons |= (1 << 1);
        if (!gpio_get(GAMEPAD_X_PIN)) report.buttons |= (1 << 2);
        if (!gpio_get(GAMEPAD_Y_PIN)) report.buttons |= (1 << 3);
        if (!gpio_get(GAMEPAD_LB_PIN)) report.buttons |= (1 << 4);
        if (!gpio_get(GAMEPAD_RB_PIN)) report.buttons |= (1 << 5);
        if (!gpio_get(GAMEPAD_SHARE_PIN)) report.buttons |= (1 << 6);
        if (!gpio_get(GAMEPAD_OPTIONS_PIN)) report.buttons |= (1 << 7);
        if (!gpio_get(GAMEPAD_L3_PIN)) report.buttons |= (1 << 8);
        if (!gpio_get(GAMEPAD_R3_PIN)) report.buttons |= (1 << 9);

        if (!gpio_get(GAMEPAD_HAT_UP_PIN) && !gpio_get(GAMEPAD_HAT_RIGHT_PIN)) report.hat = 1;
        else if (!gpio_get(GAMEPAD_HAT_RIGHT_PIN) && !gpio_get(GAMEPAD_HAT_DOWN_PIN)) report.hat = 3;
        else if (!gpio_get(GAMEPAD_HAT_DOWN_PIN) && !gpio_get(GAMEPAD_HAT_LEFT_PIN)) report.hat = 5;
        else if (!gpio_get(GAMEPAD_HAT_LEFT_PIN) && !gpio_get(GAMEPAD_HAT_UP_PIN)) report.hat = 7;
        else if (!gpio_get(GAMEPAD_HAT_UP_PIN)) report.hat = 0;
        else if (!gpio_get(GAMEPAD_HAT_RIGHT_PIN)) report.hat = 2;
        else if (!gpio_get(GAMEPAD_HAT_DOWN_PIN)) report.hat = 4;
        else if (!gpio_get(GAMEPAD_HAT_LEFT_PIN)) report.hat = 6;
        else report.hat = 8;

        if (now - last_uart_time >= 1000)  {
            last_uart_time = now;
            snprintf(buf, sizeof(buf), "CORRECTED, X = %d, Y = %d, Xr = %d, Yr = %d\n\r", report.x, report.y, report.z, report.rz);
            uart_puts(UART_PORT, buf);

            if (tud_hid_ready()) {
                uart_puts(UART_PORT, "tud_hid works!\n\r");
                snprintf(buf, sizeof(buf), "%d\n\r", report.hat);
                uart_puts(UART_PORT, buf);
            }
        }

        if (tud_hid_ready()) {
            tud_hid_report(REPORT_ID_GAMEPAD, &report, sizeof(report));
        }

        sleep_ms(5);
    }
}
