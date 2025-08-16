#include "feather2d/feather2d.h"
#include <stdio.h>

int main() {
    Feather2D_Window* window = feather2d_create_window("Feather2D Example", 800, 600);
    if (!window) return 1;

    unsigned int start_ticks = feather2d_get_ticks();
    int mouse_x = 0, mouse_y = 0;

    while (!feather2d_should_close(window)) {
        feather2d_clear(window, RGB(30, 30, 30));

        // Draw primitives
        feather2d_draw_line(window, 100, 100, 700, 500, RGB(255, 0, 0));
        feather2d_draw_rect(window, 200, 150, 400, 300, RGB(0, 255, 0));
        feather2d_fill_rect(window, 220, 170, 360, 260, RGB(0, 80, 0));
        feather2d_draw_circle(window, 400, 300, 100, RGB(0, 0, 255));
        feather2d_fill_circle(window, 400, 300, 80, RGB(0, 0, 80));
        feather2d_draw_pixel(window, 400, 300, RGB(255, 255, 0));

        // Draw BMP image (if test.bmp exists)
        feather2d_draw_bmp(window, 600, 50, "test.bmp");

        // Draw text
        feather2d_draw_text(window, 20, 20, "Feather2D Demo", RGB(255, 255, 255));

        // Show mouse position
        feather2d_get_mouse_pos(&mouse_x, &mouse_y);
        char mouse_info[64];
        sprintf(mouse_info, "Mouse: %d,%d", mouse_x, mouse_y);
        feather2d_draw_text(window, 20, 50, mouse_info, RGB(200, 200, 200));

        // Show key state (ESC to quit)
        if (feather2d_key_down(VK_ESCAPE)) break;
        if (feather2d_mouse_down(0)) feather2d_draw_text(window, 20, 80, "Left Mouse Down", RGB(255, 0, 0));

        // Animation: show elapsed time
        unsigned int ticks = feather2d_get_ticks() - start_ticks;
        char time_info[64];
        sprintf(time_info, "Time: %u ms", ticks);
        feather2d_draw_text(window, 20, 110, time_info, RGB(0, 255, 255));

        feather2d_poll_events(window);
        Sleep(16); // ~60 FPS
    }
    feather2d_destroy_window(window);
    return 0;
}
