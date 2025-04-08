#include <SDL/SDL.h> 
#include "header.h"
#include<SDL/SDL_mixer.h>
#include <SDL/SDL_image.h>
void init_minimap(minimap *m,int niveau)
{
	
    if (niveau==1)
    m->backg_img = IMG_Load("");
    else 
    {m->back_img = IMG_Load("");}
	
	m->player_img = IMG_Load("");

    m->pos_minimap.x = 0;
    m->pos_minimap.y = 0;
    m->pos_player.x = 0;
    m->pos_player.y = 0;
}


void MAJMinimap(SDL_Rect posJoueur, minimap *m, SDL_Rect camera, int redimensionnement)
{
    m->pos_player.x = (posJoueur.x + camera.x) * redimensionnement/100;
    m->pos_player.y = (posJoueur.y + camera.y) * redimensionnement/100;
}

void afficher (minimap m, SDL_Surface * screen)
{
	SDL_BlitSurface(m.back_img, NULL, screen, &m.pos_back);
	SDL_BlitSurface(m.player_img, NULL, screen, &m.pos_player);


}
void Liberer (minimap * m)
{
SDL_FreeSurface(m->back_img);
SDL_FreeSurface(m->player_img);
}

SDL_Surface *surf = IMG_load("mario.jpg");
SDL_Surface * surfM = IMG_load("backgroundMask.jpg");



SDL_Color GetPixel(SDL_Surface *pSurface,int x,int y)
{SDL_Color color;
 Uint32 col=0;
//Determine position
char* pPosition=(char* ) pSurface->pixels;
 pPosition+= (pSurface->pitch *y);
 pPosition+= (pSurface->format->BytesPerPixel *x);
memcpy(&col ,pPosition ,pSurface->format->BytesPerPixel);
//convertir color
SDL_GetRGB(col,pSurface->format, &color.r, &color.g, &color.b);
 return (color);
}

int CollisionParfaite(SDL_Surface *masque, SDL_Rect posJoueur) {
    SDL_Color obstacleColor;
    int collision ;

    SDL_Rect pos[8];
pos[0].x=pos_joueur.x;
pos[0].y=pos_joueur.y;

pos[1].x=pos_joueur.x+pos_joueur.w/2;
pos[1].y=pos_joueur.y;

pos[2].x=pos_joueur.x+pos_joueur.w;
pos[2].y=pos_joueur.y;

pos[3].x=pos_joueur.x;
pos[3].y=pos_joueur.y+pos_joueur.h/2;

pos[4].x=pos_joueur.x;
pos[4].y=pos_joueur.y+pos_joueur.h;

pos[5].x=pos_joueur.x+pos_joueur.w;
pos[5].y=pos_joueur.y+pos_joueur.h/2;

pos[6].x=pos_joueur.x+pos_joueur.w/2;
pos[6].y=pos_joueur.y+pos_joueur.h;

pos[7].x=pos_joueur.x+pos_joueur.w;
pos[7].y=pos_joueur.y+pos_joueur.h;

	collision=0;
    for (int i = 0; i < 8 && collision == 0; i++) {
        obstacleColor = GetPixel(masque, pos[i]);
        if (obstacleColor.r == 0 && obstacleColor.g == 0 && obstacleColor.b == 0) {
            collision = 1;
        }
    }

    return collision;
}

int collisionbb(SDL_Rect perso, SDL_Rect platforme)
{

if (
        perso.x + perso.w < platforme.x || perso.x > platforme.x + platforme.w || perso.y + perso.h < platforme.y || perso.y > platforme.y + platforme.h) {
        return 0; // Pas de collision
    } else 
        return 1; 
}
void jouerexplosion 

void animerbackground(SDL_Rect joueur, SDL_Rect platforme)
{
Mix_Chunk sonExplosion;
if(collisionbb(joueur,platforme)==1)
{
jouerexplosion(joueur.x,joueur.y);
sonExplosion= Mix_LoadWAV( "bruit dexplosion son.mp3" );
Mix_PlayChannel(-1, sonExplosion, 0);
}

}
