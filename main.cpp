#include <iostream>
#include <raylib.h>
#include <raymath.h>
using namespace std;
const int screen_height = 800;
const int screen_width = 1200;
int score_player=0;
int score_cpu=0;
class Ball
{
public:
    float x, y;
    int speed_x;
    int speed_y;
    int radius;
    void Draw()
    {
        DrawCircle(x, y, radius, WHITE);
    }
    void Move()
    {
        x += speed_x;
        y += speed_y;
        if (y + radius >= GetScreenHeight()||(y-radius <=0))
        {
            speed_y *= -1;
        }
        if (x + radius >= GetScreenWidth() || (x - radius <= 0))
        {
            speed_x *= -1;
        }
        if (x - radius <= 0){
            score_cpu++;
            Reset();
        }
        if (x + radius >= GetScreenWidth()){
            score_player++;
            Reset();
        }
    }
    void Update()
    {
        Move();
    }
    void Reset(){
        x = GetScreenWidth()/2;
        y = GetScreenHeight()/2;
        int choose_speed[2]= {-1,1};
        speed_x *= choose_speed[GetRandomValue(0,1)];
        speed_y *= choose_speed[GetRandomValue(0,1)];
    }
};

class Paddle
{
protected:
    void limitMovement()
    {
        if (y <= 0)
        {
            y = 0;
        }
        if (y >= GetScreenHeight() - height)
        {
            y = GetScreenHeight() - height;
        }
    }

public:
    float x, y;
    int speed_y;
    float width, height;
    void Draw()
    {
        DrawRectangle(x, y, width, height, WHITE);
    }
    void Move()
    {
        if (IsKeyDown(KEY_W))
        {
            y -= speed_y;
        }
        if (IsKeyDown(KEY_S))
        {
            y += speed_y;
        }

        // limit move
        limitMovement();
    }
    void Update()
    {
        Move();
    }
};

class Cpu : public Paddle
{
public:
    Ball ball;
    void Update(int y_ball)
    {

        // if (y_ball < y + 60)
        // {
        //     y -= speed_y;
        // }
        // if (y_ball > y + 60)
        // {
        //     y += speed_y;
        // }
        if (IsKeyDown(KEY_UP))
        {
            y -= speed_y;
        }
        if (IsKeyDown(KEY_DOWN))
        {
            y += speed_y;
        }
        limitMovement();
    }
};
int main()
{

    InitWindow(screen_width, screen_height, "Pong Game");
    SetTargetFPS(60);
    Ball ball;
    ball.x = GetScreenWidth() / 2;
    ball.y = GetScreenHeight() / 2;
    ball.speed_x = 7;
    ball.speed_y = 7;
    ball.radius = 20;
    Paddle paddle;
    paddle.height = 120;
    paddle.width = 20;
    paddle.x = 10;
    paddle.y = GetScreenHeight() / 2 - paddle.height / 2;
    paddle.speed_y = 6;
    Cpu cpu;
    cpu.width = 20;
    cpu.height = 120;
    cpu.x = GetScreenWidth() - 10 - cpu.width;
    cpu.y = GetScreenHeight() / 2 - cpu.height / 2;
    cpu.speed_y = 6;
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ball.Update();
        paddle.Update();
        cpu.Update(ball.y);
        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{paddle.x, paddle.y, paddle.width, paddle.height}))
        {
            ball.speed_x *= -1;
            
        }
        if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.height}))
        {
            ball.speed_x *= -1;
            
        }

        // Drawing
        ClearBackground(BLACK);
        paddle.Draw();
        cpu.Draw();
        ball.Draw();
        DrawText(TextFormat("%i", score_player), GetScreenWidth() / 4, 10, 60, WHITE);
        DrawText(TextFormat("%i", score_cpu), 3 * GetScreenWidth() / 4, 10, 60, WHITE);
        DrawLine(GetScreenWidth() / 2, 0, GetScreenWidth() / 2, GetScreenHeight(), WHITE);
        EndDrawing();
    }
    CloseWindow();
}