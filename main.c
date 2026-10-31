#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

#define screenWidth 800
#define screenHeight 450

void draw_pixel(int xPos, int yPos, Color color){
    if((xPos > screenWidth || xPos < 0) || (yPos > screenHeight || yPos < 0)){
        printf("Trying to draw oob, skipping pixel\n");
        return;
    }
    DrawPixel(xPos, yPos, color);
}

void draw_line(int startX, int startY, int endX, int endY, Color color){
    int dx = endX - startX;
    int dy = endY - startY;

    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    if(steps == 0){
        draw_pixel(startX, startY, color);
        return;
    }

    float slopeX = (float)dx / steps;
    float slopeY = (float)dy / steps;
    
    for(int i = 0; i <= steps; i++){
        draw_pixel((int)(startX + slopeX * i), (int)(startY + slopeY * i), color);
    }
}

//always use xN yN not startX or startY
void draw_triangle_wire(int x0, int y0, int x1, int y1, int x2, int y2, Color color){
    int area2 = (x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0);
    if (area2 == 0) return; // 'collinear', not a valid triangle
    draw_line(x0, y0, x1, y1, color);
    draw_line(x1, y1, x2, y2, color);
    draw_line(x2, y2, x0, y0, color);
}

typedef struct {
    int x;
    int y;
} Point;

//fill version
void draw_triangle(int x0, int y0, int x1, int y1, int x2, int y2, Color color){
    //draw_triangle_wire(x0, y0, x1, y1, x2, y2, color);

    Point top_point;
    if(y0 >= y1 && y0 >= y2){
        top_point = (Point){ .x = x0, .y = y0 };
    } else if (y1 >= y0 && y1 >= y2){
        top_point = (Point){ .x = x1, .y = y1 };
    } else {
        top_point = (Point){ .x = x2, .y = y2 };
    }

    Point bottom_point;
    if(y0 <= y1 && y0 <= y2){
        bottom_point = (Point){ .x = x0, .y = y0 };
    } else if (y1 <= y0 && y1 <= y2){
        bottom_point = (Point){ .x = x1, .y = y1 };
    } else {
        bottom_point = (Point){ .x = x2, .y = y2 };
    }

    Point mid_point = {
        .x = x0 + x1 + x2 - top_point.x - bottom_point.x,
        .y = y0 + y1 + y2 - top_point.y - bottom_point.y
    };

    int dx = mid_point.x - top_point.x;
    int dy = mid_point.y - top_point.y;

    float top_mid_slope = (float)(mid_point.x - top_point.x) / (float)(mid_point.y - top_point.y);
    
    float top_bottom_slope = (float)(bottom_point.x - top_point.x) / (float)(bottom_point.y - top_point.y);

    float bottom_mid_slope = (float)(bottom_point.x - mid_point.x) / (float)(bottom_point.y - mid_point.y);

    //int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    int step = 1;
    //top half
    for(int i = top_point.y; i > mid_point.y; i--){
        //x2 = x1 + (y2 - y1) / m
        draw_line((int)(top_point.x + ((i - top_point.y) * top_bottom_slope)), i, (int)(top_point.x + ((i - top_point.y) * top_mid_slope)), i, color);
        step++;
    }

    //bottom half
    for(int i = mid_point.y; i > bottom_point.y; i--){
        draw_line((int)(mid_point.x + ((i - mid_point.y) * bottom_mid_slope)), i, (int)(top_point.x + (i - top_point.y) * top_bottom_slope), i, color);
    }

}

int main(void) {

    InitWindow(screenWidth, screenHeight, "hi");

    // Define the camera to look into our 3d world
    Camera3D camera = { 0 };
    camera.position = (Vector3){ 10.0f, 10.0f, 10.0f }; // Camera position
    camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 45.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;             // Camera projection type

    Vector3 cubePosition = { 0.0f, 0.0f, 0.0f };

    //DisableCursor();                    // Limit cursor to relative movement inside the window

    SetTargetFPS(60);                   // Set our game to run at 60 frames-per-second

    // Main game loop
    while (!WindowShouldClose())        // Detect window close button or ESC key
    {
        UpdateCamera(&camera, CAMERA_FREE);

        if (IsKeyPressed(KEY_Z)) camera.target = (Vector3){ 0.0f, 0.0f, 0.0f };
            BeginDrawing();

           //ClearBackground(RAYWHITE);

            //BeginMode3D(camera);

            //DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
            //DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, MAROON);

            //DrawGrid(10, 1.0f);
            //draw_line((int)(screenWidth / 2), (int)(screenHeight / 2), 50, 0, RED);

            //draw_triangle_wire(400, 50, 700, 400, 100, 400, BLUE);
            draw_triangle(100, 50, 700, 50, 400, 400, BLUE);
            //EndMode3D(); 

            //DrawRectangle( 10, 10, 320, 93, Fade(SKYBLUE, 0.5f));

            //DrawText("- Z to zoom to (0, 0, 0)", 40, 80, 10, DARKGRAY);

        EndDrawing();
    }
    CloseWindow(); 
    return 0;
}