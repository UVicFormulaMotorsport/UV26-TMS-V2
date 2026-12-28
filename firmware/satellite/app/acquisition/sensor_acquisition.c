#include "sensor_acquisition.h"
#include "mux/mux_mapping.h"
#include <stddef.h>

// TODO: Include the required headers for mux_control and adc_driver.

SensorAcquisitionStatus sensor_read_raw(
    uint8_t mux,
    uint8_t channel,
    uint16_t *adc_value
)
{
    // Check that the output pointer is valid.
    if (adc_value == NULL){
        return ACQUISITION_ERROR;
    }

    // Local variables.
    uint8_t sensor_index;

    // Determine whether the supplied MUX and channel correspond
    // to a valid temperature sensor.
    MuxMappingStatus sensor_valid = mux_get_sensor_index(
        mux, channel, &sensor_index
    );

    if (sensor_valid != MUX_MAPPING_OK){
        return ACQUISITION_ERROR;
    }

    // some constraints:
        // - Read the existing .h files to understand how to use each module.
        //- Do not modify the underlying ADC or MUX drivers.
        //- Do not introduce STM32 HAL calls into this file.
        //- Do not perform voltage or temperature conversion.
        //- Ask before making architectural changes.
    // At this point, we know that adc_value is not NULL
    // and the requested sensor is valid.

    // TODO 1: Select the MUX channel.
    // - Use the existing function in mux_control.c.
    // - Pass the requested channel into the function.
    // - Store the returned status in a local variable.
    // - If channel selection fails, return ACQUISITION_ERROR.

    // TODO 2: Allow the analog voltage to settle.
    // - Changing the MUX channel changes its output voltage.
    // - We need to allow the voltage to stabilize before reading it.
    // - The required delay will be determined during hardware testing.

    // TODO 3: Acquire the raw ADC measurement.
    // - Use the existing function in adc_driver.c.
    // - The mux parameter determines which ADC input to read.
    // - Pass adc_value as the output pointer.
    // - Store the returned ADC status in a local variable.

    // TODO 4: Check whether ADC acquisition was successful.
    // - If the ADC driver returns anything other than ADC_READ_OK,
    //   return ACQUISITION_ERROR.
    // - Otherwise, the raw ADC measurement has successfully
    //   been written to the memory pointed to by adc_value.

    // TODO 5: Return success only after all previous steps
    // have been completed successfully.

    return ACQUISITION_OK;
}