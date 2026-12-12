#include "raylib.h"
#include <iostream>

class Button
{
public:
    Texture2D texture;
    float pos[2];
    float size[2];
    Color tint;

    void draw(float scale)
    {
        Rectangle src = {0.0f, 0.0f, (float)texture.width, (float)texture.height};
        Rectangle dst = {pos[0] * scale, pos[1] * scale, size[0] * scale, size[1] * scale};
        DrawTexturePro(texture, src, dst, {0.0f, 0.0f}, 0.0f, tint);
    }

    bool button(float scale)
    {
        float x = pos[0] * scale;
        float y = pos[1] * scale;
        float w = size[0] * scale;
        float h = size[1] * scale;
        Vector2 mouse = GetMousePosition();

        return mouse.x >= x && mouse.x <= x + w &&
               mouse.y >= y && mouse.y <= y + h &&
               IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    }
};

class Notes
{
public:
    Texture2D texture;
    float pos[2];
    Color tint;

    void draw(float scale)
    {
        Rectangle src = {0.0f, 0.0f, (float)texture.width, (float)texture.height};
        Rectangle dst = {pos[0] * scale, pos[1] * scale, texture.width * scale, texture.height * scale};
        DrawTexturePro(texture, src, dst, {0.0f, 0.0f}, 0.0f, tint);
    }
};

int main()
{
    const float baseW = 1400.0f;
    const float baseH = 750.0f;
    int SW = 1400;
    int SH = 750;
    int plc_state = 0;
    bool flash_state = true;
    float timer = 0.0f;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SW, SH, "test");
    SetTargetFPS(60);

    Texture2D storymode = LoadTexture("assets/main menu/story_mode.png");
    Texture2D freeplay = LoadTexture("assets/main menu/freeplay.png");
    Texture2D bg = LoadTexture("assets/background.png");
    Texture2D notes_texture = LoadTexture("assets/main menu/images/notes/NOTE_assets.png");

    Button storymode_button;
    storymode_button.texture = storymode;
    storymode_button.pos[0] = baseW / 2.0f - 150.0f;
    storymode_button.pos[1] = baseH / 10.0f - 40.0f;
    storymode_button.size[0] = 300.0f;
    storymode_button.size[1] = 120.0f;
    storymode_button.tint = WHITE;

    Button freeplay_button;
    freeplay_button.texture = freeplay;
    freeplay_button.pos[0] = baseW / 2.0f - 150.0f;
    freeplay_button.pos[1] = storymode_button.pos[1] + 140.0f;
    freeplay_button.size[0] = 300.0f;
    freeplay_button.size[1] = 120.0f;
    freeplay_button.tint = WHITE;

    Notes playernote;
    playernote.texture = notes_texture;
    playernote.pos[0] = baseW - (playernote.texture.width / 2.0f);
    playernote.pos[1] = 0.0f;
    playernote.tint = WHITE;

    Notes opponentnotes;
    opponentnotes.texture = notes_texture;
    opponentnotes.pos[0] = 0.0f;
    opponentnotes.pos[1] = 0.0f;
    opponentnotes.tint = WHITE;

    HideCursor();

    while (!WindowShouldClose())
    {
        if (IsWindowResized())
        {
            SW = GetScreenWidth();
            SH = GetScreenHeight();
        }

        float scaleX = (float)SW / baseW;
        float scaleY = (float)SH / baseH;
        float scale = scaleY;
        if (scaleX < scaleY)
        {
            scale = scaleX;
        }

        BeginDrawing();

        if (plc_state == 0)
        {
            ClearBackground(RAYWHITE);
            int fontSize = (int)(20.0f * scale);
            if (fontSize < 10)
                fontSize = 10;
            const char *msg = "press space to enable the cursor";
            DrawText(msg, SW / 2 - MeasureText(msg, fontSize) / 2, SH / 2 - fontSize / 2, fontSize, BLACK);
        }

        if (IsKeyPressed(KEY_SPACE) && plc_state == 0)
        {
            plc_state = 1;
        }

        if (plc_state == 1)
        {
            timer += GetFrameTime();
            if (timer < 0.125f)
            {
                ClearBackground(BLACK);
            }
            else if (timer < 0.250f)
            {
                ClearBackground(WHITE);
            }
            else
            {
                ClearBackground(DARKGRAY);
                flash_state = false;
            }
            ShowCursor();
        }

        if (plc_state == 1 && !flash_state)
        {
            ClearBackground(Color{10, 20, 20, 255});

            Rectangle bgSrc = {0.0f, 0.0f, (float)bg.width, (float)bg.height};
            Rectangle bgDst = {0.0f, 0.0f, (float)SW, (float)SH};
            DrawTexturePro(bg, bgSrc, bgDst, {0.0f, 0.0f}, 0.0f, Color{120, 220, 220, 255});

            storymode_button.draw(scale);
            freeplay_button.draw(scale);
        }

        if (storymode_button.button(scale) && plc_state == 1 && !flash_state)
        {
            plc_state = 2;
            UnloadTexture(storymode);
            UnloadTexture(freeplay);
            UnloadTexture(bg);
        }

        if (plc_state == 2)
        {
            ClearBackground(Color{10, 20, 20, 255});
            int tutFont = (int)(40.0f * scale);
            if (tutFont < 16)
                tutFont = 16;
            int tutW = MeasureText("Tutorial", tutFont);
            int tutX = SW / 2 - tutW / 2;
            int tutY = (int)(SH / 4.0f);

            DrawText("Tutorial", tutX, tutY, tutFont, WHITE);

            Vector2 mouse = GetMousePosition();
            if (mouse.x >= tutX && mouse.x <= tutX + tutW &&
                mouse.y >= tutY && mouse.y <= tutY + tutFont &&
                IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                plc_state = 3;
            }
        }

        if (plc_state == 3)
        {
            ClearBackground(Color{10, 20, 20, 255});

            playernote.draw(scale / 1.25f);

            opponentnotes.draw(scale / 1.25f);
        }

        DrawText(TextFormat("FPS: %i", GetFPS()), 10, 10, 20, GREEN);
        EndDrawing();
    }
    UnloadTexture(bg);
    UnloadTexture(storymode);
    UnloadTexture(freeplay);
    UnloadTexture(notes_texture);
    CloseWindow();
    return 0;
}