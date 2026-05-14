#include "Game_1_Local.h"

static int16_t Game1_ClampInt16(int16_t value, int16_t min_value, int16_t max_value) {
    if (value < min_value) {
        return min_value;
    }
    if (value > max_value) {
        return max_value;
    }
    return value;
}

static void Game1_BeginNextTurn(PenaltyPlayData* play_data) {
    play_data->state = PLAY_STATE_AIMING;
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
    play_data->ai_selected_col = 1;
    play_data->ai_selected_row = 1;
    play_data->ai_dive_direction = 1;
    play_data->player_dive_direction = 1;
}

static void Game1_ResetShootoutMatch(PenaltyPlayData* play_data) {
    play_data->turn = TURN_PLAYER_SHOOT;
    play_data->player_score = 0;
    play_data->opponent_score = 0;
    play_data->current_round = 1;
    play_data->sudden_death_mode = 0;
    play_data->match_finished = 0;
    play_data->player_won_match = 0;
    play_data->match_draw = 0;
    play_data->tournament_won = 0;
    play_data->tournament_advancing = 0;
    Game1_BeginNextTurn(play_data);
}

static void Game1_FinishMatch(PenaltyPlayData* play_data) {
    play_data->match_finished = 1;

    if (play_data->player_score > play_data->opponent_score) {
        play_data->player_won_match = 1;
        play_data->match_draw = 0;
    } else if (play_data->player_score < play_data->opponent_score) {
        play_data->player_won_match = 0;
        play_data->match_draw = 0;
    } else {
        play_data->player_won_match = 0;
        play_data->match_draw = 1;
    }
}

static void Game1_FinishStreak(PenaltyPlayData* play_data) {
    play_data->match_finished = 1;
    play_data->player_won_match = 0;
    play_data->match_draw = 0;
}

static void Game1_HandleShootoutResult(PenaltyPlayData* play_data) {
    if (!play_data->tournament_active) {
        Game1_FinishMatch(play_data);
        return;
    }

    if (play_data->player_score > play_data->opponent_score) {
        play_data->player_won_match = 1;
        play_data->match_draw = 0;

        if (play_data->current_tournament_stage == TOURNAMENT_FINAL) {
            play_data->tournament_won = 1;
            Game1_FinishMatch(play_data);
        } else {
            play_data->tournament_advancing = 1;
            play_data->result_timer = 0;
        }
    } else {
        play_data->tournament_won = 0;
        Game1_FinishMatch(play_data);
    }
}

static uint8_t Game1_CheckEarlyFinish(PenaltyPlayData* play_data) {
    uint8_t player_remaining_shots;
    uint8_t opponent_remaining_shots;

    if (play_data->sudden_death_mode) {
        return 0;
    }

    player_remaining_shots = SHOOTOUT_TOTAL_ROUNDS - play_data->current_round;

    if (play_data->turn == TURN_PLAYER_SHOOT) {
        opponent_remaining_shots = player_remaining_shots + 1;
    } else {
        opponent_remaining_shots = player_remaining_shots;
    }

    if (play_data->player_score > (play_data->opponent_score + opponent_remaining_shots)) {
        Game1_FinishMatch(play_data);
        return 1;
    }

    if (play_data->opponent_score > (play_data->player_score + player_remaining_shots)) {
        Game1_FinishMatch(play_data);
        return 1;
    }

    return 0;
}

void Game1_UpdateTimingBar(PenaltyPlayData* play_data) {
    int16_t next_value = play_data->timing_value + (play_data->timing_direction * TIMING_BAR_STEP);

    if (next_value >= TIMING_BAR_MAX) {
        next_value = TIMING_BAR_MAX;
        play_data->timing_direction = -1;
    } else if (next_value <= 0) {
        next_value = 0;
        play_data->timing_direction = 1;
    }

    play_data->timing_value = (uint8_t)next_value;
}

ShotQuality Game1_GetShotQuality(uint8_t timing_value) {
    if (timing_value <= 10 || timing_value >= 90) {
        return SHOT_MISS;
    }

    if (timing_value <= 25 || timing_value >= 75) {
        return SHOT_BAD;
    }

    if (timing_value >= 45 && timing_value <= 55) {
        return SHOT_PERFECT;
    }

    return SHOT_GOOD;
}

void Game1_SetShotTarget(PenaltyPlayData* play_data) {
    int16_t x_offset = 0;
    int16_t y_offset = 0;
    
    if (play_data->shot_quality == SHOT_PERFECT) {
        play_data->shot_target_x = play_data->aim_x;
        play_data->shot_target_y = play_data->aim_y;
        play_data->shot_was_goal = 1;
        return;
    }
    if (play_data->shot_quality == SHOT_GOOD) {
        if (play_data->timing_value < 50) {
            x_offset = -6;
            y_offset = 4;
        } else {
            x_offset = 6;
            y_offset = -4;
        }
        play_data->shot_target_x = Game1_ClampInt16(play_data->aim_x + x_offset, GOAL_X + 8, GOAL_X + GOAL_WIDTH - 8);
        play_data->shot_target_y = Game1_ClampInt16(play_data->aim_y + y_offset, GOAL_Y + 8, GOAL_Y + GOAL_HEIGHT - 8);
        play_data->shot_was_goal = 1;
        return;
    }
    if (play_data->shot_quality == SHOT_BAD) {
        if (play_data->timing_value < 50) {
            x_offset = -16;
            y_offset = 8;
        } else {
            x_offset = 16;
            y_offset = -8;
        }
        play_data->shot_target_x = Game1_ClampInt16(play_data->aim_x + x_offset, GOAL_X + 8, GOAL_X + GOAL_WIDTH - 8);
        play_data->shot_target_y = Game1_ClampInt16(play_data->aim_y + y_offset, GOAL_Y + 8, GOAL_Y + GOAL_HEIGHT - 8);
        play_data->shot_was_goal = 1;
        return;
    }
    if (play_data->timing_value < 50) {
        play_data->shot_target_x = play_data->aim_x - 28;
    } else {
        play_data->shot_target_x = play_data->aim_x + 28;
    }

    if (play_data->selected_row == 0) {
        play_data->shot_target_y = GOAL_Y - 18;
    } else if (play_data->selected_row == 2) {
        play_data->shot_target_y = GOAL_Y + GOAL_HEIGHT + 18;
    } else {
        play_data->shot_target_y = play_data->aim_y;
    }
    play_data->shot_was_goal = 0;
}

void Game1_StartShot(PenaltyPlayData* play_data) {
    play_data->state = PLAY_STATE_SHOT_ANIMATING;
    play_data->shot_quality = Game1_GetShotQuality(play_data->timing_value);

    if (play_data->turn == TURN_PLAYER_SHOOT) {
        play_data->ai_dive_direction = Random_U16(3);
        Game1_SetShotTarget(play_data);

        if (play_data->shot_quality != SHOT_MISS && play_data->selected_col != play_data->ai_dive_direction) {
            play_data->shot_was_goal = 1;
            play_data->player_score++;
        } else {
            play_data->shot_was_goal = 0;
        }
    } else {
        play_data->ai_selected_col = Random_U16(3);
        play_data->ai_selected_row = Random_U16(3);
        play_data->shot_target_x = GOAL_COL_CENTRE_X(play_data->ai_selected_col);
        play_data->shot_target_y = GOAL_ROW_CENTRE_Y(play_data->ai_selected_row);

        if (play_data->player_dive_direction == play_data->ai_selected_col) {
            play_data->shot_was_goal = 0;
        } else {
            play_data->shot_was_goal = 1;
            play_data->opponent_score++;
        }
    }

    play_data->animation_frame = 0;
    play_data->result_timer = 0;
}

void Game1_UpdateShotAnimation(PenaltyPlayData* play_data) {
    int32_t dx = play_data->shot_target_x - BALL_START_X;
    int32_t dy = play_data->shot_target_y - BALL_START_Y;

    if (play_data->animation_frame < SHOT_ANIMATION_FRAMES) {
        play_data->animation_frame++;
    }

    play_data->ball_x = BALL_START_X + (int16_t)((dx * play_data->animation_frame) / SHOT_ANIMATION_FRAMES);
    play_data->ball_y = BALL_START_Y + (int16_t)((dy * play_data->animation_frame) / SHOT_ANIMATION_FRAMES);

    if (play_data->animation_frame >= SHOT_ANIMATION_FRAMES) {
        play_data->state = PLAY_STATE_SHOW_RESULT;
        play_data->result_timer = 0;
    }
}

void Game1_UpdateResultState(PenaltyPlayData* play_data, uint8_t selected_mode) {
    play_data->result_timer++;

    if (play_data->result_timer >= RESULT_DISPLAY_FRAMES) {
        if (play_data->match_finished) {
            return;
        }

        if (selected_mode == GAME1_MODE_STRIKER_STREAK) {
            if (play_data->shot_was_goal) {
                play_data->current_round++;
                play_data->turn = TURN_PLAYER_SHOOT;
                Game1_BeginNextTurn(play_data);
            } else {
                Game1_FinishStreak(play_data);
            }
            return;
        }

        if (selected_mode == GAME1_MODE_KEEPER_STREAK) {
            if (play_data->shot_was_goal) {
                Game1_FinishStreak(play_data);
            } else {
                play_data->player_score++;
                play_data->current_round++;
                play_data->turn = TURN_PLAYER_SAVE;
                Game1_BeginNextTurn(play_data);
            }
            return;
        }

        if (selected_mode == GAME1_MODE_SHOOTOUT && play_data->tournament_advancing) {
            play_data->current_tournament_stage++;
            Game1_ResetShootoutMatch(play_data);
            return;
        }

        if (Game1_CheckEarlyFinish(play_data)) {
            if (selected_mode == GAME1_MODE_SHOOTOUT && play_data->match_finished) {
                play_data->match_finished = 0;
                Game1_HandleShootoutResult(play_data);
            }
            return;
        }

        if (play_data->turn == TURN_PLAYER_SHOOT) {
            play_data->turn = TURN_PLAYER_SAVE;
            Game1_BeginNextTurn(play_data);
        } else {
            if (play_data->sudden_death_mode) {
                if (play_data->player_score != play_data->opponent_score) {
                    Game1_HandleShootoutResult(play_data);
                } else {
                    play_data->current_round++;
                    play_data->turn = TURN_PLAYER_SHOOT;
                    Game1_BeginNextTurn(play_data);
                }
            } else if (play_data->current_round >= SHOOTOUT_TOTAL_ROUNDS) {
                if (play_data->player_score == play_data->opponent_score) {
                    play_data->sudden_death_mode = 1;
                    play_data->current_round++;
                    play_data->turn = TURN_PLAYER_SHOOT;
                    Game1_BeginNextTurn(play_data);
                } else {
                    Game1_HandleShootoutResult(play_data);
                }
            } else {
                play_data->current_round++;
                play_data->turn = TURN_PLAYER_SHOOT;
                Game1_BeginNextTurn(play_data);
            }
        }
    }
}
