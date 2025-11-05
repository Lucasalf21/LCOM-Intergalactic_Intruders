/**
 * @file keyboard.h
 * @brief Functions for handling keyboard interrupts and commands.
 *
 * This file contains the function declarations for subscribing to keyboard
 * interrupts, handling keyboard interrupts, and reading/writing commands
 * to the i8042 keyboard controller.
 */

#ifndef __KEYBOARD_H
#define __KEYBOARD_H

#include <stdint.h>
#include "i8042.h"

/**
 * @brief Subscribes to keyboard interrupts.
 *
 * This function subscribes to keyboard interrupts and enables notifications
 * via the bit number specified.
 *
 * @param bit_no Pointer to a variable to store the bit number to be set in the
 * interrupt mask upon an interrupt.
 * @return 0 on success, non-zero otherwise.
 */
int (kbc_subscribe_int)(uint8_t *bit_no);

/**
 * @brief Unsubscribes from keyboard interrupts.
 *
 * This function unsubscribes from keyboard interrupts.
 *
 * @return 0 on success, non-zero otherwise.
 */
int (kbc_unsubscribe_int)();

/**
 * @brief Keyboard interrupt handler.
 *
 * This function is the interrupt handler for keyboard interrupts. It should be
 * called whenever a keyboard interrupt occurs.
 */
void (kbc_ih)();

/**
 * @brief Reads a command output from the specified port.
 *
 * This function reads a command output from the specified port and stores it
 * in the output variable.
 *
 * @param port The port to read the command output from.
 * @param output Pointer to a variable to store the read output.
 * @return 0 on success, non-zero otherwise.
 */
int (read_command_output)(uint8_t port, uint8_t *output);

/**
 * @brief Writes a command byte to the specified port.
 *
 * This function writes a command byte to the specified port.
 *
 * @param port The port to write the command byte to.
 * @param commandbyte The command byte to write.
 * @return 0 on success, non-zero otherwise.
 */
int (write_command_output)(uint8_t port, uint8_t commandbyte);

/**
 * @brief Enables keyboard interrupts.
 *
 * This function enables keyboard interrupts by setting the appropriate bits
 * in the command byte.
 *
 * @return 0 on success, non-zero otherwise.
 */
int (enable_keyboard_interrupts)();

#endif // __KEYBOARD_H
