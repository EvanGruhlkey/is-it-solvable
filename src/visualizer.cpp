#include "visualizer.hpp"
#include "explorer.hpp"
#include "raylib.h"

#include <array>
#include <algorithm>

#define NANOSVG_IMPLEMENTATION
#include "nanosvg.h"

#define NANOSVGRAST_IMPLEMENTATION
#include "nanosvgrast.h"

Texture2D loadPiece(const char* path) {
    NSVGimage* svg = nsvgParseFromFile(path, "px", 96);

    if (!svg) return {};

    constexpr int size = 128;

    std::vector<unsigned char> pixels(size * size * 4);

    NSVGrasterizer* rasterizer = nsvgCreateRasterizer();

    if (!rasterizer || svg->width <= 0 || svg->height <= 0) {
        if (rasterizer) nsvgDeleteRasterizer(rasterizer);
        nsvgDelete(svg);
        return {};
    }

    float scale = size / std::max(svg->width, svg->height);

    nsvgRasterize(
        rasterizer, svg,
        (size - svg->width * scale) / 2,
        (size - svg->height * scale) / 2,
        scale,
        pixels.data(),
        size, size, size * 4
    );

    Image image{
        pixels.data(),
        size, size, 1,
        PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    Texture2D texture = LoadTextureFromImage(image);

    nsvgDeleteRasterizer(rasterizer);
    nsvgDelete(svg);

    return texture;
}
void drawBoard(
    const Board& board,
    const std::array<Texture2D, 7>& textures
) {
    int cell = std::min(
        480 / board.width,
        480 / board.height
    );

    int startX = 40 + (480 - board.width * cell) / 2;
    int startY = 100 + (480 - board.height * cell) / 2;

    for (int y = 0; y < board.height; y++) {
        for (int x = 0; x < board.width; x++) {

            int screenX = startX + x * cell;
            int screenY = startY +
                (board.height - 1 - y) * cell;

            Color color = (x + y) % 2 == 0
                ? Color{113, 139, 155, 255}
                : Color{220, 228, 232, 255};

            DrawRectangle(
                screenX, screenY,
                cell, cell, color
            );

            Piece piece = board.squares[
                y * board.width + x
            ];

            if (piece == Piece::Empty) continue;

            int id = static_cast<int>(piece);
            Texture2D texture = textures[id];

            if (texture.id == 0) {
                const char symbols[] = ".KNRknr";
                char label[] = {symbols[id], '\0'};

                DrawText(label, screenX + cell / 3,
                         screenY + cell / 3,
                         cell / 3, BLACK);
                continue;
            }

            DrawTexturePro(
                texture,
                {0, 0, (float)texture.width,
                       (float)texture.height},
                {(float)screenX, (float)screenY,
                 (float)cell, (float)cell},
                {0, 0},
                0,
                WHITE
            );
        }
    }
}
void runVisualizer(const std::vector<Board>& boards) {
    if (boards.empty()) return;

    InitWindow(960, 680, "Chess Frontier");
    SetTargetFPS(30);

    std::array<Texture2D, 7> textures{};

    const char* files[] = {
        "",
        "assets/wK.svg",
        "assets/wN.svg",
        "assets/wR.svg",
        "assets/bK.svg",
        "assets/bN.svg",
        "assets/bR.svg"
    };

    for (int i = 1; i < 7; i++) {
        textures[i] = loadPiece(files[i]);
    }

    size_t index = 0;
    Explorer explorer(boards[index]);

    bool running = true;
    bool autoAdvance = true;
    int speed = 1;
    double completedAt = -1;

    auto changeBoard = [&](size_t next) {
        index = next;
        explorer = Explorer(boards[index]);
        completedAt = -1;
    };

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_SPACE)) {
            running = !running;
        }

        if (IsKeyPressed(KEY_A)) {
            autoAdvance = !autoAdvance;
        }

        if (IsKeyPressed(KEY_UP)) {
            speed = std::min(speed * 10, 1000);
        }

        if (IsKeyPressed(KEY_DOWN)) {
            speed = std::max(speed / 10, 1);
        }

        if (IsKeyPressed(KEY_RIGHT)) {
            changeBoard((index + 1) % boards.size());
        }

        if (IsKeyPressed(KEY_LEFT)) {
            changeBoard(
                (index + boards.size() - 1) % boards.size()
            );
        }

        if (running) {
            for (int i = 0; i < speed; i++) {
                if (!explorer.step()) break;
            }
        }

        bool stopped =
            explorer.finished() || explorer.limitReached;

        if (stopped && completedAt < 0) {
            completedAt = GetTime();
        }

        if (running && autoAdvance && stopped &&
            GetTime() - completedAt > 2.0 &&
            index + 1 < boards.size()) {
            changeBoard(index + 1);
        }

        size_t displayed = explorer.expanded > 0
            ? explorer.expanded - 1 : 0;

        const Board& board = explorer.positions[displayed];

        BeginDrawing();

        ClearBackground({24, 28, 32, 255});

        DrawText("CHESS FRONTIER", 40, 30, 28, WHITE);

        drawBoard(board, textures);

        DrawText(
            TextFormat("%dx%d Chess", board.width, board.height),
            560, 110, 32, WHITE
        );

        DrawText("Discovered positions", 560, 180, 20, GRAY);

        DrawText(
            TextFormat("%zu", explorer.positions.size()),
            560, 210, 42, WHITE
        );

        DrawText("Expanded positions", 560, 280, 20, GRAY);

        DrawText(
            TextFormat("%zu", explorer.expanded),
            560, 310, 32, WHITE
        );

        DrawText(
            explorer.limitReached ? "LIMIT REACHED" :
            explorer.finished() ? "GRAPH COMPLETE" :
            running ? "EXPLORING" : "PAUSED",
            560, 385, 22, SKYBLUE
        );

        DrawText("Outcome: Not calculated",
                 560, 430, 20, GRAY);

        DrawText(
            TextFormat("Steps per frame: %d", speed),
            560, 470, 20, GRAY
        );

        DrawText("Space: Pause | Left/Right: Board",
                 40, 610, 18, LIGHTGRAY);

        DrawText("Up/Down: Speed | A: Auto advance",
                 40, 640, 18, LIGHTGRAY);

        EndDrawing();
    }

    for (int i = 1; i < 7; i++) {
        if (textures[i].id != 0) {
            UnloadTexture(textures[i]);
        }
    }

    CloseWindow();
}