// main.c
#include <SDL/SDL.h>
#include "enigme2.h"

int main(int argc, char *argv[]) {
    SDL_Surface *screen = NULL;
    Enigme2 enigme;
    int done = 0;
    SDL_Event event;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) return 1;

    screen = SDL_SetVideoMode(1920, 1080, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (!screen) return 1;

    if (initEnigme2(&enigme, screen) < 0) return 1;

    while (!done) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    done = 1;
                    break;
                case SDL_MOUSEBUTTONDOWN:
                    if (event.button.button == SDL_BUTTON_LEFT)
                        handleMouseClick(&enigme, event.button.x, event.button.y, SDL_MOUSEBUTTONDOWN);
                    break;
                case SDL_MOUSEBUTTONUP:
                    if (event.button.button == SDL_BUTTON_LEFT)
                        handleMouseClick(&enigme, event.button.x, event.button.y, SDL_MOUSEBUTTONUP);
                    break;
                case SDL_MOUSEMOTION:
                    if (enigme.selectedPiece != -1) {
                        enigme.mouseX = event.motion.x;
                        enigme.mouseY = event.motion.y;
                    }
                    break;
            }
        }
        updateEnigme2(&enigme);
        renderEnigme2(&enigme, screen);
        SDL_Flip(screen);
        if (enigme.solved || enigme.gameOver) done = 1;
        SDL_Delay(16);
    }
    freeEnigme2(&enigme);
    SDL_Quit();
    return 0;
}


