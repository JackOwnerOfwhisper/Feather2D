# Feather2D

Feather2D is a lightweight, modern 2D graphics and GUI library for Windows, written in C. It provides easy APIs for drawing, input, animation, image loading, sound, and advanced GUI widgets—similar to SDL2, but focused on 2D and Win32/GDI.

## Features
- 2D drawing primitives (pixels, lines, rectangles, circles, polygons, triangles)
- Alpha blending
- Image loading (PNG, JPEG, BMP)
- Text rendering

## Introduction:
Feather2D is a modern, lightweight 2D graphics and GUI library for Windows, written in C. It is designed for rapid prototyping, game development, and custom GUI applications. Inspired by SDL2, Feather2D focuses on simplicity, performance, and a rich set of features for 2D graphics and user interfaces.

## Features:
- 2D drawing primitives: pixels, lines, rectangles, circles, polygons, triangles
- Alpha blending for smooth transparency effects
- Image loading: PNG, JPEG, BMP support via stb_image
- Text rendering with custom colors and positions
- Sound playback (WAV) using WinMM
- Sprite support for animated graphics
- Input handling: keyboard and mouse (state, events, positions)
- Advanced GUI widgets: buttons, sliders, checkboxes, radio buttons, progress bars, panels, text input, dropdowns, list boxes, tabs, color picker
- Window management: move, resize, minimize, maximize, close
- Scrollbars for panels and list boxes
- Menu bar and context menus
- Customizable app icon (default provided)
- Easy integration with Win32/GDI

## Installation:
1. Clone the repository:
   ```sh
   git clone https://github.com/JackOwnerOfwhisper/Feather2D.git
   ```
2. Make sure you have MinGW installed (for gcc, gdi32, winmm).
3. Build your project:
   ```sh
   gcc main.c feather2d/feather2d.c feather2d/icon.c feather2d/icon.res -o test.exe -lgdi32 -lwinmm
   ```

## Usage:
Include `feather2d.h` in your project and link against the compiled library or source files. See `main.c` for a complete example.

## API Overview:
- Window creation: `feather2d_create_window`, `feather2d_destroy_window`, `feather2d_should_close`
- Drawing: `feather2d_draw_pixel`, `feather2d_draw_line`, `feather2d_draw_rect`, `feather2d_fill_rect`, `feather2d_draw_circle`, `feather2d_fill_circle`, `feather2d_draw_polygon`, `feather2d_draw_triangle`, `feather2d_draw_image_alpha`, `feather2d_draw_bmp`, `feather2d_draw_text`
- Sprites: `feather2d_load_sprite`, `feather2d_draw_sprite`, `feather2d_free_sprite`
- Sound: `feather2d_play_sound`
- Input: `feather2d_key_down`, `feather2d_mouse_down`, `feather2d_get_mouse_pos`, `feather2d_poll_events`, `feather2d_is_key_down`, `feather2d_is_key_pressed`, `feather2d_is_key_released`, `feather2d_is_mouse_down`, `feather2d_is_mouse_pressed`, `feather2d_is_mouse_released`

## Advanced GUI:
- Buttons: `feather2d_draw_button`, `feather2d_draw_button_adv`
- Sliders: `feather2d_draw_slider`, `feather2d_draw_slider_adv`
- Checkboxes: `feather2d_draw_checkbox`
- Radio buttons: `feather2d_draw_radio`
- Progress bars: `feather2d_draw_progress_bar`
- Panels: `feather2d_draw_panel`
- More widgets: text input, dropdowns, list boxes, tabs, color picker (see API)

## Window Management:
- Move, resize, minimize, maximize, restore, close
- Custom window class and icon support

## Customization:
- Replace `icon.ico` with your own to change the default app icon
- Extend or modify widgets for your own UI needs

## Contributing:
Pull requests and issues are welcome! Help improve Feather2D by adding features, fixing bugs, or suggesting enhancements.

## License:
MIT

## Credits:
## Motivation
Feather2D was created to fill the gap between simple Win32/GDI programming and modern, cross-platform graphics libraries. It aims to provide a fast, easy-to-use, and feature-rich toolkit for 2D graphics and GUI development on Windows, without the overhead of cross-platform dependencies. Whether you're building games, tools, or custom applications, Feather2D gives you direct access to the power of Win32 with a clean C API.

## Supported Platforms
- Windows 7, 8, 10, 11 (x86/x64)
- MinGW (GCC), MSVC (experimental)
- No cross-platform support (by design)

## Build Options
- Build as DLL, static library (.a), or directly include source files
- Custom resource embedding (icons, images)
- Easily extend with your own modules

## Example Code
Here is a minimal example to create a window and draw a rectangle:

```c
#include "feather2d.h"
int main() {
   Feather2D_Window* win = feather2d_create_window("Feather2D Demo", 800, 600);
   while (!feather2d_should_close(win)) {
      feather2d_clear(win, RGB(30,30,30));
      feather2d_draw_rect(win, 100, 100, 200, 150, RGB(255,0,0));
      feather2d_poll_events(win);
   }
   feather2d_destroy_window(win);
   return 0;
}
```

## FAQ
**Q: Can I use Feather2D for commercial projects?**
A: Yes, Feather2D is MIT licensed.

**Q: Does Feather2D support OpenGL or DirectX?**
A: No, Feather2D is built on Win32/GDI for simplicity and speed.

**Q: How do I add my own widgets?**
A: You can extend the API by adding new functions to `feather2d.c` and `feather2d.h`.

**Q: Can I use Feather2D in a cross-platform project?**
A: No, Feather2D is Windows-only by design. For cross-platform, consider SDL2 or similar libraries.

**Q: How do I change the default app icon?**
A: Replace `icon.ico` in the `feather2d` folder and rebuild your project with the resource file.

**Q: Is Feather2D thread-safe?**
A: Most APIs are thread-safe, but GUI and drawing should be done from the main thread for best results.

**Q: Can I use custom fonts?**
A: Current text rendering uses Win32/GDI fonts. Custom font support is planned for future releases.

**Q: How do I report bugs or request features?**
A: Use GitHub Issues on the Feather2D repository.

**Q: Can I contribute to Feather2D?**
A: Yes! Pull requests and suggestions are welcome.

**Q: What compilers are supported?**
A: MinGW (GCC) is recommended. MSVC is experimental and may require minor changes.

**Q: How do I optimize performance?**
A: Batch drawing calls, minimize window updates, and use sprites for animation.

**Q: Is there a license fee?**
A: No, Feather2D is free and open source under the MIT license.

**Q: Can I use Feather2D with C++ projects?**
A: Yes, Feather2D is C-compatible and can be used in C++ projects with `extern "C"` linkage.

**Q: How do I handle window resizing events?**
A: Use the window management API and handle WM_SIZE messages in your event loop.

**Q: Does Feather2D support Unicode text?**
A: Basic support via Win32/GDI. Full Unicode and internationalization features are planned.

**Q: Can I draw images with transparency?**
A: Yes, use `feather2d_draw_image_alpha` for alpha blending PNG/JPEG images.

**Q: How do I add a menu bar or context menu?**
A: Use the provided menu API or extend with Win32 menu functions.

**Q: Is Feather2D suitable for real-time games?**
A: Yes, it is optimized for 2D games and interactive tools.

**Q: How do I debug Feather2D applications?**
A: Use standard Windows debuggers (gdb, WinDbg, Visual Studio) and enable logging in your app.

**Q: Can I use Feather2D in educational settings?**
A: Absolutely! It is ideal for teaching graphics, GUI, and Win32 programming.

**Q: How do I update Feather2D to the latest version?**
A: Pull the latest changes from GitHub and rebuild your project.

**Q: Are there any known limitations?**
A: Feather2D is Windows-only, uses GDI (not hardware accelerated), and has basic font support.

## Troubleshooting
- If you see missing type errors, make sure all includes and struct definitions are at the top of your source files.
- For linker errors, check that all input state variables are defined at file scope.
- If your icon doesn't show, verify `icon.rc` and `icon.res` are included in your build.

## Performance Tips
- Minimize redraws by only updating changed regions.
- Use sprites for animated graphics to reduce CPU usage.
- Batch drawing operations when possible.

## Roadmap
- [ ] Add more GUI widgets (tree view, calendar, etc.)
- [ ] Improve text input and font support
- [ ] Add drag-and-drop support
- [ ] More image formats (GIF, TGA)
- [ ] Optional hardware acceleration (future)

## Community
- GitHub Issues: Report bugs, request features
- Pull Requests: Contributions welcome
- Discussions: Share your projects and ideas

## Credits

## Architecture
Feather2D is built as a single-header, single-source C library for maximum portability and ease of integration. The core is organized into modules for window management, drawing, input, image loading, sound, and GUI widgets. All APIs are designed to be thread-safe and minimal in dependencies.

## Design Philosophy
- Minimalism: Only essential features, no bloat
- Transparency: All code is readable and modifiable
- Performance: Fast enough for real-time games and tools
- Simplicity: Easy to learn, easy to use

## Extensibility
You can add your own widgets, drawing routines, or input handlers by extending `feather2d.c` and `feather2d.h`. The modular design makes it easy to plug in new features or replace existing ones.

## Integration Guide
Feather2D can be used in:
- Game engines
- Custom editors
- Visualization tools
- Embedded applications
Simply include `feather2d.h` and link the source or library. For DLL usage, export the API functions and link against the DLL.

## Real-World Use Cases
- Rapid prototyping of 2D games
- Building custom GUI tools for Windows
- Educational projects for learning Win32/GDI
- Internal company dashboards

## Benchmarks
Feather2D can draw thousands of primitives per frame at 60+ FPS on modern hardware. Sprite animation and alpha blending are optimized for speed. For best results, batch your drawing calls and minimize window updates.

## Changelog
- v1.0 Initial release: drawing, input, images, sound, advanced GUI, window management
- v1.1 Planned: more widgets, font improvements, drag-and-drop

## Acknowledgments
- Thanks to the open source community for feedback and ideas
- Special thanks to contributors and testers

## More Example Snippets
### Drawing a filled circle
```c
feather2d_fill_circle(win, 400, 300, 50, RGB(0,255,128));
```

### Playing a sound
```c
feather2d_play_sound("click.wav");
```

### Using a button widget
```c
if (feather2d_draw_button(win, 50, 50, 120, 40, "Click Me")) {
   // Button was pressed
}
```

- Feather2D by JackOwnerOfwhisper
- stb_image by Sean Barrett
- Win32/GDI by Microsoft

Feather2D by JackOwnerOfwhisper
Uses stb_image (Sean Barrett) for image loading
   git clone https://github.com/JackOwnerOfwhisper/Feather2D.git
   ```
2. Build with MinGW:
   ```sh
   gcc main.c feather2d/feather2d.c feather2d/icon.c feather2d/icon.res -o test.exe -lgdi32 -lwinmm
   ```
3. Run your app:
   ```sh
   ./test.exe
   ```

## Example Usage
See `main.c` for a sample program using Feather2D.

## License
MIT

---
Made by JackOwnerOfwhisper
