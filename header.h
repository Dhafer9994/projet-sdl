#ifndef	HEADER_H
#define HEADER_H
typedef struct {
    SDL_Surface *back_img;
    SDL_Rect pos_back;
    SDL_Surface *player_img;
    SDL_Rect pos_player;
} minimap;


void init_minimap(minimap *m);
void MAJMinimap(SDL_Rect posJoueur, MiniMap *m, SDL_Rect camera, int redimensionnement);
void afficher (minimap m, SDL_Surface * screen);
void Liberer (minimap * m);
SDL_Color GetPixel(SDL_Surface *pSurface,int x,int y);
int CollisionParfaite(SDL_Surface *masque, SDL_Rect posJoueur);
int collisionbb(SDL_Rect perso, SDL_Rect platforme);
void animerbackground(SDL_Rect joueur, SDL_Rect platforme);
#endif
