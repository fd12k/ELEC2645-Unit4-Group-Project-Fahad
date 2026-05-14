#include "Game_3_Local.h"
#include "Buzzer.h"

extern Buzzer_cfg_t buzzer_cfg;

static uint8_t obstacle_hits_player(const Obstacle *obstacle, uint8_t player_lane) {
    int16_t obstacle_bottom = obstacle->y + OBSTACLE_H + 8;
    int16_t player_top = PLAYER_Y;
    int16_t player_bottom = PLAYER_Y + PLAYER_H;

    return (obstacle->lane == player_lane) &&
           (obstacle_bottom >= player_top) &&
           (obstacle->y <= player_bottom);
}

static uint8_t wheel_hits_player(const WheelCollectible *wheel, uint8_t player_lane) {
    int16_t wheel_bottom = wheel->y + WHEEL_SIZE;
    int16_t player_top = PLAYER_Y;
    int16_t player_bottom = PLAYER_Y + PLAYER_H;

    return (wheel->lane == player_lane) &&
           (wheel_bottom >= player_top) &&
           (wheel->y <= player_bottom);
}

static void spawn_obstacle(Obstacle obstacles[MAX_OBSTACLES], uint32_t seed) {
    for (uint8_t i = 0; i < MAX_OBSTACLES; i++) {
        if (!obstacles[i].active) {
            obstacles[i].active = 1;
            obstacles[i].lane = seed % LANE_COUNT;
            obstacles[i].y = ROAD_TOP - OBSTACLE_H - 10;
            return;
        }
    }
}

static uint8_t spawn_wheel(WheelCollectible wheels[MAX_WHEELS], uint32_t seed) {
    for (uint8_t i = 0; i < MAX_WHEELS; i++) {
        if (!wheels[i].active) {
            wheels[i].active = 1;
            wheels[i].lane = seed % LANE_COUNT;
            wheels[i].y = ROAD_TOP - WHEEL_SIZE - 24;
            return 1;
        }
    }

    return 0;
}

static void apply_extra_life(Game3Context *ctx) {
    ctx->extra_lives--;
    ctx->life_speed_reduction_steps += (LIFE_SPEED_REDUCTION_MPS / 3);
    ctx->collision_detected = 0;

    for (uint8_t i = 0; i < MAX_OBSTACLES; i++) {
        if (ctx->obstacles[i].active && obstacle_hits_player(&ctx->obstacles[i], ctx->player_lane)) {
            ctx->obstacles[i].active = 0;
        }
    }
}

static void play_note_for_duration(Buzzer_Note_t note, uint8_t volume_percent, uint32_t duration_ms) {
    buzzer_note(&buzzer_cfg, note, volume_percent);
    HAL_Delay(duration_ms);
}

static void pause_between_notes(uint32_t duration_ms) {
    buzzer_off(&buzzer_cfg);
    HAL_Delay(duration_ms);
}

void Game3_DelayRemainingFrame(uint32_t frame_start) {
    uint32_t frame_time = HAL_GetTick() - frame_start;
    if (frame_time < GAME3_FRAME_TIME_MS) {
        HAL_Delay(GAME3_FRAME_TIME_MS - frame_time);
    }
}

void Game3_SetGameLeds(GPIO_PinState green_on, GPIO_PinState red_on) {
    HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, green_on);
    HAL_GPIO_WritePin(RED_LED_GPIO_Port, RED_LED_Pin, red_on);
}

void Game3_FlashLossRedLed(void) {
    HAL_GPIO_WritePin(RED_LED_GPIO_Port, RED_LED_Pin, GPIO_PIN_RESET);
    for (uint8_t i = 0; i < 3; i++) {
        HAL_GPIO_WritePin(RED_LED_GPIO_Port, RED_LED_Pin, GPIO_PIN_SET);
        HAL_Delay(120);
        HAL_GPIO_WritePin(RED_LED_GPIO_Port, RED_LED_Pin, GPIO_PIN_RESET);
        HAL_Delay(120);
    }
    HAL_GPIO_WritePin(RED_LED_GPIO_Port, RED_LED_Pin, GPIO_PIN_SET);
}

void Game3_PlayStartSound(void) {
    play_note_for_duration(NOTE_G5, 34, 70);
    pause_between_notes(15);
    play_note_for_duration(NOTE_C6, 38, 100);
    buzzer_off(&buzzer_cfg);
}

void Game3_PlayLossSound(void) {
    play_note_for_duration(NOTE_E5, 36, 90);
    pause_between_notes(20);
    play_note_for_duration(NOTE_C5, 38, 110);
    pause_between_notes(20);
    play_note_for_duration(NOTE_G4, 42, 170);
    buzzer_off(&buzzer_cfg);
}

void Game3_ResetObstacles(Obstacle obstacles[MAX_OBSTACLES]) {
    for (uint8_t i = 0; i < MAX_OBSTACLES; i++) {
        obstacles[i].active = 0;
        obstacles[i].lane = 0;
        obstacles[i].y = 0;
    }
}

void Game3_ResetWheels(WheelCollectible wheels[MAX_WHEELS]) {
    for (uint8_t i = 0; i < MAX_WHEELS; i++) {
        wheels[i].active = 0;
        wheels[i].lane = 0;
        wheels[i].y = 0;
    }
}

void Game3_InitContext(Game3Context *ctx) {
    ctx->state = GAME3_STATE_SELECT_SPEED;
    ctx->selected_speed = SPEED_SLOW;
    ctx->selected_row = SELECT_SPEED_ROW;
    ctx->last_direction = CENTRE;
    ctx->instructions_page = 0;
    Game3_ResetObstacles(ctx->obstacles);
    Game3_ResetWheels(ctx->wheels);
}

void Game3_ResetPlaySession(Game3Context *ctx) {
    ctx->player_lane = 1;
    ctx->dash_offset = 0;
    ctx->distance_m = 0;
    ctx->difficulty_level = 0;
    ctx->effective_difficulty_level = 0;
    ctx->achieved_new_record = 0;
    ctx->distance_accumulator = 0;
    ctx->collision_detected = 0;
    ctx->collected_wheels = 0;
    ctx->extra_lives = 0;
    ctx->life_speed_reduction_steps = 0;
    Game3_ResetObstacles(ctx->obstacles);
    Game3_ResetWheels(ctx->wheels);
}

void Game3_ConfigureSpeedMode(Game3Context *ctx) {
    if (ctx->selected_speed == SPEED_SLOW) {
        ctx->base_speed_display = 12;
        ctx->base_speed_px = 4;
        ctx->base_spawn_interval_ms = 950;
        ctx->wheel_spawn_distance_m = 500;
    } else {
        ctx->base_speed_display = 18;
        ctx->base_speed_px = 7;
        ctx->base_spawn_interval_ms = 700;
        ctx->wheel_spawn_distance_m = 750;
    }

    ctx->speed_display = ctx->base_speed_display;
    ctx->speed_px = ctx->base_speed_px;
    ctx->spawn_interval_ms = ctx->base_spawn_interval_ms;
    ctx->spawn_timer_ms = ctx->spawn_interval_ms;
    ctx->next_wheel_spawn_distance_m = ctx->wheel_spawn_distance_m;
}

void Game3_BeginPlayState(Game3Context *ctx) {
    ctx->state = GAME3_STATE_PLAYING;
    Game3_SetGameLeds(GPIO_PIN_SET, GPIO_PIN_RESET);
    Game3_ResetPlaySession(ctx);
    Game3_ConfigureSpeedMode(ctx);
    Game3_PlayStartSound();
}

void Game3_UpdateDifficulty(Game3Context *ctx) {
    ctx->difficulty_level = ctx->distance_m / DIFFICULTY_DISTANCE_M;
    if (ctx->difficulty_level > MAX_DIFFICULTY_LEVEL) {
        ctx->difficulty_level = MAX_DIFFICULTY_LEVEL;
    }

    if (ctx->difficulty_level > ctx->life_speed_reduction_steps) {
        ctx->effective_difficulty_level = ctx->difficulty_level - ctx->life_speed_reduction_steps;
    } else {
        ctx->effective_difficulty_level = 0;
    }

    ctx->speed_display = ctx->base_speed_display + (ctx->effective_difficulty_level * 3);
    ctx->speed_px = ctx->base_speed_px + ctx->effective_difficulty_level;

    if (ctx->base_spawn_interval_ms > (ctx->difficulty_level * 90)) {
        ctx->spawn_interval_ms = ctx->base_spawn_interval_ms - (ctx->difficulty_level * 90);
    } else {
        ctx->spawn_interval_ms = 180;
    }
}

void Game3_UpdatePlayerLane(Game3Context *ctx) {
    if (joystick_data.direction == W || joystick_data.direction == NW || joystick_data.direction == SW) {
        ctx->player_lane = 0;
    } else if (joystick_data.direction == E || joystick_data.direction == NE || joystick_data.direction == SE) {
        ctx->player_lane = 2;
    } else {
        ctx->player_lane = 1;
    }
}

void Game3_UpdateSpawnTimers(Game3Context *ctx) {
    if (ctx->spawn_timer_ms <= GAME3_FRAME_TIME_MS) {
        spawn_obstacle(ctx->obstacles, HAL_GetTick() + ctx->distance_m);
        ctx->spawn_timer_ms = ctx->spawn_interval_ms;
    } else {
        ctx->spawn_timer_ms -= GAME3_FRAME_TIME_MS;
    }

    while (ctx->distance_m >= ctx->next_wheel_spawn_distance_m) {
        if (spawn_wheel(ctx->wheels, HAL_GetTick() + ctx->speed_display + ctx->next_wheel_spawn_distance_m)) {
            ctx->next_wheel_spawn_distance_m += ctx->wheel_spawn_distance_m;
        } else {
            break;
        }
    }
}

void Game3_UpdateObstacles(Game3Context *ctx) {
    for (uint8_t i = 0; i < MAX_OBSTACLES; i++) {
        if (!ctx->obstacles[i].active) {
            continue;
        }

        ctx->obstacles[i].y += ctx->speed_px;

        if (obstacle_hits_player(&ctx->obstacles[i], ctx->player_lane)) {
            ctx->collision_detected = 1;
        }

        if (ctx->obstacles[i].y > ROAD_BOTTOM + 12) {
            ctx->obstacles[i].active = 0;
        }
    }
}

void Game3_UpdateWheels(Game3Context *ctx) {
    for (uint8_t i = 0; i < MAX_WHEELS; i++) {
        if (!ctx->wheels[i].active) {
            continue;
        }

        ctx->wheels[i].y += ctx->speed_px;

        if (wheel_hits_player(&ctx->wheels[i], ctx->player_lane)) {
            ctx->wheels[i].active = 0;
            ctx->collected_wheels++;
            if (ctx->collected_wheels >= WHEELS_PER_EXTRA_LIFE) {
                ctx->collected_wheels = 0;
                ctx->extra_lives++;
            }
            continue;
        }

        if (ctx->wheels[i].y > ROAD_BOTTOM + 12) {
            ctx->wheels[i].active = 0;
        }
    }
}

void Game3_UpdateDistance(Game3Context *ctx) {
    ctx->distance_accumulator += ctx->speed_display;
    while (ctx->distance_accumulator >= 10) {
        ctx->distance_m++;
        ctx->distance_accumulator -= 10;
    }
}

static uint32_t best_distance_m = 0;
static uint32_t best_speed_mps = 0;

void Game3_HandleCollision(Game3Context *ctx) {
    ctx->achieved_new_record = 0;

    if (!ctx->collision_detected) {
        return;
    }

    if (ctx->extra_lives > 0) {
        apply_extra_life(ctx);
        return;
    }

    if (ctx->distance_m > best_distance_m) {
        best_distance_m = ctx->distance_m;
        ctx->achieved_new_record = 1;
    }
    if (ctx->speed_display > best_speed_mps) {
        best_speed_mps = ctx->speed_display;
        ctx->achieved_new_record = 1;
    }

    Game3_SetGameLeds(GPIO_PIN_RESET, GPIO_PIN_RESET);
    Game3_PlayLossSound();
    Game3_FlashLossRedLed();
    ctx->state = GAME3_STATE_GAME_OVER;
}

uint32_t Game3_GetBestDistance(void) {
    return best_distance_m;
}

uint32_t Game3_GetBestSpeed(void) {
    return best_speed_mps;
}
