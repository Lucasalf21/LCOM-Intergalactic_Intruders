#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

/**
 * @file i8042.h
 * @brief Definitions for the i8042 Keyboard Controller.
 *
 * This file contains the necessary macros and constants for interacting with
 * the i8042 Keyboard Controller and the mouse.
 */
/** @def KB_STAT_REG
 *  @brief Status Register for the Keyboard Controller.
 */
#define KB_STAT_REG 0x64

/** @def IB_FULL
 *  @brief Input Buffer Full.
 */
#define IB_FULL BIT(1)

/** @def OB_FULL
 *  @brief Output Buffer Full.
 */
#define OB_FULL BIT(0)

/** @def TIMEO_ERR
 *  @brief Timeout Error.
 */
#define TIMEO_ERR BIT(6)

/** @def PARITY_ERR
 *  @brief Parity Error.
 */
#define PARITY_ERR BIT(7)

/** @def DELAY_US
 *  @brief Delay in microseconds.
 */
#define DELAY_US 20000

/** @def OUT_BUF
 *  @brief Output Buffer.
 */
#define OUT_BUF 0x60

/** @def IN_BUF
 *  @brief Input Buffer.
 */
#define IN_BUF 0x60

/** @def ESC_BREAK
 *  @brief ESC key break code.
 */
#define ESC_BREAK 0x81

/** @def TWO_BYTES
 *  @brief Two-byte scancode identifier.
 */
#define TWO_BYTES 0xE0

/** @def KBC_IN_CMD
 *  @brief KBC Input Command.
 */
#define KBC_IN_CMD 0x64

/** @def KBC_OUT_CMD
 *  @brief KBC Output Command.
 */
#define KBC_OUT_CMD 0x60

/** @def KBC_READ_CMD
 *  @brief KBC Read Command.
 */
#define KBC_READ_CMD 0x20

/** @def KBC_WRITE_CMD
 *  @brief KBC Write Command.
 */
#define KBC_WRITE_CMD 0x60

/** @def MOUSE_WRITE_BYTE
 *  @brief Mouse Write Byte Command.
 */
#define MOUSE_WRITE_BYTE 0xD4

/** @def ACK
 *  @brief Acknowledge byte.
 */
#define ACK 0xFA

/** @def DATA_REPORT_OFF
 *  @brief Disable data reporting.
 */
#define DATA_REPORT_OFF 0xF5

/** @def DATA_REPORT_ON
 *  @brief Enable data reporting.
 */
#define DATA_REPORT_ON 0xF4

/** @def Y_OVFL
 *  @brief Y Overflow.
 */
#define Y_OVFL BIT(7)

/** @def X_OVFL
 *  @brief X Overflow.
 */
#define X_OVFL BIT(6)

/** @def MSB_Y_DELTA
 *  @brief Most significant bit of Y delta.
 */
#define MSB_Y_DELTA BIT(5)

/** @def MSB_X_DELTA
 *  @brief Most significant bit of X delta.
 */
#define MSB_X_DELTA BIT(4)

/** @def MB
 *  @brief Middle mouse button pressed.
 */
#define MB BIT(2)

/** @def RB
 *  @brief Right mouse button pressed.
 */
#define RB BIT(1)

/** @def LB
 *  @brief Left mouse button pressed.
 */
#define LB BIT(0)

#endif // _LCOM_I8042_H_
