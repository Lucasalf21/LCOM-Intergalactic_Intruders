/**
 * @file mouse.h
 * @brief Functions for handling mouse interrupts and commands.
 *
 * This file contains the function declarations for subscribing to mouse
 * interrupts, handling mouse interrupts, and reading/writing commands
 * to the mouse controller.
 */

#ifndef __MOUSE_H
#define __MOUSE_H

#include <stdint.h>

/**
 * @brief Subscribes to mouse interrupts.
 *
 * This function subscribes to mouse interrupts and enables notifications
 * via the bit number specified.
 *
 * @param bit_no Pointer to a variable to store the bit number to be set in the
 * interrupt mask upon an interrupt.
 * @return 0 on success, non-zero otherwise.
 */
int (mouse_subscribe_int)(uint8_t *bit_no);

/**
 * @brief Unsubscribes from mouse interrupts.
 *
 * This function unsubscribes from mouse interrupts.
 *
 * @return 0 on success, non-zero otherwise.
 */
int (mouse_unsubscribe_int)();

/**
 * @brief Mouse interrupt handler.
 *
 * This function is the interrupt handler for mouse interrupts. It should be
 * called whenever a mouse interrupt occurs.
 */
void (mouse_ih)();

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
int (m_read_command_output)(uint8_t port, uint8_t *output);

/**
 * @brief Writes a command byte to the specified port.
 *
 * This function writes a command byte to the specified port.
 *
 * @param port The port to write the command byte to.
 * @param commandbyte The command byte to write.
 * @return 0 on success, non-zero otherwise.
 */
int (m_write_command_output)(uint8_t port, uint8_t commandbyte);

/**
 * @brief Sends a command to the mouse.
 *
 * This function sends a specified command to the mouse.
 *
 * @param command The command byte to send to the mouse.
 * @return 0 on success, non-zero otherwise.
 */
int (send_mouse_command)(uint8_t command);

/**
 * @brief Converts mouse bytes to a packet structure.
 *
 * This function processes the raw bytes from the mouse and converts them
 * into a structured packet.
 */
void (mouse_bytes_to_packet)();

/**
 * @brief Synchronizes the mouse with the host.
 *
 * This function synchronizes the mouse with the host, ensuring the mouse
 * and host are properly aligned for communication.
 */
void (sync_mouse)();

#endif // __MOUSE_H
