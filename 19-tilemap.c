// =========================================
// EXERCÍCIO 19 - TILEMAP
// =========================================

#include "raylib.h"

// Quantidade de colunas
#define MAP_WIDTH 20

// Quantidade de linhas
#define MAP_HEIGHT 12

// Tamanho de cada tile
#define TILE_SIZE 64

int main(void)
{
    InitWindow(MAP_WIDTH * TILE_SIZE, MAP_HEIGHT * TILE_SIZE, "Exercício 19 - Tilemap em Raylib");
    SetTargetFPS(60);

    // Matriz do mapa
    int mapa[MAP_HEIGHT][MAP_WIDTH] =
    {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,2,2,0,0,0,3,3,0,0,0,0,0,2,2,0,0,0,1},
        {1,0,0,0,0,0,0,3,3,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,2,2,2,2,2,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,3,3,0,0,0,0,0,0,0,2,2,2,0,0,0,0,1},
        {1,0,0,3,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    // Jogador
    Vector2 jogador = { 100, 100 };
    float velocidade = 250;

    while (!WindowShouldClose())
    {
        // UPDATE
        float delta = GetFrameTime();

        // Guarda posição antiga
        Vector2 antigaPosicao = jogador;

        // Movimento
        if (IsKeyDown(KEY_RIGHT))
            jogador.x += velocidade * delta;

        if (IsKeyDown(KEY_LEFT))
            jogador.x -= velocidade * delta;

        if (IsKeyDown(KEY_UP))
            jogador.y -= velocidade * delta;

        if (IsKeyDown(KEY_DOWN))
            jogador.y += velocidade * delta;

        // Colisão com tiles
        int coluna = jogador.x / TILE_SIZE;
        int linha = jogador.y / TILE_SIZE;

        // Verifica limites
        if (linha >= 0 && linha < MAP_HEIGHT && coluna >= 0 && coluna < MAP_WIDTH)
        {
            // Tile sólido
            if (mapa[linha][coluna] == 1)
            {
                // Volta posição antiga
                jogador = antigaPosicao;
            }
        }

        // DRAW
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Desenha mapa
        for (int linha = 0; linha < MAP_HEIGHT; linha++)
        {
            for (int coluna = 0; coluna < MAP_WIDTH; coluna++)
            {
                int x = coluna * TILE_SIZE;
                int y = linha * TILE_SIZE;
                int tile = mapa[linha][coluna];

                // Tile parede
                if (tile == 1)
                {
                    DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, DARKGRAY);
                }
                // Tile grama
                else if (tile == 2)
                {
                    DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, GREEN);
                }
                // Tile água
                else if (tile == 3)
                {
                    DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, BLUE);
                }
                // Tile vazio
                else
                {
                    DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, LIGHTGRAY);
                }
            }
        }

        // Desenha jogador
        DrawRectangleV(jogador, (Vector2){40, 40}, RED);

        // HUD
        DrawRectangle(0, 0, 1280, 90, Fade(LIGHTGRAY, 0.9f));
        DrawText("Tilemap em Raylib", 20, 20, 30, DARKBLUE);
        DrawText("Setas = mover jogador", 20, 55, 20, DARKGRAY);
        DrawText("Tilemaps = mapas feitos com blocos", 700, 55, 20, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
