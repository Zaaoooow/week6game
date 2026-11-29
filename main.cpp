/*
*/
#include <raylib.h>
#include "settings.h"
#include <deque>
#include <fstream>

//screens
enum class screen{
    menu,
    gameplay,
    guide,
    modes,
    stats
};
enum class gamemode{
    classic,
    hard,
    endless
};
enum class poweruptype{
    golden,
    ice,
    magic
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
int loadhighscore(gamemode mode){
    int highscore = 0;
    std::ifstream file;
    
    if(mode == gamemode::classic){
        file.open("score.txt");
    }
    else if(mode == gamemode::hard){
        file.open("hardscore.txt");
    }
    else if(mode == gamemode::endless){
        file.open("endlessscore.txt");
    }

    if(file.is_open()){
        file >> highscore;
        file.close();
    }

    return highscore;
}
void savehighscore(int highscore, gamemode mode){
    std::ofstream file;
    
    if(mode == gamemode::classic){
        file.open("score.txt");
    }
    else if(mode == gamemode::hard){
        file.open("hardscore.txt");
    }
    else if(mode == gamemode::endless){
        file.open("endlessscore.txt");
    }
    

    if(file.is_open()){
        file << highscore;
        file.close();
    }
}
//save stats
void savestats(int games, int wins, int losses, int fruits, int powerups, int points){
    std::ofstream file("stats.txt");
    if(file.is_open()){
        file << games << "\n";
        file << wins << "\n";
        file << losses << "\n";
        file << fruits << "\n";
        file << powerups << "\n";
        file << points << "\n";

        file.close();
    }
}

//load sats
void loadstats(int &games, int &wins, int &losses, int &fruits, int &powerups, int &points){
    std::ifstream file("stats.txt");
    if(file.is_open()){
        file >> games;
        file >> wins;
        file >> losses;
        file >> fruits;
        file >> powerups;
        file >> points;

        file.close();
    }
}
int main(){
    InitWindow(screenwidth, screenheight, "Dragon");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    //load textures
    //dragon textures
    Texture2D headup = LoadTexture("assets/dragonhead_up.png");
    Texture2D headdown = LoadTexture("assets/dragonhead_down.png");
    Texture2D headright = LoadTexture("assets/dragonhead_right.png");
    Texture2D headleft = LoadTexture("assets/dragonhead_left.png");
    Texture2D tailup = LoadTexture("assets/dragontail_up.png");
    Texture2D taildown = LoadTexture("assets/dragontail_down.png");
    Texture2D tailright = LoadTexture("assets/dragontail_right.png");
    Texture2D tailleft = LoadTexture("assets/dragontail_left.png");
    Texture2D body = LoadTexture("assets/dragonbody.png");
    //fruit textures
    Texture2D dragonfruit = LoadTexture("assets/dragonfruit.png");
    Texture2D goldenfruit = LoadTexture("assets/goldenfruit.png");
    Texture2D icefruit = LoadTexture("assets/icefruit.png");
    Texture2D magicfruit = LoadTexture("assets/magicfruit.png");
    //menu background
    Texture2D menubackground = LoadTexture("assets/background.png");
    //mode background
    Texture2D modebackground = LoadTexture("assets/modebackground.png");
    //stats background
    Texture2D statbackground = LoadTexture("assets/statsbackground.png");
    //guide background
    Texture2D guidebackground = LoadTexture("assets/guidepage.png");

    //make textures sharp
    //dragon
    SetTextureFilter(headup, TEXTURE_FILTER_POINT);
    SetTextureFilter(headdown, TEXTURE_FILTER_POINT);
    SetTextureFilter(headright, TEXTURE_FILTER_POINT);
    SetTextureFilter(headleft, TEXTURE_FILTER_POINT);
    SetTextureFilter(tailup, TEXTURE_FILTER_POINT);
    SetTextureFilter(taildown, TEXTURE_FILTER_POINT);
    SetTextureFilter(tailright, TEXTURE_FILTER_POINT);
    SetTextureFilter(tailleft, TEXTURE_FILTER_POINT);
    SetTextureFilter(body, TEXTURE_FILTER_POINT);
    //fruit textures
    SetTextureFilter(dragonfruit, TEXTURE_FILTER_POINT);
    SetTextureFilter(goldenfruit, TEXTURE_FILTER_POINT);
    SetTextureFilter(icefruit, TEXTURE_FILTER_POINT);
    SetTextureFilter(magicfruit, TEXTURE_FILTER_POINT);
    //menubackground
    SetTextureFilter(menubackground, TEXTURE_FILTER_POINT);
    //mode background
    SetTextureFilter(modebackground, TEXTURE_FILTER_POINT);
    //stats background
    SetTextureFilter(statbackground, TEXTURE_FILTER_POINT);
    //guide background
    SetTextureFilter(guidebackground, TEXTURE_FILTER_POINT);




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

    //stats button
    Rectangle statsbutton = {1050, 40, 190, 60};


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
    float mininterval = 0.10f;

    //food
    Vector2 food = spawnfood(snake);

    //powerups
    Vector2 poweruppos = {0, 0};
    poweruptype powerup = poweruptype::golden;
    bool powerupactive = false;
    float poweruptimer = 0.0f;
    float powerupinterval = 10.0f;

    //ice effect
    float icetimer = 0.0f;
    bool iceactive = false;

    //extra growth
    int pendinggrowth = 0;

    //game scores/variables
    int score = 0;
    int highscore = loadhighscore(mode);
    bool gameover = false;
    bool paused = false;

    bool gamewon = false;

    //stats 
    int totalgames = 0;
    int totalwins = 0;
    int totallosses = 0;
    int totalfruits = 0;
    int totalpowerups = 0;
    int totalpoints = 0;
    bool statsrecorded = false;
    loadstats(totalgames, totalwins, totallosses, totalfruits, totalpowerups, totalpoints);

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
        //stats input
        else if(current == screen::stats){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                if(CheckCollisionPointRec(mouse, backbutton)){
                    current = screen::modes;
                }
            }
        }
        //gamemode input
        else if(current == screen::modes){
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                if(CheckCollisionPointRec(mouse, classicbutton)){
                    mode = gamemode::classic;
                    highscore = loadhighscore(mode);
                    moveinterval = 0.15f;
                    mininterval = 0.10f;
                    current = screen::gameplay;
                }
                else if(CheckCollisionPointRec(mouse, hardbutton)){
                    mode = gamemode::hard;
                    highscore = loadhighscore(mode);
                    moveinterval = 0.10f;
                    mininterval = 0.06f;
                    current = screen :: gameplay;
                }
                else if(CheckCollisionPointRec(mouse, endlessbutton)){
                    mode = gamemode::endless;
                    highscore = loadhighscore(mode);
                    moveinterval = 0.15f;
                    mininterval = 0.15f;
                    current = screen::gameplay;
                }
                else if(CheckCollisionPointRec(mouse, backbutton)){
                    current = screen::menu;
                }
                else if(CheckCollisionPointRec(mouse, statsbutton)){
                    current = screen::stats;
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
                    if(mode == gamemode::hard){
                        moveinterval = 0.10f;
                    }
                    else{
                        moveinterval = 0.15f;
                    }
                    food = spawnfood(snake);

                    //reset pwoerups
                    powerupactive = false;
                    poweruptimer = 0.0f;
                    iceactive = false;
                    icetimer = 0.0f;
                    pendinggrowth = 0;
                    statsrecorded = false;

                    score = 0;
                    gameover = false;
                    paused = false;
                    gamewon = false;

                    if(CheckCollisionPointRec(mouse, menubutton)){
                        current = screen::menu;
                    }
                }
            }

            //record game stats
            if(gameover && !statsrecorded){
                totalgames++;
                if(gamewon){
                    totalwins++;
                }
                else{
                    totallosses++;
                }
                statsrecorded = true;
                savestats(totalgames, totalwins, totallosses, totalfruits, totalpowerups, totalpoints);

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
                    if(mode == gamemode::hard){
                        moveinterval = 0.10f;
                    }
                    else{
                        moveinterval = 0.15f;
                    }
                    food = spawnfood(snake);
                    //preset powersuop
                    powerupactive = false;
                    poweruptimer = 0.0f;
                    iceactive = false;
                    icetimer = 0.0f;
                    pendinggrowth = 0;
                    statsrecorded = false;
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
            //powerup spawning
            if(!gameover && !paused && current == screen::gameplay){
                if(!powerupactive){
                    poweruptimer += GetFrameTime();
                    if(poweruptimer >= powerupinterval && snake.size() < rows * columns - 1){
                        do{
                            poweruppos = spawnfood(snake);
                        }
                        while(poweruppos.x == food.x && poweruppos.y == food.y);

                        if(mode == gamemode::hard){
                            powerup = poweruptype::golden;
                        }
                        else{
                            powerup = (poweruptype)GetRandomValue(0, 2);
                        }
                        powerupactive = true;
                        poweruptimer = 0.0f;
                    }
                }
            }
            //ice effect timer
            if(iceactive && !gameover && !paused && current == screen::gameplay){
                icetimer -= GetFrameTime();
                if(icetimer <= 0.0f){
                    iceactive = false;
                    icetimer = 0.0f;
                }
            }
            //movement timer
            if(!gameover && !paused && current == screen::gameplay){
                movetimer += GetFrameTime();
            }
            //slow down movement
            float effectiveinterval = moveinterval;
            if(iceactive){
                effectiveinterval *= 1.5f;
            }

            if(movetimer >= effectiveinterval && !gameover && !paused && current == screen::gameplay){
                direction = nextdirection;

                Vector2 newhead = {
                    snake.front().x + direction.x,
                    snake.front().y + direction.y
                };

                //wall collision
                if(mode == gamemode::endless){
                    if(newhead.x < 0){
                        newhead.x = columns - 1;
                    }
                    else if(newhead.x >= columns){
                        newhead.x = 0;
                    }

                    if(newhead.y < 0){
                        newhead.y = rows - 1;
                    }
                    else if(newhead.y >= rows){
                        newhead.y = 0;
                    }
                }
                else{
                    if(newhead.x < 0 || newhead.x >= columns || newhead.y < 0 || newhead.y >= rows){
                        gameover = true;
                    }
                }

                //self collision
                bool eating = newhead.x == food.x &&
                              newhead.y == food.y;
                bool collectingpowerup = powerupactive && newhead.x == poweruppos.x && newhead.y == poweruppos.y;

                int bodycount = snake.size();

                if(!eating && (pendinggrowth == 0 || collectingpowerup)){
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
                    //powerup collision
                    if(collectingpowerup){
                        totalpowerups++;
                        if(powerup == poweruptype::golden){
                            score += 5;
                            totalpoints += 5;
                            pendinggrowth += 5;
                            if(score > highscore){
                                highscore = score;
                                savehighscore(highscore, mode);
                            }
                        }
                        else if(powerup == poweruptype::ice){
                            iceactive = true;
                            icetimer = 5.0f;
                        }
                        else if(powerup == poweruptype::magic){
                            for(int i = 0; i < 3; i++){
                                if(snake.size() > 4){
                                    snake.pop_back();
                                }
                            }
                        }

                        powerupactive = false;
                        poweruptimer = 0.0f;
                    }


                    if(eating){
                        score++;
                        totalfruits++;
                        totalpoints++; 

                        //save highscore
                        if(score > highscore){
                            highscore = score;
                            savehighscore(highscore, mode);
                        }

                        //increase speed
                        if(mode != gamemode::endless){
                            if(moveinterval > mininterval){
                                moveinterval -= 0.0005f;
                                if(moveinterval < mininterval){
                                    moveinterval = mininterval;
                                }
                            }
                        }

                        //check if board is full
                        if(snake.size() == rows * columns){
                            gameover = true;
                            gamewon = true;
                        }
                        else{
                            food = spawnfood(snake);

                            if(powerupactive){
                                if(snake.size() >= rows * columns - 1){
                                    powerupactive = false;
                                    poweruptimer = 0.0f;
                                }
                                else{
                                    while(food.x == poweruppos.x && food.y == poweruppos.y){
                                        food = spawnfood(snake);
                                    }
                                }
                            }
                        }
                    }
                    else if(pendinggrowth > 0 && !collectingpowerup){
                        pendinggrowth--;
                    }
                    else{
                        snake.pop_back();
                    }
                }
                //check if extra growth fills the board!!
                if(!gameover && snake.size() == rows * columns){
                    gameover = true;
                    gamewon = true;
                }
                movetimer = 0.0f;
            }
        }

        BeginDrawing();
        ClearBackground(WHITE);

        //draw main menu
        if(current == screen::menu){


            DrawTextureEx(menubackground, {0, 0}, 0, 2.0f, WHITE);
            DrawText("Used 3 waterbuckets this week! so 7 hours coded only ):", 10, 700, 20, BLACK);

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
            DrawTextureEx(modebackground, {0, 0}, 0, 2.0f, WHITE);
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

            DrawRectangleRec(statsbutton, CheckCollisionPointRec(mouse,statsbutton) ? GRAY : DARKGRAY);
            DrawText("STATS", 1090, 55, 30, WHITE);
        }
        //draw gameplay
        else if(current == screen::gameplay){

            ClearBackground(PURPLE);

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
            DrawTextureEx(
                dragonfruit,
                {
                    offsetX + food.x * tilesize,
                    offsetY + food.y * tilesize
                },
                0.0f,
                2.0f,
                WHITE
            );
            //draw powerup
            if(powerupactive){
                Texture2D currentpowerup = goldenfruit;
                if(powerup == poweruptype::golden){
                    currentpowerup = goldenfruit;
                }
                else if(powerup == poweruptype::ice){
                    currentpowerup = icefruit;
                }
                else if(powerup == poweruptype::magic){
                    currentpowerup = magicfruit;
                }

                DrawTextureEx(
                    currentpowerup,
                    {
                        offsetX + poweruppos.x * tilesize,
                        offsetY + poweruppos.y * tilesize
                    },
                    0.0f,
                    2.0f,
                    WHITE
                );
            }

            //draw snake
            for(int i = 0; i < snake.size(); i++){
                Texture2D currenttexture = body;
                
                //headdirection
                if(i == 0){
                    if(direction.x == 1){
                        currenttexture = headright;
                    }
                    else if(direction.x == -1){
                        currenttexture = headleft;
                    }
                    else if(direction.y == -1){
                        currenttexture = headup;
                    }
                    else if(direction.y == 1){
                        currenttexture = headdown;
                    }
                }
                // tail direction
                else if(i == snake.size() - 1){
                    Vector2 taildirection = {
                        snake[i].x - snake[i - 1].x,
                        snake[i].y - snake[i - 1].y
                    };

                    //fix direction for endless mode
                    if(taildirection.x > 1){
                        taildirection.x = -1;
                    }
                    else if(taildirection.x < -1){
                        taildirection.x = 1;
                    }

                    if(taildirection.y > 1){
                        taildirection.y = -1;
                    }
                    else if(taildirection.y < -1){
                        taildirection.y = 1;
                    }

                    if(taildirection.x == 1){
                        currenttexture = tailleft;
                    }
                    else if(taildirection.x == -1){
                        currenttexture = tailright;
                    }
                    else if(taildirection.y == -1){
                        currenttexture = taildown;
                    }
                    else if(taildirection.y == 1){
                        currenttexture = tailup;
                    }
                }

                DrawTextureEx(
                    currenttexture,
                    {
                        offsetX + snake[i].x * tilesize,
                        offsetY + snake[i].y * tilesize
                    },
                    0.0f,
                    2.0f,
                    WHITE
                );

            }

            //text
            DrawText(
                TextFormat("Score: %i", score),
                1020, 80, 30, BLACK
            );

            DrawText(
                TextFormat("Speed: %.1f", 1.0f / (moveinterval * (iceactive ? 1.5f : 1.0f))),
                1020, 120, 30, BLACK
            );

            DrawText(
                TextFormat("Best: %i", highscore),
                1020, 160, 30, BLACK
            );
            if(iceactive){
                DrawText(TextFormat("Ice: %.1fs", icetimer), 1020, 200, 25, BLUE);
            }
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

            DrawTextureEx(guidebackground, {0, 0}, 0, 2.0f, WHITE);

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
        //draw stats
        else if(current == screen::stats){
            DrawTextureEx(statbackground, {0, 0}, 0, 2.0f, WHITE);

            DrawText("STATISTICS", screenwidth / 2 - MeasureText("STATISTICS", 70) / 2, 80, 70, BLACK);
            DrawText(TextFormat("Games: %i", totalgames), 440, 200, 35, BLACK);
            DrawText(TextFormat("Wins: %i", totalwins), 440, 260, 35, BLACK);
            DrawText(TextFormat("Losses %i", totallosses), 440, 320, 35, BLACK);
            DrawText(TextFormat("Fruits: %i", totalfruits), 440, 380, 35, BLACK);
            DrawText(TextFormat("Powerups: %i", totalpowerups), 440, 440, 35, BLACK);
            DrawText(TextFormat("Total Points: %i", totalpoints), 440, 500, 35, BLACK);

            DrawRectangleRec(backbutton, CheckCollisionPointRec(mouse, backbutton) ? GRAY : DARKGRAY);
            DrawText("BACK", 75, 55, 30, WHITE);

            float winrate = 0.0f;
            if(totalgames > 0){
                winrate = (float)totalwins / totalgames * 100;
            }
            DrawText(TextFormat("Win Rate: %.1f%%", winrate), 440, 560, 35, BLACK);
        }
        EndDrawing();
    }

    if(gameover && !statsrecorded){
        totalgames++;
        if(gamewon){
            totalwins++;
        }
        else{
            totallosses++;
        }
    }
    savestats(totalgames, totalwins, totallosses, totalfruits, totalpowerups, totalpoints);
    //unload background
    UnloadTexture(menubackground);

    //unload mode background
    UnloadTexture(modebackground);

    //unload stats background
    UnloadTexture(statbackground);

    //unload guide backgroundf
    UnloadTexture(guidebackground);

    //unload dragon head
    UnloadTexture(headup);
    UnloadTexture(headdown);
    UnloadTexture(headright);
    UnloadTexture(headleft);

    //unloadd dragon tail
    UnloadTexture(tailup);
    UnloadTexture(taildown);
    UnloadTexture(tailleft);
    UnloadTexture(tailright);

    //unload body
    UnloadTexture(body);

    //unload fruits
    UnloadTexture(dragonfruit);
    UnloadTexture(goldenfruit);
    UnloadTexture(icefruit);
    UnloadTexture(magicfruit);


    CloseWindow();
}