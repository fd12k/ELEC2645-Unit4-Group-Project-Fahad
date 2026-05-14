#include "Game_3_Local.h"

const uint16_t game3_lane_centres[LANE_COUNT] = {55, 120, 185};

static void draw_instruction_bullet(const char *line1,
                                    const char *line2,
                                    const char *line3,
                                    uint16_t y) {
    LCD_printString("-", 18, y, 1, 2);
    LCD_printString((char *)line1, 36, y, 1, 2);

    if (line2 != NULL) {
        LCD_printString((char *)line2, 36, y + 22, 1, 2);
    }

    if (line3 != NULL) {
        LCD_printString((char *)line3, 36, y + 44, 1, 2);
    }
}

static void draw_car(int16_t center_x, int16_t base_y) {
    int16_t body_x = center_x - 13;
    int16_t body_y = base_y;

    LCD_Draw_Rect(body_x, body_y, 26, 34, 4, 1);
    LCD_Draw_Rect(body_x + 4, body_y + 4, 18, 12, 7, 1);
    LCD_Draw_Rect(body_x + 6, body_y + 17, 14, 11, 5, 1);
    LCD_Draw_Rect(body_x - 4, body_y + 8, 4, 8, 13, 1);
    LCD_Draw_Rect(body_x + 26, body_y + 8, 4, 8, 13, 1);
    LCD_Draw_Rect(body_x - 4, body_y + 24, 4, 8, 13, 1);
    LCD_Draw_Rect(body_x + 26, body_y + 24, 4, 8, 13, 1);
    LCD_Draw_Circle(body_x + 5, body_y + 4, 3, 6, 1);
    LCD_Draw_Circle(body_x + 21, body_y + 4, 3, 6, 1);
    LCD_Draw_Line(center_x, body_y + 19, center_x - 4, body_y + 27, 1);
    LCD_Draw_Line(center_x, body_y + 19, center_x + 4, body_y + 27, 1);
    LCD_Draw_Line(center_x - 4, body_y + 27, center_x + 4, body_y + 27, 1);
}

static void draw_obstacle(uint8_t lane, int16_t y) {
    int16_t x = game3_lane_centres[lane] - (OBSTACLE_W / 2);

    LCD_Draw_Rect(x, y, OBSTACLE_W, OBSTACLE_H, 5, 1);
    LCD_Draw_Rect(x + 3, y + 2, 8, 12, 1, 1);
    LCD_Draw_Rect(x + 13, y + 2, 8, 12, 5, 1);
    LCD_Draw_Rect(x + 23, y + 2, 8, 12, 1, 1);
    LCD_Draw_Line(x + 6, y + OBSTACLE_H, x + 6, y + OBSTACLE_H + 7, 13);
    LCD_Draw_Line(x + OBSTACLE_W - 7, y + OBSTACLE_H, x + OBSTACLE_W - 7, y + OBSTACLE_H + 7, 13);
    LCD_Draw_Circle(x + 6, y + OBSTACLE_H + 8, 3, 13, 1);
    LCD_Draw_Circle(x + OBSTACLE_W - 7, y + OBSTACLE_H + 8, 3, 13, 1);
}

static void draw_wheel_collectible(uint8_t lane, int16_t y) {
    int16_t center_x = game3_lane_centres[lane];
    int16_t center_y = y + (WHEEL_SIZE / 2);

    LCD_Draw_Circle(center_x, center_y, 7, 1, 0);
    LCD_Draw_Circle(center_x, center_y, 4, 13, 0);
    LCD_Draw_Line(center_x - 6, center_y, center_x + 6, center_y, 1);
    LCD_Draw_Line(center_x, center_y - 6, center_x, center_y + 6, 1);
    LCD_Draw_Line(center_x - 4, center_y - 4, center_x + 4, center_y + 4, 1);
    LCD_Draw_Line(center_x - 4, center_y + 4, center_x + 4, center_y - 4, 1);
}

static void draw_star(int16_t center_x, int16_t center_y, uint8_t colour) {
    LCD_Draw_Line(center_x, center_y - 6, center_x, center_y + 6, colour);
    LCD_Draw_Line(center_x - 6, center_y, center_x + 6, center_y, colour);
    LCD_Draw_Line(center_x - 4, center_y - 4, center_x + 4, center_y + 4, colour);
    LCD_Draw_Line(center_x - 4, center_y + 4, center_x + 4, center_y - 4, colour);
}

static void draw_road_markings(uint8_t dash_offset) {
    LCD_Draw_Rect(ROAD_LEFT, ROAD_TOP, ROAD_RIGHT - ROAD_LEFT, ROAD_BOTTOM - ROAD_TOP, 1, 0);

    for (uint16_t y = ROAD_TOP + 4; y < ROAD_BOTTOM; y += 26) {
        int16_t y0 = (int16_t)y + dash_offset;
        if (y0 > ROAD_BOTTOM) {
            continue;
        }
        if (y0 < ROAD_TOP) {
            y0 = ROAD_TOP;
        }

        int16_t y1 = y0 + 14;
        if (y1 > ROAD_BOTTOM) {
            y1 = ROAD_BOTTOM;
        }

        LCD_Draw_Line(87, y0, 87, y1, 1);
        LCD_Draw_Line(152, y0, 152, y1, 1);
    }
}

void Game3_RenderSpeedSelectScreen(SpeedMode selected_speed, SelectRow selected_row) {
    LCD_Fill_Buffer(0);

    LCD_printString("MINI RACER", 32, 18, 1, 3);
    LCD_printString("Select Start Speed", 13, 76, 1, 2);

    if (selected_row == SELECT_SPEED_ROW && selected_speed == SPEED_SLOW) {
        LCD_printString(">[SLOW]", 34, 118, 1, 2);
        LCD_printString("[FAST]", 136, 118, 1, 2);
    } else if (selected_row == SELECT_SPEED_ROW && selected_speed == SPEED_FAST) {
        LCD_printString("[SLOW]", 34, 118, 1, 2);
        LCD_printString(">[FAST]", 124, 118, 1, 2);
    } else {
        LCD_printString("[SLOW]", 34, 118, 1, 2);
        LCD_printString("[FAST]", 136, 118, 1, 2);
    }

    if (selected_row == SELECT_INSTRUCTIONS_ROW) {
        LCD_printString("> INSTRUCTIONS", 37, 164, 1, 2);
    } else {
        LCD_printString("INSTRUCTIONS", 49, 164, 1, 2);
    }

    LCD_Refresh(&cfg0);
}

void Game3_RenderInstructionsScreen(uint8_t page) {
    char page_label[16];

    LCD_Fill_Buffer(0);

    LCD_printString("INSTRUCTIONS", 22, 12, 1, 3);
    snprintf(page_label,
             sizeof(page_label),
             "PAGE %u/%u",
             (unsigned int)(page + 1),
             (unsigned int)GAME3_INSTRUCTION_PAGE_COUNT);
    LCD_printString(page_label, 68, 46, 1, 2);

    switch (page) {
    case 0:
        draw_instruction_bullet("Move joystick to", "choose speed", "SLOW or FAST", 76);
        draw_instruction_bullet("Press joystick", "to start", NULL, 154);
        break;
    case 1:
        draw_instruction_bullet("Hold left to move", "to left lane", NULL, 82);
        draw_instruction_bullet("Hold right to move", "to right lane", NULL, 148);
        break;
    case 2:
        draw_instruction_bullet("Press joystick", "to pause game", NULL, 104);
        break;
    case 3:
        draw_instruction_bullet("Avoid obstacles", NULL, NULL, 82);
        draw_instruction_bullet("Collect 4 wheels", "to earn 1 life", NULL, 142);
        break;
    case 4:
        draw_instruction_bullet("Slow mode", NULL, NULL, 82);
        draw_instruction_bullet("Tyres appear", "every 500 m", NULL, 142);
        break;
    case 5:
    default:
        draw_instruction_bullet("Fast mode", NULL, NULL, 82);
        draw_instruction_bullet("Tyres appear", "every 750 m", NULL, 142);
        break;
    }

    LCD_Refresh(&cfg0);
}

void Game3_RenderNewRecordScreen(uint32_t distance_m, uint32_t speed_display) {
    char line[32];

    LCD_Fill_Buffer(0);
    LCD_printString("GAME OVER", 44, 24, 1, 3);
    draw_star(34, 74, 6);
    draw_star(204, 74, 6);
    LCD_printString("NEW RECORD", 60, 68, 1, 2);

    snprintf(line, sizeof(line), "Distance:%lu m", (unsigned long)distance_m);
    LCD_printString(line, 38, 115, 1, 2);

    snprintf(line, sizeof(line), "Top Speed:%lu m/s", (unsigned long)speed_display);
    LCD_printString(line, 28, 145, 1, 2);

    LCD_Refresh(&cfg0);
}

void Game3_RenderGameOverScreen(uint32_t distance_m,
                                uint32_t speed_display,
                                uint32_t best_distance,
                                uint32_t best_speed) {
    char line[32];

    LCD_Fill_Buffer(0);
    LCD_printString("GAME OVER", 44, 18, 1, 3);

    snprintf(line, sizeof(line), "Distance:%lu m", (unsigned long)distance_m);
    LCD_printString(line, 38, 60, 1, 2);

    snprintf(line, sizeof(line), "Top Speed:%lu m/s", (unsigned long)speed_display);
    LCD_printString(line, 28, 88, 1, 2);

    snprintf(line, sizeof(line), "Best Dist:%lu m", (unsigned long)best_distance);
    LCD_printString(line, 34, 132, 1, 2);

    snprintf(line, sizeof(line), "Best Speed:%lu m/s", (unsigned long)best_speed);
    LCD_printString(line, 22, 160, 1, 2);

    LCD_Refresh(&cfg0);
}

void Game3_RenderPauseScreen(uint32_t distance_m, uint32_t speed_display) {
    char line[32];

    LCD_Fill_Buffer(0);

    snprintf(line, sizeof(line), "Dist:%lu m", (unsigned long)distance_m);
    LCD_printString(line, 8, HUD_Y + 2, 1, 1);

    snprintf(line, sizeof(line), "Spd:%lu m/s", (unsigned long)speed_display);
    LCD_printString(line, 164, HUD_Y + 2, 1, 1);

    LCD_Draw_Rect(38, 78, 164, 60, 1, 0);
    LCD_printString("PAUSED", 66, 98, 1, 3);
    LCD_printString("Press joystick", 36, 190, 1, 2);
    LCD_printString("to resume", 66, 214, 1, 2);
    LCD_Refresh(&cfg0);
}

void Game3_RenderPlayfield(const Game3Context *ctx) {
    char line[32];

    LCD_Fill_Buffer(0);

    snprintf(line, sizeof(line), "Dist:%lu m", (unsigned long)ctx->distance_m);
    LCD_printString(line, 8, HUD_Y + 2, 1, 1);

    snprintf(line, sizeof(line), "Spd:%lu m/s", (unsigned long)ctx->speed_display);
    LCD_printString(line, 164, HUD_Y + 2, 1, 1);

    snprintf(line, sizeof(line), "W:%u L:%u", ctx->collected_wheels, ctx->extra_lives);
    LCD_printString(line, 96, ROAD_TOP + 8, 1, 1);

    draw_road_markings(ctx->dash_offset);

    for (uint8_t i = 0; i < MAX_OBSTACLES; i++) {
        if (ctx->obstacles[i].active) {
            draw_obstacle(ctx->obstacles[i].lane, ctx->obstacles[i].y);
        }
    }

    for (uint8_t i = 0; i < MAX_WHEELS; i++) {
        if (ctx->wheels[i].active) {
            draw_wheel_collectible(ctx->wheels[i].lane, ctx->wheels[i].y);
        }
    }

    draw_car(game3_lane_centres[ctx->player_lane], PLAYER_Y);
    LCD_Refresh(&cfg0);
}
