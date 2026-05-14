#include "Game_1_Local.h"

const char* game1_penalty_menu_options[GAME1_MENU_OPTIONS] = {
    "Penalty Shootout",
    "Striker Streak",
    "Keeper Streak",
    "Instructions",
    "Trophy Cabinet"
};

static Game1TrophyCabinet game1_trophy_cabinet = {0};

static void Game1_UpdateAimPosition(PenaltyPlayData* play_data) {
    play_data->aim_x = GOAL_COL_CENTRE_X(play_data->selected_col);
    play_data->aim_y = GOAL_ROW_CENTRE_Y(play_data->selected_row);
}

void Game1_ResetPlayData(PenaltyPlayData* play_data) {
    play_data->state = PLAY_STATE_AIMING;
    play_data->turn = TURN_PLAYER_SHOOT;
    play_data->selected_col = 1;
    play_data->selected_row = 1;
    play_data->aim_x = GOAL_COL_CENTRE_X(1);
    play_data->aim_y = GOAL_ROW_CENTRE_Y(1);
    play_data->shot_target_x = play_data->aim_x;
    play_data->shot_target_y = play_data->aim_y;
    play_data->ball_x = BALL_START_X;
    play_data->ball_y = BALL_START_Y;
    play_data->animation_frame = 0;
    play_data->result_timer = 0;
    play_data->shot_was_goal = 0;
    play_data->timing_value = 0;
    play_data->timing_direction = 1;
    play_data->shot_quality = SHOT_GOOD;
    play_data->player_score = 0;
    play_data->opponent_score = 0;
    play_data->current_round = 1;
    play_data->sudden_death_mode = 0;
    play_data->tournament_active = 0;
    play_data->tournament_won = 0;
    play_data->tournament_advancing = 0;
    play_data->current_tournament_stage = TOURNAMENT_ROUND_16;
    play_data->ai_selected_col = 1;
    play_data->ai_selected_row = 1;
    play_data->ai_dive_direction = 1;
    play_data->player_dive_direction = 1;
    play_data->match_finished = 0;
    play_data->player_won_match = 0;
    play_data->match_draw = 0;
    play_data->cabinet_recorded = 0;
}

void Game1_UpdateAimFromJoystick(PenaltyPlayData* play_data, const Joystick_t* joystick) {
    float joy_x = joystick->coord_mapped.x;
    float joy_y = joystick->coord_mapped.y;

    if (joy_x < -0.33f) {
        play_data->selected_col = 0;
    } else {
        if (joy_x > 0.33f) {
            play_data->selected_col = 2;
        } else {
            play_data->selected_col = 1;
        }
    }

    if (play_data->turn == TURN_PLAYER_SAVE) {
        play_data->player_dive_direction = play_data->selected_col;
        play_data->selected_row = 1;
    } else {
        if (joy_y > 0.33f) {
            play_data->selected_row = 0;
        } else if (joy_y < -0.33f) {
            play_data->selected_row = 2;
        } else {
            play_data->selected_row = 1;
        }
    }

    Game1_UpdateAimPosition(play_data);
}

void Game1_RecordCompletedMatch(const PenaltyPlayData* play_data, uint8_t selected_mode) {
    if (selected_mode == GAME1_MODE_SHOOTOUT) {
        if (play_data->player_won_match) {
            game1_trophy_cabinet.shootout_wins++;
        } else {
            game1_trophy_cabinet.shootout_losses++;
        }

        if (play_data->tournament_won) {
            game1_trophy_cabinet.tournament_titles++;
        }
        return;
    }

    if (selected_mode == GAME1_MODE_STRIKER_STREAK) {
        if (play_data->player_score > game1_trophy_cabinet.best_striker_streak) {
            game1_trophy_cabinet.best_striker_streak = play_data->player_score;
        }
        return;
    }

    if (selected_mode == GAME1_MODE_KEEPER_STREAK) {
        if (play_data->player_score > game1_trophy_cabinet.best_keeper_streak) {
            game1_trophy_cabinet.best_keeper_streak = play_data->player_score;
        }
    }
}

const Game1TrophyCabinet* Game1_GetTrophyCabinet(void) {
    return &game1_trophy_cabinet;
}
