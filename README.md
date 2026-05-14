# ELEC2645 Unit 4 Group Project

This repository contains the final group project for ELEC2645 Unit 4.  
The project runs on an STM32L476 Nucleo board and uses the tutor-provided Unit 4 menu template to combine three separate games into one firmware project.

The player can navigate the main menu using the joystick and select a game using the board buttons. Each game uses the shared LCD screen, joystick/button input, and project drivers.

---

## Project Overview

The final project includes three games:

1. **Game 1: Penalty Shootout**
2. **Game 2: Rhythm Game**
3. **Game 3: Mini Racer**

All games are integrated into one menu-based system. The shared project structure allows the player to move between games without needing to reset the board.

---

## Game 1: Penalty Shootout

Game 1 is a football penalty shootout game. The player uses the joystick to aim at the goal and must press the button at the correct time using a timing bar mechanic.

Main features:

- Penalty Shootout tournament mode
- Striker Streak mode
- Keeper Streak mode
- Instructions screen
- Trophy Cabinet
- Joystick aiming and menu navigation
- Button input for shooting, selecting, and returning
- LCD visual feedback for goals, saves, misses, and results

The game was developed as a complete mini-game with replay value, multiple modes, and clear on-screen feedback.

---

## Game 2: Rhythm Game

Game 2 is a rhythm-based game where the player reacts to moving notes in time with the gameplay. The aim is to press the correct input at the right moment as notes move across the screen.

Main features:

- Moving note system
- Timing-based player input
- Score tracking
- Music/audio support
- Visual feedback on the LCD
- Separate music and note movement modules

The game focuses on timing, reaction speed, and coordination between the player input, screen display, and audio feedback.

---

## Game 3: Mini Racer

Game 3 is a racing-style game where the player controls a vehicle and avoids obstacles while progressing through the game.

Main features:

- Player movement using joystick/button input
- Obstacle or track-based gameplay
- Game state management
- LCD rendering for the game scene
- Separate gameplay, state, and render files
- Clear start, play, and result flow

The game adds variety to the overall project by giving the player a different style of challenge compared with the penalty and rhythm games.

---

## Hardware Used

- STM32L476 Nucleo board
- LCD screen
- Joystick
- Push buttons
- Buzzer/audio output

---

## Controls

General controls:

- **Joystick up/down**: Navigate menus
- **Joystick left/right/up/down**: Control gameplay depending on the selected game
- **BTN3**: Select, confirm, shoot, or interact
- **BTN2**: Return or go back where supported

Each game may use the controls slightly differently depending on its gameplay design.

---

## Project Structure

The main game code is organised into separate folders:

```text
game_1/
    Game_1.c
    Game_1.h
    Game_1_Gameplay.c
    Game_1_Local.h
    Game_1_Render.c
    Game_1_State.c

game_2/
    Game_2.c
    Game_2.h
    Music.c
    Music.h
    NotesMovement.c
    NotesMovement.h

game_3/
    Game_3.c
    Game_3.h
    Game_3_Gameplay.c
    Game_3_Local.h
    Game_3_Render.c
    Game_3_State.c

shared/
    InputHandler.c
    InputHandler.h
    Menu.c
    Menu.h
