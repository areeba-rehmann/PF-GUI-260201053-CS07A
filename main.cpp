#include "raylib.h"
#include <cmath>
#include <ctime>
#include <fstream>
#include <string>

float gx[5], gy[5];
float dx[5];
bool found[5];
Texture2D room, pic[5];
Sound scream, hum;
int score, lives, scare;
int last;
float timeLeft;
bool started = false;

struct Player
{
    std::string name;
    int score;
    int seconds;
};
Player top[3];
int total = 0;
std::string playerName;
bool saved = true;

void LoadScores()
{
    std::ifstream file("highestscore.txt");
    total = 0;
    while (total < 3 && file >> top[total].score >> top[total].seconds)
    {
        file.ignore();
        std::getline(file, top[total].name);
        total++;
    }
}

void SaveScore()
{
    Player me = {playerName, score, timeLeft > 0 ? (int)timeLeft : 0};

    int place = 0;
    while (place < total && (top[place].score > me.score ||
          (top[place].score == me.score && top[place].seconds > me.seconds))) place++;

    if (place == 3) return;

    if (total < 3) total++;
    for (int i = total - 1; i > place; i--) top[i] = top[i - 1];
    top[place] = me;

    std::ofstream file("highestscore.txt");
    for (int i = 0; i < total; i++)
        file << top[i].score << " " << top[i].seconds << " " << top[i].name << "\n";
}

void TypeName()
{
    int key = GetCharPressed();
    while (key > 0)
    {
        bool printable = key >= 32 && key <= 125;
        bool leadingSpace = key == 32 && playerName.empty();
        if (printable && !leadingSpace && playerName.size() < 10) playerName += (char)key;
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !playerName.empty()) playerName.pop_back();
}

void DrawScoreBoard()
{
    DrawRectangle(760, 260, 350, 180, Fade(BLACK, 0.85f));
    DrawRectangleLines(760, 260, 350, 180, GOLD);
    DrawText("TOP 3 PLAYERS", 835, 275, 26, GOLD);

    if (total == 0) DrawText("No scores yet", 860, 345, 22, LIGHTGRAY);

    for (int i = 0; i < total; i++)
    {
        int y = 320 + i * 38;
        DrawText(TextFormat("%d. %s", i + 1, top[i].name.c_str()), 775, y, 20, RAYWHITE);
        DrawText(TextFormat("%d/5", top[i].score), 990, y, 20, RAYWHITE);
        DrawText(TextFormat("%ds", top[i].seconds), 1050, y, 20, LIGHTGRAY);
    }
}

void Hide(int i)
{
    gx[i] = 80 + i * 230 + GetRandomValue(0, 80);
    gy[i] = GetRandomValue(140, 400);
    dx[i] = 0.15f;
}

void NewGame()
{
    for (int i = 0; i < 5; i++)
    {
        found[i] = false;
        Hide(i);
    }
    score = 0;
    lives = 3;
    scare = 0;
    timeLeft = 40;
    started = true;
    saved = false;
}

void DrawGhost(int i, float x, float y, float height, float visible)
{
    float size = height / pic[i].height;
    Vector2 corner = {x - pic[i].width * size / 2, y - height / 2};
    DrawTextureEx(pic[i], corner, 0, size, Fade(WHITE, visible));
}

void JumpScare(int i)
{
    last = i;
    scare = 50;
    PlaySound(scream);
}

void Update(Vector2 mouse)
{
    timeLeft -= GetFrameTime();
    bool click = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    bool hit = false;

    for (int i = 0; i < 5; i++)
    {
        if (found[i]) continue;

        if (!CheckCollisionPointCircle(mouse, {gx[i], gy[i]}, 120))
        {
            gx[i] += dx[i];
            gy[i] += 0.08f;
        }
        float left = 80 + i * 230;
        if (gx[i] < left || gx[i] > left + 80) dx[i] = -dx[i];

        if (gy[i] > 540)
        {
            lives--;
            JumpScare(i);
            Hide(i);
        }

        if (click && CheckCollisionPointRec(mouse, {gx[i] - 22, gy[i] - 45, 45, 90}))
        {
            found[i] = true;
            hit = true;
            score++;
            JumpScare(i);
        }
    }

    if (click && !hit) timeLeft -= 2;
}

void Draw(Vector2 mouse, bool playing)
{
    DrawTexture(room, 0, 0, WHITE);

    if (started)
    {
        for (int i = 0; i < 5; i++)
            if (!found[i]) DrawGhost(i, gx[i], gy[i], 90, 0.6f);

        float dark = 0.97f;
        if (GetRandomValue(1, 90) == 1) dark = 1;
        for (int i = 0; i < 5; i++)
            DrawRing(mouse, 90 + i * 16, 106 + i * 16, 0, 360, 60, Fade(BLACK, dark * (i + 1) / 6));
        DrawRing(mouse, 170, 2000, 0, 360, 90, Fade(BLACK, dark));

        bool danger = false;
        for (int i = 0; i < 5; i++)
        {
            if (found[i]) DrawGhost(i, gx[i], gy[i], 90, 1);
            else if (gy[i] > 470 || CheckCollisionPointCircle(mouse, {gx[i], gy[i]}, 180)) danger = true;
        }

        float speed = timeLeft < 10 ? 12 : 4;
        if (danger) DrawRectangleLinesEx({0, 0, 1152, 648}, 20, Fade(RED, 0.2f + 0.15f * sinf(GetTime() * speed)));

        DrawText(TextFormat("Ghosts %d/5", score), 40, 30, 30, RAYWHITE);
        DrawText(TextFormat("Time %.0f", timeLeft > 0 ? timeLeft : 0), 510, 30, 36, timeLeft < 10 ? RED : RAYWHITE);
        for (int i = 0; i < lives; i++) DrawCircle(1020 + i * 40, 46, 12, RED);
    }

    if (scare > 0)
    {
        DrawRectangle(0, 0, 1152, 648, Fade(BLACK, 0.85f));
        DrawRectangle(0, 0, 1152, 648, Fade(RED, 0.25f));
        DrawGhost(last, 576 + GetRandomValue(-12, 12), 340, 660, 1);
    }
    else if (!playing)
    {
        bool won = started && score == 5;
        DrawRectangle(0, 0, 1152, 648, Fade(BLACK, 0.55f));
        if (!won) DrawGhost(4, 920, 350, 560, 0.55f);

        const char* title = "THE LAST EXIT";
        if (started) title = won ? "YOU ESCAPED!" : "THEY GOT YOU...";
        DrawText(title, 90, 170, 76, won ? GOLD : RED);
        DrawText("Something is hiding in the dark.", 90, 290, 30, RAYWHITE);
        DrawText("Catch 5 ghosts in 40 seconds.", 90, 340, 26, LIGHTGRAY);
        DrawText("They freeze in your light. Wrong click: -2 sec.", 90, 378, 26, LIGHTGRAY);
        DrawText(TextFormat("Enter your name: %s_", playerName.c_str()), 90, 460, 36, RAYWHITE);
        DrawText("Then press ENTER", 90, 515, 30, GOLD);
        DrawScoreBoard();
    }
}

int main()
{
    InitWindow(1152, 648, "The Last Exit");
    InitAudioDevice();
    SetTargetFPS(60);
    SetRandomSeed(time(NULL));
    HideCursor();
    LoadScores();

    room = LoadTexture("assets/dungeon.png");
    for (int i = 0; i < 5; i++) pic[i] = LoadTexture(TextFormat("assets/ghost%d.png", i + 1));
    scream = LoadSound("assets/scream.wav");
    hum = LoadSound("assets/drone.wav");

    while (!WindowShouldClose())
    {
        if (!IsSoundPlaying(hum)) PlaySound(hum);
        Vector2 mouse = GetMousePosition();
        bool playing = started && score < 5 && lives > 0 && timeLeft > 0;

        if (started && !playing && !saved)
        {
            SaveScore();
            saved = true;
        }

        if (scare > 0) scare--;
        else if (playing) Update(mouse);
        else
        {
            TypeName();
            if (IsKeyPressed(KEY_ENTER) && !playerName.empty()) NewGame();
        }

        BeginDrawing();
        Draw(mouse, playing);
        EndDrawing();
    }

    for (int i = 0; i < 5; i++) UnloadTexture(pic[i]);
    UnloadTexture(room);
    UnloadSound(scream);
    UnloadSound(hum);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
