#ifndef NOTES_MOVEMENT_H
#define NOTES_MOVEMENT_H
#include <stdint.h>


void NotesMovement_Init(void);
void NotesMovement_draw(uint32_t rythm_ticks);
void NotesMovement_update(uint8_t btn2_pressed, 
    uint8_t btn4_pressed, 
    uint8_t btn5_pressed, 
    uint8_t btn6_pressed);
void NotesMovement_ShiftDown(void);
void NotesMovement_MissDetection(void);
void NotesMovement_LouisLane(void);
void NotesMovement_Lanessss(uint8_t lane);
uint8_t NotesMovement_SongFinished(void);
uint32_t NotesMovement_HitNumber(void);
uint32_t NotesMovement_MissNumber(void);
void NotesMovement_Victory(void);
void NotesMovement_Death(void);

#endif 