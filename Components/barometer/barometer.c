// barometer.c - BMP388 barometer driver implementation

#include "barometer.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;
#define I2C_TIMEOUT_MS 10

// I2C address
#define BAROMETER_I2C_ADDR (0x77 << 1)
// Chip ID
#define CHIP_ID 0x00
// Sensor errors
#define ERR_REG 0x02
// Reading status
#define STATUS 0x03
// Oversampling settings
#define OSR 0x1C
// Output data rate settings
#define ODR 0x1D
// IIR filter coefficients
#define CONFIG 0x1F
// Calibration settings (0x31 to 0x45)
#define CALIBRATION_DATA 0x31
#define CALIBRATION_DATA_LEN 21
// Commands
#define CMD 0x7E
/* Enables temperature/pressure measurement
   1 = enable, 0 = disable
   bit 0 = pressure, bit 1 = temperature, bits 5..4 = measurement mode */
#define PWR_CTRL 0x1B
// Pressure (0x04–0x06) + Temperature (0x07–0x09)
#define SENSOR_DATA 0x04
#define SENSOR_DATA_LEN 6

/*
 * TODO 3: Low-level I2C helpers (static)
 *   - read_regs(start register, buffer, length)
 *   - write_reg(register, value)
 *   - Build these on HAL_I2C_Mem_Read / HAL_I2C_Mem_Write with
 *     I2C_MEMADD_SIZE_8BIT. The BMP388 auto-increments the register
 *     address, so one read_regs call can burst-read many bytes.
 *   - Every other function goes through these two. Nothing else in this
 *     file should call the HAL I2C functions directly.
 *
 *   TEST: read CHIP_ID and printf it. Expect 0x50.
 */

// Reads the data at register_addr into len bytes starting at register_data
static barometer_status_t read_regs(uint8_t register_addr, uint8_t *register_data, uint16_t len)
{
  HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, BAROMETER_I2C_ADDR, register_addr, I2C_MEMADD_SIZE_8BIT, register_data, len, I2C_TIMEOUT_MS);
  if(status == HAL_OK) return BAROMETER_OK;
  else return BAROMETER_ERR_I2C;
}


/*
 * TODO 4: Soft reset
 *   - Write the soft-reset command to CMD, then wait a few ms (HAL_Delay).
 *   - Afterwards read ERR_REG: it should be 0. Optionally check the
 *     cmd_rdy bit in STATUS (4.3.3).
 *
 *   TEST: printf ERR_REG after reset.
 */

/*
 * TODO 5: Calibration data
 *   - Define a private struct holding the calibration coefficients.
 *     Table 22 lists each one: its register(s), size and SIGNEDNESS.
 *     Getting signedness wrong gives values that look plausible but
 *     compensate wrongly. Watch for it.
 *   - Burst-read the whole calibration block once (21 bytes from 0x31).
 *   - Multi-byte values are LITTLE-ENDIAN: low byte at the lower address.
 *   - Appendix 9.1 shows how each raw coefficient is scaled into a float
 *     (dividing by powers of two, some with an offset subtracted). Store
 *     the scaled float versions: that is what the formulas use.
 *
 *   TEST: printf the 21 raw bytes, then the scaled values. Compare the
 *   magnitudes with what the Appendix scaling implies.
 */

/*
 * TODO 6: Configuration
 *   - Pick oversampling, output data rate and IIR filter from the
 *     drone row of the 3.5 table.
 *   - Write OSR (4.3.17), ODR (4.3.18/4.3.19), CONFIG (4.3.20) FIRST.
 *   - Write PWR_CTRL (4.3.16) LAST: enable pressure + temperature and
 *     select normal mode.
 *   - Some OSR/ODR combinations are invalid: the sensor sets a config
 *     error bit in ERR_REG. Measurement time (3.9) must fit in the ODR
 *     period.
 *
 *   TEST: read each register back and printf it. Then check ERR_REG.
 */

/*
 * TODO 7: Init function (public)
 *   - Chain the above: chip ID check -> soft reset -> calibration read ->
 *     configuration. Bail out with an error at the first failure.
 *   - Call it from main.c after MX_I2C1_Init(), in USER CODE BEGIN 2.
 */

/*
 * TODO 8: Read raw data
 *   - Burst-read 6 bytes starting at the pressure data register:
 *     pressure in bytes 0-2, temperature in bytes 3-5 (4.3.4, 4.3.5).
 *   - Each is a 24-bit unsigned value, little-endian (XLSB, LSB, MSB).
 *     Assemble into a 32-bit integer.
 *   - Read all 6 in ONE transaction so both come from the same sample
 *     (see 3.10.1 data register shadowing).
 *   - Optional: check drdy bits in STATUS before reading.
 *
 *   TEST: printf the raw values in a loop. Put your finger on the sensor:
 *   raw temperature should rise.
 */

/*
 * TODO 9: Compensation (static)
 *   - Port Appendix 9.2 (temperature) and 9.3 (pressure).
 *   - TEMPERATURE FIRST: the pressure formula uses the compensated
 *     temperature (the Bosch code stores it in the calibration struct
 *     as an intermediate value).
 *
 *   TEST: temperature ~20-25 degC indoors; pressure ~100000 Pa near sea
 *   level (lower at higher elevation). Compare with a local weather report.
 */

/*
 * TODO 10: Altitude + ground reference
 *   - Barometric formula: altitude depends on (pressure / p0) raised to
 *     about 0.1903, scaled by 44330 m. Look up "international barometric
 *     formula" to understand where it comes from.
 *   - Ground reference function: average ~50-100 pressure readings at
 *     startup and store as p0, so altitude reads ~0 m on the ground.
 *
 *   TEST: lift the board ~1 m and watch the altitude change. Expect some
 *   noise, roughly +/- 0.1-0.5 m depending on your filter settings.
 */

/*
 * TODO 11: Public read function
 *   - Raw read -> compensate temperature -> compensate pressure ->
 *     altitude -> fill the caller's struct. Return status.
 *
 * LATER (not needed to get started):
 *   - Use the INT pin + data-ready interrupt instead of polling.
 *   - Non-blocking reads with HAL_I2C_Mem_Read_IT / _DMA so the flight
 *     loop never waits on I2C.
 *   - FIFO (3.6) for batching samples.
 */
