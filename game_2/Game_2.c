#include "Game_2.h"
#include "InputHandler.h"
#include "Menu.h"
#include "LCD.h"
#include "Buzzer.h"
#include "Music.h"
#include "stm32l4xx_hal.h"
#include "NotesMovement.h"
#include <stdint.h>
#include <stdio.h>

extern ST7789V2_cfg_t cfg0;
extern Buzzer_cfg_t buzzer_cfg;  // Buzzer control

/**
 * @brief Game 2 Implementation - Student can modify
 * 
 * EXAMPLE: Shows how to use the Buzzer for sound effects
 * This is a placeholder with a bouncing animation.
 * Replace this with your actual game logic!
 */

// Game state - customize for your game
static uint32_t animation_counter = 0;
static int16_t moving_y = 0;
static int8_t move_direction = 1;

// Game state flag
volatile uint8_t game_over = 0;

// Song state flag
volatile uint8_t song_over = 0;

// Frame rate for this game (in milliseconds) - runs slower than Game 1
#define GAME2_FRAME_TIME_MS 62.5  // ~16 FPS (different from Game 1!)
#define MISS_THREATHOLD 50


MenuState Game2_Run(void) {
    // Initialize game state
    animation_counter = 0;
    moving_y = 0;
    move_direction = 1;
    
    // Play a brief startup sound
    buzzer_tone(&buzzer_cfg, 1200, 30);  // 1.2kHz at 30% volume
    HAL_Delay(50);  // Brief beep duration
    buzzer_off(&buzzer_cfg);  // Stop the buzzer
    
    MenuState exit_state = MENU_STATE_HOME;  // Default: return to menu
    
    //gametick using 13 ticks 

    extern volatile uint32_t g_tim6_ticks;
    uint32_t last_note_tick = g_tim6_ticks;
    uint8_t button_2_pressed = 0;
    uint32_t coloumn_tick = 0;

    volatile uint32_t rythm_ticks = 0;
    NotesMovement_Init();
    Music_Init();

    // Game's own loop - runs until exit condition
    while (1) {

        
    

      if ((g_tim6_ticks - last_note_tick) <13) {
        continue; // this means skip this whole loop iteration and start at the top of the while loop again
        
      }
      last_note_tick = g_tim6_ticks;
      rythm_ticks ++;
        // Read input
        Input_Read();
        

        // Check if button was pressed to return to menu
        if (current_input.btn3_pressed) {
            exit_state = MENU_STATE_HOME;
            break;  // Exit game loop
        }
        
        

        LCD_Fill_Buffer(0);
       
        NotesMovement_update(current_input.btn2_pressed, 
            current_input.btn4_pressed, 
            current_input.btn5_pressed, 
            current_input.btn6_pressed);

        if (rythm_ticks %2 == 0) {
        
            NotesMovement_MissDetection();
            NotesMovement_ShiftDown();
            NotesMovement_LouisLane();
            Music_PlayNote();
        }
        
        NotesMovement_draw(rythm_ticks);
        LCD_Refresh(&cfg0);
        
        if (NotesMovement_SongFinished()){
        uint32_t Hits_global = NotesMovement_HitNumber();
        uint32_t Miss_global = NotesMovement_MissNumber();

        if (Miss_global >= MISS_THREATHOLD) {
            NotesMovement_Death();
            //HAL DELAY USED HERE BECUASE I CAN I DONT CARE IF IT IS IUNEEFFICISINEY
        
        }
        else {
            NotesMovement_Victory();
            //HAL DELAY USED HERE BECUASE I CAN I DONT CARE IF IT IS IUNEEFFICISINEY
    
        }

            Music_Stop();
            HAL_Delay(3000);

            exit_state = MENU_STATE_HOME;
                break;
            
        }

       
    }
    
    return exit_state;  // Tell main where to go next
}
