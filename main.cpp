#include "raylib.h"
#include <string>
using namespace std;

int main() {
    InitWindow(1040, 780, "Pixel Art Gallery Card");
    SetTargetFPS(60);

    string title = "PINE CAMPFIRE CARD";
    string theme = "Theme: 24x24 Wilderness Pixel Gallery";
    string name = "Areeba Rehman";
    string roll = "260201053";
    string section = "CS 07 A";
    string card = "Card #01";

    string colorNames[10] = {
        "Night Sky", "Star Cream", "Pine Dark", "Pine Leaf", "Tent Coral",
        "Tent Warm", "Tent Door", "Fire Gold", "Ember Red", "Forest Soil"
    };

    Color palette[10] = {
        {20, 28, 48, 255},
        {248, 240, 195, 255},
        {26, 78, 62, 255},
        {56, 128, 92, 255},
        {222, 108, 72, 255},
        {245, 178, 92, 255},
        {68, 44, 38, 255},
        {255, 215, 75, 255},
        {235, 85, 45, 255},
        {78, 54, 40, 255}
    };

    int art[24][24] = {
        {0,1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,1},
        {0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0},
        {0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0},
        {0,0,2,3,2,0,0,0,0,1,0,0,0,0,0,0,0,0,0,2,3,2,0,0},
        {0,2,3,3,3,2,0,0,0,0,0,0,0,0,0,0,0,0,2,3,3,3,2,0},
        {0,0,2,3,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,3,2,0,0},
        {0,2,3,3,3,2,0,0,0,0,0,0,0,0,0,0,0,0,2,3,3,3,2,0},
        {2,3,3,2,3,3,2,0,0,0,0,0,0,0,0,0,0,2,3,3,2,3,3,2},
        {0,0,2,3,2,0,0,0,0,0,0,4,4,0,0,0,0,0,0,2,3,2,0,0},
        {0,2,3,3,3,2,0,0,0,0,4,5,5,4,0,0,0,0,2,3,3,3,2,0},
        {2,3,3,2,3,3,2,0,0,4,5,5,5,5,4,0,0,2,3,3,2,3,3,2},
        {0,0,0,2,0,0,0,0,4,5,5,6,6,5,5,4,0,0,0,0,2,0,0,0},
        {0,0,0,2,0,0,0,4,5,5,6,6,6,6,5,5,4,0,0,0,2,0,0,0},
        {0,0,0,2,0,0,4,5,5,6,6,6,6,6,6,5,5,4,0,0,2,0,0,0},
        {0,0,0,2,0,4,5,5,4,6,6,6,6,6,6,4,5,5,4,0,2,0,0,0},
        {0,0,0,2,4,5,5,4,4,4,6,6,6,6,4,4,4,5,5,4,2,0,0,0},
        {0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,2,0,0,0},
        {9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9},
        {9,9,9,9,9,9,9,9,9,0,0,0,8,0,0,0,9,9,9,9,9,9,9,9},
        {9,9,9,9,9,9,9,9,0,0,0,8,7,8,0,0,0,9,9,9,9,9,9,9},
        {9,9,9,9,9,9,9,9,0,0,8,7,7,7,8,0,0,9,9,9,9,9,9,9},
        {9,9,9,9,9,9,9,9,9,6,8,7,7,7,8,6,9,9,9,9,9,9,9,9},
        {9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9},
        {9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9}
    };

    int count[10] = {0};
    for (int r = 0; r < 24; r++) {
        for (int c = 0; c < 24; c++) {
            int code = art[r][c];
            count[code]++;
        }
    }

    int totalCells = 24 * 24;
    int artworkPixels = totalCells - count[0];

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground({14, 18, 32, 255});

        DrawRectangleLines(20, 20, 1000, 740, {245, 178, 92, 255});

        DrawRectangle(36, 36, 968, 80, {24, 32, 52, 255});
        DrawRectangleLines(36, 36, 968, 80, {245, 178, 92, 255});
        DrawText(title.c_str(), 56, 52, 28, WHITE);
        DrawText(theme.c_str(), 56, 86, 18, {245, 178, 92, 255});

        DrawRectangle(36, 132, 540, 550, {24, 32, 52, 255});
        DrawRectangleLines(36, 132, 540, 550, {245, 178, 92, 255});
        DrawText("24x24 PIXEL ART CANVAS", 195, 146, 18, LIGHTGRAY);

        for (int r = 0; r < 24; r++) {
            for (int c = 0; c < 24; c++) {
                int code = art[r][c];
                int x = 66 + c * 20;
                int y = 176 + r * 20;

                DrawRectangle(x, y, 20, 20, palette[code]);
                DrawRectangleLines(x, y, 20, 20, {36, 46, 68, 255});
            }
        }

        DrawRectangle(592, 132, 412, 550, {24, 32, 52, 255});
        DrawRectangleLines(592, 132, 412, 550, {245, 178, 92, 255});
        DrawText("COLOR LEGEND", 614, 148, 20, WHITE);

        for (int i = 0; i < 10; i++) {
            int y = 184 + i * 32;
            DrawRectangle(614, y, 20, 20, palette[i]);
            DrawRectangleLines(614, y, 20, 20, WHITE);

            string label = to_string(i) + " - " + colorNames[i];
            DrawText(label.c_str(), 644, y + 2, 16, WHITE);

            string px = to_string(count[i]) + " px";
            DrawText(px.c_str(), 935, y + 2, 16, {245, 178, 92, 255});
        }

        DrawText(("Total Cells: " + to_string(totalCells)).c_str(), 614, 530, 17, LIGHTGRAY);
        DrawText(("Artwork Pixels: " + to_string(artworkPixels)).c_str(), 614, 558, 17, LIGHTGRAY);
        DrawText("Colors Used: 10 (0-9)", 614, 586, 17, LIGHTGRAY);

        DrawRectangle(36, 698, 968, 48, {24, 32, 52, 255});
        DrawRectangleLines(36, 698, 968, 48, {245, 178, 92, 255});

        string footer = "Student: " + name + " | Roll No: " + roll + " | Section: " + section;
        DrawText(footer.c_str(), 56, 714, 18, LIGHTGRAY);
        DrawText(card.c_str(), 910, 714, 18, {245, 178, 92, 255});

        EndDrawing();
    }

    CloseWindow();
    return 0;
}