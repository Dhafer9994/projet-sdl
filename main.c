#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include <stdio.h>
#include "header.h" // Assure-toi que les structs/fonctions y sont bien déclarés

int main()
{
image a;
    // Initialisation SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        printf("Erreur SDL: %s\n", SDL_GetError());
        return 1;
    }

    // Initialisation SDL_mixer
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Erreur Mix_OpenAudio: %s\n", Mix_GetError());
        return 1;
    }

    // Initialisation SDL_image
    if (!(IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) & (IMG_INIT_PNG | IMG_INIT_JPG))) {
        printf("Erreur IMG_Init: %s\n", IMG_GetError());
        return 1;
    }

    // Création de la fenêtre
    SDL_Surface *screen = SDL_SetVideoMode(736, 405, 32, SDL_HWSURFACE | SDL_DOUBLEBUF);
    SDL_WM_SetCaption("MiniMap & Collision SDL", NULL);

    // Chargement du masque pour collision parfaite
    SDL_Surface *masque = IMG_Load("backgroundmask.jpg");
    if (!masque) {
        printf("Erreur chargement masque: %s\n", IMG_GetError());
        return 1;
    }

    // Initialisation minimap
initbackground(&a);
SDL_BlitSurface(a.img,&a.pos2, screen, &a.pos1);

    minimap m;
    init_minimap(&m,1);

    // Position du joueur
    SDL_Rect joueur = {0, 0, 50, 50};

    // Camera (dans un vrai jeu scrolling, ici statique)
    SDL_Rect camera = {0, 0, 800, 600};

    // Plateforme pour collision bounding box
    SDL_Rect plateforme = {300, 100, 50, 50};

    // Boucle principale
    int continuer = 1;
    SDL_Event event;

    while (continuer)
    {
        // Gestion des événements
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                continuer = 0;
            else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym)
                {
                    case SDLK_RIGHT:
                        joueur.x += 5;
                        break;
                    case SDLK_LEFT:
                        joueur.x -= 5;
                        break;
                    case SDLK_UP:
                        joueur.y -= 5;
                        break;
                    case SDLK_DOWN:
                        joueur.y += 5;
                        break;
                }
            }
        }

    

        // Vérifier collision parfaite
        if (CollisionParfaite(masque, joueur)) {
            printf("Collision parfaite détectée !\n");
        }

        
        animerbackground(screen,joueur, plateforme);


        MAJMinimap(joueur, &m, camera, 20); 
        afficher(m, screen);

        SDL_Rect joueurDraw = joueur;
        SDL_FillRect(screen, &joueurDraw, SDL_MapRGB(screen->format, 255, 0, 0));

  
        SDL_FillRect(screen, &plateforme, SDL_MapRGB(screen->format, 0, 0, 255));

        SDL_Flip(screen);
        SDL_Delay(16); 
    }

 
    Liberer(&m);
    SDL_FreeSurface(masque);
    Mix_CloseAudio();
    IMG_Quit();
    SDL_Quit();

    return 0;
}
