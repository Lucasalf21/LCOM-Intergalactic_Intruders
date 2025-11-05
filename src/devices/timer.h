/**
 * @file timer.h
 * @brief Functions for handling the programmable interval timer.
 *
 * This file contains the function declarations for setting the timer frequency,
 * getting the timer configuration, and subscribing/unsubscribing to timer interrupts.
 */

#ifndef __TIMER_H
#define __TIMER_H

#include <stdint.h>

/**
 * @brief Sets the frequency of the specified timer.
 *
 * This function sets the frequency of the specified timer to the given value.
 *
 * @param timer The timer to set the frequency for (0, 1, or 2).
 * @param freq The frequency to set for the timer.
 * @return 0 on success, non-zero otherwise.
 */
int (timer_set_frequency)(uint8_t timer, uint32_t freq);

/**
 * @brief Gets the configuration of the specified timer.
 *
 * This function retrieves the current configuration of the specified timer
 * and stores it in the provided status variable.
 *
 * @param timer The timer to get the configuration for (0, 1, or 2).
 * @param st Pointer to a variable to store the timer's status.
 * @return 0 on success, non-zero otherwise.
 */
int (timer_get_conf)(uint8_t timer, uint8_t *st);

/**
 * @brief Subscribes to timer interrupts.
 *
 * This function subscribes to timer interrupts and enables notifications
 * via the bit number specified.
 *
 * @param bit_no Pointer to a variable to store the bit number to be set in the
 * interrupt mask upon an interrupt.
 * @return 0 on success, non-zero otherwise.
 */
int (timer_subscribe_int)(uint8_t *bit_no);

/**
 * @brief Unsubscribes from timer interrupts.
 *
 * This function unsubscribes from timer interrupts.
 *
 * @return 0 on success, non-zero otherwise.
 */
int (timer_unsubscribe_int)();

/**
 * @brief Timer interrupt handler.
 *
 * This function is the interrupt handler for timer interrupts. It should be
 * called whenever a timer interrupt occurs.
 */
void (timer_int_handler)();

#endif // __TIMER_H
