#include "visualizer.hpp"
#include "explorer.hpp"
#include "solver.hpp"
#include "raylib.h"

#include <array>
#include <algorithm>
#include <iostream>

#define NANOSVG_IMPLEMENTATION
#include "nanosvg.h"

#define NANOSVGRAST_IMPLEMENTATION
#include "nanosvgrast.h"

constexpr int HEADER_HEIGHT = 40;
constexpr int TILE_SIZE = 80;
constexpr int BOARD_PADDING = 12;
constexpr int MIN_WINDOW_WIDTH = 120;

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
        rasterizer,
        svg,
        (size - svg->width * scale) / 2,
        (size - svg->height * scale) / 2,
        scale,
        pixels.data(),
        size,
        size,
        size * 4
    );

    Image image{
        pixels.data(),
        size,
        size,
        1,
        PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
    };

    Texture2D texture = LoadTextureFromImage(image);

    nsvgDeleteRasterizer(rasterizer);
    nsvgDelete(svg);

    return texture;
}

int windowWidth(const Board& board) {
    return std::max(
        MIN_WINDOW_WIDTH,
        board.width * TILE_SIZE + 2 * BOARD_PADDING
    );
}

int windowHeight(const Board& board) {
    return board.height * TILE_SIZE +
           HEADER_HEIGHT +
           2 * BOARD_PADDING;
}

void drawBoard(
    const Board& board,
    const std::array<Texture2D, 7>& textures
) {
    int cell = std::min({
        TILE_SIZE,
        (GetScreenWidth() - 2 * BOARD_PADDING) / board.width,
        (GetScreenHeight() - HEADER_HEIGHT -
            2 * BOARD_PADDING) / board.height
    });

    if (cell <= 0) return;

    int startX =
        (GetScreenWidth() - board.width * cell) / 2;

    int startY = HEADER_HEIGHT +
        (GetScreenHeight() - HEADER_HEIGHT -
         board.height * cell) / 2;

    for (int rank = 0; rank < board.height; ++rank) {
        for (int file = 0; file < board.width; ++file) {

            int screenX = startX + file * cell;

            int screenY = startY +
                board.screenRow(rank) * cell;

            Color color = (file + rank) % 2 == 0
                ? Color{113, 139, 155, 255}
                : Color{220, 228, 232, 255};

            DrawRectangle(
                screenX,
                screenY,
                cell,
                cell,
                color
            );

            Piece piece = board.squares[
                board.index(file, rank)
            ];

            if (piece == Piece::Empty) continue;

            int id = static_cast<int>(piece);

            Texture2D texture = textures[id];

            if (texture.id == 0) {
                const char symbols[] = ".KNRknr";
                char label[] = {symbols[id], '\0'};

                DrawText(
                    label,
                    screenX + cell / 3,
                    screenY + cell / 3,
                    cell / 3,
                    DARKGRAY
                );

                continue;
            }

            DrawTexturePro(
                texture,
                {
                    0,
                    0,
                    (float)texture.width,
                    (float)texture.height
                },
                {
                    (float)screenX,
                    (float)screenY,
                    (float)cell,
                    (float)cell
                },
                {0, 0},
                0,
                WHITE
            );
        }
    }
}

void runVisualizer(const std::vector<Board>& boards) {
    if (boards.empty()) return;

    InitWindow(
        windowWidth(boards[0]),
        windowHeight(boards[0]),
        TextFormat(
            "%d x %d",
            boards[0].width,
            boards[0].height
        )
    );

    SetTargetFPS(60);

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

    double speed = 5.0;
    double stepCredit = 0.0;
    double completedAt = -1;

    auto changeBoard = [&](size_t next) {
        index = next;

        explorer = Explorer(boards[index]);

        completedAt = -1;
        stepCredit = 0.0;

        SetWindowSize(
            windowWidth(boards[index]),
            windowHeight(boards[index])
        );

        SetWindowTitle(
            TextFormat(
                "%d x %d",
                boards[index].width,
                boards[index].height
            )
        );
    };

    while (!WindowShouldClose()) {

        if (IsKeyPressed(KEY_SPACE)) {
            running = !running;
        }

        if (IsKeyPressed(KEY_A)) {
            autoAdvance = !autoAdvance;
        }

        if (IsKeyPressed(KEY_UP)) {
            speed = std::min(speed * 2.0, 30000.0);
        }

        if (IsKeyPressed(KEY_DOWN)) {
            speed = std::max(speed / 2.0, 0.25);
        }

        if (IsKeyPressed(KEY_RIGHT)) {
            changeBoard(
                (index + 1) % boards.size()
            );
        }

        if (IsKeyPressed(KEY_LEFT)) {
            changeBoard(
                (index + boards.size() - 1) % boards.size()
            );
        }

        if (IsKeyPressed(KEY_R)) {
            changeBoard(index);
        }

        if (IsKeyPressed(KEY_N)) {
            running = false;
            stepCredit = 0.0;
            explorer.step();
        }

        if (running) {
            stepCredit += GetFrameTime() * speed;

            stepCredit = std::min(stepCredit, 1000.0);

            while (stepCredit >= 1.0) {
                if (!explorer.step()) {
                    stepCredit = 0.0;
                    break;
                }

                stepCredit -= 1.0;
            }
        }

        bool stopped =
            explorer.finished() ||
            explorer.limitReached;

        // Solve the complete graph and print the results.
        if (stopped && completedAt < 0) {

            const Board& start = boards[index];

            std::cout << "\nBoard: "
                      << start.width << "x"
                      << start.height << "\n";

            std::cout << "Positions: "
                      << explorer.positions.size() << "\n";

            if (explorer.finished()) {

                Solution solution = solveGraph(explorer);

                std::cout << "Outcome: "
                          << outcomeName(
                              solution.outcomes[0],
                              start.whiteToMove
                          ) << "\n";

                if (solution.mateDistance[0] >= 0) {
                    std::cout << "Distance to mate: "
                              << solution.mateDistance[0]
                              << " half-moves\n";
                }

            } else {
                std::cout << "Outcome: Unresolved\n";
            }

            std::cout << std::endl;

            completedAt = GetTime();
        }

        if (running &&
            autoAdvance &&
            stopped &&
            GetTime() - completedAt > 2.0 &&
            index + 1 < boards.size()) {

            changeBoard(index + 1);
        }

        size_t displayed = explorer.expanded > 0
            ? explorer.expanded - 1
            : 0;

        const Board& board = explorer.positions[displayed];

        BeginDrawing();

        ClearBackground({240, 240, 240, 255});

        const char* dimensions = TextFormat(
            "%d x %d",
            board.width,
            board.height
        );

        int fontSize = 20;

        int textWidth = MeasureText(dimensions, fontSize);

        DrawText(
            dimensions,
            (GetScreenWidth() - textWidth) / 2,
            (HEADER_HEIGHT - fontSize) / 2,
            fontSize,
            DARKGRAY
        );

        drawBoard(board, textures);

        EndDrawing();
    }

    for (int i = 1; i < 7; i++) {
        if (textures[i].id != 0) {
            UnloadTexture(textures[i]);
        }
    }

    CloseWindow();
}
