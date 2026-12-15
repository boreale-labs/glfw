//========================================================================
// GLFW 3.6 - www.glfw.org
//------------------------------------------------------------------------
// Copyright (c) 2019-2021 fincs (Switch backend, devkitPro port)
// Copyright (c) 2016-2019 Camilla Löwy <elmindreda@glfw.org>
//
// This software is provided 'as-is', without any express or implied
// warranty. In no event will the authors be held liable for any damages
// arising from the use of this software.
//
// Permission is granted to anyone to use this software for any purpose,
// including commercial applications, and to alter it and redistribute it
// freely, subject to the following restrictions:
//
// 1. The origin of this software must not be misrepresented; you must not
//    claim that you wrote the original software. If you use this software
//    in a product, an acknowledgment in the product documentation would
//    be appreciated but is not required.
//
// 2. Altered source versions must be plainly marked as such, and must not
//    be misrepresented as being the original software.
//
// 3. This notice may not be removed or altered from any source
//    distribution.
//

#include "internal.h"

#include <string.h>

// Gamepad mapping source types, as in input.c
#define _GLFW_JOYSTICK_AXIS     1
#define _GLFW_JOYSTICK_BUTTON   2
#define _GLFW_JOYSTICK_HATBIT   3

// Plus, Minus, L and R held together close the application
#define SOFT_RESET_COMBO \
    (HidNpadButton_Plus | HidNpadButton_Minus | HidNpadButton_L | HidNpadButton_R)

enum
{
    SWITCH_AXIS_LEFT_X,
    SWITCH_AXIS_LEFT_Y,
    SWITCH_AXIS_RIGHT_X,
    SWITCH_AXIS_RIGHT_Y,

    SWITCH_AXIS_COUNT
};

// The first twelve buttons are the lowest bits of HidNpadButton, in order
enum
{
    SWITCH_BUTTON_A,
    SWITCH_BUTTON_B,
    SWITCH_BUTTON_X,
    SWITCH_BUTTON_Y,
    SWITCH_BUTTON_LSTICK,
    SWITCH_BUTTON_RSTICK,
    SWITCH_BUTTON_L,
    SWITCH_BUTTON_R,
    SWITCH_BUTTON_ZL,
    SWITCH_BUTTON_ZR,
    SWITCH_BUTTON_PLUS,
    SWITCH_BUTTON_MINUS,

    SWITCH_BUTTON_COUNT
};

enum
{
    SWITCH_HAT_DPAD,
    SWITCH_HAT_LEFT_STICK,
    SWITCH_HAT_RIGHT_STICK,

    SWITCH_HAT_COUNT
};

// The pad is always a gamepad, so it carries its mapping instead of looking
// one up by GUID in the SDL database
static _GLFWmapping switchMapping =
{
    .name = "Nintendo Switch Controller",
    .guid = "",
    .buttons =
    {
        [GLFW_GAMEPAD_BUTTON_A]            = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_A },
        [GLFW_GAMEPAD_BUTTON_B]            = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_B },
        [GLFW_GAMEPAD_BUTTON_X]            = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_X },
        [GLFW_GAMEPAD_BUTTON_Y]            = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_Y },
        [GLFW_GAMEPAD_BUTTON_BACK]         = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_MINUS },
        [GLFW_GAMEPAD_BUTTON_START]        = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_PLUS },
        [GLFW_GAMEPAD_BUTTON_LEFT_BUMPER]  = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_L },
        [GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER] = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_R },
        [GLFW_GAMEPAD_BUTTON_LEFT_THUMB]   = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_LSTICK },
        [GLFW_GAMEPAD_BUTTON_RIGHT_THUMB]  = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_RSTICK },
        [GLFW_GAMEPAD_BUTTON_DPAD_UP]      = { .type = _GLFW_JOYSTICK_HATBIT, .index = (SWITCH_HAT_DPAD << 4) | 0x1 },
        [GLFW_GAMEPAD_BUTTON_DPAD_RIGHT]   = { .type = _GLFW_JOYSTICK_HATBIT, .index = (SWITCH_HAT_DPAD << 4) | 0x2 },
        [GLFW_GAMEPAD_BUTTON_DPAD_DOWN]    = { .type = _GLFW_JOYSTICK_HATBIT, .index = (SWITCH_HAT_DPAD << 4) | 0x4 },
        [GLFW_GAMEPAD_BUTTON_DPAD_LEFT]    = { .type = _GLFW_JOYSTICK_HATBIT, .index = (SWITCH_HAT_DPAD << 4) | 0x8 },
    },
    .axes =
    {
        [GLFW_GAMEPAD_AXIS_LEFT_TRIGGER]   = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_ZL },
        [GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER]  = { .type = _GLFW_JOYSTICK_BUTTON, .index = SWITCH_BUTTON_ZR },
        [GLFW_GAMEPAD_AXIS_LEFT_X]         = { .type = _GLFW_JOYSTICK_AXIS, .index = SWITCH_AXIS_LEFT_X,  .axisScale = 1, .axisOffset = 0 },
        [GLFW_GAMEPAD_AXIS_LEFT_Y]         = { .type = _GLFW_JOYSTICK_AXIS, .index = SWITCH_AXIS_LEFT_Y,  .axisScale = 1, .axisOffset = 0 },
        [GLFW_GAMEPAD_AXIS_RIGHT_X]        = { .type = _GLFW_JOYSTICK_AXIS, .index = SWITCH_AXIS_RIGHT_X, .axisScale = 1, .axisOffset = 0 },
        [GLFW_GAMEPAD_AXIS_RIGHT_Y]        = { .type = _GLFW_JOYSTICK_AXIS, .index = SWITCH_AXIS_RIGHT_Y, .axisScale = 1, .axisOffset = 0 },
    },
};

// Sends a key event for one pad button, if it changed since the last update
//
static void mapKey(_GLFWwindow* window, u64 down, u64 up,
                   u64 button, int key, int scancode)
{
    if (down & button)
        _glfwInputKey(window, key, scancode, GLFW_PRESS, 0);
    else if (up & button)
        _glfwInputKey(window, key, scancode, GLFW_RELEASE, 0);
}


//////////////////////////////////////////////////////////////////////////
//////                       GLFW internal API                      //////
//////////////////////////////////////////////////////////////////////////

// Reads the pad and the touch screen; called once per event poll.  The
// buttons are also reported as keyboard keys, so that applications without
// gamepad support can be driven with the console's controls.
//
void _glfwUpdateJoysticksSwitch(void)
{
    u64 down, held, up;
    _GLFWwindow* window = _glfw.nx.window;

    padUpdate(&_glfw.nx.pad);

    down = padGetButtonsDown(&_glfw.nx.pad);
    held = padGetButtons(&_glfw.nx.pad);
    up   = padGetButtonsUp(&_glfw.nx.pad);

    if (!window)
        return;

    if ((held & SOFT_RESET_COMBO) == SOFT_RESET_COMBO)
    {
        _glfwInputWindowCloseRequest(window);
        return;
    }

    // TODO: Only do this mapping if a keyboard is not connected
    mapKey(window, down, up, HidNpadButton_Up,    GLFW_KEY_UP,     HidKeyboardKey_UpArrow);
    mapKey(window, down, up, HidNpadButton_Down,  GLFW_KEY_DOWN,   HidKeyboardKey_DownArrow);
    mapKey(window, down, up, HidNpadButton_Left,  GLFW_KEY_LEFT,   HidKeyboardKey_LeftArrow);
    mapKey(window, down, up, HidNpadButton_Right, GLFW_KEY_RIGHT,  HidKeyboardKey_RightArrow);
    mapKey(window, down, up, HidNpadButton_A,     GLFW_KEY_X,      HidKeyboardKey_X);
    mapKey(window, down, up, HidNpadButton_B,     GLFW_KEY_Z,      HidKeyboardKey_Z);
    mapKey(window, down, up, HidNpadButton_X,     GLFW_KEY_S,      HidKeyboardKey_S);
    mapKey(window, down, up, HidNpadButton_Y,     GLFW_KEY_A,      HidKeyboardKey_A);
    mapKey(window, down, up, HidNpadButton_Plus,  GLFW_KEY_ENTER,  HidKeyboardKey_Return);
    mapKey(window, down, up, HidNpadButton_Minus, GLFW_KEY_ESCAPE, HidKeyboardKey_Escape);
}


//////////////////////////////////////////////////////////////////////////
//////                       GLFW platform API                      //////
//////////////////////////////////////////////////////////////////////////

GLFWbool _glfwInitJoysticksSwitch(void)
{
    _GLFWjoystick* js = _glfwAllocJoystick(switchMapping.name,
                                           switchMapping.guid,
                                           SWITCH_AXIS_COUNT,
                                           SWITCH_BUTTON_COUNT,
                                           SWITCH_HAT_COUNT);
    if (!js)
        return GLFW_TRUE;

    js->mapping = &switchMapping;
    _glfw.nx.joystick = js;

    _glfwInputJoystick(js, GLFW_CONNECTED);
    return GLFW_TRUE;
}

void _glfwTerminateJoysticksSwitch(void)
{
    // The joystick object itself is freed by the shared code
    _glfw.nx.joystick = NULL;
}

GLFWbool _glfwPollJoystickSwitch(_GLFWjoystick* js, int mode)
{
    if (!padIsConnected(&_glfw.nx.pad))
        return GLFW_FALSE;

    if (mode & _GLFW_POLL_AXES)
    {
        const HidAnalogStickState left  = padGetStickPos(&_glfw.nx.pad, 0);
        const HidAnalogStickState right = padGetStickPos(&_glfw.nx.pad, 1);

        _glfwInputJoystickAxis(js, SWITCH_AXIS_LEFT_X,   left.x  / 32768.0f);
        _glfwInputJoystickAxis(js, SWITCH_AXIS_LEFT_Y,  -left.y  / 32768.0f);
        _glfwInputJoystickAxis(js, SWITCH_AXIS_RIGHT_X,  right.x / 32768.0f);
        _glfwInputJoystickAxis(js, SWITCH_AXIS_RIGHT_Y, -right.y / 32768.0f);
    }

    if (mode & _GLFW_POLL_BUTTONS)
    {
        int i;
        u64 keys = padGetButtons(&_glfw.nx.pad);

        // A lone Joy-Con held sideways has no L and R, only SL and SR:
        // fold them into L and R
        keys |= ((keys >> 24) & 0x3) << SWITCH_BUTTON_L; // left Joy-Con SL/SR
        keys |= ((keys >> 26) & 0x3) << SWITCH_BUTTON_L; // right Joy-Con SL/SR

        for (i = 0;  i < SWITCH_BUTTON_COUNT;  i++)
        {
            _glfwInputJoystickButton(js, i,
                                     (keys & ((u64) 1 << i)) ? GLFW_PRESS : GLFW_RELEASE);
        }

        for (i = 0;  i < SWITCH_HAT_COUNT;  i++)
        {
            // The pad lists each direction pad as Left, Up, Right, Down from
            // bit 12; GLFW wants Up, Right, Down, Left, so rotate by one
            char hatbits = (keys >> (12 + 4 * i)) & 0xF;
            hatbits = (hatbits >> 1) | ((hatbits & 1) << 3);
            _glfwInputJoystickHat(js, i, hatbits);
        }
    }

    return GLFW_TRUE;
}

const char* _glfwGetMappingNameSwitch(void)
{
    return "Switch";
}

void _glfwUpdateGamepadGUIDSwitch(char* guid)
{
    (void) guid;
}
