/**
 * @file video_gr.h
 * @brief Functions for handling graphics operations in the system.
 *
 * This file contains the function declarations for setting the graphic mode,
 * mapping the framebuffer, drawing pixels, and drawing XPM pixmaps.
 */

#ifndef __GRAPHICS_H
#define __GRAPHICS_H

#include <lcom/lcf.h>

/**
 * @brief Sets the graphic mode.
 *
 * This function sets the graphic mode to the specified mode.
 *
 * @param mode The graphic mode to set.
 * @return 0 on success, non-zero otherwise.
 */
int (set_graphic_mode)(uint16_t mode);

/**
 * @brief Maps the framebuffer for the specified mode.
 *
 * This function maps the framebuffer for the specified mode and provides
 * a pointer to the framebuffer.
 *
 * @param mode The graphic mode for which to map the framebuffer.
 * @param framebuffer Pointer to a variable to store the address of the mapped framebuffer.
 * @return 0 on success, non-zero otherwise.
 */
int (frame_mapping)(uint16_t mode, uint8_t** framebuffer);

/**
 * @brief Draws a pixel at the specified coordinates.
 *
 * This function draws a pixel at the specified (x, y) coordinates with the given color
 * in the provided framebuffer.
 *
 * @param x The x-coordinate of the pixel.
 * @param y The y-coordinate of the pixel.
 * @param color The color of the pixel.
 * @param framebuffer Pointer to the framebuffer where the pixel will be drawn.
 * @return 0 on success, non-zero otherwise.
 */
int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color, uint8_t *framebuffer);

/**
 * @brief Draws an XPM pixmap at the specified coordinates.
 *
 * This function draws an XPM pixmap at the specified (x, y) coordinates in the
 * provided framebuffer.
 *
 * @param xpm The XPM pixmap to draw.
 * @param x The x-coordinate where the pixmap will be drawn.
 * @param y The y-coordinate where the pixmap will be drawn.
 * @param draw_framebuf Pointer to the framebuffer where the pixmap will be drawn.
 * @return 0 on success, non-zero otherwise.
 */
int (draw_xpm_pixmap)(xpm_map_t xpm, uint16_t x, uint16_t y, uint8_t* draw_framebuf);

#endif // __GRAPHICS_H
