#include "image.h"
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>
#include <stdio.h>
#include <math.h>

void initBackground(Background *bg) {
    bg->image = IMG_Load("backG.png");
    if (bg->image == NULL) {
        printf("Unable to load background: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Set camera size (half the screen)
    bg->camera1.x = 0;
    bg->camera1.y = 0;
    bg->camera1.w = SCREEN_WIDTH;
    bg->camera1.h = SCREEN_HEIGHT / 2;

    bg->camera2.x = 0;
    bg->camera2.y = SCREEN_HEIGHT / 2;
    bg->camera2.w = SCREEN_WIDTH ;
    bg->camera2.h = SCREEN_HEIGHT / 2;

    // Set screen position (left and right halves)
    bg->posEcran1.x = 0;
    bg->posEcran1.y = 0;

    bg->posEcran2.x = 0;
    bg->posEcran2.y = SCREEN_HEIGHT / 2;
}
void initBackground1(Background *bg) {
    bg->image = IMG_Load("level2.png");
    if (bg->image == NULL) {
        printf("Unable to load background: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Set camera size (half the screen)
    bg->camera1.x = 0;
    bg->camera1.y = 0;
    bg->camera1.w = SCREEN_WIDTH;
    bg->camera1.h = SCREEN_HEIGHT / 2;

    bg->camera2.x = 0;
    bg->camera2.y = SCREEN_HEIGHT / 2;
    bg->camera2.w = SCREEN_WIDTH ;
    bg->camera2.h = SCREEN_HEIGHT / 2;

    // Set screen position (left and right halves)
    bg->posEcran1.x = 0;
    bg->posEcran1.y = 0;

    bg->posEcran2.x = 0;
    bg->posEcran2.y = SCREEN_HEIGHT / 2;
}

void scrollBackground(Background *bg, int dx1, int dx2) {
    // Scroll camera1 (player 1)
    bg->camera1.x += dx1;
    if (bg->camera1.x < 0)
        bg->camera1.x = 0;
    if (bg->camera1.x > bg->image->w - bg->camera1.w)
        bg->camera1.x = bg->image->w - bg->camera1.w;

    // Scroll camera2 (player 2)
    bg->camera2.x += dx2;
    if (bg->camera2.x < 0)
        bg->camera2.x = 0;
    if (bg->camera2.x > bg->image->w - bg->camera2.w)
        bg->camera2.x = bg->image->w - bg->camera2.w;
}
void displayBackground(Background bg, SDL_Surface *screen) {
    SDL_BlitSurface(bg.image, &bg.camera1, screen, &bg.posEcran1);
    SDL_BlitSurface(bg.image, &bg.camera2, screen, &bg.posEcran2);
}


void initDangerSign(DangerSign *sign, const char *imagePath,int f,int fc) {
    sign->image = IMG_Load(imagePath);
    if (!sign->image) {
        printf("Error loading danger sign: %s\n", IMG_GetError());
    }
    sign->position.x = f;
    sign->position.y = fc; // Position en haut de l'écran
}

void renderDangerSign(SDL_Surface *screen, DangerSign *sign) {
    SDL_BlitSurface(sign->image, NULL, screen, &sign->position);
}

void initGameTime(GameTime *gameTime) {
    gameTime->startTime = SDL_GetTicks();
}

Uint32 getElapsedTime(GameTime *gameTime) {
    return SDL_GetTicks() - gameTime->startTime;
}

void renderGameTimeSplit(SDL_Surface *screen, GameTime *gameTime, TTF_Font *font, SDL_Rect posEcran) {
    char timeText[20];
    sprintf(timeText, "Time: %u s", getElapsedTime(gameTime) / 1000);
    SDL_Color textColor = {255, 255, 255};
    SDL_Surface *textSurface = TTF_RenderText_Solid(font, timeText, textColor);
    if (textSurface) {
        SDL_Rect textPosition = {posEcran.x + 20, posEcran.y + 20}; // Adjusted to screen half
        SDL_BlitSurface(textSurface, NULL, screen, &textPosition);
        SDL_FreeSurface(textSurface);
    }
}

void showGuideWindow() {
    printf("Guide: Use arrow keys to scroll, G to show this guide.\n");
}

void addCloud(int *cloudCount, const char *imagePath, Cloud **clouds, int direction) {
    (*cloudCount)++;
    *clouds = realloc(*clouds, (*cloudCount) * sizeof(Cloud));
    if (!*clouds) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    Cloud *newCloud = &(*clouds)[*cloudCount - 1];

    // If moving right → Spawn on the right side
    if (direction > 0) {
        newCloud->x = SCREEN_WIDTH+100 + (rand() % 100);
    }
    // If moving left → Spawn on the left side
    else {
        newCloud->x = -300 + (rand() % 200);
    }

    newCloud->y =-30;
    newCloud->speed = 2 + rand() % 3;
    newCloud->image = IMG_Load(imagePath);

    if (!newCloud->image) {
        printf("Failed to load cloud image: %s\n", IMG_GetError());
    }
}
void addCloud1(int *cloudCount, const char *imagePath, Cloud **clouds, int direction) {
    (*cloudCount)++;
    *clouds = realloc(*clouds, (*cloudCount) * sizeof(Cloud));
    if (!*clouds) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    Cloud *newCloud = &(*clouds)[*cloudCount - 1];

    // If moving right → Spawn on the right side
    if (direction > 0) {
        newCloud->x = SCREEN_WIDTH+100 + (rand() % 100);
    }
    // If moving left → Spawn on the left side
    else {
        newCloud->x = -300 + (rand() % 200);
    }

    newCloud->y =650;
    newCloud->speed = 2 + rand() % 3;
    newCloud->image = IMG_Load(imagePath);

    if (!newCloud->image) {
        printf("Failed to load cloud image: %s\n", IMG_GetError());
    }
}
// Function to remove clouds that go off-screen
void removeOffscreenClouds(Cloud **clouds, int *cloudCount) {
    int newCount = 0;
    
    for (int i = 0; i < *cloudCount; i++) {
        if ((*clouds)[i].x >= -100 && (*clouds)[i].x <= SCREEN_WIDTH + 100) {
           (*clouds)[newCount] = (*clouds)[i];
           newCount ++;  // Keep valid clouds
        } else {
            SDL_FreeSurface((*clouds)[i].image);  // Delete offscreen clouds
        }
    }

    *cloudCount = newCount;
    *clouds = realloc(*clouds, newCount * sizeof(Cloud));
     if (*clouds == NULL && newCount >0){
      printf("Memory reallocation failed");
      exit(1);
}
}

// Update cloud positions
void updateClouds(int direction,Cloud **clouds, int *cloudCount,Cloud **c, int *cCount,const char *imagePath) {
    // Move normal clouds
    for (int i = 0; i < *cloudCount; i++) {
        (*clouds)[i].x += direction * (*clouds)[i].speed;
    }

    // Move mirrored clouds
    for (int i = 0; i < *cCount; i++) {
        (*c)[i].x += direction * (*c)[i].speed;
    }
        
    // Remove offscreen clouds
     removeOffscreenClouds(clouds, cloudCount);
     removeOffscreenClouds(c, cCount);

      // Randomly add new clouds
    if (rand() % 10 < 2) {
        if (direction > 0) {
            addCloud(cloudCount, imagePath, clouds, direction);
        } else {
            addCloud(cCount, imagePath, c, direction);
        }
    }

    
}
// Render clouds
void displayClouds(SDL_Surface *screen, Cloud *clouds, int num, SDL_Rect camera, SDL_Rect posEcran) {
    for (int i = 0; i < num; i++) {
        SDL_Rect cloudPosScreen;
        cloudPosScreen.x = clouds[i].x - camera.x;
        cloudPosScreen.y = clouds[i].y - camera.y;

        SDL_BlitSurface(clouds[i].image, NULL, screen, &cloudPosScreen);
    }
}

void initPlatform(Platform *platform, int x, int y, const char *imagePath) {
    platform->x = x;
    platform->y = y;
    platform->image = IMG_Load(imagePath);
   
    if (!platform->image) {
        printf("Failed to load platform image: %s\n", IMG_GetError());
    }
    else {
   platform->width = platform->image->w;
    platform->height = platform->image->h;}		
}
void movePlatforms(int direction,int numPlatforms,Platform *platforms) {
    for (int i = 0; i < numPlatforms; i++) {
        platforms[i].x += direction * 5;  // Move left or right
    }
}

void displayPlatforms(SDL_Surface *screen, Platform *platforms, int num, SDL_Rect camera, SDL_Rect posEcran) {
    for (int i = 0; i < num; i++) {
        SDL_Rect platPosScreen;
        platPosScreen.x = platforms[i].x - camera.x;
        platPosScreen.y = platforms[i].y - camera.y;

        SDL_BlitSurface(platforms[i].image, NULL, screen, &platPosScreen);
    }
}

void displaibackGround(Background bg,SDL_Surface *screen){
            SDL_BlitSurface(bg.image,&bg.camera1, screen,&bg.posEcran1);
     }
void scrollBackground_(Background *bg, int dx, int dy) {
    bg->camera1.x += dx;
    bg->camera1.y += dy;

    // Optional: Clamp to prevent scrolling beyond limits
    if (bg->camera1.x < 0) bg->camera1.x = 0;
    if (bg->camera1.y < 0) bg->camera1.y = 0;



bg->camera2.x += dx;
    bg->camera2.y += dy;

    // Optional: Clamp to prevent scrolling beyond limits
    if (bg->camera2.x < 0) bg->camera2.x = 0;
    if (bg->camera2.y < 0) bg->camera2.y = 0;


    // You can add max bounds check depending on your background image size
    // Example: if (bg->camera1.x > bg->image->w - SCREEN_WIDTH) bg->camera1.x = bg->image->w - SCREEN_WIDTH;
}

void scrollBackgroundSplit(Background *bg, int dx1, int dy1, int dx2, int dy2) {
    // Move camera1 (Player 1 / top screen)
    bg->camera1.x += dx1;
    bg->camera1.y += dy1;

    // Clamp camera1 (top half)
    if (bg->camera1.x < 0) bg->camera1.x = 0;
    if (bg->camera1.y < 0) bg->camera1.y = 0;
    if (bg->camera1.x + bg->camera1.w > bg->image->w)
        bg->camera1.x = bg->image->w - bg->camera1.w;
    if (bg->camera1.y + bg->camera1.h > bg->image->h / 2)  // clamp to top half
        bg->camera1.y = (bg->image->h / 2) - bg->camera1.h;

    // Move camera2 (Player 2 / bottom screen)
    bg->camera2.x += dx2;
    bg->camera2.y += dy2;

    // Clamp camera2 (bottom half)
    if (bg->camera2.x < 0) bg->camera2.x = 0;
    if (bg->camera2.y < bg->image->h / 2)  // don't scroll above the split
        bg->camera2.y = bg->image->h / 2;
    if (bg->camera2.x + bg->camera2.w > bg->image->w)
        bg->camera2.x = bg->image->w - bg->camera2.w;
    if (bg->camera2.y + bg->camera2.h > bg->image->h)

        bg->camera2.y = bg->image->h - bg->camera2.h;
}

void initBackgroundNormal(Background *bg) {
    bg->image = IMG_Load("backG.png");
    if (!bg->image) {
        printf("Failed to load background: %s\n", IMG_GetError());
        // failure
    }

    // Initialize the camera to cover the full screen
    bg->camera1.x = 0;
    bg->camera1.y = 0;
    bg->camera1.w = SCREEN_WIDTH;
    bg->camera1.h = SCREEN_HEIGHT;

    // Position to draw the background on the screen
    bg->posEcran1.x = 0;
    bg->posEcran1.y = 0;

     // success
}

void scrollBackgroundNormal(Background *bg, int speed, int speed1) {
    // Move camera1 horizontally
    bg->camera1.x += speed;

    // Move camera1 vertically
    bg->camera1.y += speed1;

    // Prevent scrolling past the background edges horizontally
    if (bg->camera1.x < 0) {
        bg->camera1.x = 0;
    } else if (bg->camera1.x + SCREEN_WIDTH > bg->image->w) {
        bg->camera1.x = bg->image->w - SCREEN_WIDTH;
    }

    
}
void initHole(Hole *h, int x, int y) {
    char filename[50];

    for (int i = 0; i < 8; i++) {
        sprintf(filename, "hole_%d.png", i); // Example: hole_0.png to hole_7.png
        h->frames[i] = IMG_Load(filename);

        if (!h->frames[i]) {
            printf("Failed to load %s: %s\n", filename, IMG_GetError());
        }
    }

    h->position.x = x;
    h->position.y = y;
    h->position.w = h->frames[0]->w;
    h->position.h = h->frames[0]->h;

    h->frame = 0;
    h->frameCount = 8;
    h->frameTimer = 0;
    h->frameDelay = 6; // Higher = slower animation
}
void animateHole(Hole *h) {
    h->frameTimer++;

    if (h->frameTimer >= h->frameDelay) {
        h->frame++;
        if (h->frame >= h->frameCount)
            h->frame = 0;

        h->frameTimer = 0;
    }
}
void renderHole(Hole *h, SDL_Surface *screen) {
    SDL_BlitSurface(h->frames[h->frame], NULL, screen, &h->position);
}
void show_congratulations(SDL_Surface* screen)
{
    // Fill background with dark blue
    SDL_FillRect(screen, NULL, SDL_MapRGB(screen->format, 10, 10, 50));

    // Load font
    TTF_Font *font = TTF_OpenFont("anas.ttf", 40);
    if (!font) {
        printf("Font load error: %s\n", TTF_GetError());
        return;
    }

    SDL_Color textColor = {255, 215, 0}; // Gold color

    SDL_Surface *text1 = TTF_RenderText_Blended(font, "CONGRATULATIONS", textColor);
    SDL_Surface *text2 = TTF_RenderText_Blended(font, "YOU HAVE COMPLETED LEVEL 1", textColor);
    SDL_Surface *text3 = TTF_RenderText_Blended(font, "PRESS ENTER TO CONTINUE", textColor);

    int x = (screen->w - text1->w) / 2;
    int y = screen->h / 4;

    SDL_Rect pos = {x, y};
    SDL_BlitSurface(text1, NULL, screen, &pos);

    pos.y += text1->h + 20;
    pos.x = (screen->w - text2->w) / 2;
    SDL_BlitSurface(text2, NULL, screen, &pos);

    pos.y += text2->h + 20;
    pos.x = (screen->w - text3->w) / 2;
    SDL_BlitSurface(text3, NULL, screen, &pos);

    SDL_FreeSurface(text1);
    SDL_FreeSurface(text2);
    SDL_FreeSurface(text3);
    TTF_CloseFont(font);
}
void initObject(BackgroundObject *obj, int x, int y, const char *imagePath) {
    obj->x = x;
    obj->y = y;
    obj->image = IMG_Load(imagePath);
   
    if (!obj->image) {
        printf("Failed to load object image: %s\n", IMG_GetError());
    }
    else {
   obj->width = obj->image->w;
    obj->height = obj->image->h;}
}
void updateObject(BackgroundObject *obj, int direction , int NUM_OBJECTS) {
    for (int i = 0; i < NUM_OBJECTS; i++) {
        obj[i].x += direction * 5;  // Move left or right
    }
}
void displayobject(SDL_Surface *screen, BackgroundObject *obj, int num, SDL_Rect camera, SDL_Rect posEcran) {
    for (int i = 0; i < num; i++) {
        SDL_Rect platPosScreen;
        platPosScreen.x = obj[i].x - camera.x;
        platPosScreen.y = obj[i].y - camera.y;

        SDL_BlitSurface(obj[i].image, NULL, screen, &platPosScreen);
    }
}

#include "image.h"
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>
#include <stdio.h>
#include <math.h>

void initBackground(Background *bg) {
    bg->image = IMG_Load("backG.png");
    if (bg->image == NULL) {
        printf("Unable to load background: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Set camera size (half the screen)
    bg->camera1.x = 0;
    bg->camera1.y = 0;
    bg->camera1.w = SCREEN_WIDTH;
    bg->camera1.h = SCREEN_HEIGHT / 2;

    bg->camera2.x = 0;
    bg->camera2.y = SCREEN_HEIGHT / 2;
    bg->camera2.w = SCREEN_WIDTH ;
    bg->camera2.h = SCREEN_HEIGHT / 2;

    // Set screen position (left and right halves)
    bg->posEcran1.x = 0;
    bg->posEcran1.y = 0;

    bg->posEcran2.x = 0;
    bg->posEcran2.y = SCREEN_HEIGHT / 2;
}
void initBackground1(Background *bg) {
    bg->image = IMG_Load("level2.png");
    if (bg->image == NULL) {
        printf("Unable to load background: %s\n", SDL_GetError());
        exit(EXIT_FAILURE);
    }

    // Set camera size (half the screen)
    bg->camera1.x = 0;
    bg->camera1.y = 0;
    bg->camera1.w = SCREEN_WIDTH;
    bg->camera1.h = SCREEN_HEIGHT / 2;

    bg->camera2.x = 0;
    bg->camera2.y = SCREEN_HEIGHT / 2;
    bg->camera2.w = SCREEN_WIDTH ;
    bg->camera2.h = SCREEN_HEIGHT / 2;

    // Set screen position (left and right halves)
    bg->posEcran1.x = 0;
    bg->posEcran1.y = 0;

    bg->posEcran2.x = 0;
    bg->posEcran2.y = SCREEN_HEIGHT / 2;
}

void scrollBackground(Background *bg, int dx1, int dx2) {
    // Scroll camera1 (player 1)
    bg->camera1.x += dx1;
    if (bg->camera1.x < 0)
        bg->camera1.x = 0;
    if (bg->camera1.x > bg->image->w - bg->camera1.w)
        bg->camera1.x = bg->image->w - bg->camera1.w;

    // Scroll camera2 (player 2)
    bg->camera2.x += dx2;
    if (bg->camera2.x < 0)
        bg->camera2.x = 0;
    if (bg->camera2.x > bg->image->w - bg->camera2.w)
        bg->camera2.x = bg->image->w - bg->camera2.w;
}
void displayBackground(Background bg, SDL_Surface *screen) {
    SDL_BlitSurface(bg.image, &bg.camera1, screen, &bg.posEcran1);
    SDL_BlitSurface(bg.image, &bg.camera2, screen, &bg.posEcran2);
}


void initDangerSign(DangerSign *sign, const char *imagePath,int f,int fc) {
    sign->image = IMG_Load(imagePath);
    if (!sign->image) {
        printf("Error loading danger sign: %s\n", IMG_GetError());
    }
    sign->position.x = f;
    sign->position.y = fc; // Position en haut de l'écran
}

void renderDangerSign(SDL_Surface *screen, DangerSign *sign) {
    SDL_BlitSurface(sign->image, NULL, screen, &sign->position);
}

void initGameTime(GameTime *gameTime) {
    gameTime->startTime = SDL_GetTicks();
}

Uint32 getElapsedTime(GameTime *gameTime) {
    return SDL_GetTicks() - gameTime->startTime;
}

void renderGameTimeSplit(SDL_Surface *screen, GameTime *gameTime, TTF_Font *font, SDL_Rect posEcran) {
    char timeText[20];
    sprintf(timeText, "Time: %u s", getElapsedTime(gameTime) / 1000);
    SDL_Color textColor = {255, 255, 255};
    SDL_Surface *textSurface = TTF_RenderText_Solid(font, timeText, textColor);
    if (textSurface) {
        SDL_Rect textPosition = {posEcran.x + 20, posEcran.y + 20}; // Adjusted to screen half
        SDL_BlitSurface(textSurface, NULL, screen, &textPosition);
        SDL_FreeSurface(textSurface);
    }
}

void showGuideWindow() {
    printf("Guide: Use arrow keys to scroll, G to show this guide.\n");
}

void addCloud(int *cloudCount, const char *imagePath, Cloud **clouds, int direction) {
    (*cloudCount)++;
    *clouds = realloc(*clouds, (*cloudCount) * sizeof(Cloud));
    if (!*clouds) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    Cloud *newCloud = &(*clouds)[*cloudCount - 1];

    // If moving right → Spawn on the right side
    if (direction > 0) {
        newCloud->x = SCREEN_WIDTH+100 + (rand() % 100);
    }
    // If moving left → Spawn on the left side
    else {
        newCloud->x = -300 + (rand() % 200);
    }

    newCloud->y =-30;
    newCloud->speed = 2 + rand() % 3;
    newCloud->image = IMG_Load(imagePath);

    if (!newCloud->image) {
        printf("Failed to load cloud image: %s\n", IMG_GetError());
    }
}
void addCloud1(int *cloudCount, const char *imagePath, Cloud **clouds, int direction) {
    (*cloudCount)++;
    *clouds = realloc(*clouds, (*cloudCount) * sizeof(Cloud));
    if (!*clouds) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    Cloud *newCloud = &(*clouds)[*cloudCount - 1];

    // If moving right → Spawn on the right side
    if (direction > 0) {
        newCloud->x = SCREEN_WIDTH+100 + (rand() % 100);
    }
    // If moving left → Spawn on the left side
    else {
        newCloud->x = -300 + (rand() % 200);
    }

    newCloud->y =650;
    newCloud->speed = 2 + rand() % 3;
    newCloud->image = IMG_Load(imagePath);

    if (!newCloud->image) {
        printf("Failed to load cloud image: %s\n", IMG_GetError());
    }
}
// Function to remove clouds that go off-screen
void removeOffscreenClouds(Cloud **clouds, int *cloudCount) {
    int newCount = 0;
    
    for (int i = 0; i < *cloudCount; i++) {
        if ((*clouds)[i].x >= -100 && (*clouds)[i].x <= SCREEN_WIDTH + 100) {
           (*clouds)[newCount] = (*clouds)[i];
           newCount ++;  // Keep valid clouds
        } else {
            SDL_FreeSurface((*clouds)[i].image);  // Delete offscreen clouds
        }
    }

    *cloudCount = newCount;
    *clouds = realloc(*clouds, newCount * sizeof(Cloud));
     if (*clouds == NULL && newCount >0){
      printf("Memory reallocation failed");
      exit(1);
}
}

// Update cloud positions
void updateClouds(int direction,Cloud **clouds, int *cloudCount,Cloud **c, int *cCount,const char *imagePath) {
    // Move normal clouds
    for (int i = 0; i < *cloudCount; i++) {
        (*clouds)[i].x += direction * (*clouds)[i].speed;
    }

    // Move mirrored clouds
    for (int i = 0; i < *cCount; i++) {
        (*c)[i].x += direction * (*c)[i].speed;
    }
        
    // Remove offscreen clouds
     removeOffscreenClouds(clouds, cloudCount);
     removeOffscreenClouds(c, cCount);

      // Randomly add new clouds
    if (rand() % 10 < 2) {
        if (direction > 0) {
            addCloud(cloudCount, imagePath, clouds, direction);
        } else {
            addCloud(cCount, imagePath, c, direction);
        }
    }

    
}
// Render clouds
void displayClouds(SDL_Surface *screen, Cloud *clouds, int num, SDL_Rect camera, SDL_Rect posEcran) {
    for (int i = 0; i < num; i++) {
        SDL_Rect cloudPosScreen;
        cloudPosScreen.x = clouds[i].x - camera.x;
        cloudPosScreen.y = clouds[i].y - camera.y;

        SDL_BlitSurface(clouds[i].image, NULL, screen, &cloudPosScreen);
    }
}

void initPlatform(Platform *platform, int x, int y, const char *imagePath) {
    platform->x = x;
    platform->y = y;
    platform->image = IMG_Load(imagePath);
   
    if (!platform->image) {
        printf("Failed to load platform image: %s\n", IMG_GetError());
    }
    else {
   platform->width = platform->image->w;
    platform->height = platform->image->h;}		
}
void movePlatforms(int direction,int numPlatforms,Platform *platforms) {
    for (int i = 0; i < numPlatforms; i++) {
        platforms[i].x += direction * 5;  // Move left or right
    }
}

void displayPlatforms(SDL_Surface *screen, Platform *platforms, int num, SDL_Rect camera, SDL_Rect posEcran) {
    for (int i = 0; i < num; i++) {
        SDL_Rect platPosScreen;
        platPosScreen.x = platforms[i].x - camera.x;
        platPosScreen.y = platforms[i].y - camera.y;

        SDL_BlitSurface(platforms[i].image, NULL, screen, &platPosScreen);
    }
}

void displaibackGround(Background bg,SDL_Surface *screen){
            SDL_BlitSurface(bg.image,&bg.camera1, screen,&bg.posEcran1);
     }
void scrollBackground_(Background *bg, int dx, int dy) {
    bg->camera1.x += dx;
    bg->camera1.y += dy;

    // Optional: Clamp to prevent scrolling beyond limits
    if (bg->camera1.x < 0) bg->camera1.x = 0;
    if (bg->camera1.y < 0) bg->camera1.y = 0;



bg->camera2.x += dx;
    bg->camera2.y += dy;

    // Optional: Clamp to prevent scrolling beyond limits
    if (bg->camera2.x < 0) bg->camera2.x = 0;
    if (bg->camera2.y < 0) bg->camera2.y = 0;


    // You can add max bounds check depending on your background image size
    // Example: if (bg->camera1.x > bg->image->w - SCREEN_WIDTH) bg->camera1.x = bg->image->w - SCREEN_WIDTH;
}

void scrollBackgroundSplit(Background *bg, int dx1, int dy1, int dx2, int dy2) {
    // Move camera1 (Player 1 / top screen)
    bg->camera1.x += dx1;
    bg->camera1.y += dy1;

    // Clamp camera1 (top half)
    if (bg->camera1.x < 0) bg->camera1.x = 0;
    if (bg->camera1.y < 0) bg->camera1.y = 0;
    if (bg->camera1.x + bg->camera1.w > bg->image->w)
        bg->camera1.x = bg->image->w - bg->camera1.w;
    if (bg->camera1.y + bg->camera1.h > bg->image->h / 2)  // clamp to top half
        bg->camera1.y = (bg->image->h / 2) - bg->camera1.h;

    // Move camera2 (Player 2 / bottom screen)
    bg->camera2.x += dx2;
    bg->camera2.y += dy2;

    // Clamp camera2 (bottom half)
    if (bg->camera2.x < 0) bg->camera2.x = 0;
    if (bg->camera2.y < bg->image->h / 2)  // don't scroll above the split
        bg->camera2.y = bg->image->h / 2;
    if (bg->camera2.x + bg->camera2.w > bg->image->w)
        bg->camera2.x = bg->image->w - bg->camera2.w;
    if (bg->camera2.y + bg->camera2.h > bg->image->h)

        bg->camera2.y = bg->image->h - bg->camera2.h;
}

void initBackgroundNormal(Background *bg) {
    bg->image = IMG_Load("backG.png");
    if (!bg->image) {
        printf("Failed to load background: %s\n", IMG_GetError());
        // failure
    }

    // Initialize the camera to cover the full screen
    bg->camera1.x = 0;
    bg->camera1.y = 0;
    bg->camera1.w = SCREEN_WIDTH;
    bg->camera1.h = SCREEN_HEIGHT;

    // Position to draw the background on the screen
    bg->posEcran1.x = 0;
    bg->posEcran1.y = 0;

     // success
}

void scrollBackgroundNormal(Background *bg, int speed, int speed1) {
    // Move camera1 horizontally
    bg->camera1.x += speed;

    // Move camera1 vertically
    bg->camera1.y += speed1;

    // Prevent scrolling past the background edges horizontally
    if (bg->camera1.x < 0) {
        bg->camera1.x = 0;
    } else if (bg->camera1.x + SCREEN_WIDTH > bg->image->w) {
        bg->camera1.x = bg->image->w - SCREEN_WIDTH;
    }

    
}
void initHole(Hole *h, int x, int y) {
    char filename[50];

    for (int i = 0; i < 8; i++) {
        sprintf(filename, "hole_%d.png", i); // Example: hole_0.png to hole_7.png
        h->frames[i] = IMG_Load(filename);

        if (!h->frames[i]) {
            printf("Failed to load %s: %s\n", filename, IMG_GetError());
        }
    }

    h->position.x = x;
    h->position.y = y;
    h->position.w = h->frames[0]->w;
    h->position.h = h->frames[0]->h;

    h->frame = 0;
    h->frameCount = 8;
    h->frameTimer = 0;
    h->frameDelay = 6; // Higher = slower animation
}
void animateHole(Hole *h) {
    h->frameTimer++;

    if (h->frameTimer >= h->frameDelay) {
        h->frame++;
        if (h->frame >= h->frameCount)
            h->frame = 0;

        h->frameTimer = 0;
    }
}
void renderHole(Hole *h, SDL_Surface *screen) {
    SDL_BlitSurface(h->frames[h->frame], NULL, screen, &h->position);
}
void show_congratulations(SDL_Surface* screen)
{
    // Fill background with dark blue
    SDL_FillRect(screen, NULL, SDL_MapRGB(screen->format, 10, 10, 50));

    // Load font
    TTF_Font *font = TTF_OpenFont("anas.ttf", 40);
    if (!font) {
        printf("Font load error: %s\n", TTF_GetError());
        return;
    }

    SDL_Color textColor = {255, 215, 0}; // Gold color

    SDL_Surface *text1 = TTF_RenderText_Blended(font, "CONGRATULATIONS", textColor);
    SDL_Surface *text2 = TTF_RenderText_Blended(font, "YOU HAVE COMPLETED LEVEL 1", textColor);
    SDL_Surface *text3 = TTF_RenderText_Blended(font, "PRESS ENTER TO CONTINUE", textColor);

    int x = (screen->w - text1->w) / 2;
    int y = screen->h / 4;

    SDL_Rect pos = {x, y};
    SDL_BlitSurface(text1, NULL, screen, &pos);

    pos.y += text1->h + 20;
    pos.x = (screen->w - text2->w) / 2;
    SDL_BlitSurface(text2, NULL, screen, &pos);

    pos.y += text2->h + 20;
    pos.x = (screen->w - text3->w) / 2;
    SDL_BlitSurface(text3, NULL, screen, &pos);

    SDL_FreeSurface(text1);
    SDL_FreeSurface(text2);
    SDL_FreeSurface(text3);
    TTF_CloseFont(font);
}
void initObject(BackgroundObject *obj, int x, int y, const char *imagePath) {
    obj->x = x;
    obj->y = y;
    obj->image = IMG_Load(imagePath);
   
    if (!obj->image) {
        printf("Failed to load object image: %s\n", IMG_GetError());
    }
    else {
   obj->width = obj->image->w;
    obj->height = obj->image->h;}
}
void updateObject(BackgroundObject *obj, int direction , int NUM_OBJECTS) {
    for (int i = 0; i < NUM_OBJECTS; i++) {
        obj[i].x += direction * 5;  // Move left or right
    }
}
void displayobject(SDL_Surface *screen, BackgroundObject *obj, int num, SDL_Rect camera, SDL_Rect posEcran) {
    for (int i = 0; i < num; i++) {
        SDL_Rect platPosScreen;
        platPosScreen.x = obj[i].x - camera.x;
        platPosScreen.y = obj[i].y - camera.y;

        SDL_BlitSurface(obj[i].image, NULL, screen, &platPosScreen);
    }
}
#ifndef IMAGE_H
#define IMAGE_H

#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>

#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 680

// Structure pour le background
typedef struct {
    SDL_Surface *image;
    SDL_Rect camera1;     // Camera for player 1
    SDL_Rect camera2;     // Camera for player 2
    SDL_Rect posEcran1;   // Where to draw player 1's background
    SDL_Rect posEcran2;   // Where to draw player 2's background
} Background;

// Structure pour la gestion du temps
typedef struct {
    Uint32 startTime;
} GameTime;

// Structure pour le panneau de danger
typedef struct {
    SDL_Surface *image;
    SDL_Rect position;
} DangerSign;

typedef struct {
    SDL_Surface *image;
    SDL_Rect position;
} backGround;


typedef struct {
    SDL_Surface *image;
    int x, y, speed;
} Cloud;
typedef struct {
    int x, y;       // Position
    int width, height; // Dimensions
    SDL_Surface *image; // Platform image
} Platform;
typedef struct {
    SDL_Surface *frames[8];  // Array of animation frames
    SDL_Rect position;       // Where to render the hole
    int frame;               // Current frame index
    int frameCount;          // Total number of frames
    int frameTimer;          // Frame timing control
    int frameDelay;          // Delay between frames
} Hole;
typedef struct {
    int x, y;       
    int width, height; 
    SDL_Surface *image; 
} BackgroundObject;
void initBackground(Background *bg) ;
void initBackgroundNormal(Background *bg) ;
void displaibackGround(Background bg,SDL_Surface *screen);
void scrollBackground(Background *bg, int dx1, int dx2) ;
void displayBackground(Background bg, SDL_Surface *screen) ;

// Gestion du panneau de danger
void initDangerSign(DangerSign *sign, const char *imagePath,int f,int fc) ;
void renderDangerSign(SDL_Surface *screen, DangerSign *sign);

// Gestion du temps
void initGameTime(GameTime *gameTime);
Uint32 getElapsedTime(GameTime *gameTime);
void renderGameTimeSplit(SDL_Surface *screen, GameTime *gameTime, TTF_Font *font, SDL_Rect posEcran) ;
// Affichage de l'aide
void showGuideWindow();
//
void addCloud(int *cloudCount, const char *imagePath, Cloud **clouds, int direction) ;
void removeOffscreenClouds(Cloud **clouds, int *cloudCount) ;
void updateClouds(int direction,Cloud **clouds, int *cloudCount,Cloud **c, int *cCount,const char *imagePath) ;
void displayClouds(SDL_Surface *screen, Cloud *clouds, int num, SDL_Rect camera, SDL_Rect posEcran); 
void initPlatform(Platform *platforms, int x, int y, const char *imagePath) ;
void movePlatforms(int direction,int numPlatforms,Platform *platforms) ;
void displayPlatforms(SDL_Surface *screen, Platform *platforms, int num, SDL_Rect camera, SDL_Rect posEcran);
void scrollBackground_(Background *bg, int dx, int dy) ;
void scrollBackgroundSplit(Background *bg, int dx1, int dy1, int dx2, int dy2) ;
void scrollBackgroundNormal(Background *bg, int speed, int speed1);
void addCloud1(int *cloudCount, const char *imagePath, Cloud **clouds, int direction);
void initHole(Hole *h, int x, int y) ;
void animateHole(Hole *h);
void renderHole(Hole *h, SDL_Surface *screen);
void show_congratulations(SDL_Surface *screen);
void initObject(BackgroundObject *obj, int x, int y, const char *imagePath);
void updateObject(BackgroundObject *obj, int direction , int NUM_OBJECTS) ;
void displayobject(SDL_Surface *screen, BackgroundObject *obj, int num, SDL_Rect camera, SDL_Rect posEcran) ;
void initBackground1(Background *bg);
#endif


