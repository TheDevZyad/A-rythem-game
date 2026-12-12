#include "raylib.h"
#include <iostream>
class Button
{
public:
    Texture2D texture;
    int pos[2];
    Color tint;
    void draw()
    {
        DrawTexture(texture, pos[0], pos[1], tint);
    };
    bool button(int width, int height)
    {
        return GetMousePosition().x >= pos[0] && GetMousePosition().x <= pos[0] + width &&
               GetMousePosition().y >= pos[1] && GetMousePosition().y <= pos[1] + height &&
               IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    }
};
class Notes
{
public:
    Texture2D texture;
    int pos[2];
    Color tint;
    void draw()
    {
        DrawTexture(texture, pos[0], pos[1], tint);
    };
};
int main()
{
    int SW = 1400;
    int SH = 750;
    int plc_state = 0;
    bool flash_state = 1;
    float timer = 0.0f;
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(SW, SH, "test");
    SetTargetFPS(60);
    Texture2D storymode = LoadTexture("assets/main menu/story_mode.png");
    Texture2D freeplay = LoadTexture("assets/main menu/freeplay.png");
    Texture2D bg = LoadTexture("assets/background.png");
    Texture2D playernote_texture = LoadTexture("assets/main menu/images/notes/NOTE_assets.png");
    Button storymode_button;
    storymode_button.texture = storymode;
    storymode_button.pos[0] = SW / 2 - 150;
    storymode_button.pos[1] = SH / 10 - 40;
    storymode_button.tint = WHITE;
    Button freeplay_button;
    freeplay_button.texture = freeplay;
    freeplay_button.pos[0] = SW / 2 - 150;
    freeplay_button.pos[1] = storymode_button.pos[1] + 140;
    freeplay_button.tint = WHITE;
    HideCursor();
    while (!WindowShouldClose())
    {
        if (IsWindowResized())
        {
            SW = GetScreenWidth();
            SH = GetScreenHeight(); 
            storymode_button.pos[0] = SW / 2 - 150;
            storymode_button.pos[1] = SH / 10 - 40;
            freeplay_button.pos[0] = SW / 2 - 150;
            freeplay_button.pos[1] = storymode_button.pos[1] + 140;
        }
        BeginDrawing();
        if (plc_state == 0)
        {
            ClearBackground(RAYWHITE);
            DrawText("press space to enable the cursor",
                     SW / 2 - MeasureText("press space to enable the cursor", 20) / 2,
                     SH / 2 - 10, 20, BLACK);
        }
        if (IsKeyPressed(KEY_SPACE) && plc_state == 0)
        {
            plc_state = 1;
        } // making a flash effect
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
                ClearBackground(DARKGRAY),
                    flash_state = 0;
            }
            ShowCursor();
        }

        if (plc_state == 1 && flash_state == 0)
        {
            ClearBackground(Color{10, 20, 20, 255});
            DrawTexture(bg, 0, 0, Color{120, 220, 220, 255});
            storymode_button.draw();
            freeplay_button.draw();
        }
        // Now i should start building the main menu, four images, each image is a button,
        // storymode, freeplay, credits, then i'll add settings later
        if (storymode_button.button(300, 120) && plc_state == 1)
        {
            plc_state = 2;
            UnloadTexture(storymode);
            UnloadTexture(freeplay);
            UnloadTexture(bg);
        }
        if (plc_state == 2)
        {
            ClearBackground(Color{10, 20, 20, 255});
            DrawText("Tutorial", SW / 2 - MeasureText("Tutorial", 40) / 2, SH / 10, 40, WHITE);
            if (GetMousePosition().x >= SW / 2 - MeasureText("Tutorial", 40) / 2 && GetMousePosition().x <= SW / 2 + MeasureText("Tutorial", 40) / 2 &&
                GetMousePosition().y >= SH / 10 && GetMousePosition().y <= SH / 10 + 40 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                plc_state = 3;
            }
        }
        if (plc_state == 3)
        {
            ClearBackground(Color{10, 20, 20, 255});
            Notes playernote;
            playernote.texture = playernote_texture;
            playernote.pos[0] = SW - playernote.texture.width;
            playernote.pos[1] = 0;
            playernote.tint = WHITE;
            playernote.draw();

            // an fnf tutorial will be added here later
        }
        DrawText(TextFormat("FPS: %i", GetFPS()), 10, 10, 20, GREEN);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}