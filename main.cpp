#include "raylib.h"

int main() {
    InitWindow(800, 600, "BUET Gravity Simulator - First Run");
    SetTargetFPS(60);

    Vector2 ballPos = { 400, 100 };
    float velocityY = 0;
    float gravity = 1000.0f;

    while (!WindowShouldClose()) {
        // Physics update
        float dt = GetFrameTime();
        velocityY += gravity * dt;
        ballPos.y += velocityY * dt;

        // Simple bounce so it doesn't fall forever
        if (ballPos.y > 580) {
            ballPos.y = 580;
            velocityY *= -0.8f; 
        }

        BeginDrawing();
            ClearBackground(BLACK);
            DrawCircleV(ballPos, 20, YELLOW);
            DrawText("If you see this, Raylib is WORKING!", 10, 10, 20, RAYWHITE);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}