#pragma once
#define M_PI 3.14159265358979323846

struct Parameters{
    static constexpr float cell_size = 40.f;
    static constexpr float player_jump = 555;
    static constexpr float time_step = 0.017f;
    static constexpr float gravity = 1200.f;
    static constexpr float player_speed = 500.f;
    static constexpr float player_size = cell_size * 1.75;
    static constexpr float boss_size = cell_size * 2.00;

    static constexpr float enemy_speed = 200.f;

    // Player max jumps, used to allow a double jump
    static constexpr int maxJumps = 2;

    // Room information
    static constexpr int game_width = 720;
    static constexpr int game_height = 720;
    static constexpr float tile_size = 40.0f;
    static constexpr char const* level_1 = "resources/levels/level_1.txt";
    static constexpr char const* level_2 = "resources/levels/level_2.txt";

    static constexpr bool enabledEnemies = true;
    static constexpr bool doors = false;
    static constexpr bool debug = false;
};
