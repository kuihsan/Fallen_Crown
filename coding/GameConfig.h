#pragma once

namespace GameConfig {
    // Screen Configuration
    constexpr int SCREEN_WIDTH = 1920;
    constexpr int SCREEN_HEIGHT = 1080;
    constexpr int STATUS_BAR_HEIGHT = 100;
    constexpr int FRAME_RATE = 60;
    constexpr double SECONDS_PER_FRAME = 1.0 / 60.0;
    constexpr int MILLIS_PER_FRAME = 17;
    
    // Game Configuration
    constexpr int TILE_SIZE = 64;
    constexpr int GRAVITY = 120;
    constexpr int NUMBER_OF_LEVELS = 2;
    constexpr int NUMBER_OF_MAPS = 3;
    constexpr int MAP_START = 0;
    constexpr int TILES_WIDTH = 8;
    constexpr int TILES_HEIGHT = 8;
    
    // Game Over Delay (frames)
    constexpr int GAME_OVER_DELAY = 120;
    
    // Window Configuration
    constexpr const char* WINDOW_TITLE = "Fallen Crown";
}
