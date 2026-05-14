#include "Game_3_Local.h"

static void handle_select_speed_state(Game3Context *ctx) {
    if ((joystick_data.direction == N) && (ctx->last_direction != N)) {
        ctx->selected_row = SELECT_SPEED_ROW;
    } else if ((joystick_data.direction == S) && (ctx->last_direction != S)) {
        ctx->selected_row = SELECT_INSTRUCTIONS_ROW;
    }

    if (ctx->selected_row == SELECT_SPEED_ROW) {
        if ((joystick_data.direction == W) && (ctx->last_direction != W)) {
            ctx->selected_speed = SPEED_SLOW;
        } else if ((joystick_data.direction == E) && (ctx->last_direction != E)) {
            ctx->selected_speed = SPEED_FAST;
        }
    }

    Game3_RenderSpeedSelectScreen(ctx->selected_speed, ctx->selected_row);

    if (current_input.btn3_pressed) {
        if (ctx->selected_row == SELECT_INSTRUCTIONS_ROW) {
            ctx->state = GAME3_STATE_INSTRUCTIONS;
            ctx->instructions_page = 0;
        } else {
            Game3_BeginPlayState(ctx);
        }
    }
}

static void handle_instructions_state(Game3Context *ctx) {
    if ((joystick_data.direction == W) && (ctx->last_direction != W) && ctx->instructions_page > 0) {
        ctx->instructions_page--;
    } else if ((joystick_data.direction == E) &&
               (ctx->last_direction != E) &&
               ctx->instructions_page + 1 < GAME3_INSTRUCTION_PAGE_COUNT) {
        ctx->instructions_page++;
    }

    Game3_RenderInstructionsScreen(ctx->instructions_page);

    if (current_input.btn3_pressed) {
        ctx->state = GAME3_STATE_SELECT_SPEED;
        ctx->selected_row = SELECT_INSTRUCTIONS_ROW;
    }
}

static uint8_t handle_playing_state(Game3Context *ctx, uint32_t frame_start) {
    Game3_UpdateDifficulty(ctx);
    Game3_UpdatePlayerLane(ctx);

    if (current_input.btn3_pressed) {
        ctx->state = GAME3_STATE_PAUSED;
        Game3_SetGameLeds(GPIO_PIN_RESET, GPIO_PIN_SET);
        Game3_RenderPauseScreen(ctx->distance_m, ctx->speed_display);
        ctx->last_direction = joystick_data.direction;
        Game3_DelayRemainingFrame(frame_start);
        return 1;
    }

    ctx->dash_offset = (ctx->dash_offset + ctx->speed_px) % 26;
    Game3_UpdateSpawnTimers(ctx);
    Game3_UpdateObstacles(ctx);
    Game3_UpdateWheels(ctx);
    Game3_UpdateDistance(ctx);
    Game3_RenderPlayfield(ctx);
    Game3_HandleCollision(ctx);
    return 0;
}

static void handle_paused_state(Game3Context *ctx) {
    Game3_SetGameLeds(GPIO_PIN_RESET, GPIO_PIN_SET);
    Game3_RenderPauseScreen(ctx->distance_m, ctx->speed_display);

    if (current_input.btn3_pressed) {
        ctx->state = GAME3_STATE_PLAYING;
        Game3_SetGameLeds(GPIO_PIN_SET, GPIO_PIN_RESET);
    }
}

static void handle_game_over_state(Game3Context *ctx) {
    Game3_SetGameLeds(GPIO_PIN_RESET, GPIO_PIN_SET);

    if (ctx->achieved_new_record) {
        Game3_RenderNewRecordScreen(ctx->distance_m, ctx->speed_display);
    } else {
        Game3_RenderGameOverScreen(ctx->distance_m,
                                   ctx->speed_display,
                                   Game3_GetBestDistance(),
                                   Game3_GetBestSpeed());
    }

    if (current_input.btn3_pressed) {
        ctx->state = GAME3_STATE_SELECT_SPEED;
        ctx->selected_speed = SPEED_SLOW;
    }
}

uint8_t Game3_ShouldExitToMenu(const Game3Context *ctx) {
    return current_input.btn2_pressed && ctx->state != GAME3_STATE_INSTRUCTIONS;
}

uint8_t Game3_RunState(Game3Context *ctx, uint32_t frame_start) {
    switch (ctx->state) {
    case GAME3_STATE_SELECT_SPEED:
        handle_select_speed_state(ctx);
        return 0;
    case GAME3_STATE_INSTRUCTIONS:
        handle_instructions_state(ctx);
        return 0;
    case GAME3_STATE_PLAYING:
        return handle_playing_state(ctx, frame_start);
    case GAME3_STATE_PAUSED:
        handle_paused_state(ctx);
        return 0;
    case GAME3_STATE_GAME_OVER:
    default:
        handle_game_over_state(ctx);
        return 0;
    }
}
