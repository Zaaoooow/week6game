#include <raylib.h>
#include "settings.h"
#include <deque>

//fucntions
Vector2 spawnfood (const std::deque<Vector2>& snake){
    Vector2 food;
    bool valid;

    do{
        valid = true;
        food = {
            (float)GetRandomValue(0, columns - 1),
            (float)GetRandomValue(0, rows - 1)
        };
        for(int i = 0; i < snake.size(); i++){
            if(food.x == snake[i].x && food.y == snake[i].y){
                valid = false;
                break;
            }
        }
    }
    while(!valid);
    return food;
}

int main(){
    InitWindow(screenwidth, screenheight, "Dragon");
    SetTargetFPS(60);

    //create snake
    std::deque<Vector2> snake = {
        {15, 10},
        {14, 10},
        {13, 10}
    };
    //direction
    Vector2 direction = {1, 0};
    Vector2 nextdirection = direction;

    //movement time
    float movetimer = 0.0f;
    float moveinterval = 0.15f;
    const float mininterval = 0.05f;

    //food
    Vector2 food = spawnfood(snake);

    //game scores/variables
    int score = 0;
    bool gameover = false;

    while(!WindowShouldClose()){
        if(gameover && IsKeyPressed(KEY_R)){
            snake = {
                {15, 10},
                {14, 10},
                {13, 10}
            };
            direction = {1,0};
            nextdirection = direction;

            movetimer = 0.0f;
            moveinterval = 0.15f;
            food = spawnfood(snake);
            score = 0;
            gameover = false;
        }

        //directioninput
        if(IsKeyPressed(KEY_W) && direction.y == 0){
            nextdirection = {0, -1};
        }
        else if(IsKeyPressed(KEY_S) && direction.y == 0){
            nextdirection = {0, 1};
        }
        else if(IsKeyPressed(KEY_A) && direction.x == 0){
            nextdirection = {-1, 0};
        }
        else if(IsKeyPressed(KEY_D) && direction.x == 0){
            nextdirection = {1, 0};
        }
        
        //movem timer code
        if (!gameover){
            movetimer += GetFrameTime();
        }
        if(movetimer >= moveinterval && !gameover){
            direction = nextdirection;
            Vector2 newhead = {
                snake.front().x + direction.x,
                snake.front().y + direction.y
            };
            //wall collsion
            if(newhead.x < 0 || newhead.x >= columns || newhead.y < 0 ||newhead.y >= rows){
                gameover = true;
            }
            //self collision
            bool eating = newhead.x == food.x && newhead.y == food.y;
            int bodycount = snake.size();
            if(!eating){
                bodycount--;
            }
            for(int i = 0; i < bodycount; i++){
                if(newhead.x == snake[i].x && newhead.y == snake[i].y){
                    gameover = true;
                    break;
                }
            }
            //food collision
            if(!gameover){
                snake.push_front(newhead);
                if(eating){
                    score++;
                    //increase speed
                    if(moveinterval > mininterval){
                        moveinterval -= 0.005f;
                        if(moveinterval < mininterval){
                            moveinterval = mininterval;
                        }
                    }
                    if(snake.size() == rows * columns){
                        gameover = true;
                    }
                    else{
                        food = spawnfood(snake);
                    }
                }
                else{
                    snake.pop_back();
                }
            }
            movetimer = 0.0f;
        }
        BeginDrawing();
        ClearBackground(WHITE);

        //draw grid
        for(int y = 0; y < rows; y++){
            for(int x = 0; x < columns; x++){
                DrawRectangle(
                    offsetX + x * tilesize,
                    offsetY + y * tilesize,
                    tilesize, 
                    tilesize,
                    DARKGRAY
                );
                DrawRectangleLines(
                    offsetX + x * tilesize,
                    offsetY + y * tilesize,
                    tilesize,
                    tilesize,
                    GRAY
                );
            }
        }
        //draw food
        DrawRectangle(
            offsetX + food.x * tilesize,
            offsetY + food.y * tilesize,
            tilesize,
            tilesize,
            RED
        );

        //draw snake
        for(int i = 0; i < snake.size(); i++){
            DrawRectangle(
                offsetX + snake[i].x * tilesize,
                offsetY + snake[i].y * tilesize,
                tilesize,
                tilesize,
                i == 0 ? PURPLE : GREEN
            );
        }

        //text
        DrawText(TextFormat("Score: %i", score), 1020, 80, 30, BLACK);
        DrawText(
            TextFormat("Speed: %.1f", 1.0f/moveinterval),
            1020, 120, 30, BLACK
        );

        //gameover
        if(gameover){
            DrawRectangle(0, 0, screenwidth, screenheight, Fade(BLACK, 0.7f));
            DrawText("GAME OVER",
                screenwidth / 2 - MeasureText("GAME OVER", 70) / 2,
                screenheight / 2 - 30,
                70,
                RED
            );
            DrawText(
                "Press R to Restart",
                screenwidth / 2 - MeasureText("Press R to Restart", 30) / 2,
                screenheight / 2 + 50,
                30,
                WHITE
            );
        }
        EndDrawing();


    }

    CloseWindow();

}