#include <raylib.h>
#include "settings.h"
#include <deque>
#include <fstream>

//screens
enum class screen{
    menu,
    gameplay,
    guide,
    modes
};
enum class gamemode{
    classic,
    hard,
    endless
};

//functions
Vector2 spawnfood(const std::deque<Vector2>& snake){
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

int loadhighscore(){
    int highscore = 0;
    std::ifstream file("score.txt");

    if(file.is_open()){
        file >> highscore;
        file.close();
    }

    return highscore;
}

void savehighscore(int highscore){
    std::ofstream file("score.txt");

    if(file.is_open()){
        file << highscore;
        file.close();
    }
}

int main(){
    InitWindow(screenwidth, screenheight, "Dragon");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    screen current = screen::menu;
    gamemode mode = gamemode::classic;
    bool running = true;

    //menu buttons
    Rectangle playbutton = {440, 240, 400, 100};
    Rectangle guidebutton = {440, 380, 400, 100};
    Rectangle quitbutton = {440, 520, 400, 100};

    Rectangle backbutton = {40, 40, 160, 60};

    //paused buttons
    Rectangle resumebutton = {440, 240, 400, 90};
    Rectangle restartbutton = {440, 360, 400, 90};
    Rectangle menubutton = {440, 480, 400, 90};

    //gameover buttons
    Rectangle playagainbutton = {440, 360, 400, 90};
    Rectangle gameovermenubutton = {440, 480, 400, 90};

    //gamemode buttons
    Rectangle classicbutton = {440, 240, 400, 90};
    Rectangle hardbutton = {440, 360, 400, 90};
    Rectangle endlessbutton = {440, 480, 400, 90};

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
    const float mininterval = 0.10f;

    //food
    Vector2 food = spawnfood(snake);

    //game scores/variables
    int score = 0;
    int highscore = loadhighscore();
    bool gameover = false;
    bool paused = false;

    bool gamewon = false;

    while(!WindowShouldClose() && running){

        //mouse detect
        Vector2 mouse = GetMousePosition();

        //menu input
        if(current == screen::menu){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                if(CheckCollisionPointRec(mouse, playbutton)){
                    current = screen::modes;
                }
                else if(CheckCollisionPointRec(mouse, guidebutton)){
                    current = screen::guide;
                }
                else if(CheckCollisionPointRec(mouse, quitbutton)){
                    running = false;
                }
            }
        }

        //guide input
        else if(current == screen::guide){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                if(CheckCollisionPointRec(mouse, backbutton)){
                    current = screen::menu;
                }
            }
        }
        //gamemode input
        else if(current == screen::modes){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                if(CheckCollisionPointRec(mouse, classicbutton)){
                    mode = gamemode::classic;
                    moveinterval = 0.15f;
                    current = screen::gameplay;
                }
                else if(CheckCollisionPointRec(mouse, hardbutton)){
                    mode = gamemode::hard;
                    moveinterval = 0.10f;
                    current = screen :: gameplay;
                }
                else if(CheckCollisionPointRec(mouse, endlessbutton)){
                    mode = gamemode::endless;
                    moveinterval = 0.15f;
                    current = screen::gameplay;
                }
                else if(CheckCollisionPointRec(mouse, backbutton)){
                    current = screen::menu;
                }
            }
        }
        //gameplay logic
        if(current == screen::gameplay){

            //escape key
            if(IsKeyPressed(KEY_ESCAPE) && !gameover){
                paused = !paused;
            }
            //paused button input
            if(paused && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                if(CheckCollisionPointRec(mouse, resumebutton)){
                    paused = false;
                }
                else if(CheckCollisionPointRec(mouse, restartbutton) || CheckCollisionPointRec(mouse, menubutton)){
                    snake = {
                        {15, 10},
                        {14, 10},
                        {13, 10}
                    };
                    direction = {1, 0};
                    nextdirection = direction;

                    movetimer = 0.0f;
                    moveinterval = 0.15f;
                    food = spawnfood(snake);

                    score = 0;
                    gameover = false;
                    paused = false;
                    gamewon = false;

                    if(CheckCollisionPointRec(mouse, menubutton)){
                        current = screen::menu;
                    }
                }
            }

            //restart game
            if(gameover){
                bool playagain = IsKeyPressed(KEY_R) || (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, playagainbutton));
                bool returnmenu = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mouse, gameovermenubutton);
                if(playagain || returnmenu){
                    snake = {
                        {15, 10},
                        {14, 10},
                        {13, 10}
                    };
                    direction = {1, 0};
                    nextdirection = direction;

                    movetimer = 0.0f;
                    moveinterval = 0.15f;
                    food = spawnfood(snake);
                    score = 0;
                    gameover = false;
                    gamewon = false;
                    paused = false;
                    if(returnmenu){
                        current = screen::menu;
                    }
                }
                
            }

            //directioninput
            if(!paused && !gameover){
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
            }

            //movement timer
            if(!gameover && !paused && current == screen::gameplay){
                movetimer += GetFrameTime();
            }

            if(movetimer >= moveinterval && !gameover && !paused && current == screen::gameplay){
                direction = nextdirection;

                Vector2 newhead = {
                    snake.front().x + direction.x,
                    snake.front().y + direction.y
                };

                //wall collision
                if(newhead.x < 0 || newhead.x >= columns ||
                   newhead.y < 0 || newhead.y >= rows){
                    gameover = true;
                }

                //self collision
                bool eating = newhead.x == food.x &&
                              newhead.y == food.y;

                int bodycount = snake.size();

                if(!eating){
                    bodycount--;
                }

                for(int i = 0; i < bodycount; i++){
                    if(newhead.x == snake[i].x &&
                       newhead.y == snake[i].y){
                        gameover = true;
                        break;
                    }
                }

                //food collision
                if(!gameover){
                    snake.push_front(newhead);

                    if(eating){
                        score++;

                        //save highscore
                        if(score > highscore){
                            highscore = score;
                            savehighscore(highscore);
                        }

                        //increase speed
                        if(moveinterval > mininterval){
                            moveinterval -= 0.0005f;

                            if(moveinterval < mininterval){
                                moveinterval = mininterval;
                            }
                        }

                        //check if board is full
                        if(snake.size() == rows * columns){
                            gameover = true;
                            gamewon = true;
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
        }

        BeginDrawing();
        ClearBackground(WHITE);

        //draw main menu
        if(current == screen::menu){

            DrawText(
                "DRAGON",
                screenwidth / 2 - MeasureText("DRAGON", 90) / 2,
                70,
                90,
                BLACK
            );

            DrawRectangleRec(
                playbutton,
                CheckCollisionPointRec(mouse, playbutton)
                ? GRAY : DARKGRAY
            );

            DrawRectangleRec(
                guidebutton,
                CheckCollisionPointRec(mouse, guidebutton)
                ? GRAY : DARKGRAY
            );

            DrawRectangleRec(
                quitbutton,
                CheckCollisionPointRec(mouse, quitbutton)
                ? GRAY : DARKGRAY
            );

            DrawText("PLAY", 580, 270, 40, WHITE);
            DrawText("GUIDE", 570, 410, 40, WHITE);
            DrawText("QUIT", 580, 550, 40, WHITE);
        }
        //draw gamemodes
        else if(current == screen::modes){
            DrawText("GAME MODES",
            screenwidth / 2 - MeasureText("GAME MODES", 70) / 2,
            80, 70, BLACK);

            DrawRectangleRec(
                classicbutton,
                CheckCollisionPointRec(mouse, classicbutton) ? GRAY : DARKGRAY
            );
            DrawRectangleRec(
                hardbutton,
                CheckCollisionPointRec(mouse, hardbutton) ? GRAY : DARKGRAY
            );
            DrawRectangleRec(
                endlessbutton,
                CheckCollisionPointRec(mouse, endlessbutton) ? GRAY : DARKGRAY
            );

            DrawRectangleRec(
                backbutton,
                CheckCollisionPointRec(mouse, backbutton) ? GRAY : DARKGRAY
            );

            DrawText("CLASSIC", 550, 265, 40, WHITE);
            DrawText("HARD", 580, 385, 40, WHITE);
            DrawText("ENDLESS", 550, 505, 40, WHITE);
            DrawText("BACK", 75, 55, 30, WHITE);
        }
        //draw gameplay
        else if(current == screen::gameplay){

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
            DrawText(
                TextFormat("Score: %i", score),
                1020, 80, 30, BLACK
            );

            DrawText(
                TextFormat("Speed: %.1f", 1.0f / moveinterval),
                1020, 120, 30, BLACK
            );

            DrawText(
                TextFormat("Best: %i", highscore),
                1020, 160, 30, BLACK
            );
            //pause screen
            if(paused){
               DrawRectangle(0, 0, screenwidth, screenheight, Fade(BLACK, 0.7f));
               DrawText("PAUSED", screenwidth / 2 - MeasureText("PAUSED", 70) /2,
               100, 70, WHITE);

               DrawRectangleRec(resumebutton, CheckCollisionPointRec(mouse, resumebutton) ? GRAY : DARKGRAY);
               DrawRectangleRec(restartbutton, CheckCollisionPointRec(mouse, restartbutton) ? GRAY : DARKGRAY);
               DrawRectangleRec(menubutton, CheckCollisionPointRec(mouse, menubutton) ? GRAY : DARKGRAY);

               DrawText("RESUME", 550, 265, 40, WHITE);
               DrawText("RESTART", 540, 385, 40, WHITE);
               DrawText("MAIN MENU", 520, 505, 40, WHITE);
            }
            //gameover
            if(gameover){
                DrawRectangle(
                    0, 0,
                    screenwidth,
                    screenheight,
                    Fade(BLACK, 0.7f)
                );

                const char* result = gamewon ? "YOU WIN!" : "GAME OVER";
                DrawText(
                    result,
                    screenwidth / 2 - MeasureText(result, 70) / 2,
                    100,
                    70,
                    gamewon ? GREEN : RED
                );

                DrawText(TextFormat("Final Score: %i", score), 500, 230, 40, WHITE);
                DrawRectangleRec(playagainbutton, CheckCollisionPointRec(mouse, playagainbutton) ? GRAY : DARKGRAY);
                DrawRectangleRec(gameovermenubutton, CheckCollisionPointRec(mouse, gameovermenubutton) ? GRAY : DARKGRAY);

                DrawText("PLAY AGAIN", 520, 385, 40, WHITE);
                DrawText("MAIN MENU", 520, 505, 40, WHITE);
            }
        }

        //draw guide
        else if(current == screen::guide){

            DrawText("GUIDE", 500, 80, 80, BLACK);

            DrawText("W - Move Up", 400, 220, 30, BLACK);
            DrawText("S - Move Down", 400, 270, 30, BLACK);
            DrawText("A - Move Left", 400, 320, 30, BLACK);
            DrawText("D - Move Right", 400, 370, 30, BLACK);

            DrawText(
                "Collect food to grow and earn points.",
                300, 460, 30, BLACK
            );

            DrawText(
                "Avoid walls and your own body.",
                300, 510, 30, BLACK
            );

            DrawRectangleRec(
                backbutton,
                CheckCollisionPointRec(mouse, backbutton)
                ? GRAY : DARKGRAY
            );

            DrawText("BACK", 75, 55, 30, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
}