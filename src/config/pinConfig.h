#pragma once

enum {
    TAG_RX,
    TAG_TX
};

#if defined(USING_CONFIG_RX)
#define CONF_TAG TAG_RX
#define MY_MISO_PIN 19
#define MY_MOSI_PIN 23
#define MY_SCK_PIN 18
#define MY_SS_PIN 5
#define MY_RST_PIN 26
#define MY_DIO0_PIN 21
#define MY_PWMA_PIN 17
#define MY_PWMB_PIN 16
#define MY_AIN1_PIN 4
#define MY_BIN1_PIN 0
#define MY_AIN2_PIN 2
#define MY_BIN2_PIN 15
#define MY_EN1_PIN 12
#define MY_EN2_PIN 14
#define MY_SERVO_PWM_PIN 32

#elif defined(USING_CONFIG_TX)
#define CONF_TAG TAG_TX
#define MY_SS_PIN 10
#define MY_RST_PIN 9
#define MY_DIO0_PIN 2

#endif