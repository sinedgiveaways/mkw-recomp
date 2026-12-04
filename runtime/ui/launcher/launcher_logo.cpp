// The start screen's logo and motion (launcher_logo.h), split from launcher.cpp, which keeps the pages. MKW Together:
// the logo is ui/branding/logo.jpg.
#include <math.h>

#include <SDL3/SDL.h>
#include <stdint.h>

#include "ui/launcher/launcher_backdrop.h"
#include "ui/launcher/launcher_logo.h"

// MKW Together's logo (ui/branding/logo.jpg, built into the program) in place of the port's chequered flag: the emblem cut out
// of the picture's dark border, with the corners rounded as the flag's square had them. Halved copies (512 to 64 px)
// so a small logo is not a linear filter's sampling of 1024 px. #embed is relative to this file (menu_look.cpp).
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wc23-extensions"   // #embed in C++
static const unsigned char logo_jpg[] = {
#embed "../branding/logo.jpg"
};
#pragma clang diagnostic pop
static_assert(sizeof logo_jpg > 10000, "ui/branding/logo.jpg not embedded");

// MKW Together's logo — one texture at full resolution (1024px); halving done by the renderer at draw time.
static SDL_Texture *g_logo_tex;
static int g_logo_px_w;

void launcher_logo_load(SDL_Renderer *ren) {
    int w = 0, h = 0;
    g_logo_tex = launcher_jpeg_texture(ren, logo_jpg, sizeof logo_jpg, 0, &w, &h);
    g_logo_px_w = w;
    // Write diagnostic to logo-debug.txt beside the exe
    if (FILE *f = fopen("logo-debug.txt", "w")) {
        fprintf(f, "jpg_size=%d stbi=%s tex=%p w=%d sdl_err=%s\n",
                (int)sizeof logo_jpg,
                g_logo_tex ? "ok" : "null",
                (void*)g_logo_tex, w,
                SDL_GetError());
        fclose(f);
    }
}

void launcher_logo_free(void) {
    if (g_logo_tex) SDL_DestroyTexture(g_logo_tex);
    g_logo_tex = nullptr;
    g_logo_px_w = 0;
}

// The port's chequered flag, drawn as before: only when the logo could not be decoded.
static void flag_logo(ImDrawList *dl, ImVec2 p, float size) {
    auto at = [&](float x, float y) { return ImVec2(p.x + x * size, p.y + y * size); };
    auto wave = [](float x) { return 0.045f * sinf(x * 2 * 3.14159265f * 1.1f); };
    ImU32 top = IM_COL32(36, 84, 196, 255), bottom = IM_COL32(18, 38, 110, 255);
    // the rounded square with its gradient: the gradient filled square, its corners cut by the background's colour
    // would show on a picture; so a rounded fill, then the gradient clipped inside its straight middle band
    float r = 0.18f;
    dl->AddRectFilled(at(0, 0), at(1, 1), top, r * size);
    dl->AddRectFilled(at(0, 0.5f), at(1, 1), bottom, r * size, ImDrawFlags_RoundCornersBottom);
    dl->AddRectFilledMultiColor(at(0, r), at(1, 1 - r), top, top, bottom, bottom);
    dl->AddRectFilled(at(0.24f, 0.16f), at(0.30f, 0.86f), IM_COL32(235, 235, 240, 255));
    const int kSteps = 6;
    for (int row = 0; row < 3; row++)
        for (int col = 0; col < 4; col++) {
            ImU32 c = (row + col) % 2 == 0 ? IM_COL32(250, 250, 250, 255) : IM_COL32(20, 20, 24, 255);
            for (int i = 0; i < kSteps; i++) {
                float f0 = (col + (float)i / kSteps) / 4, f1 = (col + (float)(i + 1) / kSteps) / 4;
                float x0 = 0.30f + 0.52f * f0, x1 = 0.30f + 0.52f * f1, y0 = 0.20f + row * 0.14f, y1 = y0 + 0.14f;
                dl->AddQuadFilled(at(x0, y0 + wave(x0)), at(x1 + 0.002f, y0 + wave(x1)), at(x1 + 0.002f, y1 + wave(x1)),
                                  at(x0, y1 + wave(x0)), c);
            }
        }
}


void launcher_logo(ImDrawList *dl, ImVec2 p, float size) {
    if (!g_logo_tex) {
        flag_logo(dl, p, size);
        return;
    }
    const float cut = 80.0f / 1024;
    // Use AddImage (no rounding) first to test if texture renders at all
    dl->AddImage((ImTextureID)(intptr_t)g_logo_tex,
                 ImVec2(p.x + cut * size, p.y + cut * size),
                 ImVec2(p.x + (1 - cut) * size, p.y + (1 - cut) * size));
}

float launcher_ease_out(float p) {
    p = fminf(1.0f, fmaxf(0.0f, p));
    return 1 - (1 - p) * (1 - p) * (1 - p);
}

// As Dusklight's start screen does: the elements come in one after the other.
float launcher_intro(double t0, int i) {
    if (t0 <= 0) return 1;
    return launcher_ease_out((float)((ImGui::GetTime() - t0 - 0.08 * i) / 0.35));
}

// One call fades whatever an element drew, its shapes and its text alike. The hit box stays put.
void launcher_intro_apply(ImDrawList *dl, int start, float k, float scale) {
    if (k >= 1) return;
    float dy = (1 - k) * 12 * scale;
    for (int i = start; i < dl->VtxBuffer.Size; i++) {
        ImDrawVert &v = dl->VtxBuffer[i];
        v.pos.y += dy;
        ImU32 a = (v.col >> IM_COL32_A_SHIFT) & 0xFF;
        v.col = (v.col & ~IM_COL32_A_MASK) | ((ImU32)(a * k) << IM_COL32_A_SHIFT);
    }
}

bool launcher_fade(ImDrawList *dl, float w, float h, ImU32 c, double t0, float secs) {
    float k = launcher_ease_out((float)((ImGui::GetTime() - t0) / secs));
    if (k >= 1) return false;
    dl->AddRectFilled(ImVec2(0, 0), ImVec2(w, h), (c & ~IM_COL32_A_MASK) | ((ImU32)(255 * (1 - k)) << IM_COL32_A_SHIFT));
    return true;
}
