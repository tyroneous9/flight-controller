// barometer.h - public interface for the BMP388 barometer driver

#ifndef BAROMETER_H
#define BAROMETER_H

// Status codes
typedef enum barometer_status_t
{
  BAROMETER_OK = 0, 
  BAROMETER_ERR_I2C = 1, 
  BAROMETER_ERR_CHIP_ID = 2, 
  BAROMETER_ERR_SENSOR = 3
} barometer_status_t;

// Output format
typedef struct barometer_reading_t
{
  float pressure_pa;
  float temperature_c;
  float altitude_m;
} barometer_reading_t;

/* Initializes the barometer.
 * Returns BAROMETER_OK or the first error */
barometer_status_t barometer_init(void);

/* Fills the input barometer_reading_t object with the latest reading.
 * Returns BAROMETER_OK or the first error */
barometer_status_t barometer_read(barometer_reading_t *barometer_reading);

/* Sets the current altitude level as ground.
 * Returns BAROMETER_OK or the first error */
barometer_status_t barometer_set_ground(void);

#endif //BAROMETER_H