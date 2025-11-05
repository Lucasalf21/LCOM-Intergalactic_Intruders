/**
 * @file update.h
 * @brief Functions and states for the game update logic.
 *
 * This file contains the function declarations and state definitions for
 * handling game updates, drawing elements on the screen, and managing
 * the game state.
 */

#ifndef UPDATE_H
#define UPDATE_H

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include "devices/video_gr.h"
#include "sprite.h"
#include "macros.h"

/**
 * @brief Enum representing the different menu states.
 */
typedef enum {
    START,    /**< Start menu state. */
    RULES,    /**< Rules menu state. */
    INGAME,   /**< In-game state. */
    GAMEOVER  /**< Game over state. */
} MenuState;

/**
 * @brief Enum representing the different system states.
 */
typedef enum {
    RUNNING, /**< System is running. */
    EXIT     /**< System is exiting. */
} SystemState;

/**
 * @brief Moves the spaceship based on the scancode input.
 *
 * @param scancode The keyboard scancode indicating the direction to move.
 * @param x Pointer to the x-coordinate of the spaceship.
 * @param y Pointer to the y-coordinate of the spaceship.
 * @return 0 on success, non-zero otherwise.
 */
int move_spaceship(uint8_t scancode, int16_t *x, int16_t *y);

/**
 * @brief Draws the rules on the screen.
 */
void draw_rules();

/**
 * @brief Creates an asteroid at a random position.
 *
 * @return 0 on success, non-zero otherwise.
 */
int create_asteroid();

/**
 * @brief Moves the asteroid and checks for collisions with the spaceship.
 *
 * @param x Pointer to the x-coordinate of the asteroid.
 * @param y Pointer to the y-coordinate of the asteroid.
 * @param x_ship Pointer to the x-coordinate of the spaceship.
 * @param y_ship Pointer to the y-coordinate of the spaceship.
 * @return 0 on success, non-zero otherwise.
 */
int move_asteroid(int *x, int *y, int16_t *x_ship, int16_t *y_ship);

/**
 * @brief Checks if an asteroid has collided with the spaceship.
 *
 * @param x_asteroid The x-coordinate of the asteroid.
 * @param y_asteroid The y-coordinate of the asteroid.
 * @param x_ship The x-coordinate of the spaceship.
 * @param y_ship The y-coordinate of the spaceship.
 * @return true if there is a collision, false otherwise.
 */
bool check_collision_asteroid(int x_asteroid, int y_asteroid, int16_t x_ship, int16_t y_ship);

/**
 * @brief Creates an alien at a random position.
 *
 * @return 0 on success, non-zero otherwise.
 */
int create_alien();

/**
 * @brief Moves the alien and checks for collisions with the spaceship.
 *
 * @param x Pointer to the x-coordinate of the alien.
 * @param y Pointer to the y-coordinate of the alien.
 * @param x_ship Pointer to the x-coordinate of the spaceship.
 * @param y_ship Pointer to the y-coordinate of the spaceship.
 * @return 0 on success, non-zero otherwise.
 */
int move_alien(int *x, int *y, int16_t *x_ship, int16_t *y_ship);

/**
 * @brief Checks if an alien has collided with the spaceship.
 *
 * @param x_alien The x-coordinate of the alien.
 * @param y_alien The y-coordinate of the alien.
 * @param x_ship The x-coordinate of the spaceship.
 * @param y_ship The y-coordinate of the spaceship.
 * @return true if there is a collision, false otherwise.
 */
bool check_collision_alien(int x_alien, int y_alien, int16_t x_ship, int16_t y_ship);

/**
 * @brief Eliminates the alien by removing it from the game.
 */
void eliminate_alien();

/**
 * @brief Checks if a projectile has collided with an alien.
 *
 * @param x_projectile The x-coordinate of the projectile.
 * @param y_projectile The y-coordinate of the projectile.
 * @param x_alien The x-coordinate of the alien.
 * @param y_alien The y-coordinate of the alien.
 * @return true if there is a collision, false otherwise.
 */
bool check_collision_projectile(int x_projectile, int y_projectile, int x_alien, int y_alien);

/**
 * @brief Updates the game state based on keyboard input.
 *
 * @param scancode The keyboard scancode indicating the input.
 */
void update_state_kbd(uint8_t scancode);

/**
 * @brief Draws the game menu on the screen.
 */
void draw_menu();

/**
 * @brief Draws a single digit at the specified position.
 *
 * @param digit The digit to draw.
 * @param x The x-coordinate to draw the digit at.
 * @param y The y-coordinate to draw the digit at.
 */
void draw_digit(int digit, int x, int y);

/**
 * @brief Draws the current score on the screen.
 *
 * @param score The score to draw.
 */
void draw_score(int score);

/**
 * @brief Initializes double buffering for the specified video mode.
 *
 * @param mode The video mode to initialize double buffering for.
 * @return 0 on success, non-zero otherwise.
 */
int double_buffering(uint16_t mode);

/**
 * @brief Copies the content from the double buffer to the main framebuffer.
 */
void copy_to_main_framebuf();

/**
 * @brief Draws the background on the screen.
 */
void draw_background();

/**
 * @brief Refreshes the screen by updating the display.
 */
void refresh_screen();

/**
 * @brief Draws an alien at the specified position.
 *
 * @param x_ali The x-coordinate to draw the alien at.
 * @param y_ali The y-coordinate to draw the alien at.
 */
void draw_alien(int x_ali, int y_ali);

/**
 * @brief Draws an asteroid at the specified position.
 *
 * @param x_ast The x-coordinate to draw the asteroid at.
 * @param y_ast The y-coordinate to draw the asteroid at.
 */
void draw_asteroid(int x_ast, int y_ast);

/**
 * @brief Draws a projectile at the specified position.
 *
 * @param x The x-coordinate to draw the projectile at.
 * @param y The y-coordinate to draw the projectile at.
 */
void draw_projectile(int x, int y);

/**
 * @brief Draws the game over screen.
 */
void draw_gameover_screen();

/**
 * @brief Draws the final score at the specified position.
 *
 * @param score The final score to draw.
 * @param x The x-coordinate to draw the score at.
 * @param y The y-coordinate to draw the score at.
 */
void draw_final_score(int score, int x, int y);

/**
 * @brief Draws the mouse cursor at the specified position.
 *
 * @param x The x-coordinate to draw the mouse cursor at.
 * @param y The y-coordinate to draw the mouse cursor at.
 */
void draw_mouse(int x, int y);

/**
 * @brief Handles mouse clicks at the specified position.
 *
 * @param x The x-coordinate where the mouse was clicked.
 * @param y The y-coordinate where the mouse was clicked.
 */
void handle_mouse_click(int x, int y);

#endif /* UPDATE_H */
