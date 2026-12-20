#include <SDL.h> /* maps main -> SDL_main (needed on Android) */
#include "Application.h"
#include "platform/Platform.h"

int main(int argc, char ** args) {
    (void)argc; (void)args;
    Platform_Init();
    return ApplicationZuma_Start();
}
