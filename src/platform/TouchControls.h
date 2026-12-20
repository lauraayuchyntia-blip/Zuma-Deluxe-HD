#ifndef ZUMA_TOUCH_CONTROLS_H
#define ZUMA_TOUCH_CONTROLS_H

#include <SDL.h>
#include <stdbool.h>

/* In-game touch scheme (so the finger never covers the playfield):
 *  - drag anywhere        : moves the aim crosshair RELATIVELY (touchpad style)
 *  - quick tap            : shoot
 *  - FIRE button (bottom right) : shoot,  SWAP button : swap frog balls
 * Menus keep the default "tap = click at that spot" behaviour. */

/* active=true while in a level; false in menus. Toggles SDL's touch->mouse emulation. */
void TouchControls_SetActive(SDL_Renderer* r, bool active);
bool TouchControls_IsActive(void);

/* True for mouse events that SDL synthesised from a finger (must be ignored while active). */
bool TouchControls_IsTouchMouseEvent(const SDL_Event* e);

/* Feed every SDL event. Returns 0 (nothing), 1 (shoot), 2 (swap) or 3 (open HUD menu). */
int  TouchControls_HandleEvent(const SDL_Event* e);

/* Aim position in the game's 1280x720 logical coordinates. */
void TouchControls_GetCursor(int* x, int* y);

/* Draw crosshair + buttons (call after the game frame, before RenderPresent). */
void TouchControls_Draw(SDL_Renderer* r);

#endif
