#include "Game_1_Local.h"
#include <stdio.h>

extern ST7789V2_cfg_t cfg0;

#define GAME1_UI_BLACK   0
#define GAME1_UI_WHITE   1
#define GAME1_UI_RED     2
#define GAME1_UI_GREEN   3
#define GAME1_UI_BLUE    4
#define GAME1_UI_ORANGE  5
#define GAME1_UI_YELLOW  6
#define GAME1_UI_OLIVE   12
#define GAME1_UI_NAVY    9
#define GAME1_UI_GOLD    10
#define GAME1_UI_GREY    13
#define GAME1_UI_CYAN    14

static void Game1_DrawPanel(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t fill_colour) {
    LCD_Draw_Rect(x, y, width, height, fill_colour, 1);
    LCD_Draw_Rect(x, y, width, height, GAME1_UI_WHITE, 0);
}

static void Game1_DrawTrophyIcon(uint16_t centre_x, uint16_t top_y) {
    LCD_Draw_Rect(centre_x - 16, top_y + 10, 32, 18, GAME1_UI_GOLD, 1);
    LCD_Draw_Rect(centre_x - 12, top_y + 28, 24, 6, GAME1_UI_GOLD, 1);
    LCD_Draw_Rect(centre_x - 4, top_y + 34, 8, 10, GAME1_UI_GOLD, 1);
    LCD_Draw_Rect(centre_x - 14, top_y + 44, 28, 6, GAME1_UI_GOLD, 1);
    LCD_Draw_Line(centre_x - 16, top_y + 14, centre_x - 24, top_y + 18, GAME1_UI_GOLD);
    LCD_Draw_Line(centre_x - 24, top_y + 18, centre_x - 22, top_y + 28, GAME1_UI_GOLD);
    LCD_Draw_Line(centre_x + 16, top_y + 14, centre_x + 24, top_y + 18, GAME1_UI_GOLD);
    LCD_Draw_Line(centre_x + 24, top_y + 18, centre_x + 22, top_y + 28, GAME1_UI_GOLD);
    LCD_Draw_Rect(centre_x - 16, top_y + 10, 32, 18, GAME1_UI_WHITE, 0);
}

static void Game1_DrawGoalFrame(void) {
    int16_t back_left_x = GOAL_X + 18;
    int16_t back_right_x = GOAL_X + GOAL_WIDTH - 18;
    int16_t back_top_y = GOAL_Y + 10;
    int16_t back_bottom_y = GOAL_Y + GOAL_HEIGHT - 12;

    LCD_Draw_Rect(GOAL_X, GOAL_Y, GOAL_WIDTH, GOAL_HEIGHT, GAME1_UI_WHITE, 0);
    LCD_Draw_Rect(GOAL_X + 1, GOAL_Y + 1, GOAL_WIDTH - 2, GOAL_HEIGHT - 2, GAME1_UI_WHITE, 0);

    LCD_Draw_Line(back_left_x, back_top_y, back_right_x, back_top_y, GAME1_UI_WHITE);
    LCD_Draw_Line(back_left_x, back_bottom_y, back_right_x, back_bottom_y, GAME1_UI_WHITE);
    LCD_Draw_Line(back_left_x, back_top_y, back_left_x, back_bottom_y, GAME1_UI_WHITE);
    LCD_Draw_Line(back_right_x, back_top_y, back_right_x, back_bottom_y, GAME1_UI_WHITE);

    LCD_Draw_Line(GOAL_X, GOAL_Y, back_left_x, back_top_y, GAME1_UI_WHITE);
    LCD_Draw_Line(GOAL_X, GOAL_Y + GOAL_HEIGHT, back_left_x, back_bottom_y, GAME1_UI_WHITE);
    LCD_Draw_Line(GOAL_X + GOAL_WIDTH, GOAL_Y, back_right_x, back_top_y, GAME1_UI_WHITE);
    LCD_Draw_Line(GOAL_X + GOAL_WIDTH, GOAL_Y + GOAL_HEIGHT, back_right_x, back_bottom_y, GAME1_UI_WHITE);
}

static void Game1_DrawGoalGrid(void) {
    int16_t back_left_x = GOAL_X + 18;
    int16_t back_right_x = GOAL_X + GOAL_WIDTH - 18;
    int16_t back_top_y = GOAL_Y + 10;
    int16_t back_bottom_y = GOAL_Y + GOAL_HEIGHT - 12;

    Game1_DrawGoalFrame();

    for (int16_t x = back_left_x + 10; x < back_right_x; x += 10) {
        LCD_Draw_Line(x, back_top_y, x, back_bottom_y, GAME1_UI_CYAN);
    }

    for (int16_t y = back_top_y + 8; y < back_bottom_y; y += 8) {
        LCD_Draw_Line(back_left_x, y, back_right_x, y, GAME1_UI_CYAN);
    }

    for (int16_t x = 0; x <= 14; x += 7) {
        LCD_Draw_Line(GOAL_X + x, GOAL_Y + ((x * 10) / 18), GOAL_X + x, GOAL_Y + GOAL_HEIGHT - ((x * 12) / 18), GAME1_UI_CYAN);
        LCD_Draw_Line(GOAL_X + GOAL_WIDTH - x, GOAL_Y + ((x * 10) / 18), GOAL_X + GOAL_WIDTH - x, GOAL_Y + GOAL_HEIGHT - ((x * 12) / 18), GAME1_UI_CYAN);
    }

    for (int16_t y = back_top_y + 8; y < back_bottom_y; y += 8) {
        LCD_Draw_Line(GOAL_X + 2, y, back_left_x, y, GAME1_UI_CYAN);
        LCD_Draw_Line(back_right_x, y, GOAL_X + GOAL_WIDTH - 2, y, GAME1_UI_CYAN);
    }
}

static void Game1_DrawPenaltySpot(void) {
    LCD_Draw_Circle(BALL_START_X, BALL_START_Y - 14, 2, GAME1_UI_WHITE, 1);
    LCD_Draw_Circle(BALL_START_X, BALL_START_Y - 14, 8, GAME1_UI_WHITE, 0);
}

static void Game1_DrawKicker(uint16_t centre_x, uint16_t base_y) {
    LCD_Draw_Circle(centre_x + 1, base_y - 20, 7, GAME1_UI_BLACK, 1);
    LCD_Draw_Circle(centre_x, base_y - 21, 6, GAME1_UI_GOLD, 1);
    LCD_Draw_Rect(centre_x - 6, base_y - 15, 13, 18, GAME1_UI_BLACK, 1);
    LCD_Draw_Rect(centre_x - 5, base_y - 14, 11, 16, GAME1_UI_RED, 1);
    LCD_Draw_Rect(centre_x - 13, base_y - 10, 8, 4, GAME1_UI_WHITE, 1);
    LCD_Draw_Rect(centre_x + 5, base_y - 10, 8, 4, GAME1_UI_WHITE, 1);
    LCD_Draw_Line(centre_x - 2, base_y + 2, centre_x - 9, base_y + 13, GAME1_UI_WHITE);
    LCD_Draw_Line(centre_x - 1, base_y + 2, centre_x - 8, base_y + 13, GAME1_UI_WHITE);
    LCD_Draw_Line(centre_x + 2, base_y + 2, centre_x + 8, base_y + 12, GAME1_UI_WHITE);
    LCD_Draw_Line(centre_x + 3, base_y + 2, centre_x + 9, base_y + 12, GAME1_UI_WHITE);
}

static void Game1_DrawKeeperFigure(uint16_t centre_x, uint16_t base_y, int8_t dive_direction) {
    LCD_Draw_Circle(centre_x + 1, base_y - 18, 7, GAME1_UI_BLACK, 1);
    LCD_Draw_Circle(centre_x, base_y - 19, 6, GAME1_UI_YELLOW, 1);
    LCD_Draw_Rect(centre_x - 8, base_y - 13, 17, 22, GAME1_UI_BLACK, 1);
    LCD_Draw_Rect(centre_x - 7, base_y - 12, 15, 20, GAME1_UI_ORANGE, 1);
    LCD_Draw_Rect(centre_x - 5, base_y - 10, 11, 14, GAME1_UI_RED, 1);

    if (dive_direction < 0) {
        LCD_Draw_Rect(centre_x - 21, base_y - 8, 15, 5, GAME1_UI_BLACK, 1);
        LCD_Draw_Rect(centre_x - 20, base_y - 7, 13, 3, GAME1_UI_WHITE, 1);
        LCD_Draw_Rect(centre_x + 6, base_y - 5, 8, 4, GAME1_UI_BLACK, 1);
        LCD_Draw_Rect(centre_x + 7, base_y - 4, 6, 2, GAME1_UI_WHITE, 1);
        LCD_Draw_Line(centre_x - 3, base_y + 8, centre_x - 12, base_y + 20, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x - 2, base_y + 8, centre_x - 11, base_y + 20, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x + 3, base_y + 8, centre_x + 9, base_y + 18, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x + 4, base_y + 8, centre_x + 10, base_y + 18, GAME1_UI_WHITE);
    } else if (dive_direction > 0) {
        LCD_Draw_Rect(centre_x - 14, base_y - 5, 8, 4, GAME1_UI_BLACK, 1);
        LCD_Draw_Rect(centre_x - 13, base_y - 4, 6, 2, GAME1_UI_WHITE, 1);
        LCD_Draw_Rect(centre_x + 6, base_y - 8, 15, 5, GAME1_UI_BLACK, 1);
        LCD_Draw_Rect(centre_x + 7, base_y - 7, 13, 3, GAME1_UI_WHITE, 1);
        LCD_Draw_Line(centre_x - 3, base_y + 8, centre_x - 9, base_y + 18, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x - 2, base_y + 8, centre_x - 8, base_y + 18, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x + 3, base_y + 8, centre_x + 12, base_y + 20, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x + 4, base_y + 8, centre_x + 13, base_y + 20, GAME1_UI_WHITE);
    } else {
        LCD_Draw_Rect(centre_x - 18, base_y - 5, 10, 4, GAME1_UI_BLACK, 1);
        LCD_Draw_Rect(centre_x - 17, base_y - 4, 8, 2, GAME1_UI_WHITE, 1);
        LCD_Draw_Rect(centre_x + 8, base_y - 5, 10, 4, GAME1_UI_BLACK, 1);
        LCD_Draw_Rect(centre_x + 9, base_y - 4, 8, 2, GAME1_UI_WHITE, 1);
        LCD_Draw_Line(centre_x - 3, base_y + 8, centre_x - 9, base_y + 20, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x - 2, base_y + 8, centre_x - 8, base_y + 20, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x + 3, base_y + 8, centre_x + 9, base_y + 20, GAME1_UI_WHITE);
        LCD_Draw_Line(centre_x + 4, base_y + 8, centre_x + 10, base_y + 20, GAME1_UI_WHITE);
    }
}

static void Game1_DrawPitchBackground(void) {
    LCD_Fill_Buffer(GAME1_UI_GREEN);
    LCD_Draw_Rect(6, 40, 228, 232, GAME1_UI_WHITE, 0);
    LCD_Draw_Rect(8, 150, 224, 120, GAME1_UI_GREEN, 1);

    LCD_Draw_Line(8, 150, 232, 150, GAME1_UI_WHITE);
    LCD_Draw_Rect(28, 150, 184, 58, GAME1_UI_WHITE, 0);
    LCD_Draw_Rect(66, 150, 108, 28, GAME1_UI_WHITE, 0);
    LCD_Draw_Circle(120, 192, 18, GAME1_UI_WHITE, 0);
    LCD_Draw_Line(102, 192, 138, 192, GAME1_UI_GREEN);
    LCD_Draw_Line(102, 193, 138, 193, GAME1_UI_GREEN);
    Game1_DrawPenaltySpot();
}

static const char* Game1_GetTournamentStageLabel(TournamentStage stage) {
    if (stage == TOURNAMENT_ROUND_16) {
        return "R16";
    }
    if (stage == TOURNAMENT_QUARTER_FINAL) {
        return "QF";
    }
    if (stage == TOURNAMENT_SEMI_FINAL) {
        return "SF";
    }
    return "FINAL";
}

static const char* Game1_GetNextTournamentStageLabel(TournamentStage stage) {
    if (stage == TOURNAMENT_ROUND_16) {
        return "QF";
    }
    if (stage == TOURNAMENT_QUARTER_FINAL) {
        return "SF";
    }
    return "FINAL";
}

void Game1_RenderMenu(uint8_t selected_option) {
    uint16_t y_pos;

    LCD_Fill_Buffer(GAME1_UI_GREEN);
    LCD_Draw_Rect(6, 6, 228, 268, GAME1_UI_WHITE, 0);
    Game1_DrawPanel(14, 14, 212, 42, GAME1_UI_NAVY);

    LCD_printString("PENALTY SHOOTOUT", 18, 26, GAME1_UI_GOLD, 2);

    for (uint8_t i = 0; i < GAME1_MENU_OPTIONS; i++) {
        y_pos = 72 + (i * 28);

        if (i == selected_option) {
            Game1_DrawPanel(22, y_pos - 4, 196, 24, GAME1_UI_GOLD);
            LCD_printString(">", 32, y_pos, GAME1_UI_BLACK, 2);
            LCD_printString(game1_penalty_menu_options[i], 46, y_pos + 4, GAME1_UI_BLACK, 1);
        } else {
            Game1_DrawPanel(22, y_pos - 4, 196, 24, GAME1_UI_NAVY);
            LCD_printString(game1_penalty_menu_options[i], 46, y_pos + 4, GAME1_UI_WHITE, 1);
        }
    }

    Game1_DrawPanel(18, 225, 204, 26, GAME1_UI_NAVY);
    LCD_printString("BT3: Select", 44, 234, GAME1_UI_GOLD, 1);
    LCD_printString("BT2: Back", 136, 234, GAME1_UI_CYAN, 1);

    LCD_Refresh(&cfg0);
}

void Game1_RenderGoalScene(PenaltyPlayData* play_data, uint8_t selected_mode) {
    char score_text[24];
    char round_text[24];
    char turn_text[24];
    char final_text[24];
    uint16_t hud_height = 36;
    int16_t marker_x;

    Game1_DrawPitchBackground();
    Game1_DrawPanel(8, 8, 224, hud_height, GAME1_UI_NAVY);
    LCD_Draw_Line(16, 24, 224, 24, GAME1_UI_CYAN);

    if (selected_mode == GAME1_MODE_SHOOTOUT) {
        sprintf(score_text, "P:%d", play_data->player_score);
        if (play_data->sudden_death_mode) {
            sprintf(round_text, "Sudden Death %d", play_data->current_round - SHOOTOUT_TOTAL_ROUNDS);
        } else {
            sprintf(round_text, "Round %d/%d", play_data->current_round, SHOOTOUT_TOTAL_ROUNDS);
        }
        if (play_data->turn == TURN_PLAYER_SHOOT) {
            sprintf(turn_text, "KICKER");
        } else {
            sprintf(turn_text, "KEEPER");
        }
        LCD_printString(score_text, 16, 13, GAME1_UI_WHITE, 1);
        sprintf(score_text, "AI:%d", play_data->opponent_score);
        LCD_printString(score_text, 186, 13, GAME1_UI_WHITE, 1);
        LCD_printString(turn_text, 88, 13, GAME1_UI_GOLD, 1);
        LCD_printString(round_text, 58, 28, GAME1_UI_CYAN, 1);
    } else if (selected_mode == GAME1_MODE_STRIKER_STREAK || selected_mode == GAME1_MODE_KEEPER_STREAK) {
        if (selected_mode == GAME1_MODE_STRIKER_STREAK) {
            sprintf(turn_text, "KICKER");
        } else {
            sprintf(turn_text, "KEEPER");
        }
        LCD_printString(turn_text, 88, 13, GAME1_UI_GOLD, 1);
        sprintf(score_text, "Streak %d", play_data->player_score);
        sprintf(round_text, "Round %d", play_data->current_round);
        LCD_printString(score_text, 16, 28, GAME1_UI_WHITE, 1);
        LCD_printString(round_text, 148, 28, GAME1_UI_CYAN, 1);
    }

    Game1_DrawGoalGrid();

    if (play_data->turn == TURN_PLAYER_SHOOT) {
        if (play_data->state == PLAY_STATE_AIMING) {
            Game1_DrawKeeperFigure(GOAL_COL_CENTRE_X(1), 104, 0);
        } else {
            Game1_DrawKeeperFigure(GOAL_COL_CENTRE_X(play_data->ai_dive_direction), 104, play_data->ai_dive_direction - 1);
        }
    } else {
        Game1_DrawKeeperFigure(GOAL_COL_CENTRE_X(play_data->player_dive_direction), 104, play_data->player_dive_direction - 1);
    }
    Game1_DrawKicker(120, 200);

    if (play_data->turn == TURN_PLAYER_SHOOT) {
        int16_t miss_left_x = TIMING_BAR_X + ((TIMING_BAR_WIDTH * 10) / 100);
        int16_t bad_left_x = TIMING_BAR_X + ((TIMING_BAR_WIDTH * 25) / 100);
        int16_t perfect_left_x = TIMING_BAR_X + ((TIMING_BAR_WIDTH * 45) / 100);
        int16_t perfect_right_x = TIMING_BAR_X + ((TIMING_BAR_WIDTH * 55) / 100);
        int16_t bad_right_x = TIMING_BAR_X + ((TIMING_BAR_WIDTH * 75) / 100);
        int16_t miss_right_x = TIMING_BAR_X + ((TIMING_BAR_WIDTH * 90) / 100);

        uint16_t timing_bar_y = TIMING_BAR_Y + 10;
        uint16_t timing_bar_height = TIMING_BAR_HEIGHT + 6;

        Game1_DrawPanel(TIMING_BAR_X - 4, timing_bar_y - 4, TIMING_BAR_WIDTH + 8, timing_bar_height + 8, GAME1_UI_NAVY);
        LCD_Draw_Rect(TIMING_BAR_X, timing_bar_y, TIMING_BAR_WIDTH, timing_bar_height, GAME1_UI_WHITE, 0);
        LCD_Draw_Rect(TIMING_BAR_X + 1, timing_bar_y + 1, miss_left_x - TIMING_BAR_X - 1, timing_bar_height - 2, GAME1_UI_RED, 1);
        LCD_Draw_Rect(miss_left_x, timing_bar_y + 1, bad_left_x - miss_left_x, timing_bar_height - 2, GAME1_UI_ORANGE, 1);
        LCD_Draw_Rect(bad_left_x, timing_bar_y + 1, perfect_left_x - bad_left_x, timing_bar_height - 2, GAME1_UI_YELLOW, 1);
        LCD_Draw_Rect(perfect_left_x, timing_bar_y + 1, perfect_right_x - perfect_left_x, timing_bar_height - 2, GAME1_UI_GREEN, 1);
        LCD_Draw_Rect(perfect_right_x, timing_bar_y + 1, bad_right_x - perfect_right_x, timing_bar_height - 2, GAME1_UI_YELLOW, 1);
        LCD_Draw_Rect(bad_right_x, timing_bar_y + 1, miss_right_x - bad_right_x, timing_bar_height - 2, GAME1_UI_ORANGE, 1);
        LCD_Draw_Rect(miss_right_x, timing_bar_y + 1, TIMING_BAR_X + TIMING_BAR_WIDTH - miss_right_x - 1, timing_bar_height - 2, GAME1_UI_RED, 1);

        LCD_Draw_Line(miss_left_x, timing_bar_y, miss_left_x, timing_bar_y + timing_bar_height, GAME1_UI_WHITE);
        LCD_Draw_Line(bad_left_x, timing_bar_y, bad_left_x, timing_bar_y + timing_bar_height, GAME1_UI_WHITE);
        LCD_Draw_Line(perfect_left_x, timing_bar_y, perfect_left_x, timing_bar_y + timing_bar_height, GAME1_UI_WHITE);
        LCD_Draw_Line(perfect_right_x, timing_bar_y, perfect_right_x, timing_bar_y + timing_bar_height, GAME1_UI_WHITE);
        LCD_Draw_Line(bad_right_x, timing_bar_y, bad_right_x, timing_bar_y + timing_bar_height, GAME1_UI_WHITE);
        LCD_Draw_Line(miss_right_x, timing_bar_y, miss_right_x, timing_bar_y + timing_bar_height, GAME1_UI_WHITE);

        marker_x = TIMING_BAR_X + 2 + (int16_t)((play_data->timing_value * (TIMING_BAR_WIDTH - 6)) / TIMING_BAR_MAX);
        if (!play_data->match_finished && play_data->state == PLAY_STATE_AIMING) {
            LCD_Draw_Line(marker_x - 1, timing_bar_y - 4, marker_x - 1, timing_bar_y + timing_bar_height + 4, GAME1_UI_BLACK);
            LCD_Draw_Line(marker_x, timing_bar_y - 4, marker_x, timing_bar_y + timing_bar_height + 4, GAME1_UI_WHITE);
            LCD_Draw_Line(marker_x + 1, timing_bar_y - 4, marker_x + 1, timing_bar_y + timing_bar_height + 4, GAME1_UI_BLACK);
            LCD_Draw_Line(marker_x + 2, timing_bar_y - 3, marker_x + 2, timing_bar_y + timing_bar_height + 3, GAME1_UI_WHITE);
        }
    }

    if (play_data->state == PLAY_STATE_AIMING) {
        if (play_data->turn == TURN_PLAYER_SHOOT) {
            LCD_Draw_Circle(play_data->aim_x, play_data->aim_y, AIM_RADIUS + 4, GAME1_UI_WHITE, 0);
            LCD_Draw_Circle(play_data->aim_x, play_data->aim_y, AIM_RADIUS + 2, GAME1_UI_RED, 0);
            LCD_Draw_Line(play_data->aim_x - 4, play_data->aim_y, play_data->aim_x + 4, play_data->aim_y, GAME1_UI_RED);
            LCD_Draw_Line(play_data->aim_x, play_data->aim_y - 4, play_data->aim_x, play_data->aim_y + 4, GAME1_UI_RED);
        } else {
            LCD_Draw_Line(BALL_START_X - 32, BALL_START_Y - 6, BALL_START_X + 32, BALL_START_Y - 6, GAME1_UI_WHITE);
            LCD_Draw_Line(BALL_START_X - 32, BALL_START_Y - 5, BALL_START_X + 32, BALL_START_Y - 5, GAME1_UI_CYAN);
        }
    } else {
        LCD_Draw_Circle(play_data->shot_target_x, play_data->shot_target_y, AIM_RADIUS + 2, GAME1_UI_WHITE, 0);
        LCD_Draw_Circle(play_data->shot_target_x, play_data->shot_target_y, AIM_RADIUS + 1, GAME1_UI_RED, 0);
        LCD_Draw_Line(BALL_START_X, BALL_START_Y, play_data->shot_target_x, play_data->shot_target_y, GAME1_UI_WHITE);
        LCD_Draw_Line(BALL_START_X + 1, BALL_START_Y, play_data->shot_target_x + 1, play_data->shot_target_y, GAME1_UI_CYAN);
    }

    LCD_Draw_Circle(play_data->ball_x, play_data->ball_y, BALL_RADIUS + 4, GAME1_UI_BLACK, 1);
    LCD_Draw_Circle(play_data->ball_x, play_data->ball_y, BALL_RADIUS + 3, GAME1_UI_YELLOW, 1);
    LCD_Draw_Circle(play_data->ball_x, play_data->ball_y, BALL_RADIUS + 1, GAME1_UI_WHITE, 1);

    if (play_data->match_finished) {
        Game1_DrawPanel(26, 186, 188, 54, GAME1_UI_NAVY);
        if (selected_mode == GAME1_MODE_STRIKER_STREAK || selected_mode == GAME1_MODE_KEEPER_STREAK) {
            LCD_printString("STREAK OVER", 62, 192, GAME1_UI_GOLD, 2);
            sprintf(final_text, "Final Streak %d", play_data->player_score);
            LCD_printString(final_text, 58, 218, GAME1_UI_WHITE, 1);
        } else if (selected_mode == GAME1_MODE_SHOOTOUT && play_data->tournament_won) {
            LCD_printString("CHAMPION!", 70, 192, GAME1_UI_GOLD, 2);
            LCD_printString("Tournament won", 62, 218, GAME1_UI_WHITE, 1);
        } else if (selected_mode == GAME1_MODE_SHOOTOUT) {
            LCD_printString("TOURN OVER", 68, 192, GAME1_UI_RED, 2);
            sprintf(final_text, "Lost at %s", Game1_GetTournamentStageLabel(play_data->current_tournament_stage));
            LCD_printString(final_text, 66, 218, GAME1_UI_WHITE, 1);
        } else if (play_data->match_draw) {
            LCD_printString("DRAW", 98, 192, GAME1_UI_YELLOW, 2);
        } else if (play_data->player_won_match) {
            LCD_printString("YOU WIN!", 75, 192, GAME1_UI_GREEN, 2);
        } else {
            LCD_printString("YOU LOSE", 76, 192, GAME1_UI_RED, 2);
        }
        LCD_printString("BT2 back to menu", 50, 228, GAME1_UI_CYAN, 1);
    } else if (play_data->state == PLAY_STATE_AIMING) {
        if (selected_mode == GAME1_MODE_STRIKER_STREAK) {
            Game1_DrawPanel(18, 242, 204, 20, GAME1_UI_NAVY);
            LCD_printString("BT3 shoot  BT2 back", 48, 248, GAME1_UI_GOLD, 1);
        } else if (selected_mode == GAME1_MODE_KEEPER_STREAK) {
            Game1_DrawPanel(18, 242, 204, 20, GAME1_UI_NAVY);
            LCD_printString("BT3 dive  BT2 back", 52, 248, GAME1_UI_CYAN, 1);
        } else if (play_data->turn == TURN_PLAYER_SHOOT) {
            Game1_DrawPanel(18, 242, 204, 20, GAME1_UI_NAVY);
            LCD_printString("BT3 shoot  BT2 back", 48, 248, GAME1_UI_GOLD, 1);
        } else {
            Game1_DrawPanel(18, 242, 204, 20, GAME1_UI_NAVY);
            LCD_printString("BT3 dive  BT2 back", 52, 248, GAME1_UI_CYAN, 1);
        }
    } else if (play_data->state == PLAY_STATE_SHOT_ANIMATING) {
        Game1_DrawPanel(26, 236, 188, 20, GAME1_UI_NAVY);
        LCD_printString("Shot in progress", 64, 242, GAME1_UI_WHITE, 1);
    } else {
        Game1_DrawPanel(26, 186, 188, 54, GAME1_UI_NAVY);
        if (selected_mode == GAME1_MODE_SHOOTOUT && play_data->tournament_advancing) {
            LCD_printString("MATCH WON", 76, 192, GAME1_UI_GREEN, 2);
            sprintf(final_text, "Next: %s", Game1_GetNextTournamentStageLabel(play_data->current_tournament_stage));
            LCD_printString(final_text, 80, 218, GAME1_UI_GOLD, 1);
        } else if (selected_mode == GAME1_MODE_STRIKER_STREAK) {
            if (play_data->shot_quality == SHOT_PERFECT) {
                LCD_printString("PERFECT!", 78, 192, GAME1_UI_GREEN, 2);
            } else if (play_data->shot_quality == SHOT_GOOD) {
                LCD_printString("GOOD!", 88, 192, GAME1_UI_YELLOW, 2);
            } else if (play_data->shot_quality == SHOT_BAD) {
                LCD_printString("BAD!", 94, 192, GAME1_UI_ORANGE, 2);
            } else {
                LCD_printString("MISS!", 90, 192, GAME1_UI_RED, 2);
            }

            if (play_data->shot_quality == SHOT_MISS) {
                LCD_printString("Streak ends", 78, 218, GAME1_UI_WHITE, 1);
            } else if (play_data->shot_was_goal) {
                LCD_printString("Streak +1", 82, 218, GAME1_UI_GOLD, 1);
            } else {
                LCD_printString("Saved - end", 78, 218, GAME1_UI_WHITE, 1);
            }
        } else if (selected_mode == GAME1_MODE_KEEPER_STREAK) {
            if (play_data->shot_was_goal) {
                LCD_printString("AI SCORED", 74, 192, GAME1_UI_RED, 2);
                LCD_printString("Streak ends", 78, 218, GAME1_UI_WHITE, 1);
            } else {
                LCD_printString("YOU SAVED!", 66, 192, GAME1_UI_CYAN, 2);
                LCD_printString("Streak +1", 82, 218, GAME1_UI_GOLD, 1);
            }
        } else if (play_data->turn == TURN_PLAYER_SHOOT) {
            if (play_data->shot_quality == SHOT_PERFECT) {
                LCD_printString("PERFECT!", 78, 192, GAME1_UI_GREEN, 2);
            } else if (play_data->shot_quality == SHOT_GOOD) {
                LCD_printString("GOOD!", 88, 192, GAME1_UI_YELLOW, 2);
            } else if (play_data->shot_quality == SHOT_BAD) {
                LCD_printString("BAD!", 94, 192, GAME1_UI_ORANGE, 2);
            } else {
                LCD_printString("MISS!", 90, 192, GAME1_UI_RED, 2);
            }

            if (play_data->shot_quality == SHOT_MISS) {
                LCD_printString("Off target", 80, 218, GAME1_UI_WHITE, 1);
            } else if (play_data->shot_was_goal) {
                LCD_printString("GOAL!", 92, 218, GAME1_UI_GOLD, 1);
            } else {
                LCD_printString("Saved!", 85, 218, GAME1_UI_WHITE, 1);
            }
        } else {
            if (play_data->shot_was_goal) {
                LCD_printString("AI SCORED", 74, 192, GAME1_UI_RED, 2);
            } else {
                LCD_printString("YOU SAVED!", 66, 192, GAME1_UI_CYAN, 2);
            }
        }
        LCD_printString("Next shot...", 82, 228, GAME1_UI_WHITE, 1);
    }

    LCD_Refresh(&cfg0);
}

void Game1_RenderInstructions(uint8_t page) {
    LCD_Fill_Buffer(GAME1_UI_BLUE);
    LCD_Draw_Rect(6, 6, 228, 268, GAME1_UI_WHITE, 0);
    LCD_Draw_Rect(10, 10, 220, 260, GAME1_UI_CYAN, 0);
    Game1_DrawPanel(48, 16, 144, 24, GAME1_UI_WHITE);
    Game1_DrawPanel(18, 54, 204, 164, GAME1_UI_WHITE);
    Game1_DrawPanel(38, 228, 164, 20, GAME1_UI_WHITE);

    LCD_printString("INSTRUCTIONS", 61, 24, GAME1_UI_NAVY, 1);
    if (page >= GAME1_INSTRUCTION_PAGES) {
        page = 0;
    }

    if (page == 0) {
        LCD_printString("PAGE 1/4", 92, 48, GAME1_UI_NAVY, 1);
        LCD_printString("MENU CONTROLS", 50, 76, GAME1_UI_BLACK, 1);
        LCD_printString("Joystick up/down:", 38, 106, GAME1_UI_BLACK, 1);
        LCD_printString("move through menus", 34, 122, GAME1_UI_BLACK, 1);
        LCD_printString("BT3: confirm choice", 34, 148, GAME1_UI_ORANGE, 1);
        LCD_printString("BT2: back to menu", 34, 166, GAME1_UI_RED, 1);
    } else if (page == 1) {
        LCD_printString("PAGE 2/4", 92, 48, GAME1_UI_NAVY, 1);
        LCD_printString("TAKING A SHOT", 48, 76, GAME1_UI_BLACK, 1);
        LCD_printString("Move joystick to aim", 28, 106, GAME1_UI_BLACK, 1);
        LCD_printString("left, centre or right", 26, 122, GAME1_UI_BLACK, 1);
        LCD_printString("Use up/down for height", 26, 138, GAME1_UI_BLACK, 1);
        LCD_printString("Press BT3 to shoot", 38, 170, GAME1_UI_ORANGE, 1);
    } else if (page == 2) {
        LCD_printString("PAGE 3/4", 92, 48, GAME1_UI_NAVY, 1);
        LCD_printString("TIMING BAR", 72, 76, GAME1_UI_BLACK, 1);
        LCD_printString("Stop the marker near", 30, 106, GAME1_UI_BLACK, 1);
        LCD_printString("the green centre zone", 28, 122, GAME1_UI_GREEN, 1);
        LCD_printString("Yellow/orange are weaker", 24, 148, GAME1_UI_ORANGE, 1);
        LCD_printString("Red edges can miss", 40, 174, GAME1_UI_RED, 1);
    } else {
        LCD_printString("PAGE 4/4", 92, 48, GAME1_UI_NAVY, 1);
        LCD_printString("GAME MODES", 72, 76, GAME1_UI_BLACK, 1);
        LCD_printString("Shootout: win 4 rounds", 24, 106, GAME1_UI_BLACK, 1);
        LCD_printString("from R16 to the final", 26, 122, GAME1_UI_BLACK, 1);
        LCD_printString("Striker/Keeper streak:", 26, 148, GAME1_UI_BLACK, 1);
        LCD_printString("keep going until you fail", 20, 164, GAME1_UI_ORANGE, 1);
    }

    LCD_printString("Up/down: change page", 48, 214, GAME1_UI_NAVY, 1);
    LCD_printString("BT2 returns", 78, 234, GAME1_UI_NAVY, 1);

    LCD_Refresh(&cfg0);
}

void Game1_RenderTrophyCabinet(const Game1TrophyCabinet* cabinet) {
    char line[32];

    LCD_Fill_Buffer(GAME1_UI_GREEN);
    LCD_Draw_Rect(6, 6, 228, 268, GAME1_UI_WHITE, 0);
    Game1_DrawPanel(18, 14, 204, 42, GAME1_UI_NAVY);
    Game1_DrawPanel(18, 66, 204, 170, GAME1_UI_NAVY);
    Game1_DrawPanel(38, 244, 164, 18, GAME1_UI_WHITE);

    LCD_printString("TROPHY CABINET", 36, 26, GAME1_UI_GOLD, 2);
    Game1_DrawTrophyIcon(120, 76);

    sprintf(line, "Titles: %u", cabinet->tournament_titles);
    LCD_printString(line, 42, 142, GAME1_UI_GOLD, 1);

    sprintf(line, "Shootout W: %u", cabinet->shootout_wins);
    LCD_printString(line, 42, 162, GAME1_UI_WHITE, 1);

    sprintf(line, "Shootout L: %u", cabinet->shootout_losses);
    LCD_printString(line, 42, 178, GAME1_UI_WHITE, 1);

    sprintf(line, "Best striker: %u", cabinet->best_striker_streak);
    LCD_printString(line, 42, 198, GAME1_UI_CYAN, 1);

    sprintf(line, "Best keeper: %u", cabinet->best_keeper_streak);
    LCD_printString(line, 42, 214, GAME1_UI_CYAN, 1);

    LCD_printString("BT2 back to menu", 50, 248, GAME1_UI_NAVY, 1);
    LCD_Refresh(&cfg0);
}
