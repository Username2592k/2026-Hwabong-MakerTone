#pragma once

#if defined(USING_CONFIG_RX)
//#define CONF_TAG "RX"
#define MISO_PIN 19
#define MOSI_PIN 23
#define SCK_PIN 18
#define SS_PIN 5
#define RST_PIN 26
#define DIO0_PIN 21
#define PWMA_PIN 17
#define PWMB_PIN 16
#define AIN1_PIN 4
#define BIN1_PIN 0
#define AIN2_PIN 2
#define BIN2_PIN 15
#define EN1_PIN 12
#define EN2_PIN 14
#define SERVO_PWM_PIN 22;

#elif defined(USING_CONFIG_TX)
//#define CONF_TAG "TX"
#define SS_PIN 10
#define RST_PIN 9
#define DIO0_PIN 2

#endif