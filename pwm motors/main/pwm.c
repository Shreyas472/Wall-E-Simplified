#include "pwm.h"

#define PWM_FREQUENCY_HZ  1000
#define PWM_RESOLUTION_HZ 1000000
#define PWM_PERIOD_TICKS  (PWM_RESOLUTION_HZ / PWM_FREQUENCY_HZ)

static mcpwm_timer_handle_t motor_timer[2];
static mcpwm_cmpr_handle_t motor_cmpa[2];
static mcpwm_cmpr_handle_t motor_cmpb[2];
static mcpwm_gen_handle_t motor_gena[2];
static mcpwm_gen_handle_t motor_genb[2];

static const int motor_pins_a[2] = {MOTOR_PIN_0A, MOTOR_PIN_1A};
static const int motor_pins_b[2] = {MOTOR_PIN_0B, MOTOR_PIN_1B};

// Set up the MCPWM timer, operator, comparators and generators for one motor.
static void motor_init(int index, int pin_a, int pin_b)
{
    mcpwm_timer_config_t timer_config = {
        .group_id = 0,
        .clk_src = MCPWM_TIMER_CLK_SRC_DEFAULT,
        .resolution_hz = PWM_RESOLUTION_HZ,
        .period_ticks = PWM_PERIOD_TICKS,
        .count_mode = MCPWM_TIMER_COUNT_MODE_UP,
    };
    ESP_ERROR_CHECK(mcpwm_new_timer(&timer_config, &motor_timer[index]));

    mcpwm_operator_config_t operator_config = {
        .group_id = 0,
    };
    mcpwm_oper_handle_t motor_operator;
    ESP_ERROR_CHECK(mcpwm_new_operator(&operator_config, &motor_operator));
    ESP_ERROR_CHECK(mcpwm_operator_connect_timer(motor_operator, motor_timer[index]));

    mcpwm_comparator_config_t comparator_config = {
        .flags.update_cmp_on_tez = true,
    };
    ESP_ERROR_CHECK(mcpwm_new_comparator(motor_operator, &comparator_config, &motor_cmpa[index]));
    ESP_ERROR_CHECK(mcpwm_new_comparator(motor_operator, &comparator_config, &motor_cmpb[index]));
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(motor_cmpa[index], 0));
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(motor_cmpb[index], 0));

    mcpwm_generator_config_t generator_config = {
        .gen_gpio_num = pin_a,
    };
    ESP_ERROR_CHECK(mcpwm_new_generator(motor_operator, &generator_config, &motor_gena[index]));
    generator_config.gen_gpio_num = pin_b;
    ESP_ERROR_CHECK(mcpwm_new_generator(motor_operator, &generator_config, &motor_genb[index]));

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(motor_gena[index],
        MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(motor_gena[index],
        MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, motor_cmpa[index], MCPWM_GEN_ACTION_LOW)));

    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(motor_genb[index],
        MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH)));
    ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(motor_genb[index],
        MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, motor_cmpb[index], MCPWM_GEN_ACTION_LOW)));
}

// Clamp the duty cycle and update both comparators for one motor.
static void pwm_set_duty(int index, float duty_cycle)
{
    if (duty_cycle < 0) {
        duty_cycle = 0;
    }
    if (duty_cycle > 100) {
        duty_cycle = 100;
    }

    uint32_t compare_value = (uint32_t)((duty_cycle / 100.0f) * PWM_PERIOD_TICKS);
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(motor_cmpa[index], compare_value));
    ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(motor_cmpb[index], compare_value));
}

// Initialize MCPWM objects for both motors.
void initialize_pwm_gpio_pins(void)
{
    for (int i = 0; i < 2; i++) {
        motor_init(i, motor_pins_a[i], motor_pins_b[i]);
    }
}

// Enable and start the MCPWM timers.
void pwm_gpio_configuration(void)
{
    for (int i = 0; i < 2; i++) {
        ESP_ERROR_CHECK(mcpwm_timer_enable(motor_timer[i]));
        ESP_ERROR_CHECK(mcpwm_timer_start_stop(motor_timer[i], MCPWM_TIMER_START_NO_STOP));
    }
}

// Drive both motors forward at the given duty cycle.
void pwm_motor_forward(float duty_cycle)
{
    for (int i = 0; i < 2; i++) {
        ESP_ERROR_CHECK(mcpwm_generator_set_force_level(motor_genb[i], 0, true));
        ESP_ERROR_CHECK(mcpwm_generator_set_force_level(motor_gena[i], -1, true));
    }
    pwm_set_duty(0, duty_cycle);
    pwm_set_duty(1, duty_cycle);
}

// Drive both motors backward at the given duty cycle.
void pwm_motor_backward(float duty_cycle)
{
    for (int i = 0; i < 2; i++) {
        ESP_ERROR_CHECK(mcpwm_generator_set_force_level(motor_gena[i], 0, true));
        ESP_ERROR_CHECK(mcpwm_generator_set_force_level(motor_genb[i], -1, true));
    }
    pwm_set_duty(0, duty_cycle);
    pwm_set_duty(1, duty_cycle);
}
