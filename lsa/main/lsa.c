#include "lsa.h"

const int LSA_PINS[LSA_NUM_SENSORS] = {LSA_PIN_0, LSA_PIN_1, LSA_PIN_2, LSA_PIN_3, LSA_PIN_4};

static adc_oneshot_unit_handle_t adc1_handle;
static adc_channel_t lsa_channels[LSA_NUM_SENSORS];
static int lsa_readings[LSA_NUM_SENSORS];

// Configure ADC1 and map each LSA pin to an ADC channel.
void lsa_configuration(void) {
    adc_oneshot_unit_init_cfg_t unit_config = {
        .unit_id = ADC_UNIT_1,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_config, &adc1_handle));

    adc_oneshot_chan_cfg_t channel_config = {
        .bitwidth = ADC_BITWIDTH_12,
        .atten = ADC_ATTEN_DB_12,
    };

    for (int i = 0; i < LSA_NUM_SENSORS; i++) {
        adc_unit_t unit;
        ESP_ERROR_CHECK(adc_oneshot_io_to_channel(LSA_PINS[i], &unit, &lsa_channels[i]));
        ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, lsa_channels[i], &channel_config));
    }
}

// Read and return the raw ADC value for sensor i.
int lsa_read(int i) {
    ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, lsa_channels[i], &lsa_readings[i]));
    return lsa_readings[i];
}
