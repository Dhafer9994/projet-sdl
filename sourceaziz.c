#include <SDL/SDL.h>
#include <SDL/SDL_image.h>
#include <SDL/SDL_ttf.h>
#include <stdlib.h>
#include <time.h>
#include "enigme2.h"

int initEnigme2(Enigme2 *enigme, SDL_Surface *screen) {
    srand(time(NULL));

    if (TTF_Init() < 0) {
        fprintf(stderr, "SDL_ttf Init failed: %s\n", TTF_GetError());
        return -1;
    }

    enigme->selectedPiece = -1;
    enigme->solved = 0;
    enigme->gameOver = 0;
    enigme->startTime = SDL_GetTicks();
    enigme->timeLeft = MAX_TIME;

    // Load puzzle image
    enigme->puzzle = IMG_Load("assets/puzzle.png");
    if (!enigme->puzzle) {
        fprintf(stderr, "Failed to load assets/puzzle.png: %s\n", IMG_GetError());
        return -1;
    }
    SDL_SetColorKey(enigme->puzzle, SDL_SRCCOLORKEY, SDL_MapRGB(enigme->puzzle->format, 0, 0, 0));

    // Load pieces (p1.png, p2.png, p3.png, p4.png)
    char filename[50];
    for (int i = 0; i < NUM_PIECES; i++) {
        sprintf(filename, "assets/p%d.png", i + 1);
        enigme->pieces[i] = IMG_Load(filename);
        if (!enigme->pieces[i]) {
            fprintf(stderr, "Failed to load %s: %s\n", filename, IMG_GetError());
            return -1;
        }
    }

    // Timer bar
    enigme->timerBar = SDL_CreateRGBSurface(SDL_HWSURFACE, 300, 20, 32, 0, 0, 0, 0);
    if (!enigme->timerBar) {
        fprintf(stderr, "Failed to create timer bar: %s\n", SDL_GetError());
        return -1;
    }

    // Random position for missing piece (in grid coordinates)
    int missingGridX = rand() % GRID_W;
    int missingGridY = rand() % GRID_H;
    enigme->missingX = missingGridX * GRID_PIECE_W;
    enigme->missingY = missingGridY * GRID_PIECE_H;

    // Assume p1.png is the correct piece
    enigme->correctIndex = 0;

    // Generate random positions for pieces below the puzzle (y > 400)
    for (int i = 0; i < NUM_PIECES; i++) {
        int placed = 0;
        while (!placed) {
            // Random position: x between 0 and 700, y between 410 and 500
            enigme->pieceX[i] = rand() % (800 - PIECE_W);  // 0 to 700
            enigme->pieceY[i] = 410 + rand() % (600 - 410 - PIECE_H);  // 410 to 500
            // Check for collision with other pieces
            int collides = 0;
            for (int j = 0; j < i; j++) {
                if (abs(enigme->pieceX[i] - enigme->pieceX[j]) < PIECE_W &&
                    abs(enigme->pieceY[i] - enigme->pieceY[j]) < PIECE_H) {
                    collides = 1;
                    break;
                }
            }
            if (!collides) {
                placed = 1;
            }
        }
    }

    return 0;
}

void updateEnigme2(Enigme2 *enigme) {
    Uint32 currentTime = SDL_GetTicks();
    enigme->timeLeft = MAX_TIME - (currentTime - enigme->startTime);
    if (enigme->timeLeft <= 0) {
        enigme->timeLeft = 0;
        enigme->gameOver = 1;
    }

    SDL_FillRect(enigme->timerBar, NULL, SDL_MapRGB(enigme->timerBar->format, 0, 0, 0));
    int barWidth = (enigme->timeLeft * 300) / MAX_TIME;
    SDL_Rect fillRect = {0, 0, barWidth, 20};
    SDL_FillRect(enigme->timerBar, &fillRect, SDL_MapRGB(enigme->timerBar->format, 255, 215, 0));
}

void renderEnigme2(Enigme2 *enigme, SDL_Surface *screen) {
    SDL_Rect pos;

    // Clear screen to cyan
    SDL_FillRect(screen, NULL, SDL_MapRGB(screen->format, 0, 255, 255));

    // Draw puzzle
    pos.x = 200;
    pos.y = 100;
    SDL_BlitSurface(enigme->puzzle, NULL, screen, &pos);

    // Draw pieces if not being dragged or if solved
    for (int i = 0; i < NUM_PIECES; i++) {
        if (enigme->selectedPiece != i || enigme->solved) {
            pos.x = enigme->pieceX[i];
            pos.y = enigme->pieceY[i];
            SDL_BlitSurface(enigme->pieces[i], NULL, screen, &pos);
        }
    }

    // Draw selected piece at mouse position
    if (enigme->selectedPiece != -1 && !enigme->solved) {
        pos.x = enigme->mouseX - PIECE_W / 2;
        pos.y = enigme->mouseY - PIECE_H / 2;
        SDL_BlitSurface(enigme->pieces[enigme->selectedPiece], NULL, screen, &pos);
    }

    // Draw timer bar
    pos.x = 250;
    pos.y = 50;
    SDL_BlitSurface(enigme->timerBar, NULL, screen, &pos);

    // Draw title "Puzzle Enigme"
    TTF_Font *font = TTF_OpenFont("assets/arial.ttf", 24);
    if (!font) {
        fprintf(stderr, "Failed to load font: %s\n", TTF_GetError());
        return;
    }
    SDL_Color textColor = {0, 0, 0};
    SDL_Surface *textSurface = TTF_RenderText_Solid(font, "Puzzle Enigme", textColor);
    if (!textSurface) {
        fprintf(stderr, "Failed to render text: %s\n", TTF_GetError());
        TTF_CloseFont(font);
        return;
    }
    pos.x = 340;
    pos.y = 10;
    SDL_BlitSurface(textSurface, NULL, screen, &pos);
    SDL_FreeSurface(textSurface);

    // Draw "Game Over" if timer ends
    if (enigme->gameOver && !enigme->solved) {
        textSurface = TTF_RenderText_Solid(font, "Game Over", textColor);
        if (!textSurface) {
            fprintf(stderr, "Failed to render text: %s\n", TTF_GetError());
            TTF_CloseFont(font);
            return;
        }
        pos.x = (400 - textSurface->w) / 2;  // Center horizontally
        pos.y = (200 - textSurface->h) / 2;  // Center vertically
        SDL_BlitSurface(textSurface, NULL, screen, &pos);
        SDL_FreeSurface(textSurface);
    }

    // Draw placed piece if solved
    if (enigme->solved) {
        pos.x = 200 + enigme->missingX;
        pos.y = 100 + enigme->missingY;
        SDL_Rect dstRect = {200 + enigme->missingX, 100 + enigme->missingY, GRID_PIECE_W, GRID_PIECE_H};
        SDL_Surface *scaledPiece = SDL_CreateRGBSurface(SDL_HWSURFACE, GRID_PIECE_W, GRID_PIECE_H, 32, 0, 0, 0, 0);
        SDL_BlitSurface(enigme->pieces[enigme->correctIndex], NULL, scaledPiece, NULL);
        SDL_BlitSurface(scaledPiece, NULL, screen, &dstRect);
        SDL_FreeSurface(scaledPiece);
    }

    TTF_CloseFont(font);
}

void handleMouseClick(Enigme2 *enigme, int x, int y, Uint32 eventType) {
    if (enigme->solved || enigme->gameOver) return;

    if (eventType == SDL_MOUSEBUTTONDOWN) {
        // Start dragging: check if clicking on a piece
        if (enigme->selectedPiece == -1) {
            for (int i = 0; i < NUM_PIECES; i++) {
                if (x >= enigme->pieceX[i] && x <= enigme->pieceX[i] + PIECE_W &&
                    y >= enigme->pieceY[i] && y <= enigme->pieceY[i] + PIECE_H) {
                    enigme->selectedPiece = i;
                    enigme->mouseX = x;
                    enigme->mouseY = y;
                    break;
                }
            }
        }
    }
    else if (eventType == SDL_MOUSEBUTTONUP) {
        // Stop dragging: release the piece
        if (enigme->selectedPiece != -1) {
            int puzzleX = x - 200;  // Relative to puzzle's top-left corner
            int puzzleY = y - 100;
            // Check if dropped near the missing spot
            if (abs(puzzleX - enigme->missingX) < 20 && abs(puzzleY - enigme->missingY) < 20) {
                if (enigme->selectedPiece == enigme->correctIndex) {
                    enigme->solved = 1;
                    return;  // Don't update position if solved
                }
            }
            // Update the piece's position to where it was dropped
            enigme->pieceX[enigme->selectedPiece] = x - PIECE_W / 2;
            enigme->pieceY[enigme->selectedPiece] = y - PIECE_H / 2;
            enigme->selectedPiece = -1;
        }
    }
}

void freeEnigme2(Enigme2 *enigme) {
    if (enigme->puzzle) SDL_FreeSurface(enigme->puzzle);
    for (int i = 0; i < NUM_PIECES; i++) {
        if (enigme->pieces[i]) SDL_FreeSurface(enigme->pieces[i]);
    }
    if (enigme->timerBar) SDL_FreeSurface(enigme->timerBar);
    TTF_Quit();
}
