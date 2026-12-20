#ifndef ZUMA_PLATFORM_H
#define ZUMA_PLATFORM_H

/* Returns a malloc'd (SDL_free-able) directory path with trailing separator
 * where the game's `content` files live. On Android this is the app's
 * internal storage, where ZumaActivity extracts the APK assets on first run. */
char* Platform_BasePath(void);

/* Call once at startup: makes settings.txt / progress.bin land in a writable dir. */
void Platform_Init(void);

#endif
