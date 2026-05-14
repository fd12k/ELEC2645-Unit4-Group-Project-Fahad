#include "Game_3_Local.h"

MenuState Game3_Run(void) {
    Game3Context ctx = {0};

    Game3_SetGameLeds(GPIO_PIN_RESET, GPIO_PIN_RESET);
    Game3_InitContext(&ctx);

    while (1) {
        uint32_t frame_start = HAL_GetTick();

        Input_Read();
        Joystick_Read(&joystick_cfg, &joystick_data);

        if (Game3_ShouldExitToMenu(&ctx)) {
            Game3_SetGameLeds(GPIO_PIN_RESET, GPIO_PIN_RESET);
            return MENU_STATE_HOME;
        }

        if (Game3_RunState(&ctx, frame_start)) {
            continue;
        }

        ctx.last_direction = joystick_data.direction;
        Game3_DelayRemainingFrame(frame_start);
    }
}
