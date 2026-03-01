#include "raylib.h"
#include "encryption.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_LEN 16

int main(void) {
    const int screenWidth = 1000;
    const int screenHeight = 650;

    InitWindow(screenWidth, screenHeight, "SecureFileX | Image Encryptor");
    SetTargetFPS(60);

    Image currentImage = { 0 };
    Texture2D currentTexture = { 0 };
    bool imageLoaded = false;
    char keyText[MAX_KEY_LEN + 1] = "12345";
    int key = 12345;
    
    Rectangle keyBox = { 50, 120, 250, 40 };
    bool keyActive = false;
    char statusMsg[128] = "Status: Waiting for image...";

    while (!WindowShouldClose()) {
        // --- Input Handling ---
        if (IsFileDropped()) {
            FilePathList dropped = LoadDroppedFiles();
            if (dropped.count > 0) {
                if (imageLoaded) {
                    UnloadTexture(currentTexture);
                    UnloadImage(currentImage);
                }
                currentImage = LoadImage(dropped.paths[0]);
                if (currentImage.data != NULL) {
                    ImageFormat(&currentImage, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
                    currentTexture = LoadTextureFromImage(currentImage);
                    imageLoaded = true;
                    strcpy(statusMsg, "Status: Image loaded.");
                } else {
                    strcpy(statusMsg, "Status: Failed to load image.");
                }
            }
            UnloadDroppedFiles(dropped);
        }

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            keyActive = CheckCollisionPointRec(GetMousePosition(), keyBox);
        }

        if (keyActive) {
            int ch = GetCharPressed();
            while (ch > 0) {
                if (ch >= '0' && ch <= '9' && strlen(keyText) < MAX_KEY_LEN) {
                    int len = strlen(keyText);
                    keyText[len] = (char)ch;
                    keyText[len + 1] = '\0';
                }
                ch = GetCharPressed();
            }
            if (IsKeyPressed(KEY_BACKSPACE) && strlen(keyText) > 0) {
                keyText[strlen(keyText) - 1] = '\0';
            }
            key = atoi(keyText);
        }

        // --- Processing ---
        if (imageLoaded) {
            if (IsKeyPressed(KEY_E)) {
                if (encrypt_pixels(currentImage.data, currentImage.width, currentImage.height, key)) {
                    ExportImage(currentImage, "encrypted_output.png");
                    UnloadTexture(currentTexture);
                    currentTexture = LoadTextureFromImage(currentImage);
                    strcpy(statusMsg, "Status: Encrypted & saved as encrypted_output.png");
                }
            }
            if (IsKeyPressed(KEY_D)) {
                if (decrypt_pixels(currentImage.data, currentImage.width, currentImage.height, key)) {
                    ExportImage(currentImage, "decrypted_output.png");
                    UnloadTexture(currentTexture);
                    currentTexture = LoadTextureFromImage(currentImage);
                    strcpy(statusMsg, "Status: Decrypted & saved as decrypted_output.png");
                }
            }
        }

        // --- Drawing ---
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("SecureFileX", 50, 30, 30, MAROON);
        DrawText("Drag & Drop PNG/JPG to start", 50, 70, 18, DARKGRAY);

        DrawText("Numeric Key:", 50, 100, 16, BLACK);
        DrawRectangleRec(keyBox, keyActive ? LIGHTGRAY : RAYWHITE);
        DrawRectangleLinesEx(keyBox, 2, keyActive ? BLUE : GRAY);
        DrawText(keyText, keyBox.x + 10, keyBox.y + 10, 20, BLACK);

        DrawText("Controls:", 50, 180, 18, DARKGRAY);
        DrawRectangle(50, 205, 250, 80, Fade(LIGHTGRAY, 0.3f));
        DrawText("[E] Encrypt Image", 60, 215, 18, DARKBLUE);
        DrawText("[D] Decrypt Image", 60, 245, 18, DARKGREEN);

        DrawText(statusMsg, 50, 310, 16, DARKGRAY);

        if (imageLoaded) {
            // Center image preview
            float scale = (float)(screenWidth - 400) / currentImage.width;
            if (currentImage.height * scale > screenHeight - 100) 
                scale = (float)(screenHeight - 100) / currentImage.height;
            
            DrawTextureEx(currentTexture, (Vector2){350, 50}, 0.0f, scale, WHITE);
        }

        EndDrawing();
    }

    if (imageLoaded) {
        UnloadTexture(currentTexture);
        UnloadImage(currentImage);
    }
    CloseWindow();
    return 0;
}