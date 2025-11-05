/**
 * @file sprite.h
 * @brief Sprite handling for graphics display.
 *
 * This file contains the definitions and functions for creating, destroying,
 * and manipulating sprites in a graphical environment.
 */

#ifndef _SPRITE_H_
#define _SPRITE_H_

#include "devices/video_gr.h"
#include "xpms.h"
#include <stdint.h> 

/**
 * @brief A structure representing a sprite.
 */
typedef struct {
    uint16_t height;    /**< Height of the sprite. */
    uint16_t width;     /**< Width of the sprite. */
    uint32_t *map;      /**< Pointer to the sprite's pixel map. */
} Sprite; 

/**
 * @brief Creates a sprite from an XPM map.
 *
 * @param sprite The XPM map to create the sprite from.
 * @return A pointer to the created sprite.
 */
Sprite *create_sprite_xpm(xpm_map_t sprite);

/**
 * @brief Destroys a sprite and frees its resources.
 *
 * @param sprite The sprite to be destroyed.
 */
void destroy_sprite(Sprite *sprite);

/**
 * @brief Sets up the initial configuration for sprites.
 *
 * This function should be called before using any other sprite-related functions.
 */
void setup_sprites();

/**
 * @brief Draws a sprite at the specified coordinates on the framebuffer.
 *
 * @param sprite The sprite to be drawn.
 * @param x The x-coordinate where the sprite should be drawn.
 * @param y The y-coordinate where the sprite should be drawn.
 * @param framebuffer The framebuffer to draw the sprite on.
 * @return 0 on success, non-zero on failure.
 */
int draw_sprite_xpm(Sprite *sprite, int x, int y, uint8_t *framebuffer);

/**
 * @brief Cleans up and unsets the sprite configuration.
 *
 * This function should be called to release any resources allocated for sprites.
 */
void unset_sprites();

#endif // _SPRITE_H_
