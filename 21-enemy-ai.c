// =========================================
// EXERCÍCIO 21 - ENEMY AI (IA DE INIMIGOS)
// =========================================

#include "raylib.h"
#include <math.h>

// Estados do inimigo
typedef enum EnemyState
{
    IDLE,
    PATROL,
    CHASE
} EnemyState;

// Struct do inimigo
typedef struct Enemy
{
    Vector2 posicao;
    float velocidade;
    int direcao;
    EnemyState estado;
} Enemy;

int main(void)
{
    InitWindow(1200, 700, "Exercício 21 - Enemy AI");
    SetTargetFPS(60);

    // Jogador
    Vector2 jogador = { 300, 300 };
    float velocidadeJogador = 300;

    // Inimigo
    Enemy inimigo;
    inimigo.posicao = (Vector2){ 700, 300 };
    inimigo.velocidade = 150;
    inimigo.direcao = 1;
    inimigo.estado = PATROL;

    while (!WindowShouldClose())
    {
        // UPDATE
        float delta = GetFrameTime();

        // Movimento do jogador
        if (IsKeyDown(KEY_RIGHT))
            jogador.x += velocidadeJogador * delta;

        if (IsKeyDown(KEY_LEFT))
            jogador.x -= velocidadeJogador * delta;

        if (IsKeyDown(KEY_UP))
            jogador.y -= velocidadeJogador * delta;

        if (IsKeyDown(KEY_DOWN))
            jogador.y += velocidadeJogador * delta;

        // Distância entre jogador e inimigo
        float distancia = Vector2Distance(jogador, inimigo.posicao);

        // Troca de estado
        if (distancia < 250)
        {
            inimigo.estado = CHASE;
        }
        else
        {
            inimigo.estado = PATROL;
        }

        // IA - Patrulha
        if (inimigo.estado == PATROL)
        {
            inimigo.posicao.x += inimigo.velocidade * inimigo.direcao * delta;

            if (inimigo.posicao.x > 900)
            {
                inimigo.direcao = -1;
            }

            if (inimigo.posicao.x < 500)
            {
                inimigo.direcao = 1;
            }
        }

        // IA - Perseguição
        if (inimigo.estado == CHASE)
        {
            Vector2 direcao = Vector2Subtract(jogador, inimigo.posicao);
            direcao = Vector2Normalize(direcao);

            inimigo.posicao.x += direcao.x * inimigo.velocidade * 1.5f * delta;
            inimigo.posicao.y += direcao.y * inimigo.velocidade * 1.5f * delta;
        }

        // DRAW
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Chão
        DrawRectangle(0, 620, 1200, 80, DARKGREEN);

        // Jogador
        DrawRectangleV(jogador, (Vector2){50, 50}, BLUE);

        // Inimigo
        Color corInimigo;
        if (inimigo.estado == PATROL)
        {
            corInimigo = ORANGE;
        }
        else
        {
            corInimigo = RED;
        }

        DrawRectangleV(inimigo.posicao, (Vector2){50, 50}, corInimigo);

        // Linha de visão
        if (inimigo.estado == CHASE)
        {
            DrawLineV(jogador, inimigo.posicao, RED);
        }

        // HUD
        DrawRectangle(0, 0, 1200, 120, Fade(LIGHTGRAY, 0.9f));
        DrawText("Enemy AI em Raylib", 20, 20, 30, DARKBLUE);
        DrawText("Setas = mover jogador", 20, 60, 20, DARKGRAY);
        DrawText(TextFormat("Distancia: %.2f", distancia), 20, 90, 20, BLACK);
        DrawText(TextFormat("Estado: %s", inimigo.estado == PATROL ? "PATROL" : "CHASE"), 320, 90, 20, BLACK);
        DrawText("Laranja = patrulha | Vermelho = perseguicao", 650, 90, 20, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
