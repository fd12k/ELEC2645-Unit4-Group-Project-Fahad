#include "NotesMovement.h"
#include "LCD.h"
#include <stdint.h>
#include <stdio.h>
#include <stdint.h>
#include "Buzzer.h"

#define NOTE_ROWS 6
#define NOTE_LANES 4
#define ACTIVE_ROW 5
#define HITZONE_Y 170 
#define HITZONE_SIZE 15


#define SONG_LONG 100


extern ST7789V2_cfg_t cfg0;
extern Buzzer_cfg_t buzzer_cfg;
static uint8_t size = 20;
static uint16_t position_y = 0;
static int press_button_window = 0;
static int button_hit = 0;
static uint32_t missed_hits = 0;
static uint32_t correct_hits = 0;
static uint8_t hit_indicator = 0;
static int missed_note_buzz = 0;
static uint8_t song_finished =0;
static uint16_t song_status = 0;

static int16_t lane_x[4] = {30, 50, 70, 90};
static int16_t row_y[6] = {30, 50, 70, 90, 110, 130};
static uint8_t note_lane = 0;


static uint8_t notes[NOTE_ROWS][NOTE_LANES] = {
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0}
};

static uint8_t song1[SONG_LONG][NOTE_LANES] = {
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        {0,1,0,0},
        {1,0,0,0},
        {1,0,0,0},
        {0,1,0,0},
        {1,0,1,0},
        {0,0,0,1},
        {0,0,1,0},
        
        
        
        
        
        
        //buffer zeros for song to finish and the player to finish the notes:
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0},
        {0,0,0,0}


};



void NotesMovement_Init(void){
    size = 20;
    position_y = 0;
    press_button_window = 0;
    button_hit = 0;
    missed_hits = 0;
    correct_hits = 0;
    note_lane = 0;
    hit_indicator = 0;
    missed_note_buzz = 0;
    song_finished = 0;
    song_status = 0;
};



void NotesMovement_update(uint8_t btn2_pressed,
    uint8_t btn4_pressed,
    uint8_t btn5_pressed, 
    uint8_t btn6_pressed ){
    
    //position_y = position_y + 5;

    

    if (btn2_pressed) {
            
            printf("BTN2 pressed\n");
            //button_hit = 1;

            if (notes[ACTIVE_ROW][2] == 1) {
            //press_button_window = 1;
            //buzzer_tone(&buzzer_cfg, 1000, 50);
            correct_hits ++;
            notes[ACTIVE_ROW][2] = 0;

            } else {
            //buzzer_tone(&buzzer_cfg, 100, 50);
            missed_hits ++;
            }
        }
    if (btn4_pressed) {
            
            printf("BTN4 pressed\n");
            //button_hit = 1;

            if (notes[ACTIVE_ROW][3] == 1) {
            //press_button_window = 1;
            //buzzer_tone(&buzzer_cfg, 1000, 50);
            correct_hits ++;
            hit_indicator = 1;
            notes[ACTIVE_ROW][3] = 0;


            } else {
            //buzzer_tone(&buzzer_cfg, 100, 50);
            missed_hits ++;
            hit_indicator = 0;
            }
        }
    if (btn5_pressed) {
            
            printf("BTN5 pressed\n");
            //button_hit = 1;

            if (notes[ACTIVE_ROW][1] == 1) {
            //press_button_window = 1;
            //buzzer_tone(&buzzer_cfg, 1000, 50);
            correct_hits ++;
            notes[ACTIVE_ROW][1] = 0;

            } else {
            //buzzer_tone(&buzzer_cfg, 100, 50);
            missed_hits ++;
            }
        }
    if (btn6_pressed) {
            
            printf("BTN2 pressed\n");
            //button_hit = 1;

            if (notes[ACTIVE_ROW][0] == 1) {
            //press_button_window = 1;
            //buzzer_tone(&buzzer_cfg, 1000, 50);
            correct_hits ++;
            notes[ACTIVE_ROW][0] = 0;

            } else {
            //buzzer_tone(&buzzer_cfg, 100, 50);
            missed_hits ++;
            }
        }
    
   
    
    

    if (size >100) {
        size = 20;
    
    }
    //if (position_y > 120) {
        //position_y = 0;
        //note_lane = note_lane + 1;

         //if (note_lane > 3)
        //{
        //note_lane = 0;
        //}
    
    //}
};


void NotesMovement_ShiftDown(void){
    
    for (uint8_t row = NOTE_ROWS-1; row > 0; row--) {

        for (uint8_t lane = 0; lane < NOTE_LANES; lane++) {

        notes[row][lane] =  notes[row - 1][lane];
        }
        }

        for (uint8_t lane = 0; lane < NOTE_LANES; lane++) {

        notes[0][lane] =0;
        }
}

void NotesMovement_LouisLane(void){

    if (song_finished == 1){
        return;
    }
    for (uint8_t lane = 0; lane < NOTE_LANES; lane++) {

        notes[0][lane] =  song1[song_status][lane];
        }
        
        song_status++;

        if (song_status >= SONG_LONG) {
            song_finished = 1;
        } 

       
        
}

void NotesMovement_MissDetection(void){
    for (uint8_t lane = 0; lane < NOTE_LANES; lane++) {

        if (notes[ACTIVE_ROW][lane] == 1) {
            missed_hits++;
            notes[ACTIVE_ROW][lane]=0;
            missed_note_buzz = 1;
        
        }

        if (missed_note_buzz == 1) {
            //buzzer_tone(&buzzer_cfg, 100, 5);
            missed_note_buzz = 0;
        }
            
        
        }
 }
        
         


void NotesMovement_Death(void){

     LCD_Fill_Buffer(0);

    LCD_printString("I HATE YOU!", 30, 60, 1, 4);

    char stats[32];
    sprintf(stats, "Hit:%lu Miss:%lu",
            (unsigned long)correct_hits,
            (unsigned long)missed_hits);





     LCD_printString(stats, 20, 130, 1, 2);
    LCD_Refresh(&cfg0);
}
void NotesMovement_Victory(void){
        
   LCD_Fill_Buffer(0);

    LCD_printString("I LOVE YOU!", 30, 60, 1, 4);



    char stats[32];
    sprintf(stats, "Hit:%lu Miss:%lu",
            (unsigned long)correct_hits,
            (unsigned long)missed_hits);



    LCD_printString(stats, 20, 130, 1, 2);
    LCD_Refresh(&cfg0);
}
uint8_t NotesMovement_SongFinished(void){
return song_finished;}

uint32_t NotesMovement_HitNumber(void){
return correct_hits;}

uint32_t NotesMovement_MissNumber(void){
return missed_hits;}
    
void NotesMovement_Lanessss(uint8_t lane)
{
    for (uint8_t row = 0; row < NOTE_ROWS; row++){
        if (notes[row][lane] == 1){
            LCD_Draw_Rect(lane_x[lane], row_y[row], size, size / 2, lane + 1, 1);
        }
    }
}



void NotesMovement_draw(uint32_t rythm_ticks){
    //lanes dont matter in order, they are allways there, but rows need to go from top to 
    //bottom. Im not sure how many rows to load at once. I will keep it simple for now
    for (uint8_t lane = 0; lane < NOTE_LANES; lane ++) {

        NotesMovement_Lanessss(lane);

       
 
    
    }

    LCD_Draw_Rect(0, HITZONE_Y, 240, HITZONE_SIZE, 4, 1);
    //LCD_Draw_Rect(lane_x[note_lane], position_y, size, size / 2, size /10, 1);
    //LCD_Draw_Rect(100, 110, 240, 20, 4, 1);
    
    
    char top_str[32];
    sprintf(top_str, "Missed:%2lu Hit:%2lu", 
        (unsigned long)missed_hits, (unsigned long)correct_hits);


    LCD_Draw_Rect(0, 0, 240, 20, 0, 1);
    LCD_printString(top_str, 0, 0, 1, 2);



    char ticks_str[32];
    sprintf(ticks_str, "Ticks passed:%2lu",
            (unsigned long) rythm_ticks);



    LCD_printString(ticks_str, 0, 25, 1, 2);
};

