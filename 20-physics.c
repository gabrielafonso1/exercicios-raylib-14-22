// =========================================
// EXERCÍCIO 20 - PHYSICS (FÍSICA BÁSICA)
// =========================================

#include "raylib.h"

int main(void)
{
    InitWindow(1200, 700, "Exercício 20 - Physics em Raylib");
    SetTargetFPS(60);

    // Posição do jogador
    Vector2 jogador = { 200, 300 };

    // Velocidade vertical
    float velocidadeY = 0;

    // Velocidade horizontal
    float velocidadeX = 300;

    // Gravidade
    float gravidade = 900;

    // Força do pulo
    float forcaPulo = -500;

    // Verifica se está no chão
    bool noChao = false;

    // Chão
    Rectangle chao = { 0, 600, 1200, 100 };

    while (!WindowShouldClose())
    {
        // UPDATE
        float delta = GetFrameTime();

        // Movimento horizontal
        if (IsKeyDown(KEY_RIGHT))
        {
            jogador.x += velocidadeX * delta;
        }

        if (IsKeyDown(KEY_LEFT))
        {
            jogador.x -= velocidadeX * delta;
        }

        // Pulo - só pula se estiver no chão
        if (IsKeyPressed(KEY_SPACE) && noChao)
        {
            velocidadeY = forcaPulo;
            noChao = false;
        }

        // Gravidade
        velocidadeY += gravidade * delta;

        // Movimento vertical
        jogador.y += velocidadeY * delta;

        // Hitbox do jogador
        Rectangle jogadorRect = { jogador.x, jogador.y, 50, 50 };

        // Colisão com chão
        if (CheckCollisionRecs(jogadorRect, chao))
        {
            jogador.y = chao.y - 50;
            velocidadeY = 0;
            noChao = true;
        }

        // DRAW
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Chão
        DrawRectangleRec(chao, DARKGREEN);

        // Jogador
        DrawRectangleV(jogador, (Vector2){50, 50}, BLUE);

        // HUD
        DrawRectangle(0, 0, 1200, 120, Fade(LIGHTGRAY, 0.9f));
        DrawText("Physics em Raylib", 20, 20, 30, DARKBLUE);
        DrawText("Setas = mover | ESPACO = pular", 20, 60, 20, DARKGRAY);
        DrawText(TextFormat("Velocidade Y: %.2f", velocidadeY), 20, 90, 20, BLACK);
        DrawText(TextFormat("Posicao Y: %.2f", jogador.y), 320, 90, 20, BLACK);
        DrawText(TextFormat("No Chao: %s", noChao ? "SIM" : "NAO"), 620, 90, 20, BLACK);
        DrawText("Fisica = aceleracao + velocidade + colisao", 720, 90, 20, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
