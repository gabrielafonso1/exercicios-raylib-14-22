// =========================================
// EXERCÍCIO 14 - MENU COM ESTADOS DO JOGO
// =========================================

#include "raylib.h"

// Cria estados possíveis do jogo
typedef enum GameState
{
    MENU,
    GAME,
    INSTRUCTIONS,
    GAME_OVER
} GameState;

int main(void)
{
    // Cria janela
    InitWindow(800, 450, "Exercício 14 - Menu em Raylib");

    // Define FPS
    SetTargetFPS(60);

    // Estado inicial do jogo
    GameState estadoAtual = MENU;

    // Posição do jogador
    Vector2 jogador = { 400, 225 };

    // Velocidade do jogador
    float velocidade = 4.0f;

    // Loop principal
    while (!WindowShouldClose())
    {
        // =========================
        // UPDATE
        // =========================

        if (estadoAtual == MENU)
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                estadoAtual = GAME;
            }

            if (IsKeyPressed(KEY_I))
            {
                estadoAtual = INSTRUCTIONS;
            }

            if (IsKeyPressed(KEY_ESCAPE))
            {
                break;
            }
        }
        else if (estadoAtual == INSTRUCTIONS)
        {
            if (IsKeyPressed(KEY_BACKSPACE))
            {
                estadoAtual = MENU;
            }
        }
        else if (estadoAtual == GAME)
        {
            if (IsKeyDown(KEY_RIGHT)) jogador.x += velocidade;
            if (IsKeyDown(KEY_LEFT))  jogador.x -= velocidade;
            if (IsKeyDown(KEY_UP))    jogador.y -= velocidade;
            if (IsKeyDown(KEY_DOWN))  jogador.y += velocidade;

            if (IsKeyPressed(KEY_G))
            {
                estadoAtual = GAME_OVER;
            }
        }
        else if (estadoAtual == GAME_OVER)
        {
            if (IsKeyPressed(KEY_R))
            {
                jogador = (Vector2){ 400, 225 };
                estadoAtual = GAME;
            }

            if (IsKeyPressed(KEY_M))
            {
                jogador = (Vector2){ 400, 225 };
                estadoAtual = MENU;
            }
        }

        // =========================
        // DRAW
        // =========================

        BeginDrawing();

        ClearBackground(RAYWHITE);

        if (estadoAtual == MENU)
        {
            DrawText("MEU JOGO EM RAYLIB", 230, 90, 32, DARKBLUE);
            DrawText("Pressione ENTER para jogar", 250, 170, 22, BLACK);
            DrawText("Pressione I para instrucoes", 260, 210, 22, DARKGRAY);
            DrawText("Pressione ESC para sair", 275, 250, 22, MAROON);
        }
        else if (estadoAtual == INSTRUCTIONS)
        {
            DrawText("INSTRUCOES", 300, 80, 32, DARKBLUE);
            DrawText("Use as setas para mover o jogador.", 180, 160, 22, BLACK);
            DrawText("Pressione G para simular GAME OVER.", 180, 200, 22, BLACK);
            DrawText("Pressione BACKSPACE para voltar.", 180, 260, 22, MAROON);
        }
        else if (estadoAtual == GAME)
        {
            DrawText("JOGO RODANDO", 20, 20, 24, DARKBLUE);
            DrawText("Use as setas para mover", 20, 55, 18, DARKGRAY);
            DrawText("Pressione G para Game Over", 20, 80, 18, MAROON);

            DrawRectangleV(jogador, (Vector2){ 40, 40 }, BLUE);
        }
        else if (estadoAtual == GAME_OVER)
        {
            DrawText("GAME OVER", 270, 120, 48, RED);
            DrawText("Pressione R para reiniciar", 260, 220, 22, BLACK);
            DrawText("Pressione M para voltar ao menu", 235, 260, 22, DARKGRAY);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
