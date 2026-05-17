#pragma once

namespace Constants {
    const float WINDOW_WIDTH = 600.f;
    const float WINDOW_HEIGHT = 800.f;
    const float SCREEN_MIDDLE = 400.f;

    // player
    const float PLAYER_WIDTH = 85.f;
    const float PLAYER_HEIGHT = 85.f;
    const sf::Vector2f PLAYER_INITIAL_POS(300.f, 200.f);


    const float JUMP_SPEED = -500.f;
    const float GRAVITY = 500.f;
    const float HORIZENTAL_SPEED = 250.f;

    // platform
    const float PLATFORM_WIDTH = 80.f;
    const float PLATFORM_HEIGHT = 20.f;
    const int INITIAL_PLATFORM_COUNT = 20;

    // Enemies
    const float GREEN_MONSTER_WIDTH = 150.f;
    const float GREEN_MONSTER_HEIGHT = 51.632;

    const float BLUE_MONSTER_WIDTH = 50;
    const float BLUE_MONSTER_HEIGHT = 60;

    // spring on platform
    const float SPRING_WIDTH = 30.f;
    const float SPRING_HEIGHT = 37.f;

    // physics formula for maximum jump calculated off of jump speed and gravity
    const float MAX_PLATFORM_GAP = (JUMP_SPEED * JUMP_SPEED) / (2 * GRAVITY);
    const float MIN_PLATFORM_GAP = 45.f;
    // physics formula for maxmimum air time when jumping off of a platform
    const float MAX_AIR_TIME = 2 * (-JUMP_SPEED / GRAVITY);
    // another phsyics formula 
    const float MAX_HORIZENTAL_MOVE = HORIZENTAL_SPEED * MAX_AIR_TIME;

    const int NUM_OF_PLATFORMS_TYPE = 3;
    

    
     
}