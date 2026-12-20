#include "TouchControls.h"
#include <math.h>

#define LW 1280.0f
#define LH 720.0f
#define AIM_SENS 1.7f          /* logical px moved per logical px of finger travel */
#define TAP_MAX_MS 200
#define TAP_MAX_TRAVEL 18.0f

typedef struct { float x, y, r; } Btn;
static const Btn BTN_FIRE = { LW - 130.0f, LH - 130.0f, 95.0f };
/* HUD MENU button (top right), tapped directly */
static const float MENU_X0 = 1110.0f, MENU_X1 = 1270.0f, MENU_Y0 = 0.0f, MENU_Y1 = 70.0f;
static const Btn BTN_SWAP = { LW - 305.0f, LH -  90.0f, 60.0f };

static SDL_Renderer* g_r = NULL;
static bool g_active = false;
static float g_vx = LW / 2, g_vy = LH * 0.25f; /* start above the frog, not on it */

static bool g_aimDown = false;
static SDL_FingerID g_aimId = 0;
static float g_lastX, g_lastY, g_travel;
static Uint32 g_t0;

static bool ToLogical(const SDL_TouchFingerEvent* f, float* lx, float* ly) {
    if (!g_r) return false;
    int ww, wh;
    SDL_GetWindowSize(SDL_RenderGetWindow(g_r), &ww, &wh);
    SDL_RenderWindowToLogical(g_r, f->x * ww, f->y * wh, lx, ly);
    return true;
}

static bool InBtn(const Btn* b, float x, float y) {
    float dx = x - b->x, dy = y - b->y;
    float r = b->r * 1.15f; /* a bit forgiving */
    return dx * dx + dy * dy <= r * r;
}

static float Clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

void TouchControls_SetActive(SDL_Renderer* r, bool active) {
    g_r = r;
    if (active == g_active) return;
    g_active = active;
    g_aimDown = false;
    if (active) g_vx = LW / 2, g_vy = LH * 0.25f;
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, active ? "0" : "1");
}

bool TouchControls_IsActive(void) { return g_active; }

bool TouchControls_IsTouchMouseEvent(const SDL_Event* e) {
    switch (e->type) {
    case SDL_MOUSEMOTION:     return e->motion.which == SDL_TOUCH_MOUSEID;
    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP:   return e->button.which == SDL_TOUCH_MOUSEID;
    default:                  return false;
    }
}

int TouchControls_HandleEvent(const SDL_Event* e) {
    if (!g_active) return 0;
    float lx, ly;

    switch (e->type) {
    case SDL_FINGERDOWN:
        if (!ToLogical(&e->tfinger, &lx, &ly)) return 0;
        if (InBtn(&BTN_FIRE, lx, ly)) return 1;
        if (InBtn(&BTN_SWAP, lx, ly)) return 2;
        if (lx >= MENU_X0 && lx <= MENU_X1 && ly >= MENU_Y0 && ly <= MENU_Y1) return 3;
        if (!g_aimDown) {
            g_aimDown = true; g_aimId = e->tfinger.fingerId;
            g_lastX = lx; g_lastY = ly; g_travel = 0; g_t0 = SDL_GetTicks();
        }
        break;

    case SDL_FINGERMOTION:
        if (g_aimDown && e->tfinger.fingerId == g_aimId && ToLogical(&e->tfinger, &lx, &ly)) {
            float dx = lx - g_lastX, dy = ly - g_lastY;
            g_lastX = lx; g_lastY = ly;
            g_travel += fabsf(dx) + fabsf(dy);
            g_vx = Clampf(g_vx + dx * AIM_SENS, 0, LW - 1);
            g_vy = Clampf(g_vy + dy * AIM_SENS, 0, LH - 1);
        }
        break;

    case SDL_FINGERUP:
        if (g_aimDown && e->tfinger.fingerId == g_aimId) {
            g_aimDown = false;
            if (SDL_GetTicks() - g_t0 < TAP_MAX_MS && g_travel < TAP_MAX_TRAVEL) return 1;
        }
        break;
    }
    return 0;
}

void TouchControls_GetCursor(int* x, int* y) { *x = (int)g_vx; *y = (int)g_vy; }

static void FillCircle(SDL_Renderer* r, float cx, float cy, float rad) {
    for (int dy = (int)-rad; dy <= (int)rad; dy++) {
        float w = sqrtf(rad * rad - (float)(dy * dy));
        SDL_RenderDrawLine(r, (int)(cx - w), (int)(cy + dy), (int)(cx + w), (int)(cy + dy));
    }
}

static void RingCircle(SDL_Renderer* r, float cx, float cy, float rad) {
    for (int i = 0; i < 64; i++) {
        float a0 = i * 6.2831853f / 64, a1 = (i + 1) * 6.2831853f / 64;
        SDL_RenderDrawLine(r, (int)(cx + cosf(a0) * rad), (int)(cy + sinf(a0) * rad),
                              (int)(cx + cosf(a1) * rad), (int)(cy + sinf(a1) * rad));
    }
}

void TouchControls_Draw(SDL_Renderer* r) {
    if (!g_active) return;
    SDL_BlendMode old; SDL_GetRenderDrawBlendMode(r, &old);
    Uint8 or_, og, ob, oa; SDL_GetRenderDrawColor(r, &or_, &og, &ob, &oa);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

    /* FIRE */
    SDL_SetRenderDrawColor(r, 255, 140, 30, 85);  FillCircle(r, BTN_FIRE.x, BTN_FIRE.y, BTN_FIRE.r);
    SDL_SetRenderDrawColor(r, 255, 220, 150, 190); RingCircle(r, BTN_FIRE.x, BTN_FIRE.y, BTN_FIRE.r);
    RingCircle(r, BTN_FIRE.x, BTN_FIRE.y, BTN_FIRE.r * 0.35f);

    /* SWAP: two arrows */
    SDL_SetRenderDrawColor(r, 90, 200, 255, 85);   FillCircle(r, BTN_SWAP.x, BTN_SWAP.y, BTN_SWAP.r);
    SDL_SetRenderDrawColor(r, 200, 240, 255, 190); RingCircle(r, BTN_SWAP.x, BTN_SWAP.y, BTN_SWAP.r);
    {
        int cx = (int)BTN_SWAP.x, cy = (int)BTN_SWAP.y;
        SDL_RenderDrawLine(r, cx - 28, cy - 12, cx + 28, cy - 12);
        SDL_RenderDrawLine(r, cx + 28, cy - 12, cx + 16, cy - 22);
        SDL_RenderDrawLine(r, cx + 28, cy - 12, cx + 16, cy -  2);
        SDL_RenderDrawLine(r, cx + 28, cy + 12, cx - 28, cy + 12);
        SDL_RenderDrawLine(r, cx - 28, cy + 12, cx - 16, cy +  2);
        SDL_RenderDrawLine(r, cx - 28, cy + 12, cx - 16, cy + 22);
    }

    /* crosshair */
    SDL_SetRenderDrawColor(r, 255, 255, 255, 220);
    int x = (int)g_vx, y = (int)g_vy;
    RingCircle(r, x, y, 14);
    SDL_RenderDrawLine(r, x - 22, y, x - 8, y); SDL_RenderDrawLine(r, x + 8, y, x + 22, y);
    SDL_RenderDrawLine(r, x, y - 22, x, y - 8); SDL_RenderDrawLine(r, x, y + 8, x, y + 22);

    SDL_SetRenderDrawColor(r, or_, og, ob, oa);
    SDL_SetRenderDrawBlendMode(r, old);
}
