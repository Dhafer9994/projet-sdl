#ifndef ENIGME2_H
#define ENIGME2_H

#include <SDL/SDL.h>

#define PUZZLE_W 400
#define PUZZLE_H 300
#define PIECE_W 150  // Width of all pieces (p1.png, p2.png, p3.png, p4.png)
#define PIECE_H 150  // Height of all pieces (p1.png, p2.png, p3.png, p4.png)
#define GRID_W 2
#define GRID_H 2
#define GRID_PIECE_W 200  // Actual puzzle piece size in the 400x300 puzzle (400/2)
#define GRID_PIECE_H 150  // (300/2)
#define MAX_TIME 50000    // 50 seconds
#define NUM_PIECES 4      // Total number of pieces (p1, p2, p3, p4)

typedef struct {
    SDL_Surface *puzzle;
    SDL_Surface *pieces[NUM_PIECES];  // Array of pieces (p1.png, p2.png, p3.png, p4.png)
    SDL_Surface *timerBar;
    int correctIndex;  // Index of the correct piece (0 for p1)
    int missingX, missingY;  // Position of the missing piece in puzzle coordinates
    int selectedPiece;  // -1 if none, 0 to 3 for pieces
    int mouseX, mouseY;
    int solved;
    int gameOver;  // Flag to indicate if the game ended due to timer
    int pieceX[NUM_PIECES];  // Current x positions of pieces
    int pieceY[NUM_PIECES];  // Current y positions of pieces
    Uint32 startTime;
    Uint32 timeLeft;
} Enigme2;

int initEnigme2(Enigme2 *enigme, SDL_Surface *screen);
void updateEnigme2(Enigme2 *enigme);
void renderEnigme2(Enigme2 *enigme, SDL_Surface *screen);
void handleMouseClick(Enigme2 *enigme, int x, int y, Uint32 eventType);
void freeEnigme2(Enigme2 *enigme);

#endif
