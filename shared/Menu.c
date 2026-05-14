#include "Menu.h"
#include "Buzzer.h"
#include "InputHandler.h"
#include "Joystick.h"
#include "LCD.h"
#include "stm32l4xx_hal.h"
#include <stdint.h>

extern ST7789V2_cfg_t cfg0;
extern Joystick_cfg_t joystick_cfg;
extern Joystick_t joystick_data;
extern Buzzer_cfg_t buzzer_cfg;

#define NUM_MENU_OPTIONS 3
#define MENU_FRAME_TIME_MS 30

#define MENU_BLACK 0
#define MENU_WHITE 1
#define MENU_RED 2
#define MENU_GREEN 3
#define MENU_BLUE 4
#define MENU_ORANGE 5
#define MENU_YELLOW 6
#define MENU_NAVY 9
#define MENU_GOLD 10
#define MENU_GREY 13
#define MENU_CYAN 14

typedef struct {
    const char* title;
    const char* subtitle;
    uint8_t accent_colour;
} MenuCard;

static const MenuCard menu_cards[NUM_MENU_OPTIONS] = {
    {"Game 1", "Penalty shootout", MENU_GOLD},
    {"Game 2", "Rhythm challenge", MENU_CYAN},
    {"Game 3", "Road dodger", MENU_ORANGE}
};

static uint32_t menu_buzzer_end_tick = 0;

static void menu_play_beep(Buzzer_Note_t note, uint8_t volume, uint32_t duration_ms) {
    buzzer_note(&buzzer_cfg, note, volume);
    menu_buzzer_end_tick = HAL_GetTick() + duration_ms;
}

static void menu_update_buzzer(void) {
    if (menu_buzzer_end_tick != 0 && HAL_GetTick() >= menu_buzzer_end_tick) {
        buzzer_off(&buzzer_cfg);
        menu_buzzer_end_tick = 0;
    }
}

static void menu_draw_panel(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t fill_colour) {
    LCD_Draw_Rect(x, y, width, height, fill_colour, 1);
    LCD_Draw_Rect(x, y, width, height, MENU_WHITE, 0);
}

static void menu_draw_game1_icon(uint16_t x, uint16_t y, uint8_t accent) {
    LCD_Draw_Rect(x + 3, y + 2, 28, 18, MENU_GREEN, 1);
    LCD_Draw_Rect(x + 3, y + 2, 28, 18, MENU_WHITE, 0);
    LCD_Draw_Line(x + 12, y + 2, x + 12, y + 20, MENU_WHITE);
    LCD_Draw_Line(x + 22, y + 2, x + 22, y + 20, MENU_WHITE);
    LCD_Draw_Line(x + 3, y + 8, x + 31, y + 8, MENU_WHITE);
    LCD_Draw_Line(x + 3, y + 14, x + 31, y + 14, MENU_WHITE);
    LCD_Draw_Circle(x + 17, y + 25, 3, accent, 1);
}

static void menu_draw_game2_icon(uint16_t x, uint16_t y, uint8_t accent) {
    LCD_Draw_Rect(x + 4, y + 5, 4, 18, accent, 1);
    LCD_Draw_Rect(x + 11, y + 9, 4, 14, MENU_YELLOW, 1);
    LCD_Draw_Rect(x + 18, y + 4, 4, 19, MENU_WHITE, 1);
    LCD_Draw_Rect(x + 25, y + 11, 4, 12, MENU_ORANGE, 1);
    LCD_Draw_Line(x + 3, y + 25, x + 31, y + 25, MENU_WHITE);
}

static void menu_draw_game3_icon(uint16_t x, uint16_t y, uint8_t accent) {
    LCD_Draw_Rect(x + 7, y + 2, 18, 26, MENU_GREY, 1);
    LCD_Draw_Rect(x + 7, y + 2, 18, 26, MENU_WHITE, 0);
    LCD_Draw_Line(x + 16, y + 4, x + 16, y + 26, MENU_YELLOW);
    LCD_Draw_Rect(x + 10, y + 18, 5, 7, accent, 1);
    LCD_Draw_Rect(x + 17, y + 12, 5, 7, MENU_CYAN, 1);
}

static void menu_draw_icon(uint8_t index, uint16_t x, uint16_t y, uint8_t accent) {
    if (index == 0) {
        menu_draw_game1_icon(x, y, accent);
    } else if (index == 1) {
        menu_draw_game2_icon(x, y, accent);
    } else {
        menu_draw_game3_icon(x, y, accent);
    }
}

static void render_home_menu(const MenuSystem* menu) {
    uint8_t selected = menu->selected_option;

    LCD_Fill_Buffer(MENU_NAVY);

    menu_draw_panel(18, 12, 204, 24, MENU_BLACK);
    LCD_printString("GAME SELECT", 56, 20, MENU_GOLD, 2);
    LCD_printString("Choose one", 82, 44, MENU_WHITE, 1);

    for (uint8_t i = 0; i < NUM_MENU_OPTIONS; i++) {
        uint16_t y = 68 + (i * 34);
        uint8_t accent = menu_cards[i].accent_colour;
        uint8_t fill = (i == selected) ? accent : MENU_BLACK;
        uint8_t title_colour = (i == selected) ? MENU_BLACK : MENU_WHITE;
        uint8_t sub_colour = (i == selected) ? MENU_NAVY : MENU_CYAN;

        menu_draw_panel(24, y, 192, 26, fill);
        if (i == selected) {
            LCD_printString(">", 30, y + 5, MENU_BLACK, 2);
        }

        menu_draw_icon(i, 42, y, (i == selected) ? MENU_BLACK : accent);
        LCD_printString((char*)menu_cards[i].title, 76, y + 3, title_colour, 2);
        LCD_printString((char*)menu_cards[i].subtitle, 76, y + 16, sub_colour, 1);
    }

    menu_draw_panel(34, 184, 172, 18, MENU_BLACK);
    LCD_printString("Up/down move", 70, 189, MENU_GOLD, 1);
    menu_draw_panel(34, 208, 172, 18, MENU_BLACK);
    LCD_printString("BT3 start", 86, 213, MENU_WHITE, 1);

    LCD_Refresh(&cfg0);
}

void Menu_Init(MenuSystem* menu) {
    menu->selected_option = 0;
    buzzer_off(&buzzer_cfg);
    menu_buzzer_end_tick = 0;
}

MenuState Menu_Run(MenuSystem* menu) {
    static Direction last_direction = CENTRE;
    MenuState selected_game = MENU_STATE_HOME;

    while (1) {
        uint32_t frame_start = HAL_GetTick();
        Direction current_direction;

        Input_Read();
        Joystick_Read(&joystick_cfg, &joystick_data);
        menu_update_buzzer();

        current_direction = joystick_data.direction;

        if (current_direction == S && last_direction != S) {
            menu->selected_option++;
            if (menu->selected_option >= NUM_MENU_OPTIONS) {
                menu->selected_option = 0;
            }
            menu_play_beep(NOTE_E5, 30, 60);
        } else if (current_direction == N && last_direction != N) {
            if (menu->selected_option == 0) {
                menu->selected_option = NUM_MENU_OPTIONS - 1;
            } else {
                menu->selected_option--;
            }
            menu_play_beep(NOTE_E5, 30, 60);
        }

        last_direction = current_direction;

        if (current_input.btn3_pressed) {
            if (menu->selected_option == 0) {
                selected_game = MENU_STATE_GAME_1;
            } else if (menu->selected_option == 1) {
                selected_game = MENU_STATE_GAME_2;
            } else {
                selected_game = MENU_STATE_GAME_3;
            }
            buzzer_off(&buzzer_cfg);
            menu_buzzer_end_tick = 0;
            break;
        }

        render_home_menu(menu);

        {
            uint32_t frame_time = HAL_GetTick() - frame_start;
            if (frame_time < MENU_FRAME_TIME_MS) {
                HAL_Delay(MENU_FRAME_TIME_MS - frame_time);
            }
        }
    }

    buzzer_off(&buzzer_cfg);
    menu_buzzer_end_tick = 0;
    return selected_game;
}
