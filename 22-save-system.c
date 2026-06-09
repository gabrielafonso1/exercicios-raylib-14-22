// =========================================
// EXERCÍCIO 22 - SAVE SYSTEM (SALVAR/CARREGAR)
// =========================================

#include "raylib.h"
#include <stdio.h>

// Struct SaveData
typedef struct SaveData
{
    Vector2 jogador;
    int score;
} SaveData;

// Função Save
void SalvarJogo(SaveData dados)
{
    FILE *arquivo = fopen("save.txt", "w");

    if (arquivo != NULL)
    {
        fprintf(arquivo, "%f\n", dados.jogador.x);
        fprintf(arquivo, "%f\n", dados.jogador.y);
        fprintf(arquivo, "%d\n", dados.score);

        fclose(arquivo);
    }
}

// Função Load
void CarregarJogo(SaveData *dados)
{
    FILE *arquivo = fopen("save.txt", "r");

    if (arquivo != NULL)
    {
        fscanf(arquivo, "%f", &dados->jogador.x);
        fscanf(arquivo, "%f", &dados->jogador.y);
        fscanf(arquivo, "%d", &dados->score);

        fclose(arquivo);
    }
}

int main(void)
{
    InitWindow(1200, 700, "Exercício 22 - Save System");
    SetTargetFPS(60);

    // Dados do jogo
    SaveData dados;
    dados.jogador = (Vector2){300, 300};
    dados.score = 0;

    // Velocidade
    float velocidade = 300;

    while (!WindowShouldClose())
    {
        // UPDATE
        float delta = GetFrameTime();

        // Movimento
        if (IsKeyDown(KEY_RIGHT))
            dados.jogador.x += velocidade * delta;

        if (IsKeyDown(KEY_LEFT))
            dados.jogador.x -= velocidade * delta;

        if (IsKeyDown(KEY_UP))
            dados.jogador.y -= velocidade * delta;

        if (IsKeyDown(KEY_DOWN))
            dados.jogador.y += velocidade * delta;

        // Score
        if (IsKeyPressed(KEY_P))
        {
            dados.score += 10;
        }

        // SAVE
        if (IsKeyPressed(KEY_S))
        {
            SalvarJogo(dados);
        }

        // LOAD
        if (IsKeyPressed(KEY_L))
        {
            CarregarJogo(&dados);
        }

        // DRAW
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Jogador
        DrawRectangleV(dados.jogador, (Vector2){50, 50}, BLUE);

        // HUD
        DrawRectangle(0, 0, 1200, 140, Fade(LIGHTGRAY, 0.9f));
        DrawText("Save System em Raylib", 20, 20, 30, DARKBLUE);
        DrawText("Setas = mover", 20, 60, 20, DARKGRAY);
        DrawText("P = ganha score", 20, 90, 20, DARKGRAY);
        DrawText("S = salvar | L = carregar", 220, 90, 20, MAROON);
        DrawText(TextFormat("Score: %d", dados.score), 520, 90, 20, BLACK);
        DrawText(TextFormat("Posicao: %.0f %.0f", dados.jogador.x, dados.jogador.y), 720, 90, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
