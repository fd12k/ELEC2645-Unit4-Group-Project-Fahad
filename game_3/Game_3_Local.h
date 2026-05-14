#ifndef GAME_3_LOCAL_H
#define GAME_3_LOCAL_H

#include "Game_3.h"
#include "InputHandler.h"
#include "LCD.h"
#include "Joystick.h"
#include "stm32l4xx_hal.h"
#include <stdio.h>

extern ST7789V2_cfg_t cfg0;
extern Joystick_cfg_t joystick_cfg;
extern Joystick_t joystick_data;

#define GAME3_FRAME_TIME_MS 30

#define ROAD_LEFT 22
#define ROAD_RIGHT 218
#define ROAD_TOP 22
#define ROAD_BOTTOM 239
#define HUD_Y 6
#define LANE_COUNT 3
#define PLAYER_Y 186
#define PLAYER_H 42
#define OBSTACLE_W 34
#define OBSTACLE_H 16
#define MAX_OBSTACLES 4
#define WHEEL_SIZE 14
#define MAX_WHEELS 2
#define WHEELS_PER_EXTRA_LIFE 4
#define LIFE_SPEED_REDUCTION_MPS 6
#define DIFFICULTY_DISTANCE_M 500
#define MAX_DIFFICULTY_LEVEL 5
#define GAME3_INSTRUCTION_PAGE_COUNT 6

typedef enum {
    SPEED_SLOW = 0,
    SPEED_FAST
} SpeedMode;

typedef enum {
    GAME3_STATE_SELECT_SPEED = 0,
    GAME3_STATE_INSTRUCTIONS,
    GAME3_STATE_PLAYING,
    GAME3_STATE_PAUSED,
    GAME3_STATE_GAME_OVER
} Game3State;

typedef enum {
    SELECT_SPEED_ROW = 0,
    SELECT_INSTRUCTIONS_ROW
} SelectRow;

typedef struct {
    int16_t y;
    uint8_t lane;
    uint8_t active;
} Obstacle;

typedef struct {
    int16_t y;
    uint8_t lane;
    uint8_t active;
} WheelCollectible;

typedef struct {
    Game3State state;
    SpeedMode selected_speed;
    SelectRow selected_row;
    Direction last_direction;
    Obstacle obstacles[MAX_OBSTACLES];
    WheelCollectible wheels[MAX_WHEELS];
    uint8_t player_lane;
    uint8_t dash_offset;
    uint8_t collision_detected;
    uint8_t collected_wheels;
    uint8_t extra_lives;
    uint8_t achieved_new_record;
    uint8_t instructions_page;
    uint32_t distance_m;
    uint32_t speed_display;
    uint32_t speed_px;
    uint32_t base_speed_display;
    uint32_t base_speed_px;
    uint32_t difficulty_level;
    uint32_t effective_difficulty_level;
    uint32_t life_speed_reduction_steps;
    uint32_t distance_accumulator;
    uint32_t spawn_timer_ms;
    uint32_t spawn_interval_ms;
    uint32_t base_spawn_interval_ms;
    uint32_t wheel_spawn_distance_m;
    uint32_t next_wheel_spawn_distance_m;
} Game3Context;

extern const uint16_t game3_lane_centres[LANE_COUNT];

void Game3_DelayRemainingFrame(uint32_t frame_start);

void Game3_SetGameLeds(GPIO_PinState green_on, GPIO_PinState red_on);
void Game3_FlashLossRedLed(void);
void Game3_PlayStartSound(void);
void Game3_PlayLossSound(void);

void Game3_RenderSpeedSelectScreen(SpeedMode selected_speed, SelectRow selected_row);
void Game3_RenderInstructionsScreen(uint8_t page);
void Game3_RenderNewRecordScreen(uint32_t distance_m, uint32_t speed_display);
void Game3_RenderGameOverScreen(uint32_t distance_m,
                                uint32_t speed_display,
                                uint32_t best_distance,
                                uint32_t best_speed);
void Game3_RenderPauseScreen(uint32_t distance_m, uint32_t speed_display);
void Game3_RenderPlayfield(const Game3Context *ctx);

void Game3_ResetObstacles(Obstacle obstacles[MAX_OBSTACLES]);
void Game3_ResetWheels(WheelCollectible wheels[MAX_WHEELS]);
void Game3_InitContext(Game3Context *ctx);
void Game3_ResetPlaySession(Game3Context *ctx);
void Game3_ConfigureSpeedMode(Game3Context *ctx);
void Game3_BeginPlayState(Game3Context *ctx);
void Game3_UpdateDifficulty(Game3Context *ctx);
void Game3_UpdatePlayerLane(Game3Context *ctx);
void Game3_UpdateSpawnTimers(Game3Context *ctx);
void Game3_UpdateObstacles(Game3Context *ctx);
void Game3_UpdateWheels(Game3Context *ctx);
void Game3_UpdateDistance(Game3Context *ctx);
void Game3_HandleCollision(Game3Context *ctx);
uint32_t Game3_GetBestDistance(void);
uint32_t Game3_GetBestSpeed(void);

uint8_t Game3_ShouldExitToMenu(const Game3Context *ctx);
uint8_t Game3_RunState(Game3Context *ctx, uint32_t frame_start);

#endif
