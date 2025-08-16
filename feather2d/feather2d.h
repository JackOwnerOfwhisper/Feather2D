#ifndef FEATHER2D_H
#define FEATHER2D_H

#include <windows.h>

typedef struct Feather2D_Window Feather2D_Window;

Feather2D_Window* feather2d_create_window(const char* title, int width, int height);
void feather2d_destroy_window(Feather2D_Window* window);

void feather2d_clear(Feather2D_Window* window, COLORREF color);
void feather2d_draw_pixel(Feather2D_Window* window, int x, int y, COLORREF color);
void feather2d_draw_line(Feather2D_Window* window, int x1, int y1, int x2, int y2, COLORREF color);
void feather2d_draw_rect(Feather2D_Window* window, int x, int y, int w, int h, COLORREF color);

void feather2d_fill_rect(Feather2D_Window* window, int x, int y, int w, int h, COLORREF color);

void feather2d_draw_circle(Feather2D_Window* window, int cx, int cy, int radius, COLORREF color);

void feather2d_fill_circle(Feather2D_Window* window, int cx, int cy, int radius, COLORREF color);

void feather2d_draw_bmp(Feather2D_Window* window, int x, int y, const char* filename);

void feather2d_draw_text(Feather2D_Window* window, int x, int y, const char* text, COLORREF color);

int feather2d_key_down(int vk_code);
int feather2d_mouse_down(int button);
void feather2d_get_mouse_pos(int* x, int* y);

unsigned int feather2d_get_ticks();

void feather2d_poll_events(Feather2D_Window* window);
int feather2d_should_close(Feather2D_Window* window);

// Keyboard input
int feather2d_is_key_down(int vk_code); // Returns 1 if key is down
int feather2d_is_key_pressed(int vk_code); // Returns 1 if key was pressed this frame
int feather2d_is_key_released(int vk_code); // Returns 1 if key was released this frame

// Mouse input
void feather2d_get_mouse_pos(int* x, int* y); // Get mouse position
int feather2d_is_mouse_down(int button); // 0=left, 1=right, 2=middle
int feather2d_is_mouse_pressed(int button); // Returns 1 if mouse button pressed this frame
int feather2d_is_mouse_released(int button); // Returns 1 if mouse button released this frame

void feather2d_draw_pixel_alpha(Feather2D_Window* window, int x, int y, COLORREF color, float alpha);
void feather2d_draw_image_alpha(Feather2D_Window* window, int x, int y, const char* filename, float alpha);

typedef struct Feather2D_Sprite Feather2D_Sprite;
Feather2D_Sprite* feather2d_load_sprite(const char* filename, int frame_width, int frame_height);
void feather2d_draw_sprite(Feather2D_Window* window, Feather2D_Sprite* sprite, int x, int y, int frame, float alpha);
void feather2d_free_sprite(Feather2D_Sprite* sprite);

void feather2d_play_sound(const char* filename);

int feather2d_load_font(const char* filename, int size);
void feather2d_draw_text_ex(Feather2D_Window* window, int x, int y, const char* text, int font_id, COLORREF color);

void feather2d_draw_triangle(Feather2D_Window* window, int x1, int y1, int x2, int y2, int x3, int y3, COLORREF color);
void feather2d_draw_polygon(Feather2D_Window* window, const POINT* points, int count, COLORREF color);

int feather2d_draw_button(Feather2D_Window* window, int x, int y, int w, int h, const char* label);
int feather2d_draw_slider(Feather2D_Window* window, int x, int y, int w, int min, int max, int* value);

#endif