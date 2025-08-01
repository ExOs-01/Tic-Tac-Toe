#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

const int WIDTH = 300, HEIGHT = 300;
const int GRID_SIZE = 3;
int board[3][3] = {0};
int currentPlayer = 1;
int gameOver = 0;
int inMenu = 1;
int scoreX = 0, scoreO = 0;

TTF_Font* font = NULL;
char playerX[50] = "Player X";
char playerO[50] = "Player O";

void SDL_RenderCircle(SDL_Renderer* renderer, int x, int y, int r);
void resetBoard();
void drawMenu(SDL_Renderer* renderer);
void drawGrid(SDL_Renderer* renderer);
void drawXO(SDL_Renderer* renderer);
void drawScores(SDL_Renderer* renderer);
int checkWinner();
int isDraw();
void renderText(SDL_Renderer* renderer, const char* text, int x, int y);
void updateScoreFile();
void showScoresFromFile();

void resetBoard() {
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            board[i][j] = 0;
    currentPlayer = 1;
    gameOver = 0;
}

int checkWinner() {
    for (int i = 0; i < GRID_SIZE; i++) {
        if (board[i][0] && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
        if (board[0][i] && board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }
    if (board[0][0] && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] && board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];
    return 0;
}

int isDraw() {
    for (int i = 0; i < GRID_SIZE; i++)
        for (int j = 0; j < GRID_SIZE; j++)
            if (board[i][j] == 0)
                return 0;
    return 1;
}

void drawGrid(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    for (int i = 1; i < GRID_SIZE; i++) {
        SDL_RenderLine(renderer, i * 100, 0, i * 100, 300);
        SDL_RenderLine(renderer, 0, i * 100, 300, i * 100);
    }
}

void drawXO(SDL_Renderer* renderer) {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int x = j * 100;
            int y = i * 100;
            if (board[i][j] == 1) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                SDL_RenderLine(renderer, x + 20, y + 20, x + 80, y + 80);
                SDL_RenderLine(renderer, x + 80, y + 20, x + 20, y + 80);
            } else if (board[i][j] == 2) {
                SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                SDL_RenderCircle(renderer, x + 50, y + 50, 30);
            }
        }
    }
}

void SDL_RenderCircle(SDL_Renderer* renderer, int x, int y, int r) {
    for (int w = 0; w < r * 2; w++) {
        for (int h = 0; h < r * 2; h++) {
            int dx = r - w;
            int dy = r - h;
            if ((dx * dx + dy * dy) <= (r * r)) {
                SDL_RenderPoint(renderer, x + dx, y + dy);
            }
        }
    }
}

void renderText(SDL_Renderer* renderer, const char* text, int x, int y) {
    SDL_Color color = {0, 0, 0, 255};
    SDL_Surface* surface = TTF_RenderText_Solid(font, text, strlen(text), color);
    if (!surface) return;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    int tw = surface->w;
    int th = surface->h;
    SDL_FRect dst = { (float)x, (float)y, (float)tw, (float)th };
    SDL_RenderTexture(renderer, texture, NULL, &dst);
    SDL_DestroyTexture(texture);
    SDL_DestroySurface(surface);
}

void drawMenu(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 220, 220, 220, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderRect(renderer, &(SDL_FRect){100, 100, 100, 40});
    renderText(renderer, "Play", 125, 110);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderRect(renderer, &(SDL_FRect){100, 160, 100, 40});
    renderText(renderer, "Exit", 125, 170);
}

void drawScores(SDL_Renderer* renderer) {
    char scoreText[100];
    sprintf(scoreText, "%s (X): %d   %s (O): %d", playerX, scoreX, playerO, scoreO);
    renderText(renderer, scoreText, 10, 5);
}

void updateScoreFile() {
    FILE* f = fopen("scores.txt", "a");
    if (f) {
        fprintf(f, "%s: %d\t%s: %d\n", playerX, scoreX, playerO, scoreO);
        fclose(f);
    }
}

void showScoresFromFile() {
    FILE* f = fopen("scores.txt", "r");
    if (!f) {
        printf("No score data found.\n");
        return;
    }
    printf("\nPast Scores:\n==============================\n");
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        printf("%s", line);
    }
    fclose(f);
}

int main(int argc, char* argv[]) {
    printf("1. Play\n2. Score\nChoose: ");
    int choice;
    scanf("%d", &choice);
    getchar(); // consume newline

    if (choice == 2) {
        showScoresFromFile();
        return 0;
    }

    printf("Enter Player X name: ");
    fgets(playerX, sizeof(playerX), stdin);
    strtok(playerX, "\n");
    printf("Enter Player O name: ");
    fgets(playerO, sizeof(playerO), stdin);
    strtok(playerO, "\n");

    SDL_Init(SDL_INIT_VIDEO);
    TTF_Init();

    font = TTF_OpenFont("OpenSans.ttf", 20);
    if (!font) return 1;

    SDL_Window* window = SDL_CreateWindow("Tic Tac Toe", WIDTH, HEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    SDL_Event event;
    int running = 1;

    while (running) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderClear(renderer);

        if (inMenu) drawMenu(renderer);
        else {
            drawGrid(renderer);
            drawXO(renderer);
            drawScores(renderer);
        }

        SDL_RenderPresent(renderer);

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT)
                running = 0;
            else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                int mx = event.button.x;
                int my = event.button.y;

                if (inMenu) {
                    if (mx >= 100 && mx <= 200 && my >= 100 && my <= 140) {
                        inMenu = 0;
                        resetBoard();
                        PlaySound(NULL, 0, 0);
                    } else if (mx >= 100 && mx <= 200 && my >= 160 && my <= 200) {
                        running = 0;
                    }
                } else if (!gameOver) {
                    int row = my / 100;
                    int col = mx / 100;

                } else {
                    inMenu = 1;
                    PlaySound(NULL, 0, 0);
                }
            }
        }
    }

    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
