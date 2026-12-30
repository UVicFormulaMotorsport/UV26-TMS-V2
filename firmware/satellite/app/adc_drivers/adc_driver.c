#include "adc_driver.h"
#include "adc.h"
#include <stddef.h>

#define ADC_INPUT_LINE_COUNT 3
static const uint32_t adc_sensor_lookup[ADC_INPUT_LINE_COUNT] = {ADC_CHANNEL_2, ADC_CHANNEL_1, ADC_CHANNEL_3};
// yes, for some reason these are not numbered accordingly in the ioc file
ADCReadStatus read_adc(
    uint8_t adc_input_line,
    uint16_t *adc_value
){
    //check if input parameters are valud
    if (adc_input_line >= ADC_INPUT_LINE_COUNT  || adc_value == NULL){
        return ADC_READ_ERROR;
        // invalid adc input line supplied or adc_value points to null
    }

    // input line 0 = MUX01 on PA2
    // input line 1 = MUX02 on PA1
    // input line 2 = MUX03 on PA3

    // configure adc
    ADC_ChannelConfTypeDef sConfig = {0};

    sConfig.Channel = adc_sensor_lookup[adc_input_line];// this needs to dynamically change

    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_4CYCLES;

      uint32_t current_adc_measurement = 0; // initialize measurement to 0

    // error handling and checks
   
    if (HAL_ADC_ConfigChannel(&hadc, &sConfig) != HAL_OK)
    {
        // config failed
        return ADC_CONFIG_ERROR;
    }

    if (HAL_ADC_Start(&hadc) != HAL_OK){
        // start failed
        return ADC_FAILED_TO_START;
    }
    // try to poll for conversion
    HAL_StatusTypeDef conversion_status = HAL_ADC_PollForConversion(&hadc, 10);
    // result is OK unless any part during conversion fails
    ADCReadStatus acquisition_result = ADC_READ_OK;
    
    if (conversion_status == HAL_TIMEOUT){
        // poll for conversion times out after 10 ms
        acquisition_result = ADC_TIMEOUT;
    }
    else if (conversion_status != HAL_OK){
        // error during polling
        acquisition_result = ADC_POLL_ERROR;
    } else {
        // will only get here if HAL_OK
        // try to pull measurement
        current_adc_measurement = HAL_ADC_GetValue(&hadc);
    }

   // initialize stopping conversion
    HAL_StatusTypeDef stopcode = HAL_ADC_Stop(&hadc);
    if (stopcode != HAL_OK){
        // stopping has an error, yes this can happen
        return ADC_STOP_ERROR;
    } else if (acquisition_result == ADC_READ_OK){
        // if nothing changes the acquisition result above, write measurement into pointer.
        *adc_value = current_adc_measurement;
    }
    return acquisition_result;
}
