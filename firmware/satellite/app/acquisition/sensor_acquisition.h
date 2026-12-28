#ifndef SENSOR_ACQUISITION_H
#define SENSOR_ACQUISITION_H

#include <stdint.h>

typedef enum {
    ACQUISITION_OK,
    ACQUISITION_ERROR
} SensorAcquisitionStatus;

// Acquires a single raw ADC measurement from a temperature sensor.
//
// Parameters:
// mux       - MUX index (0-2).
// channel   - MUX channel (0-7).
// adc_value - Pointer to the variable where the raw ADC
//             measurement will be stored.
//
// Returns:
// ACQUISITION_OK    - Measurement successfully acquired.
// ACQUISITION_ERROR - Invalid input or acquisition failure.
//
// The measurement is a 12-bit ADC count (0-4095),
// not a voltage or temperature.
//
// The output variable must remain unchanged on failure.

// - Return value: tells the caller whether the operation succeeded.
// - Output pointer: provides the actual measurement to the caller.    

SensorAcquisitionStatus sensor_read_raw(
    uint8_t mux,
    uint8_t channel,
    uint16_t *adc_value
);

#endif