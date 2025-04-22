#include <SDL/SDL.h> 
#include <SDL/SDL_image.h>
#include <SDL/SDL_mixer.h>
#include "header.h"

void init_minimap(minimap *m, int niveau)
{
    m->player_img = IMG_Load("mario5.png");
    if (!m->player_img) {
        printf("Erreur chargement mario2.png : %s\n", IMG_GetError());
    }

    if (niveau ==1)
        m->back_img = IMG_Load("mini.jpg");
    else 
        m->back_img = IMG_Load("image1.png");

    if (!m->back_img) {
        printf("Erreur chargement image fond minimap : %s\n", IMG_GetError());
    }

    m->pos_back.x = 589;
    m->pos_back.y = 0;

    int back_width = m->back_img->w;
    m->pos_player.x = m->pos_back.x + back_width - m->player_img->w;
    m->pos_player.y = 0;
}

void initbackground(image *a,int niveau)
{	if (niveau ==1){
    a->img = IMG_Load("level1.jpg");}
else 
	 a->img = IMG_Load("image.png");

    if (!a->img) return;

    a->pos1.x = 0;
    a->pos1.y = 0;
    a->pos1.w = 736;
    a->pos1.h = 405;

    a->pos2 = a->pos1;
}

void MAJMinimap(SDL_Rect posJoueur, minimap *m, SDL_Rect camera, int redimensionnement)
{
    m->pos_player.x = m->pos_back.x + ((posJoueur.x + camera.x) * redimensionnement / 100);
    m->pos_player.y = m->pos_back.y + ((posJoueur.y + camera.y) * redimensionnement / 100) - 5; // 🟢 Encore plus haut
}

void afficher(minimap m, SDL_Surface *screen)
{
    SDL_BlitSurface(m.back_img, NULL, screen, &m.pos_back);
    SDL_BlitSurface(m.player_img, NULL, screen, &m.pos_player);
}

void Liberer(minimap *m)
{
    SDL_FreeSurface(m->back_img);
    SDL_FreeSurface(m->player_img);
}

SDL_Color GetPixel(SDL_Surface *pSurface, int x, int y)
{
    SDL_Color color;
    Uint32 col = 0;
    char* pPosition = (char*)pSurface->pixels;
    pPosition += (pSurface->pitch * y);
    pPosition += (pSurface->format->BytesPerPixel * x);
    memcpy(&col, pPosition, pSurface->format->BytesPerPixel);
    SDL_GetRGB(col, pSurface->format, &color.r, &color.g, &color.b);
    return color;
}

int CollisionParfaite(SDL_Surface *masque, SDL_Rect pos_joueur)
{
    SDL_Color obstacleColor;
    int collision = 0;

    SDL_Rect pos[8] = {
        {pos_joueur.x, pos_joueur.y},
        {pos_joueur.x + pos_joueur.w / 2, pos_joueur.y},
        {pos_joueur.x + pos_joueur.w, pos_joueur.y},
        {pos_joueur.x, pos_joueur.y + pos_joueur.h / 2},
        {pos_joueur.x, pos_joueur.y + pos_joueur.h},
        {pos_joueur.x + pos_joueur.w, pos_joueur.y + pos_joueur.h / 2},
        {pos_joueur.x + pos_joueur.w / 2, pos_joueur.y + pos_joueur.h},
        {pos_joueur.x + pos_joueur.w, pos_joueur.y + pos_joueur.h}
    };

    for (int i = 0; i < 8 && collision == 0; i++) {
        obstacleColor = GetPixel(masque, pos[i].x, pos[i].y);
        if (obstacleColor.r == 0 && obstacleColor.g == 0 && obstacleColor.b == 0) {
            collision = 1;
        }
    }

    return collision;
}

int collisionbb(SDL_Rect perso, SDL_Rect platforme)
{
    if (perso.x + perso.w < platforme.x || perso.x > platforme.x + platforme.w ||
        perso.y + perso.h < platforme.y || perso.y > platforme.y + platforme.h)
        return 0;
    else
        return 1;
}

void jouerexplosion(SDL_Surface *screen, int x, int y)
{
    Mix_Chunk *sonExplosion = Mix_LoadWAV("explosion.wav");
    if (!sonExplosion) {
        printf("Erreur chargement son : %s\n", Mix_GetError());
        return;
    }

    Mix_PlayChannel(-1,sonExplosion, 0);

    SDL_Surface *image = NULL;
    SDL_Rect pos = {x, y};
    char filename[50];


    for (int i = 1; i <= 4; i++) {
        snprintf(filename, sizeof(filename), "sprite%d.png", i);
        image = IMG_Load(filename);
        if (!image) {
            printf("Erreur chargement %s : %s\n", filename, IMG_GetError());
            continue;
        }
	
        SDL_BlitSurface(image, NULL, screen, &pos);
        SDL_Delay(50);
        SDL_FreeSurface(image);
    }

    Mix_FreeChunk(sonExplosion);
}

void animerbackground(SDL_Surface *screen, SDL_Rect joueur, SDL_Rect platforme)
{
    if (collisionbb(joueur, platforme)) {
        jouerexplosion(screen, joueur.x, joueur.y);
    }
}

