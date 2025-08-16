#include "feather2d.h"
#include <windows.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <stdlib.h>
#include <mmsystem.h> // For PlaySound
#pragma comment(lib, "winmm.lib")
struct Feather2D_Window {
    HWND hwnd;
    HDC hdc;
    int should_close;
};
// Input state (file scope for extern references)
BYTE prev_key_state[256] = {0};
BYTE curr_key_state[256] = {0};
int prev_mouse_buttons[3] = {0};
int curr_mouse_buttons[3] = {0};
POINT mouse_pos = {0, 0};

static COLORREF blend_color(COLORREF src, COLORREF dst, float alpha) {
    int sr = GetRValue(src), sg = GetGValue(src), sb = GetBValue(src);
    int dr = GetRValue(dst), dg = GetGValue(dst), db = GetBValue(dst);
    int r = (int)(sr * alpha + dr * (1.0f - alpha));
    int g = (int)(sg * alpha + dg * (1.0f - alpha));
    int b = (int)(sb * alpha + db * (1.0f - alpha));
    return RGB(r, g, b);
}
void feather2d_draw_pixel_alpha(Feather2D_Window* window, int x, int y, COLORREF color, float alpha) {
    COLORREF dst = GetPixel(window->hdc, x, y);
    COLORREF blended = blend_color(color, dst, alpha);
    SetPixel(window->hdc, x, y, blended);
}

void feather2d_draw_image_alpha(Feather2D_Window* window, int x, int y, const char* filename, float alpha) {
    int w, h, channels;
    unsigned char* data = stbi_load(filename, &w, &h, &channels, 4);
    if (!data) return;
    for (int iy = 0; iy < h; ++iy) {
        for (int ix = 0; ix < w; ++ix) {
            int idx = (iy * w + ix) * 4;
            unsigned char r = data[idx];
            unsigned char g = data[idx + 1];
            unsigned char b = data[idx + 2];
            unsigned char a = data[idx + 3];
            float a_norm = (a / 255.0f) * alpha;
            COLORREF src = RGB(r, g, b);
            feather2d_draw_pixel_alpha(window, x + ix, y + iy, src, a_norm);
        }
    }
    stbi_image_free(data);
}

struct Feather2D_Window {
    HWND hwnd;
    HDC hdc;
    int should_close;
};

static LRESULT CALLBACK Feather2D_WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    Feather2D_Window* window = (Feather2D_Window*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    switch (msg) {
        case WM_CLOSE:
            if (window) window->should_close = 1;
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}

Feather2D_Window* feather2d_create_window(const char* title, int width, int height) {
    WNDCLASS wc = {0};
    wc.lpfnWndProc = Feather2D_WndProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = "Feather2DWindowClass";
    RegisterClass(&wc);

    HWND hwnd = CreateWindow(wc.lpszClassName, title, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, width, height, NULL, NULL, wc.hInstance, NULL);
    if (!hwnd) return NULL;

    Feather2D_Window* window = (Feather2D_Window*)malloc(sizeof(Feather2D_Window));
    window->hwnd = hwnd;
    window->hdc = GetDC(hwnd);
    window->should_close = 0;
    SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)window);
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    return window;
}

void feather2d_destroy_window(Feather2D_Window* window) {
    if (!window) return;
    ReleaseDC(window->hwnd, window->hdc);
    DestroyWindow(window->hwnd);
    free(window);
}

void feather2d_clear(Feather2D_Window* window, COLORREF color) {
    RECT rect;
    GetClientRect(window->hwnd, &rect);
    HBRUSH brush = CreateSolidBrush(color);
    FillRect(window->hdc, &rect, brush);
    DeleteObject(brush);
}

void feather2d_draw_pixel(Feather2D_Window* window, int x, int y, COLORREF color) {
    SetPixel(window->hdc, x, y, color);
}

void feather2d_draw_line(Feather2D_Window* window, int x1, int y1, int x2, int y2, COLORREF color) {
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HPEN oldPen = SelectObject(window->hdc, pen);
    MoveToEx(window->hdc, x1, y1, NULL);
    LineTo(window->hdc, x2, y2);
    SelectObject(window->hdc, oldPen);
    DeleteObject(pen);
}

void feather2d_draw_rect(Feather2D_Window* window, int x, int y, int w, int h, COLORREF color) {
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HBRUSH brush = (HBRUSH)GetStockObject(NULL_BRUSH);
    HPEN oldPen = SelectObject(window->hdc, pen);
    HBRUSH oldBrush = SelectObject(window->hdc, brush);
    Rectangle(window->hdc, x, y, x + w, y + h);
    SelectObject(window->hdc, oldPen);
    SelectObject(window->hdc, oldBrush);
    DeleteObject(pen);
}

void feather2d_fill_rect(Feather2D_Window* window, int x, int y, int w, int h, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color);
    RECT rect = {x, y, x + w, y + h};
    FillRect(window->hdc, &rect, brush);
    DeleteObject(brush);
}

void feather2d_draw_circle(Feather2D_Window* window, int cx, int cy, int radius, COLORREF color) {
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HPEN oldPen = SelectObject(window->hdc, pen);
    HBRUSH oldBrush = SelectObject(window->hdc, GetStockObject(NULL_BRUSH));
    Ellipse(window->hdc, cx - radius, cy - radius, cx + radius, cy + radius);
    SelectObject(window->hdc, oldPen);
    SelectObject(window->hdc, oldBrush);
    DeleteObject(pen);
}

void feather2d_fill_circle(Feather2D_Window* window, int cx, int cy, int radius, COLORREF color) {
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HBRUSH brush = CreateSolidBrush(color);
    HPEN oldPen = SelectObject(window->hdc, pen);
    HBRUSH oldBrush = SelectObject(window->hdc, brush);
    Ellipse(window->hdc, cx - radius, cy - radius, cx + radius, cy + radius);
    SelectObject(window->hdc, oldPen);
    SelectObject(window->hdc, oldBrush);
    DeleteObject(pen);
    DeleteObject(brush);
}

void feather2d_draw_bmp(Feather2D_Window* window, int x, int y, const char* filename) {
    HBITMAP bmp = (HBITMAP)LoadImageA(NULL, filename, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE | LR_CREATEDIBSECTION);
    if (!bmp) return;
    BITMAP bm;
    GetObject(bmp, sizeof(BITMAP), &bm);
    HDC memdc = CreateCompatibleDC(window->hdc);
    HBITMAP oldBmp = (HBITMAP)SelectObject(memdc, bmp);
    BitBlt(window->hdc, x, y, bm.bmWidth, bm.bmHeight, memdc, 0, 0, SRCCOPY);
    SelectObject(memdc, oldBmp);
    DeleteDC(memdc);
    DeleteObject(bmp);
}

void feather2d_draw_text(Feather2D_Window* window, int x, int y, const char* text, COLORREF color) {
    SetTextColor(window->hdc, color);
    SetBkMode(window->hdc, TRANSPARENT);
    TextOutA(window->hdc, x, y, text, (int)strlen(text));
}

// Input state

int feather2d_key_down(int vk_code) {
    return (GetAsyncKeyState(vk_code) & 0x8000) != 0;
}

int feather2d_mouse_down(int button) {
    switch (button) {
        case 0: return (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
        case 1: return (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
        case 2: return (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;
        default: return 0;
    }
}

void feather2d_get_mouse_pos(int* x, int* y) {
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(GetForegroundWindow(), &pt);
    if (x) *x = pt.x;
    if (y) *y = pt.y;
}

unsigned int feather2d_get_ticks() {
    return (unsigned int)GetTickCount();
}

void feather2d_poll_events(Feather2D_Window* window) {
    // Use file-scope variables for input state

    // Update keyboard state
    for (int i = 0; i < 256; ++i) {
        prev_key_state[i] = curr_key_state[i];
        curr_key_state[i] = (GetAsyncKeyState(i) & 0x8000) ? 1 : 0;
    }

    // Update mouse button state
    for (int i = 0; i < 3; ++i) prev_mouse_buttons[i] = curr_mouse_buttons[i];
    curr_mouse_buttons[0] = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) ? 1 : 0;
    curr_mouse_buttons[1] = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) ? 1 : 0;
    curr_mouse_buttons[2] = (GetAsyncKeyState(VK_MBUTTON) & 0x8000) ? 1 : 0;

    // Update mouse position
    GetCursorPos(&mouse_pos);
    ScreenToClient(window->hwnd, &mouse_pos);

    MSG msg;
    while (PeekMessage(&msg, window->hwnd, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

int feather2d_is_key_down(int vk_code) {
    extern BYTE curr_key_state[256];
    return curr_key_state[vk_code];
}

int feather2d_is_key_pressed(int vk_code) {
    extern BYTE curr_key_state[256], prev_key_state[256];
    return curr_key_state[vk_code] && !prev_key_state[vk_code];
}

int feather2d_is_key_released(int vk_code) {
    extern BYTE curr_key_state[256], prev_key_state[256];
    return !curr_key_state[vk_code] && prev_key_state[vk_code];
}

int feather2d_is_mouse_down(int button) {
    extern int curr_mouse_buttons[3];
    if (button >= 0 && button < 3) return curr_mouse_buttons[button];
    return 0;
}

int feather2d_is_mouse_pressed(int button) {
    extern int curr_mouse_buttons[3], prev_mouse_buttons[3];
    if (button >= 0 && button < 3) return curr_mouse_buttons[button] && !prev_mouse_buttons[button];
    return 0;
}

int feather2d_is_mouse_released(int button) {
    extern int curr_mouse_buttons[3], prev_mouse_buttons[3];
    if (button >= 0 && button < 3) return !curr_mouse_buttons[button] && prev_mouse_buttons[button];
    return 0;
}

int feather2d_should_close(Feather2D_Window* window) {
    return window->should_close;
}


struct Feather2D_Sprite {
    unsigned char* data;
    int w, h, frame_w, frame_h, frames;
};

Feather2D_Sprite* feather2d_load_sprite(const char* filename, int frame_width, int frame_height) {
    Feather2D_Sprite* sprite = (Feather2D_Sprite*)malloc(sizeof(Feather2D_Sprite));
    int channels;
    sprite->data = stbi_load(filename, &sprite->w, &sprite->h, &channels, 4);
    sprite->frame_w = frame_width;
    sprite->frame_h = frame_height;
    sprite->frames = (sprite->w / frame_width) * (sprite->h / frame_height);
    return sprite;
}

void feather2d_draw_sprite(Feather2D_Window* window, Feather2D_Sprite* sprite, int x, int y, int frame, float alpha) {
    if (!sprite || !sprite->data) return;
    int frames_x = sprite->w / sprite->frame_w;
    int fx = frame % frames_x;
    int fy = frame / frames_x;
    for (int iy = 0; iy < sprite->frame_h; ++iy) {
        for (int ix = 0; ix < sprite->frame_w; ++ix) {
            int idx = ((fy * sprite->frame_h + iy) * sprite->w + (fx * sprite->frame_w + ix)) * 4;
            unsigned char r = sprite->data[idx];
            unsigned char g = sprite->data[idx + 1];
            unsigned char b = sprite->data[idx + 2];
            unsigned char a = sprite->data[idx + 3];
            float a_norm = (a / 255.0f) * alpha;
            COLORREF src = RGB(r, g, b);
            feather2d_draw_pixel_alpha(window, x + ix, y + iy, src, a_norm);
        }
    }
}

void feather2d_free_sprite(Feather2D_Sprite* sprite) {
    if (!sprite) return;
    if (sprite->data) stbi_image_free(sprite->data);
    free(sprite);
}

void feather2d_play_sound(const char* filename) {
    PlaySoundA(filename, NULL, SND_FILENAME | SND_ASYNC);
}

void feather2d_draw_triangle(Feather2D_Window* window, int x1, int y1, int x2, int y2, int x3, int y3, COLORREF color) {
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HPEN oldPen = SelectObject(window->hdc, pen);
    MoveToEx(window->hdc, x1, y1, NULL);
    LineTo(window->hdc, x2, y2);
    LineTo(window->hdc, x3, y3);
    LineTo(window->hdc, x1, y1);
    SelectObject(window->hdc, oldPen);
    DeleteObject(pen);
}

void feather2d_draw_polygon(Feather2D_Window* window, const POINT* points, int count, COLORREF color) {
    if (count < 2) return;
    HPEN pen = CreatePen(PS_SOLID, 1, color);
    HPEN oldPen = SelectObject(window->hdc, pen);
    MoveToEx(window->hdc, points[0].x, points[0].y, NULL);
    for (int i = 1; i < count; ++i) {
        LineTo(window->hdc, points[i].x, points[i].y);
    }
    LineTo(window->hdc, points[0].x, points[0].y);
    SelectObject(window->hdc, oldPen);
    DeleteObject(pen);
}

int feather2d_draw_button(Feather2D_Window* window, int x, int y, int w, int h, const char* label) {
    feather2d_fill_rect(window, x, y, w, h, RGB(60, 60, 60));
    feather2d_draw_rect(window, x, y, w, h, RGB(200, 200, 200));
    feather2d_draw_text(window, x + 8, y + h / 2 - 8, label, RGB(255, 255, 255));
    int mx, my;
    feather2d_get_mouse_pos(&mx, &my);
    if (mx >= x && mx < x + w && my >= y && my < y + h && feather2d_is_mouse_pressed(0)) return 1;
    return 0;
}

int feather2d_draw_slider(Feather2D_Window* window, int x, int y, int w, int min, int max, int* value) {
    int range = max - min;
    int slider_w = 10;
    int pos = (int)((*value - min) * (w - slider_w) / (float)range);
    feather2d_draw_rect(window, x, y + 8, w, 4, RGB(200, 200, 200));
    feather2d_fill_rect(window, x + pos, y, slider_w, 20, RGB(100, 100, 255));
    int mx, my;
    feather2d_get_mouse_pos(&mx, &my);
    if (mx >= x + pos && mx < x + pos + slider_w && my >= y && my < y + 20 && feather2d_is_mouse_down(0)) {
        int new_pos = mx - x - slider_w / 2;
        if (new_pos < 0) new_pos = 0;
        if (new_pos > w - slider_w) new_pos = w - slider_w;
        *value = min + (int)(new_pos * range / (float)(w - slider_w));
        return 1;
    }
    return 0;
}

// Advanced Button Widget
int feather2d_draw_button_adv(Feather2D_Window* window, int x, int y, int w, int h, const char* label, int* state) {
    int mx, my;
    feather2d_get_mouse_pos(&mx, &my);
    int hovered = (mx >= x && mx < x + w && my >= y && my < y + h);
    int pressed = hovered && feather2d_is_mouse_down(0);
    int released = hovered && feather2d_is_mouse_released(0);
    if (hovered && !pressed) {
        feather2d_fill_rect(window, x, y, w, h, RGB(80, 80, 120)); // Hover color
    } else if (pressed) {
        feather2d_fill_rect(window, x, y, w, h, RGB(120, 80, 80)); // Active color
    } else {
        feather2d_fill_rect(window, x, y, w, h, RGB(60, 60, 60)); // Normal color
    }
    feather2d_draw_rect(window, x, y, w, h, RGB(200, 200, 200));
    feather2d_draw_text(window, x + 8, y + h / 2 - 8, label, RGB(255, 255, 255));
    if (state) {
        if (pressed) *state = 1;
        else if (released) *state = 2;
        else if (hovered) *state = 3;
        else *state = 0;
    }
    return released;
}

int feather2d_draw_slider_adv(Feather2D_Window* window, int x, int y, int w, int min, int max, int* value, int* state) {
    int range = max - min;
    int slider_w = 14;
    int pos = (int)((*value - min) * (w - slider_w) / (float)range);
    feather2d_draw_rect(window, x, y + 10, w, 4, RGB(200, 200, 200));
    int mx, my;
    feather2d_get_mouse_pos(&mx, &my);
    int hovered = (mx >= x + pos && mx < x + pos + slider_w && my >= y && my < y + 24);
    int pressed = hovered && feather2d_is_mouse_down(0);
    int released = hovered && feather2d_is_mouse_released(0);
    COLORREF knob_color = pressed ? RGB(120, 80, 80) : (hovered ? RGB(80, 80, 120) : RGB(100, 100, 255));
    feather2d_fill_rect(window, x + pos, y, slider_w, 24, knob_color);
    feather2d_draw_rect(window, x + pos, y, slider_w, 24, RGB(200, 200, 200));
    char valstr[32];
    sprintf(valstr, "%d", *value);
    feather2d_draw_text(window, x + w + 8, y + 4, valstr, RGB(255, 255, 255));
    if (pressed) {
        int new_pos = mx - x - slider_w / 2;
        if (new_pos < 0) new_pos = 0;
        if (new_pos > w - slider_w) new_pos = w - slider_w;
        *value = min + (int)(new_pos * range / (float)(w - slider_w));
        if (state) *state = 1;
    } else if (released) {
        if (state) *state = 2;
    } else if (hovered) {
        if (state) *state = 3;
    } else {
        if (state) *state = 0;
    }
    return pressed;
}

// Advanced Checkbox Widget
int feather2d_draw_checkbox(Feather2D_Window* window, int x, int y, int size, int* checked, const char* label) {
    int mx, my;
    feather2d_get_mouse_pos(&mx, &my);
    int hovered = (mx >= x && mx < x + size && my >= y && my < y + size);
    int pressed = hovered && feather2d_is_mouse_pressed(0);
    feather2d_fill_rect(window, x, y, size, size, hovered ? RGB(80, 120, 80) : RGB(60, 60, 60));
    feather2d_draw_rect(window, x, y, size, size, RGB(200, 200, 200));
    if (*checked) {
        feather2d_draw_line(window, x + 3, y + size / 2, x + size / 2, y + size - 3, RGB(0, 255, 0));
        feather2d_draw_line(window, x + size / 2, y + size - 3, x + size - 3, y + 3, RGB(0, 255, 0));
    }
    feather2d_draw_text(window, x + size + 8, y + size / 2 - 8, label, RGB(255, 255, 255));
    if (pressed) *checked = !(*checked);
    return pressed;
}

// Advanced Radio Button Widget
int feather2d_draw_radio(Feather2D_Window* window, int x, int y, int size, int* selected, int value, const char* label) {
    int mx, my;
    feather2d_get_mouse_pos(&mx, &my);
    int hovered = (mx >= x && mx < x + size && my >= y && my < y + size);
    int pressed = hovered && feather2d_is_mouse_pressed(0);
    feather2d_fill_circle(window, x + size / 2, y + size / 2, size / 2, hovered ? RGB(120, 80, 80) : RGB(60, 60, 60));
    feather2d_draw_circle(window, x + size / 2, y + size / 2, size / 2, RGB(200, 200, 200));
    if (*selected == value) {
        feather2d_fill_circle(window, x + size / 2, y + size / 2, size / 4, RGB(0, 255, 0));
    }
    feather2d_draw_text(window, x + size + 8, y + size / 2 - 8, label, RGB(255, 255, 255));
    if (pressed) *selected = value;
    return pressed;
}

// Advanced Progress Bar Widget
void feather2d_draw_progress_bar(Feather2D_Window* window, int x, int y, int w, int h, float percent) {
    feather2d_draw_rect(window, x, y, w, h, RGB(200, 200, 200));
    int fill_w = (int)(w * percent);
    feather2d_fill_rect(window, x, y, fill_w, h, RGB(80, 180, 80));
}

// Advanced Panel Container Widget
void feather2d_draw_panel(Feather2D_Window* window, int x, int y, int w, int h, const char* title) {
    feather2d_fill_rect(window, x, y, w, h, RGB(40, 40, 60));
    feather2d_draw_rect(window, x, y, w, h, RGB(200, 200, 200));
    feather2d_draw_text(window, x + 8, y + 8, title, RGB(255, 255, 255));
}
