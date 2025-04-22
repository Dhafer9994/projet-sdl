#ifndef	HEADER_H
#define HEADER_H
typedef struct {
    SDL_Surface *back_img;
    SDL_Rect pos_back;
    SDL_Surface *player_img;
    SDL_Rect pos_player;
} minimap;
struct image {
SDL_Rect pos1;
SDL_Rect pos2;
SDL_Surface *img;};
typedef struct image image;

void init_minimap(minimap *m,int niveau);
void MAJMinimap(SDL_Rect posJoueur, minimap *m, SDL_Rect camera, int redimensionnement);
void afficher (minimap m, SDL_Surface * screen);
void Liberer (minimap * m);
void initbackground(image *a,int niveau);
SDL_Color GetPixel(SDL_Surface *pSurface,int x,int y);
int CollisionParfaite(SDL_Surface *masque, SDL_Rect pos_joueur);
int collisionbb(SDL_Rect perso, SDL_Rect platforme);
void jouerexplosion(SDL_Surface *screen, int x, int y);
void animerbackground(SDL_Surface *screen,SDL_Rect joueur, SDL_Rect platforme);
#endif
