#include "Game_1.h"
#include "Game_1_Local.h"
#include "Buzzer.h"
#include "InputHandler.h"
#include "Joystick.h"
#include "stm32l4xx_hal.h"

extern Joystick_cfg_t joystick_cfg;
extern Joystick_t joystick_data;
extern Buzzer_cfg_t buzzer_cfg;

static uint32_t game1_sound_end_tick = 0;

static void Game1_PlaySound(Buzzer_Note_t note, uint8_t volume, uint32_t duration_ms) {
    buzzer_note(&buzzer_cfg, note, volume);
    game1_sound_end_tick = HAL_GetTick() + duration_ms;
}

static void Game1_StopSound(void) {
    buzzer_off(&buzzer_cfg);
    game1_sound_end_tick = 0;
}

static void Game1_UpdateSound(void) {
    if (game1_sound_end_tick != 0 && HAL_GetTick() >= game1_sound_end_tick) {
        Game1_StopSound();
    }
}

MenuState Game1_Run(void) {
    static Direction last_direction = CENTRE;
    uint8_t selected_option = 0;
    uint8_t selected_mode = 0;
    uint8_t instruction_page = 0;
    PenaltyScreen current_screen = PENALTY_SCREEN_MENU;
    PenaltyPlayData play_data;
    uint8_t win_sound_played = 0;

    Game1_ResetPlayData(&play_data);

    while (1) {
        uint32_t frame_start = HAL_GetTick();

        Input_Read();
        Joystick_Read(&joystick_cfg, &joystick_data);
        Game1_UpdateSound();

        if (current_input.btn2_pressed) {
            if (current_screen == PENALTY_SCREEN_MENU) {
                Game1_StopSound();
                return MENU_STATE_HOME;
            }

            current_screen = PENALTY_SCREEN_MENU;
            instruction_page = 0;
            Game1_ResetPlayData(&play_data);
            Game1_StopSound();
            win_sound_played = 0;
        }

        if (current_screen == PENALTY_SCREEN_MENU) {
            Direction current_direction = joystick_data.direction;

            if (current_direction == S && last_direction != S) {
                selected_option++;
                if (selected_option >= GAME1_MENU_OPTIONS) {
                    selected_option = 0;
                }
            } else if (current_direction == N && last_direction != N) {
                if (selected_option == 0) {
                    selected_option = GAME1_MENU_OPTIONS - 1;
                } else {
                    selected_option--;
                }
            }

            last_direction = current_direction;

            if (current_input.btn3_pressed) {
                if (selected_option == 0) {
                    selected_mode = GAME1_MODE_SHOOTOUT;
                    Game1_ResetPlayData(&play_data);
                    play_data.tournament_active = 1;
                    win_sound_played = 0;
                    current_screen = PENALTY_SCREEN_PLAY;
                } else if (selected_option == 1) {
                    selected_mode = GAME1_MODE_STRIKER_STREAK;
                    Game1_ResetPlayData(&play_data);
                    play_data.tournament_active = 0;
                    win_sound_played = 0;
                    current_screen = PENALTY_SCREEN_PLAY;
                } else if (selected_option == 2) {
                    selected_mode = GAME1_MODE_KEEPER_STREAK;
                    Game1_ResetPlayData(&play_data);
                    play_data.tournament_active = 0;
                    play_data.turn = TURN_PLAYER_SAVE;
                    win_sound_played = 0;
                    current_screen = PENALTY_SCREEN_PLAY;
                } else if (selected_option == 3) {
                    instruction_page = 0;
                    current_screen = PENALTY_SCREEN_INSTRUCTIONS;
                } else {
                    current_screen = PENALTY_SCREEN_TROPHY;
                }
            }

            Game1_RenderMenu(selected_option);
        } else if (current_screen == PENALTY_SCREEN_PLAY) {
            last_direction = joystick_data.direction;

            if (play_data.match_finished) {
                if (!play_data.cabinet_recorded) {
                    Game1_RecordCompletedMatch(&play_data, selected_mode);
                    play_data.cabinet_recorded = 1;
                }
                play_data.state = PLAY_STATE_SHOW_RESULT;

                if (!win_sound_played) {
                    if ((selected_mode == GAME1_MODE_SHOOTOUT && play_data.player_won_match) ||
                        (selected_mode == GAME1_MODE_SHOOTOUT && play_data.tournament_won) ||
                        (selected_mode == GAME1_MODE_KEEPER_STREAK && play_data.shot_was_goal == 0) ||
                        (selected_mode == GAME1_MODE_STRIKER_STREAK && play_data.player_score > 0)) {
                        Game1_PlaySound(NOTE_A5, 42, 140);
                    }
                    win_sound_played = 1;
                }
            } else if (play_data.state == PLAY_STATE_AIMING) {
                Game1_UpdateAimFromJoystick(&play_data, &joystick_data);

                if (play_data.turn == TURN_PLAYER_SHOOT) {
                    Game1_UpdateTimingBar(&play_data);
                }

                if (current_input.btn3_pressed) {
                    Game1_PlaySound(NOTE_E5, 32, 70);
                    Game1_StartShot(&play_data);
                }
            } else if (play_data.state == PLAY_STATE_SHOT_ANIMATING) {
                Game1_UpdateShotAnimation(&play_data);
            } else {
                Game1_UpdateResultState(&play_data, selected_mode);
            }

            Game1_RenderGoalScene(&play_data, selected_mode);
        } else if (current_screen == PENALTY_SCREEN_INSTRUCTIONS) {
            Direction current_direction = joystick_data.direction;

            if (current_direction == S && last_direction != S) {
                instruction_page++;
                if (instruction_page >= GAME1_INSTRUCTION_PAGES) {
                    instruction_page = 0;
                }
            } else if (current_direction == N && last_direction != N) {
                if (instruction_page == 0) {
                    instruction_page = GAME1_INSTRUCTION_PAGES - 1;
                } else {
                    instruction_page--;
                }
            }

            last_direction = current_direction;
            Game1_RenderInstructions(instruction_page);
        } else {
            last_direction = joystick_data.direction;
            Game1_StopSound();
            Game1_RenderTrophyCabinet(Game1_GetTrophyCabinet());
        }

        {
            uint32_t frame_time = HAL_GetTick() - frame_start;
            if (frame_time < GAME1_FRAME_TIME_MS) {
                HAL_Delay(GAME1_FRAME_TIME_MS - frame_time);
            }
        }
    }
}
