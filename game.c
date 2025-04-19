#include "game.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>


void initEnnemi(Ennemi *e, int niveau, int x, int y) {
    
    if (niveau == LEVEL1) {
        e->sprite = IMG_Load("ennemi1.png");
    } else {
        e->sprite = IMG_Load("ennemi2.png");

    if (e->sprite == NULL) {
        printf("Erreur chargement sprite ennemi\n");
        e->position.w = 0;
        e->position.h = 0;
        return;
    }}

   
    e->position.x = x;
    e->position.y = y;
    e->position.w = e->sprite->w / NB_FRAMES;
    e->position.h = e->sprite->h / NB_FRAMES;

  
    e->frame.x = 0;
    e->frame.y = 0;
    e->frame.w = e->sprite->w / NB_FRAMES;
    e->frame.h = e->sprite->h / NB_FRAMES;

    
    e->direction = rand() % 2;
    e->niveau = niveau;
    e->etat = VIVANT;
    e->vie = 100;
}

void initEntiteSecondaire(EntiteSecondaire *es, int type, int x, int y) {
 
    es->sprite = IMG_Load("es.png");

    if (es->sprite == NULL) {
        printf("Erreur chargement sprite entite\n");
        es->position.w = 0;
        es->position.h = 0;
        return;
    }

  
    es->position.x = x;
    es->position.y = y;
    es->position.w = es->sprite->w;
    es->position.h = es->sprite->h;

   es->direction = DROITE;
}

void deplacerEnnemi(Ennemi *e) {
    int deplacement;
    
    if (e->niveau == LEVEL1) {
        deplacement = (rand() % 5) + 1;
        
        if (e->direction == DROITE) {
            e->position.x += deplacement;
            if (e->position.x > SCREEN_WIDTH - e->position.w) {
                e->direction = GAUCHE;
            }
        } else {
            e->position.x -= deplacement;
            if (e->position.x < 0) {
                e->direction = DROITE;
            }
        }
    } 
    else {
        static float angle = 0.0f;
        angle += 0.05f;
        
        e->position.x += (int)(3 * cos(angle));
        e->position.y += (int)(2 * sin(angle));
        
        if (e->position.x < 0) e->position.x = 0;
        if (e->position.x > SCREEN_WIDTH - e->position.w) e->position.x = SCREEN_WIDTH - e->position.w;
        if (e->position.y < 0) e->position.y = 0;
        if (e->position.y > SCREEN_HEIGHT - e->position.h) e->position.y = SCREEN_HEIGHT - e->position.h;
    }
}

void deplacerEntite(EntiteSecondaire *es) {
    const int vitesse = 3;
    
    if (es->direction == DROITE) {
        es->position.x += vitesse;
        if (es->position.x > SCREEN_WIDTH - es->position.w) {
            es->direction = GAUCHE;
        }
    } 
    else {
        es->position.x -= vitesse;
        if (es->position.x < 0) {
            es->direction = DROITE;
        }
    }
}

void updateFrame(Ennemi *e, int ligne) {
    e->frame.x += e->frame.w;
    
    if (e->frame.x >= NB_FRAMES * e->frame.w) {
        e->frame.x = 0;
    }
    
    e->frame.y = ligne * e->frame.h;
}

void animerEnnemi(Ennemi *e) {
    int ligne;
    
    switch(e->etat) {
        case VIVANT:
            ligne = e->direction;
            break;
        case BLESSE:
            ligne = 2;
            break;
        case NEUTRALISE:
            ligne = 3;
            e->frame.x = 0;
            e->frame.y = ligne * e->frame.h;
            return;
    }
    
    updateFrame(e, ligne);
}

int checkCollision(SDL_Rect a, SDL_Rect b) {
    if (a.x + a.w < b.x || a.x > b.x + b.w ||
        a.y + a.h < b.y || a.y > b.y + b.h) {
        return 0;
    }
    return 1;
}

void updateSanteEnnemi(Ennemi *e) {
    if (e->vie <= 0) {
        e->etat = NEUTRALISE;
        e->vie = 0;
    } 
    else if (e->vie < 50) {
        e->etat = BLESSE;
    } 
    else {
        e->etat = VIVANT;
    }
}

void afficherBarreVie(SDL_Surface *ecran, Ennemi e) {
    SDL_Rect contour = {
        e.position.x,           
        e.position.y - 10,       
        e.position.w,            
        5                        
    };

    SDL_Rect vie = {
        e.position.x,            
        e.position.y - 10,      
        (e.position.w * e.vie) / 100, 
        5                        
    };

    Uint32 couleur;
    if (e.vie > 50) {
        couleur = SDL_MapRGB(ecran->format, 0, 255, 0);
    } else {
        couleur = SDL_MapRGB(ecran->format, 255, 0, 0);
    }

    SDL_FillRect(ecran, &contour, SDL_MapRGB(ecran->format, 255, 255, 255));
    SDL_FillRect(ecran, &vie, couleur);
}
