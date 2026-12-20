#include "Platform.h"
#include <SDL.h>

#ifdef __ANDROID__
#include <unistd.h>

char* Platform_BasePath(void) {
    const char* dir = SDL_AndroidGetInternalStoragePath();
    if (!dir) return SDL_strdup("./");
    size_t n = SDL_strlen(dir) + 2;
    char* out = SDL_malloc(n);
    SDL_snprintf(out, n, "%s/", dir);
    return out;
}

void Platform_Init(void) {
    const char* dir = SDL_AndroidGetInternalStoragePath();
    if (dir) chdir(dir);
}
#else
char* Platform_BasePath(void) {
    char* p = SDL_GetBasePath();
    return p ? p : SDL_strdup("./");
}
void Platform_Init(void) {}
#endif
