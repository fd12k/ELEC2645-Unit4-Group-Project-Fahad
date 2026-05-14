#include "Music.h"
#include "Buzzer.h"
#include <stdint.h>
#include <stdio.h>
#include <stdint.h>


extern Buzzer_cfg_t buzzer_cfg;
#define REST 0
#define MELODY_LENGTH 384
static uint8_t melody_current = 0;

static uint16_t melody[] = {
   //buffer for the evil
   
    REST, REST, REST, REST, REST, REST, REST, REST,
    REST, REST, REST, REST,
    
    
    // Section 1
    REST, REST, REST, REST,
    NOTE_D5,
    NOTE_B4, NOTE_B4,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST,
    NOTE_A4,
    NOTE_FS5,
    NOTE_E5, NOTE_E5,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST, REST,
    NOTE_D5,
    NOTE_B4, NOTE_B4,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    //Section 2
    REST,
    NOTE_B4,
    NOTE_B4,
    NOTE_G4, NOTE_G4,
    NOTE_B4,

    NOTE_A4, NOTE_A4,
    NOTE_B4,
    NOTE_A4, NOTE_A4,
    NOTE_D4, NOTE_D4, NOTE_D4, NOTE_D4,

    REST, REST,
    NOTE_D5,
    NOTE_B4, NOTE_B4,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST,
    NOTE_A4,
    NOTE_FS5,
    NOTE_E5, NOTE_E5,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    //Section 3
    REST, REST,
    NOTE_D5,
    NOTE_B4, NOTE_B4,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST,
    NOTE_B4,
    NOTE_B4,
    NOTE_G4, NOTE_G4,
    NOTE_B4,

    NOTE_A4, NOTE_A4,
    NOTE_B4,
    NOTE_A4, NOTE_A4,
    NOTE_D4,
    NOTE_D4,
    NOTE_FS4,

    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,

    REST,
    NOTE_D4,
    NOTE_E4,
    NOTE_FS4, NOTE_FS4, NOTE_FS4, NOTE_FS4,
    NOTE_FS4, NOTE_FS4, NOTE_FS4, NOTE_FS4,
    NOTE_FS4, NOTE_FS4, NOTE_FS4, NOTE_FS4,

    REST,
    NOTE_D4,
    NOTE_D4,
    NOTE_FS4,
    NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4,
    NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4,
    NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4,

    REST,
    NOTE_D4,
    NOTE_F4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,

    //Section 5
    REST, REST, REST, REST,
    NOTE_D5,
    NOTE_B4, NOTE_B4,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST,
    NOTE_A4,
    NOTE_FS5,
    NOTE_E5, NOTE_E5,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST, REST,
    NOTE_D5,
    NOTE_B4, NOTE_B4,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST,
    NOTE_B4,
    NOTE_B4,
    NOTE_G4, NOTE_G4,
    NOTE_B4,

    NOTE_A4, NOTE_A4,
    NOTE_B4,
    NOTE_A4, NOTE_A4,
    NOTE_D4, NOTE_D4, NOTE_D4, NOTE_D4,

    REST, REST,
    NOTE_D5,
    NOTE_B4, NOTE_B4,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST,
    NOTE_A4,
    NOTE_FS5,
    NOTE_E5, NOTE_E5,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST, REST,
    NOTE_D5,
    NOTE_B4, NOTE_B4,
    NOTE_D5,

    NOTE_CS5, NOTE_CS5,
    NOTE_D5,
    NOTE_CS5, NOTE_CS5,
    NOTE_A4, NOTE_A4, NOTE_A4, NOTE_A4,

    REST,
    NOTE_B4,
    NOTE_B4,
    NOTE_G4, NOTE_G4,
    NOTE_B4,

    NOTE_A4, NOTE_A4,
    NOTE_B4,
    NOTE_A4, NOTE_A4,
    NOTE_D4,
    NOTE_D4,
    NOTE_FS4,

    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,

    REST,
    NOTE_D4,
    NOTE_E4,
    NOTE_FS4, NOTE_FS4, NOTE_FS4, NOTE_FS4,
    NOTE_FS4, NOTE_FS4, NOTE_FS4, NOTE_FS4,
    NOTE_FS4, NOTE_FS4, NOTE_FS4, NOTE_FS4,

    REST,
    NOTE_D4,
    NOTE_D4,
    NOTE_FS4,
    NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4,
    NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4,
    NOTE_F4, NOTE_F4, NOTE_F4, NOTE_F4,

    REST,
    NOTE_D4,
    NOTE_F4,
    NOTE_E4,

    NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4, NOTE_E4,
    NOTE_A4,
    NOTE_CS5,

    NOTE_FS5,
    NOTE_E5, NOTE_E5,
    NOTE_D5,
    NOTE_A5, NOTE_A5, NOTE_A5
    
};

void Music_Init(void)
{
    melody_current = 0;
    buzzer_off(&buzzer_cfg);
}

void Music_PlayNote(void){

    uint16_t ear = melody[melody_current];
    if (melody_current >= MELODY_LENGTH){
        buzzer_off(&buzzer_cfg);
        return;
    }

    if (ear == 0){
        buzzer_off(&buzzer_cfg);
    }
    else {
        buzzer_note(&buzzer_cfg, ear, 25);
    }
    melody_current++;
}

void Music_Stop(void)
{
    buzzer_off(&buzzer_cfg);
}
