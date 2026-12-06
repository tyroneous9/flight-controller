/*
 * barometer.h - public interface for the BMP388 barometer driver
 *
 * Start here: decide WHAT the rest of the program needs from the barometer
 * before deciding HOW the driver does it. Anything main.c doesn't need
 * (register addresses, calibration math, raw ADC values) stays private
 * in barometer.c.
 *
 * Reference: docs/bmp388-datasheet.pdf
 */

/*
 * TODO 1: Include guard
 *   - Wrap the whole header so it is safe to include more than once.
 *   - Look at Core/Inc/main.h for the style CubeMX uses.
 */

#ifndef BAROMETER_H
#define BAROMETER_H
/*
 * TODO 2: Includes
 *   - You will need fixed-width integer types for anything you expose.
 *   - Decide whether this header needs the HAL I2C handle type.
 *     Hint: if your init function takes the I2C handle as a parameter
 *     (more reusable), the header needs the HAL types. If barometer.c
 *     just uses hi2c1 directly via extern (simpler), it doesn't.
 *   - Compare how Components/radio/radio.h handles its peripheral.
 */

/*
 * TODO 3: Device address
 *   - Your scan found the BMP388 at 0x77 (SDO pulled high on the breakout).
 *   - Decide whether the address belongs here (public, so a user could
 *     change it) or in barometer.c (private).
 *   - Remember HAL wants the 7-bit address shifted left by one.
 */

/*
 * TODO 4: Status / error reporting
 *   - How will callers know init failed (wrong chip ID, I2C timeout,
 *     sensor error flag)?
 *   - Options: return HAL_StatusTypeDef, return a bool, or define your own
 *     small enum of driver errors (e.g. OK, I2C error, wrong chip ID,
 *     sensor error). Your own enum gives the most useful debug info.
 */

/*
 * TODO 5: Data struct
 *   - What does one reading contain? At minimum: temperature (degC) and
 *     pressure (Pa). Probably also altitude (m).
 *   - float is fine here: the F446 has a hardware FPU and the datasheet's
 *     reference compensation (Appendix 9) is floating point.
 */

/*
 * TODO 6: Function prototypes - keep the public API small
 *   - init:      check chip ID, soft reset, read calibration, configure.
 *                Returns success/failure.
 *   - read:      fill your data struct with one compensated reading.
 *   - set ground reference: average a few seconds of pressure at startup
 *                and store it as p0, so altitude is relative to takeoff.
 *   - (optional) data ready: lets the caller check before reading.
 *
 *   Hint: write each prototype with a one-line comment saying what it does
 *   and what it returns. If a function is hard to describe in one line,
 *   it is probably doing too much.
 */


#endif //BAROMETER_H