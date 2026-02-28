#include "motor_driver.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_log.h"
#include <stdbool.h>

#define TAG "MOTOR"

// ---------------- PIN DEFINITIONS ----------------
#define IN1 GPIO_NUM_18
#define IN2 GPIO_NUM_19
#define IN3 GPIO_NUM_21
#define IN4 GPIO_NUM_22

#define ENA GPIO_NUM_5
#define ENB GPIO_NUM_17

// ---------------- PWM SETTINGS ----------------
#define PWM_FREQ 1000
#define PWM_RES LEDC_TIMER_8_BIT
#define PWM_MODE LEDC_HIGH_SPEED_MODE
#define PWM_TIMER LEDC_TIMER_0

#define LEFT_PWM_CHANNEL  LEDC_CHANNEL_0
#define RIGHT_PWM_CHANNEL LEDC_CHANNEL_1

// ---------------- INTERNAL FUNCTIONS ----------------

static void set_left_motor(bool forward)
{
    gpio_set_level(IN1, forward);
    gpio_set_level(IN2, !forward);
}

static void set_right_motor(bool forward)
{
    gpio_set_level(IN3, forward);
    gpio_set_level(IN4, !forward);
}

static void set_speed(uint8_t left, uint8_t right)
{
    ledc_set_duty(PWM_MODE, LEFT_PWM_CHANNEL, left);
    ledc_update_duty(PWM_MODE, LEFT_PWM_CHANNEL);

    ledc_set_duty(PWM_MODE, RIGHT_PWM_CHANNEL, right);
    ledc_update_duty(PWM_MODE, RIGHT_PWM_CHANNEL);
}

// ---------------- INITIALIZATION ----------------

void motor_init(void)
{
    gpio_config_t io_conf = {
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask =
            (1ULL << IN1) |
            (1ULL << IN2) |
            (1ULL << IN3) |
            (1ULL << IN4),
    };
    gpio_config(&io_conf);

    ledc_timer_config_t timer = {
        .speed_mode = PWM_MODE,
        .timer_num = PWM_TIMER,
        .duty_resolution = PWM_RES,
        .freq_hz = PWM_FREQ,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&timer);

    ledc_channel_config_t left_pwm = {
        .gpio_num = ENA,
        .speed_mode = PWM_MODE,
        .channel = LEFT_PWM_CHANNEL,
        .timer_sel = PWM_TIMER,
        .duty = 0
    };

    ledc_channel_config_t right_pwm = {
        .gpio_num = ENB,
        .speed_mode = PWM_MODE,
        .channel = RIGHT_PWM_CHANNEL,
        .timer_sel = PWM_TIMER,
        .duty = 0
    };

    ledc_channel_config(&left_pwm);
    ledc_channel_config(&right_pwm);

    ESP_LOGI(TAG, "Motor driver initialized");
}

// ---------------- MOVEMENT FUNCTIONS ----------------

void move_forward(uint8_t speed)
{
    ESP_LOGI(TAG, "Forward");
    set_left_motor(true);
    set_right_motor(true);
    set_speed(speed, speed);
}

void move_backward(uint8_t speed)
{
    ESP_LOGI(TAG, "Backward");
    set_left_motor(false);
    set_right_motor(false);
    set_speed(speed, speed);
}

void turn_left(uint8_t speed)
{
    ESP_LOGI(TAG, "Turn Left");
    set_left_motor(false);
    set_right_motor(true);
    set_speed(speed, speed);
}

void turn_right(uint8_t speed)
{
    ESP_LOGI(TAG, "Turn Right");
    set_left_motor(true);
    set_right_motor(false);
    set_speed(speed, speed);
}

void spin_left(uint8_t speed)
{
    ESP_LOGI(TAG, "Spin Left");
    set_left_motor(false);
    set_right_motor(true);
    set_speed(speed, speed);
}

void spin_right(uint8_t speed)
{
    ESP_LOGI(TAG, "Spin Right");
    set_left_motor(true);
    set_right_motor(false);
    set_speed(speed, speed);
}

void stop_motors(void)
{
    ESP_LOGI(TAG, "Stop");
    set_speed(0, 0);
}
