# Exercícios 14-22: Raylib - Ponteiros e Malloc

Soluções dos exercícios de programação em C usando a biblioteca Raylib.

## 📋 Lista de Exercícios

| # | Exercício | Arquivo | Conceitos |
|---|-----------|---------|-----------|
| 14 | Menu | `14-menu.c` | Estados do jogo, enum, navegação |
| 15 | HUD | `15-hud.c` | Interface, barra de vida, TextFormat |
| 16 | Partículas | `16-particulas.c` | Structs, arrays, explosões |
| 17 | Sprite Sheet | `17-animacao-sprite-sheet.c` | Animação 2D, frames |
| 18 | Camera2D | `18-camera2d.c` | Câmera, zoom, rotação, mundo grande |
| 19 | Tilemap | `19-tilemap.c` | Mapas 2D, grid, colisão de cenário |
| 20 | Physics | `20-physics.c` | Gravidade, pulo, física básica |
| 21 | Enemy AI | `21-enemy-ai.c` | IA, perseguição, patrulha |
| 22 | Save System | `22-save-system.c` | Arquivos, persistência, fopen/fprintf |

## 🔧 Como Compilar

### Pré-requisitos

1. **GCC** (compilador C)
2. **Raylib** (biblioteca gráfica)

### Linux / MacOS

```bash
# Instalar Raylib (Ubuntu/Debian)
sudo apt install libraylib-dev

# Compilar um exercício
gcc 14-menu.c -o 14-menu -lraylib -lm

# Executar
./14-menu
```

### Windows (MinGW)

```bash
# Compilar
gcc 14-menu.c -o 14-menu.exe -lraylib -lopengl32 -lgdi32 -lwinmm

# Executar
14-menu.exe
```

### Compilar todos os exercícios (Linux/MacOS)

```bash
#!/bin/bash
for file in *.c; do
    name="${file%.c}"
    gcc "$file" -o "$name" -lraylib -lm
    echo "✓ Compilado: $name"
done
```

## 🎮 Como Usar

Cada exercício tem controles específicos mostrados na tela:

- **Setas**: Movimento do jogador
- **Espaço**: Ação (pulo, explosão, etc.)
- **Mouse**: Interações específicas
- **Teclas especiais**: Mostradas no HUD de cada programa

## 📚 Conceitos de Programação

### Exercício 14 - Menu
- `enum` para estados
- Máquina de estados
- Navegação entre telas

### Exercício 15 - HUD
- TextFormat para formatação
- Barras visuais
- Interface do usuário

### Exercício 16 - Partículas
- Arrays de structs
- Sistema de ativação/desativação
- Tempo de vida

### Exercício 17 - Animação
- Sprite sheets
- Frames de animação
- Looping temporal

### Exercício 18 - Camera2D
- BeginMode2D / EndMode2D
- Zoom e rotação
- Mundo maior que tela

### Exercício 19 - Tilemap
- Matrizes 2D
- Grid-based collision
- Renderização de tiles

### Exercício 20 - Physics
- Gravidade e aceleração
- Delta time
- Colisão com solo

### Exercício 21 - Enemy AI
- Máquina de estados
- Vector2Distance
- Patrulha e perseguição

### Exercício 22 - Save System
- fopen, fprintf, fscanf
- Ponteiros para structs
- Persistência de dados

## 🐛 Resolução de Problemas

### Erro: "raylib.h: No such file or directory"
```bash
# Ubuntu/Debian
sudo apt install libraylib-dev

# MacOS (Homebrew)
brew install raylib
```

### Erro de linkagem
Certifique-se de incluir as flags:
```bash
-lraylib -lm
```

## 📖 Referências

- [Raylib Official](https://www.raylib.com/)
- [Raylib Cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)
- [Tutorial Original](https://github.com/murilloed/Pointer-malloc-Learning-Game---C-Language)

## 👤 Autor

Exercícios resolvidos para compartilhar com o professor.

## 📝 Licença

Código educacional - livre para uso acadêmico.
