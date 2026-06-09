// =========================================
// EXERCÍCIO 17 - ANIMAÇÃO COM SPRITE SHEET
// =========================================

#include "raylib.h"

int main(void)
{
    InitWindow(1000, 600, "Exercício 17 - Sprite Sheet");
    SetTargetFPS(60);

    // Carrega textura (simularemos com retângulos)
    // Texture2D sprite = LoadTexture("player.png");

    // Quantidade de frames
    int frames = 4;

    // Frame atual
    int frameAtual = 0;

    // Simulando dimensões de sprite
    int larguraFrame = 64;
    int alturaFrame = 64;

    // Controle do tempo da animação
    float tempoAnimacao = 0;
    float velocidadeAnimacao = 0.15f;

    // Posição do personagem
    Vector2 posicao = { 450, 250 };

    while (!WindowShouldClose())
    {
        // UPDATE
        float delta = GetFrameTime();

        // Atualiza tempo da animação
        tempoAnimacao += delta;

        // Troca frame
        if (tempoAnimacao >= velocidadeAnimacao)
        {
            frameAtual++;

            if (frameAtual >= frames)
            {
                frameAtual = 0;
            }

            tempoAnimacao = 0;
        }

        // Movimento do personagem
        if (IsKeyDown(KEY_RIGHT))
            posicao.x += 200 * delta;

        if (IsKeyDown(KEY_LEFT))
            posicao.x -= 200 * delta;

        if (IsKeyDown(KEY_UP))
            posicao.y -= 200 * delta;

        if (IsKeyDown(KEY_DOWN))
            posicao.y += 200 * delta;

        // DRAW
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Animacao com Sprite Sheet", 20, 20, 30, DARKBLUE);
        DrawText("Use as setas para mover", 20, 60, 20, DARKGRAY);

        // Desenha sprite animado (simulado com retângulos coloridos)
        Color cores[] = {BLUE, SKYBLUE, DARKBLUE, PURPLE};
        DrawRectangleV(
            posicao,
            (Vector2){larguraFrame, alturaFrame},
            cores[frameAtual]
        );

        DrawText(TextFormat("Frame Atual: %d", frameAtual), 20, 100, 20, BLACK);
        DrawText("Sprite Sheet = varios frames em uma unica imagem", 20, 560, 18, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
