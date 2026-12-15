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

#include <stdlib.h>
#include <string.h>

// The mode the console is currently scanning out: 1280x720 in handheld mode,
// 1920x1080 docked
//
static GLFWvidmode currentVideoMode(void)
{
    GLFWvidmode mode;
    mode.width = _glfw.nx.screenWidth;
    mode.height = _glfw.nx.screenHeight;
    mode.redBits = 8;
    mode.greenBits = 8;
    mode.blueBits = 8;
    mode.refreshRate = 60;
    return mode;
}

void _glfwPollMonitorsSwitch(void)
{
    // The built-in 6.2 inch panel; the size is only a hint and does not
    // change when docked
    _GLFWmonitor* monitor = _glfwAllocMonitor("Nintendo Switch", 137, 77);
    _glfwInputMonitor(monitor, GLFW_CONNECTED, _GLFW_INSERT_FIRST);
}


//////////////////////////////////////////////////////////////////////////
//////                       GLFW platform API                      //////
//////////////////////////////////////////////////////////////////////////

void _glfwFreeMonitorSwitch(_GLFWmonitor* monitor)
{
    (void) monitor;
}

void _glfwGetMonitorPosSwitch(_GLFWmonitor* monitor, int* xpos, int* ypos)
{
    (void) monitor;

    if (xpos)
        *xpos = 0;
    if (ypos)
        *ypos = 0;
}

void _glfwGetMonitorContentScaleSwitch(_GLFWmonitor* monitor,
                                       float* xscale, float* yscale)
{
    (void) monitor;

    if (xscale)
        *xscale = 1.f;
    if (yscale)
        *yscale = 1.f;
}

void _glfwGetMonitorWorkareaSwitch(_GLFWmonitor* monitor,
                                   int* xpos, int* ypos,
                                   int* width, int* height)
{
    const GLFWvidmode mode = currentVideoMode();
    (void) monitor;

    if (xpos)
        *xpos = 0;
    if (ypos)
        *ypos = 0;
    if (width)
        *width = mode.width;
    if (height)
        *height = mode.height;
}

GLFWvidmode* _glfwGetVideoModesSwitch(_GLFWmonitor* monitor, int* found)
{
    GLFWvidmode* modes = _glfw_calloc(1, sizeof(GLFWvidmode));
    (void) monitor;

    modes[0] = currentVideoMode();
    *found = 1;
    return modes;
}

GLFWbool _glfwGetVideoModeSwitch(_GLFWmonitor* monitor, GLFWvidmode* mode)
{
    (void) monitor;

    *mode = currentVideoMode();
    return GLFW_TRUE;
}

GLFWbool _glfwGetGammaRampSwitch(_GLFWmonitor* monitor, GLFWgammaramp* ramp)
{
    (void) monitor;
    (void) ramp;

    _glfwInputError(GLFW_FEATURE_UNAVAILABLE,
                    "Switch: Gamma ramp access is not supported");
    return GLFW_FALSE;
}

void _glfwSetGammaRampSwitch(_GLFWmonitor* monitor, const GLFWgammaramp* ramp)
{
    (void) monitor;
    (void) ramp;

    _glfwInputError(GLFW_FEATURE_UNAVAILABLE,
                    "Switch: Gamma ramp access is not supported");
}
