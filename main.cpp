#include "raylib.h"

int main() {
    InitWindow(800, 600, "BUET Gravity Simulator - Manual Control");
    SetTargetFPS(60);

    Vector2 ballPos = { 400, 300 };
    float velocityY = 0;
    float velocityX = 0;      // New variable for horizontal speed
    float gravity = 1000.0f;
    float jumpForce = -600.0f; // Negative because Y goes down in Raylib
    float moveSpeed = 400.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime(); // Get our "dt" for smooth math

        // --- INPUT HANDLING ---
        
        // Horizontal Movement (Left/Right)
        if (IsKeyDown(KEY_RIGHT)) {
            velocityX = moveSpeed;
        } else if (IsKeyDown(KEY_LEFT)) {
            velocityX = -moveSpeed;
        } else {
            velocityX = 0; // Stop moving if no key is pressed
        }

        // Jumping (Up Key)
        // We only allow jumping if the ball is on the ground (y >= 580)
        if (IsKeyPressed(KEY_UP) && ballPos.y >= 580) {
            velocityY = jumpForce;
        }

        // --- PHYSICS UPDATE ---

        // Apply Gravity to vertical velocity
        velocityY += gravity * dt;

        // Apply velocities to position
        ballPos.x += velocityX * dt;
        ballPos.y += velocityY * dt;

        // --- COLLISION / BOUNDARIES ---

        // Floor collision
        if (ballPos.y > 580) {
            ballPos.y = 580;
            velocityY *= -0.5f; // Add a little bounce when landing
        }

        // Wall collisions
        if (ballPos.x < 10) ballPos.x = 10;
        if (ballPos.x > 790) ballPos.x = 790;

        // --- DRAWING ---
        BeginDrawing();
            ClearBackground(BLACK);
            DrawText("Use ARROWS to Move and Jump", 10, 10, 20, GRAY);
            DrawCircleV(ballPos, 20, YELLOW);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}