// =========================================
// EXERCÍCIO 16 - SISTEMA DE PARTÍCULAS
// =========================================

#include "raylib.h"

// Define quantidade máxima de partículas
#define MAX_PARTICULAS 100

// Cria a estrutura da partícula
typedef struct Particula
{
    Vector2 posicao;
    Vector2 velocidade;
    float tamanho;
    float tempoVida;
    bool ativa;
    Color cor;
} Particula;

// Função para criar explosão
void CriarExplosao(Particula particulas[], Vector2 origem)
{
    for (int i = 0; i < MAX_PARTICULAS; i++)
    {
        if (!particulas[i].ativa)
        {
            particulas[i].ativa = true;
            particulas[i].posicao = origem;
            particulas[i].velocidade.x = GetRandomValue(-200, 200) / 100.0f;
            particulas[i].velocidade.y = GetRandomValue(-200, 200) / 100.0f;
            particulas[i].tamanho = GetRandomValue(3, 8);
            particulas[i].tempoVida = 1.0f;
            particulas[i].cor = ORANGE;
        }
    }
}

int main(void)
{
    InitWindow(1000, 600, "Exercício 16 - Partículas em Raylib");
    SetTargetFPS(60);

    // Cria vetor de partículas
    Particula particulas[MAX_PARTICULAS] = { 0 };

    // Posição inicial da explosão
    Vector2 origem = { 500, 300 };

    while (!WindowShouldClose())
    {
        // UPDATE
        float delta = GetFrameTime();

        // Se apertar ESPAÇO, cria explosão
        if (IsKeyPressed(KEY_SPACE))
        {
            CriarExplosao(particulas, origem);
        }

        // Move origem com o mouse
        origem = GetMousePosition();

        // Atualiza partículas
        for (int i = 0; i < MAX_PARTICULAS; i++)
        {
            if (particulas[i].ativa)
            {
                // Move partícula
                particulas[i].posicao.x += particulas[i].velocidade.x * 100 * delta;
                particulas[i].posicao.y += particulas[i].velocidade.y * 100 * delta;

                // Reduz tempo de vida
                particulas[i].tempoVida -= delta;

                // Reduz tamanho
                particulas[i].tamanho -= delta * 3;

                // Desativa se acabou
                if (particulas[i].tempoVida <= 0 || particulas[i].tamanho <= 0)
                {
                    particulas[i].ativa = false;
                }
            }
        }

        // DRAW
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Sistema de Particulas", 20, 20, 30, DARKBLUE);
        DrawText("Mova o mouse e pressione ESPACO para criar explosao", 20, 60, 20, DARKGRAY);

        // Desenha origem
        DrawCircleV(origem, 8, RED);

        // Desenha partículas
        for (int i = 0; i < MAX_PARTICULAS; i++)
        {
            if (particulas[i].ativa)
            {
                DrawCircleV(
                    particulas[i].posicao,
                    particulas[i].tamanho,
                    particulas[i].cor
                );
            }
        }

        DrawText("Particulas = posicao + velocidade + tempo de vida", 20, 560, 18, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
