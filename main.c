
#define SDL_MAIN_HANDLED

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>

#define WIDTH 600
#define HEIGHT 700
#define CELL 150

char board[3][3] = {
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
};

char currentPlayer = 'X';
char winner = ' ';
int moves = 0;
int gameOver = 0;

// Colors
SDL_Color WHITE = {255, 255, 255, 255};
SDL_Color BLUE = {50, 150, 255, 255};
SDL_Color GREEN = {0, 220, 140, 255};

// Check winner
char checkWinner()
{
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return board[i][0];

        if (board[0][i] != ' ' &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return board[0][i];
    }

    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return board[0][0];

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return board[0][2];

    return ' ';
}

// Reset game
void resetGame()
{
    memset(board, ' ', sizeof(board));

    currentPlayer = 'X';
    winner = ' ';
    moves = 0;
    gameOver = 0;
}

// Draw text
void drawText(SDL_Renderer *renderer, TTF_Font *font,
              const char *message, int x, int y,
              SDL_Color color)
{
    SDL_Surface *surface =
        TTF_RenderText_Blended(font, message, color);

    if (surface == NULL)
    {
        printf("Text Error: %s\n", TTF_GetError());
        return;
    }

    SDL_Texture *texture =
        SDL_CreateTextureFromSurface(renderer, surface);

    if (texture != NULL)
    {
        SDL_Rect rect = {
            x - surface->w / 2,
            y,
            surface->w,
            surface->h
        };

        SDL_RenderCopy(renderer, texture, NULL, &rect);
        SDL_DestroyTexture(texture);
    }

    SDL_FreeSurface(surface);
}

// Draw X
void drawX(SDL_Renderer *renderer, int x, int y)
{
    SDL_SetRenderDrawColor(renderer, 50, 150, 255, 255);

    for (int i = -3; i <= 3; i++)
    {
        SDL_RenderDrawLine(renderer,
            x + 35 + i, y + 35,
            x + 115 + i, y + 115);

        SDL_RenderDrawLine(renderer,
            x + 115 + i, y + 35,
            x + 35 + i, y + 115);
    }
}

// Draw O
void drawO(SDL_Renderer *renderer, int x, int y)
{
    SDL_SetRenderDrawColor(renderer, 0, 220, 140, 255);

    int cx = x + 75;
    int cy = y + 75;
    int radius = 43;

    int px = radius;
    int py = 0;
    int error = 1 - radius;

    while (px >= py)
    {
        SDL_RenderDrawPoint(renderer, cx + px, cy + py);
        SDL_RenderDrawPoint(renderer, cx + py, cy + px);
        SDL_RenderDrawPoint(renderer, cx - py, cy + px);
        SDL_RenderDrawPoint(renderer, cx - px, cy + py);
        SDL_RenderDrawPoint(renderer, cx - px, cy - py);
        SDL_RenderDrawPoint(renderer, cx - py, cy - px);
        SDL_RenderDrawPoint(renderer, cx + py, cy - px);
        SDL_RenderDrawPoint(renderer, cx + px, cy - py);

        py++;

        if (error < 0)
        {
            error += 2 * py + 1;
        }
        else
        {
            px--;
            error += 2 * (py - px) + 1;
        }
    }
}

// Draw game board
void drawBoard(SDL_Renderer *renderer)
{
    int startX = 75;
    int startY = 150;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    for (int i = 1; i <= 2; i++)
    {
        SDL_RenderDrawLine(renderer,
            startX + i * CELL, startY,
            startX + i * CELL, startY + 450);

        SDL_RenderDrawLine(renderer,
            startX, startY + i * CELL,
            startX + 450, startY + i * CELL);
    }

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            int x = startX + col * CELL;
            int y = startY + row * CELL;

            if (board[row][col] == 'X')
                drawX(renderer, x, y);

            else if (board[row][col] == 'O')
                drawO(renderer, x, y);
        }
    }
}

// Handle mouse click
void handleClick(int mouseX, int mouseY)
{
    if (gameOver)
    {
        if (mouseX >= 200 && mouseX <= 400 &&
            mouseY >= 620 && mouseY <= 680)
        {
            resetGame();
        }

        return;
    }

    int startX = 75;
    int startY = 150;

    if (mouseX < startX || mouseX >= startX + 450 ||
        mouseY < startY || mouseY >= startY + 450)
        return;

    int col = (mouseX - startX) / CELL;
    int row = (mouseY - startY) / CELL;

    if (board[row][col] == ' ')
    {
        board[row][col] = currentPlayer;
        moves++;

        winner = checkWinner();

        if (winner != ' ')
        {
            gameOver = 1;
        }
        else if (moves == 9)
        {
            gameOver = 1;
        }
        else
        {
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
}

// Main function
int main(int argc, char *argv[])
{
    SDL_SetMainReady();

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL Error: %s\n", SDL_GetError());
        return 1;
    }

    // Initialize SDL TTF
    if (TTF_Init() == -1)
    {
        printf("TTF Error: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    // Load Windows font
    TTF_Font *font = TTF_OpenFont(
        "C:/Windows/Fonts/arialbd.ttf", 28);

    if (font == NULL)
    {
        font = TTF_OpenFont(
            "C:/Windows/Fonts/arial.ttf", 28);
    }

    if (font == NULL)
    {
        printf("Font Error: %s\n", TTF_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    // Create window
    SDL_Window *window = SDL_CreateWindow(
        "TIC TAC TOE",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH,
        HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (window == NULL)
    {
        printf("Window Error: %s\n", SDL_GetError());
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    // Create renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED
    );

    // Software renderer fallback
    if (renderer == NULL)
    {
        renderer = SDL_CreateRenderer(
            window, -1, SDL_RENDERER_SOFTWARE
        );
    }

    if (renderer == NULL)
    {
        printf("Renderer Error: %s\n", SDL_GetError());

        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    printf("Game started successfully!\n");

    int running = 1;
    SDL_Event event;

    // Game loop
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = 0;

            if (event.type == SDL_MOUSEBUTTONDOWN &&
                event.button.button == SDL_BUTTON_LEFT)
            {
                handleClick(event.button.x, event.button.y);
            }
        }

        // Background
        SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
        SDL_RenderClear(renderer);

        // Title
        drawText(renderer, font,
            "TIC TAC TOE", 300, 20, WHITE);

        // Player status
        if (winner == 'X')
        {
            drawText(renderer, font,
                "PLAYER 1 WINS!", 300, 80, BLUE);
        }
        else if (winner == 'O')
        {
            drawText(renderer, font,
                "PLAYER 2 WINS!", 300, 80, GREEN);
        }
        else if (gameOver)
        {
            drawText(renderer, font,
                "IT'S A DRAW!", 300, 80, WHITE);
        }
        else if (currentPlayer == 'X')
        {
            drawText(renderer, font,
                "PLAYER 1 (X) TURN", 300, 80, BLUE);
        }
        else
        {
            drawText(renderer, font,
                "PLAYER 2 (O) TURN", 300, 80, GREEN);
        }

        // Draw board
        drawBoard(renderer);

        // Restart button
        if (gameOver)
        {
            SDL_Rect button = {200, 620, 200, 60};

            SDL_SetRenderDrawColor(renderer,
                80, 80, 120, 255);

            SDL_RenderFillRect(renderer, &button);

            drawText(renderer, font,
                "RESTART", 300, 635, WHITE);
        }

        SDL_RenderPresent(renderer);

        SDL_Delay(16);
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_CloseFont(font);
    TTF_Quit();
    SDL_Quit();

    return 0;
}
