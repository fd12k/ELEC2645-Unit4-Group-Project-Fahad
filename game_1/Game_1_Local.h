#ifndef GAME_1_LOCAL_H
#define GAME_1_LOCAL_H

#include "LCD.h"
#include "Joystick.h"
#include "Utils.h"
#include <stdint.h>

#define GAME1_FRAME_TIME_MS 30
#define GAME1_MENU_OPTIONS 5

#define GOAL_X 35
#define GOAL_Y 60
#define GOAL_WIDTH 170
#define GOAL_HEIGHT 85
#define GOAL_SECTION_WIDTH (GOAL_WIDTH / 3)
#define GOAL_SECTION_HEIGHT (GOAL_HEIGHT / 3)
#define GOAL_COL_CENTRE_X(col) (GOAL_X + ((col) * GOAL_SECTION_WIDTH) + (GOAL_SECTION_WIDTH / 2))
#define GOAL_ROW_CENTRE_Y(row) (GOAL_Y + ((row) * GOAL_SECTION_HEIGHT) + (GOAL_SECTION_HEIGHT / 2))

#define BALL_START_X 120
#define BALL_START_Y 220
#define BALL_RADIUS 4
#define AIM_RADIUS 3

#define TIMING_BAR_X 55
#define TIMING_BAR_Y 178
#define TIMING_BAR_WIDTH 130
#define TIMING_BAR_HEIGHT 4
#define TIMING_BAR_MAX 100
#define TIMING_BAR_STEP 7

#define SHOT_ANIMATION_FRAMES 8
#define RESULT_DISPLAY_FRAMES 25
#define SHOOTOUT_TOTAL_ROUNDS 5
#define GAME1_INSTRUCTION_PAGES 4

#define GAME1_MODE_SHOOTOUT 0
#define GAME1_MODE_STRIKER_STREAK 1
#define GAME1_MODE_KEEPER_STREAK 2

typedef enum {
    PENALTY_SCREEN_MENU = 0,
    PENALTY_SCREEN_PLAY,
    PENALTY_SCREEN_INSTRUCTIONS,
    PENALTY_SCREEN_TROPHY
} PenaltyScreen;

typedef enum {
    PLAY_STATE_AIMING = 0,
    PLAY_STATE_SHOT_ANIMATING,
    PLAY_STATE_SHOW_RESULT
} PlayState;

typedef enum {
    SHOT_MISS = 0,
    SHOT_BAD,
    SHOT_GOOD,
    SHOT_PERFECT
} ShotQuality;

typedef enum {
    TURN_PLAYER_SHOOT = 0,
    TURN_PLAYER_SAVE
} TurnState;

typedef enum {
    TOURNAMENT_ROUND_16 = 0,
    TOURNAMENT_QUARTER_FINAL,
    TOURNAMENT_SEMI_FINAL,
    TOURNAMENT_FINAL
} TournamentStage;

typedef struct {
    uint8_t shootout_wins;
    uint8_t shootout_losses;
    uint8_t tournament_titles;
    uint8_t best_striker_streak;
    uint8_t best_keeper_streak;
} Game1TrophyCabinet;

typedef struct {
    PlayState state;
    TurnState turn;
    uint8_t selected_col;
    uint8_t selected_row;
    int16_t aim_x;
    int16_t aim_y;
    int16_t shot_target_x;
    int16_t shot_target_y;
    int16_t ball_x;
    int16_t ball_y;
    uint8_t animation_frame;
    uint8_t result_timer;
    uint8_t shot_was_goal;
    uint8_t timing_value;
    int8_t timing_direction;
    ShotQuality shot_quality;
    uint8_t player_score;
    uint8_t opponent_score;
    uint8_t current_round;
    uint8_t sudden_death_mode;
    uint8_t tournament_active;
    uint8_t tournament_won;
    uint8_t tournament_advancing;
    TournamentStage current_tournament_stage;
    uint8_t ai_selected_col;
    uint8_t ai_selected_row;
    uint8_t ai_dive_direction;
    uint8_t player_dive_direction;
    uint8_t match_finished;
    uint8_t player_won_match;
    uint8_t match_draw;
    uint8_t cabinet_recorded;
} PenaltyPlayData;

extern ST7789V2_cfg_t cfg0;
extern const char* game1_penalty_menu_options[GAME1_MENU_OPTIONS];

void Game1_ResetPlayData(PenaltyPlayData* play_data);
void Game1_UpdateAimFromJoystick(PenaltyPlayData* play_data, const Joystick_t* joystick);
void Game1_UpdateTimingBar(PenaltyPlayData* play_data);
ShotQuality Game1_GetShotQuality(uint8_t timing_value);
void Game1_SetShotTarget(PenaltyPlayData* play_data);
void Game1_StartShot(PenaltyPlayData* play_data);
void Game1_UpdateShotAnimation(PenaltyPlayData* play_data);
void Game1_UpdateResultState(PenaltyPlayData* play_data, uint8_t selected_mode);
void Game1_RecordCompletedMatch(const PenaltyPlayData* play_data, uint8_t selected_mode);
const Game1TrophyCabinet* Game1_GetTrophyCabinet(void);

void Game1_RenderMenu(uint8_t selected_option);
void Game1_RenderGoalScene(PenaltyPlayData* play_data, uint8_t selected_mode);
void Game1_RenderInstructions(uint8_t page);
void Game1_RenderTrophyCabinet(const Game1TrophyCabinet* cabinet);

#endif
