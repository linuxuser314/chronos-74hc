//Thank you Google Gemini for writing a quick visual interactive GUI Testbench!

#pragma once

#include <cstdint>
#include <cstdio>
#include <cstring>

#if defined(__has_include)
#  if __has_include(<SDL2/SDL.h>)
#    define CHRONOS_HAS_SDL2 1
#  else
#    define CHRONOS_HAS_SDL2 0
#  endif
#else
#  define CHRONOS_HAS_SDL2 0
#endif

#if CHRONOS_HAS_SDL2
#  include <SDL2/SDL.h>
#  include <algorithm>
#  include <array>
#  include <string>

namespace chronos_gui {

struct Rect {
    int x;
    int y;
    int w;
    int h;

    bool contains(int px, int py) const {
        return px >= x && px < (x + w) && py >= y && py < (y + h);
    }
};

enum class SpeedMode {
    Paused,
    Hz1,
    Hz10,
    Hz100,
    Max
};

// Minimal 5x7 bitmap font (bit 4 = leftmost pixel, bit 0 = rightmost pixel)
inline std::array<uint8_t, 7> glyph_5x7(char c) {
    switch (c) {
        case '0': return {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
        case '1': return {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
        case '2': return {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F};
        case '3': return {0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E};
        case '4': return {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
        case '5': return {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E};
        case '6': return {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E};
        case '7': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08};
        case '8': return {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E};
        case '9': return {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C};
        case 'A': return {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
        case 'B': return {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
        case 'C': return {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
        case 'D': return {0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C};
        case 'E': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
        case 'F': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
        case 'H': return {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
        case 'I': return {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
        case 'M': return {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
        case 'N': return {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
        case 'O': return {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
        case 'P': return {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
        case 'R': return {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
        case 'S': return {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
        case 'T': return {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
        case 'U': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
        case 'X': return {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11};
        case 'Z': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F};
        case '+': return {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00};
        case '-': return {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
        case ':': return {0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00};
        default:  return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    }
}

inline void draw_text_centered(SDL_Renderer* r, const Rect& box, const char* text,
                               int scale, SDL_Color color) {
    const int len = static_cast<int>(std::strlen(text));
    if (len == 0) return;

    const int char_w = 5 * scale;
    const int char_h = 7 * scale;
    const int gap = scale;
    const int total_w = len * char_w + (len - 1) * gap;

    const int start_x = box.x + (box.w - total_w) / 2;
    const int start_y = box.y + (box.h - char_h) / 2;

    SDL_SetRenderDrawColor(r, color.r, color.g, color.b, color.a);
    for (int i = 0; i < len; ++i) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
        const auto rows = glyph_5x7(ch);
        const int cx = start_x + i * (char_w + gap);
        for (int row = 0; row < 7; ++row) {
            for (int col = 0; col < 5; ++col) {
                if ((rows[row] >> (4 - col)) & 1U) {
                    SDL_Rect px{cx + col * scale, start_y + row * scale, scale, scale};
                    SDL_RenderFillRect(r, &px);
                }
            }
        }
    }
}

// 7-segment bitmask: bits 0..6 => a, b, c, d, e, f, g
inline uint8_t bcd_to_segments(uint8_t digit) {
    static constexpr std::array<uint8_t, 16> kGlyphs = {
        0b0111111, // 0
        0b0000110, // 1
        0b1011011, // 2
        0b1001111, // 3
        0b1100110, // 4
        0b1101101, // 5
        0b1111101, // 6
        0b0000111, // 7
        0b1111111, // 8
        0b1101111, // 9
        0b1110111, // A (out-of-range BCD indicator)
        0b1111100, // b
        0b0111001, // C
        0b1011110, // d
        0b1111001, // E
        0b1110001, // F
    };
    return kGlyphs[digit & 0x0F];
}

inline void draw_seven_segment(SDL_Renderer* r, int x, int y, int w, int h, uint8_t val) {
    const uint8_t mask = bcd_to_segments(val);
    const int t = std::max(4, h / 12);
    const int mid_y = y + h / 2 - t / 2;

    const std::array<SDL_Rect, 7> segs = {{
        {x + t,         y,             w - 2 * t, t},         // a
        {x + w - t,     y + t,         t,         h / 2 - t}, // b
        {x + w - t,     mid_y + t / 2, t,         h / 2 - t}, // c
        {x + t,         y + h - t,     w - 2 * t, t},         // d
        {x,             mid_y + t / 2, t,         h / 2 - t}, // e
        {x,             y + t,         t,         h / 2 - t}, // f
        {x + t,         mid_y,         w - 2 * t, t},         // g
    }};

    for (int i = 0; i < 7; ++i) {
        const bool on = ((mask >> i) & 1U) != 0;
        if (on) {
            SDL_SetRenderDrawColor(r, 255, 72, 72, 255);
        } else {
            SDL_SetRenderDrawColor(r, 48, 24, 24, 255);
        }
        SDL_RenderFillRect(r, &segs[i]);
    }
}

inline void draw_colon(SDL_Renderer* r, int x, int y, int h, bool lit) {
    const int d = std::max(6, h / 10);
    SDL_SetRenderDrawColor(r, lit ? 255 : 56, lit ? 72 : 28, lit ? 72 : 28, 255);
    SDL_Rect top{x, y + h / 3 - d / 2, d, d};
    SDL_Rect bot{x, y + (2 * h) / 3 - d / 2, d, d};
    SDL_RenderFillRect(r, &top);
    SDL_RenderFillRect(r, &bot);
}

inline void draw_box(SDL_Renderer* r, const Rect& rect, SDL_Color fill, SDL_Color border) {
    SDL_Rect sdl_rect{rect.x, rect.y, rect.w, rect.h};
    SDL_SetRenderDrawColor(r, fill.r, fill.g, fill.b, fill.a);
    SDL_RenderFillRect(r, &sdl_rect);
    SDL_SetRenderDrawColor(r, border.r, border.g, border.b, border.a);
    SDL_RenderDrawRect(r, &sdl_rect);
}

inline const char* speed_label(SpeedMode mode) {
    switch (mode) {
        case SpeedMode::Paused: return "PAUSED";
        case SpeedMode::Hz1:    return "1 Hz";
        case SpeedMode::Hz10:   return "10 Hz";
        case SpeedMode::Hz100:  return "100 Hz";
        case SpeedMode::Max:    return "MAX";
    }
    return "PAUSED";
}

} // namespace chronos_gui

/*###counter_fsm###*/ // Interactive GUI testbench target module

template <typename SimContext, typename DutType>
inline int run_tests(SimContext& sim, DutType* dut) {
    using namespace chronos_gui;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::fprintf(stderr,
                     "Error: SDL2 video GUI is unavailable (SDL_Init failed: %s). Exiting.\n",
                     SDL_GetError());
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow(
        "chronos-74hc — counter_fsm Interactive GUI",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        780,
        420,
        SDL_WINDOW_SHOWN
    );
    if (!win) {
        std::fprintf(stderr,
                     "Error: Failed to create SDL2 window (GUI unavailable: %s). Exiting.\n",
                     SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) {
        ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_SOFTWARE);
    }
    if (!ren) {
        std::fprintf(stderr,
                     "Error: Failed to create SDL2 renderer (GUI unavailable: %s). Exiting.\n",
                     SDL_GetError());
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    // Direct time_in selector state (4 BCD digits: hr_in_hi, hr_in_lo, min_in_hi, min_in_lo)
    uint8_t hr_in_hi = 0;
    uint8_t hr_in_lo = 0;
    uint8_t min_in_hi = 0;
    uint8_t min_in_lo = 0;

    bool set_time_held = false;
    bool por_held = false;
    SpeedMode speed = SpeedMode::Paused;

    uint64_t ticks = 0;
    double tick_accum = 0.0;
    uint64_t last_counter = SDL_GetPerformanceCounter();
    const double perf_freq = static_cast<double>(SDL_GetPerformanceFrequency());

    // Initial safe idle state
    dut->SET_TIME_N = 1;
    dut->POWER_ON_RESET = 0;
    dut->hr_in_hi = hr_in_hi;
    dut->hr_in_lo = hr_in_lo;
    dut->min_in_hi = min_in_hi;
    dut->min_in_lo = min_in_lo;

    // Layout rectangles
    const std::array<Rect, 4> sel_dec = {{
        {60,  225, 36, 36},
        {160, 225, 36, 36},
        {300, 225, 36, 36},
        {400, 225, 36, 36},
    }};
    const std::array<Rect, 4> sel_inc = {{
        {104, 225, 36, 36},
        {204, 225, 36, 36},
        {344, 225, 36, 36},
        {444, 225, 36, 36},
    }};

    const Rect btn_set_time{520, 185, 210, 44}; // Hold to assert SET_TIME_N = 0
    const Rect btn_por{520,      240, 210, 44}; // Hold to assert POWER_ON_RESET = 1

    const Rect btn_step1{60,   325, 100, 44};
    const Rect btn_step60{172, 325, 108, 44};
    const Rect btn_pause{292,  325, 100, 44};
    const Rect btn_1hz{404,    325, 84,  44};
    const Rect btn_10hz{496,   325, 84,  44};
    const Rect btn_100hz{588,  325, 88,  44};
    const Rect btn_max{684,    325, 64,  44};

    const SDL_Color kTextLight{235, 240, 248, 255};
    const SDL_Color kTextMuted{175, 185, 200, 255};

    bool running = true;
    while (running) {
        int pending_steps = 0;

        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                running = false;
            } else if (ev.type == SDL_MOUSEBUTTONDOWN && ev.button.button == SDL_BUTTON_LEFT) {
                const int mx = ev.button.x;
                const int my = ev.button.y;

                if (btn_set_time.contains(mx, my)) set_time_held = true;
                if (btn_por.contains(mx, my))      por_held = true;

                if (sel_dec[0].contains(mx, my)) hr_in_hi  = (hr_in_hi + 15) & 0x0F;
                if (sel_inc[0].contains(mx, my)) hr_in_hi  = (hr_in_hi + 1)  & 0x0F;
                if (sel_dec[1].contains(mx, my)) hr_in_lo  = (hr_in_lo + 15) & 0x0F;
                if (sel_inc[1].contains(mx, my)) hr_in_lo  = (hr_in_lo + 1)  & 0x0F;
                if (sel_dec[2].contains(mx, my)) min_in_hi = (min_in_hi + 15) & 0x0F;
                if (sel_inc[2].contains(mx, my)) min_in_hi = (min_in_hi + 1)  & 0x0F;
                if (sel_dec[3].contains(mx, my)) min_in_lo = (min_in_lo + 15) & 0x0F;
                if (sel_inc[3].contains(mx, my)) min_in_lo = (min_in_lo + 1)  & 0x0F;

                if (btn_step1.contains(mx, my))  pending_steps += 1;
                if (btn_step60.contains(mx, my)) pending_steps += 60;
                if (btn_pause.contains(mx, my))  speed = SpeedMode::Paused;
                if (btn_1hz.contains(mx, my))    speed = SpeedMode::Hz1;
                if (btn_10hz.contains(mx, my))   speed = SpeedMode::Hz10;
                if (btn_100hz.contains(mx, my))  speed = SpeedMode::Hz100;
                if (btn_max.contains(mx, my))    speed = SpeedMode::Max;
            } else if (ev.type == SDL_MOUSEBUTTONUP && ev.button.button == SDL_BUTTON_LEFT) {
                set_time_held = false;
                por_held = false;
            }
        }

        // Drive DUT inputs directly from selectors and hold-to-assert buttons
        dut->hr_in_hi = hr_in_hi;
        dut->hr_in_lo = hr_in_lo;
        dut->min_in_hi = min_in_hi;
        dut->min_in_lo = min_in_lo;
        dut->SET_TIME_N = set_time_held ? 0 : 1;
        dut->POWER_ON_RESET = por_held ? 1 : 0;

        const uint64_t now = SDL_GetPerformanceCounter();
        const double dt = static_cast<double>(now - last_counter) / perf_freq;
        last_counter = now;

        if (speed == SpeedMode::Hz1) {
            tick_accum += dt * 1.0;
        } else if (speed == SpeedMode::Hz10) {
            tick_accum += dt * 10.0;
        } else if (speed == SpeedMode::Hz100) {
            tick_accum += dt * 100.0;
        } else if (speed == SpeedMode::Max) {
            pending_steps += 250; // Bounded burst per frame so UI stays responsive
        }

        const int auto_steps = static_cast<int>(tick_accum);
        if (auto_steps > 0) {
            tick_accum -= static_cast<double>(auto_steps);
            pending_steps += auto_steps;
        }

        for (int i = 0; i < pending_steps; ++i) {
            dut->hr_in_hi = hr_in_hi;
            dut->hr_in_lo = hr_in_lo;
            dut->min_in_hi = min_in_hi;
            dut->min_in_lo = min_in_lo;
            dut->SET_TIME_N = set_time_held ? 0 : 1;
            dut->POWER_ON_RESET = por_held ? 1 : 0;
            sim.tick(dut->clk_1Hz);
            ++ticks;
        }

        // Render background
        SDL_SetRenderDrawColor(ren, 18, 20, 24, 255);
        SDL_RenderClear(ren);

        // 7-segment clock panel (driven strictly from DUT outputs)
        draw_box(ren, {60, 32, 688, 128}, {10, 11, 14, 255}, {65, 72, 84, 255});
        const int seg_w = 64;
        const int seg_h = 96;
        const int seg_y = 48;
        draw_seven_segment(ren, 86,  seg_y, seg_w, seg_h, static_cast<uint8_t>(dut->hr_out_hi));
        draw_seven_segment(ren, 166, seg_y, seg_w, seg_h, static_cast<uint8_t>(dut->hr_out_lo));
        draw_colon(ren,         248, seg_y, seg_h, (ticks % 2) == 0);
        draw_seven_segment(ren, 282, seg_y, seg_w, seg_h, static_cast<uint8_t>(dut->min_out_hi));
        draw_seven_segment(ren, 362, seg_y, seg_w, seg_h, static_cast<uint8_t>(dut->min_out_lo));
        draw_colon(ren,         444, seg_y, seg_h, (ticks % 2) == 0);
        draw_seven_segment(ren, 478, seg_y, seg_w, seg_h, static_cast<uint8_t>(dut->sec_out_hi));
        draw_seven_segment(ren, 558, seg_y, seg_w, seg_h, static_cast<uint8_t>(dut->sec_out_lo));

        // Selector boxes (showing current BCD nibble values + labels)
        const std::array<uint8_t, 4> sel_vals = {hr_in_hi, hr_in_lo, min_in_hi, min_in_lo};
        const std::array<const char*, 4> sel_names = {"H10", "H1", "M10", "M1"};
        for (int i = 0; i < 4; ++i) {
            draw_box(ren, sel_dec[i], {38, 44, 54, 255}, {120, 130, 145, 255});
            draw_text_centered(ren, sel_dec[i], "-", 2, kTextLight);

            draw_box(ren, sel_inc[i], {38, 54, 44, 255}, {120, 130, 145, 255});
            draw_text_centered(ren, sel_inc[i], "+", 2, kTextLight);

            Rect meter{sel_dec[i].x, 185, sel_inc[i].x + sel_inc[i].w - sel_dec[i].x, 30};
            draw_box(ren, meter, {28, 32, 40, 255}, {80, 90, 105, 255});
            const int fill_w = (meter.w - 6) * (sel_vals[i] & 0x0F) / 15;
            if (fill_w > 0) {
                draw_box(ren, {meter.x + 3, meter.y + 3, fill_w, meter.h - 6},
                         {70, 165, 255, 255}, {70, 165, 255, 255});
            }

            char val_str[8];
            std::snprintf(val_str, sizeof(val_str), "%s:%X", sel_names[i], sel_vals[i] & 0x0F);
            draw_text_centered(ren, meter, val_str, 2, kTextLight);
        }

        // Hold-to-assert control buttons
        draw_box(ren, btn_set_time,
                 set_time_held ? SDL_Color{180, 120, 25, 255} : SDL_Color{34, 38, 46, 255},
                 {220, 180, 90, 255});
        draw_text_centered(ren, btn_set_time, "SET TIME", 2, kTextLight);

        draw_box(ren, btn_por,
                 por_held ? SDL_Color{185, 45, 45, 255} : SDL_Color{34, 38, 46, 255},
                 {230, 95, 95, 255});
        draw_text_centered(ren, btn_por, "POR", 2, kTextLight);

        // Step & speed buttons
        auto draw_mode_btn = [&](const Rect& r, const char* label, bool active) {
            draw_box(ren, r,
                     active ? SDL_Color{55, 115, 190, 255} : SDL_Color{32, 36, 44, 255},
                     {110, 125, 145, 255});
            draw_text_centered(ren, r, label, 2, active ? kTextLight : kTextMuted);
        };
        draw_mode_btn(btn_step1,  "+1",     false);
        draw_mode_btn(btn_step60, "+60",    false);
        draw_mode_btn(btn_pause,  "PAUSE",  speed == SpeedMode::Paused);
        draw_mode_btn(btn_1hz,    "1 HZ",   speed == SpeedMode::Hz1);
        draw_mode_btn(btn_10hz,   "10 HZ",  speed == SpeedMode::Hz10);
        draw_mode_btn(btn_100hz,  "100 HZ", speed == SpeedMode::Hz100);
        draw_mode_btn(btn_max,    "MAX",    speed == SpeedMode::Max);

        SDL_RenderPresent(ren);

        // Title bar telemetry (ticks, speed, BCD load selectors, active pins)
        char title[256];
        std::snprintf(title, sizeof(title),
                      "counter_fsm GUI | %s | ticks=%llu | load=%u%u:%u%u (sec_in=0) | SET_TIME_N=%d POR=%d",
                      speed_label(speed),
                      static_cast<unsigned long long>(ticks),
                      hr_in_hi, hr_in_lo, min_in_hi, min_in_lo,
                      set_time_held ? 0 : 1,
                      por_held ? 1 : 0);
        SDL_SetWindowTitle(win, title);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}

#else // !CHRONOS_HAS_SDL2

/*###counter_fsm###*/ // Interactive GUI testbench target module

template <typename SimContext, typename DutType>
inline int run_tests(SimContext&, DutType*) {
    std::fprintf(stderr,
                 "Error: SDL2 GUI is not available in this build environment "
                 "(missing <SDL2/SDL.h>). Install SDL2 (e.g. 'brew install sdl2') "
                 "and pass its include/link flags to tools/sim.\n");
    return 1;
}

#endif // CHRONOS_HAS_SDL2