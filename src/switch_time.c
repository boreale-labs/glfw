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

#if defined(GLFW_BUILD_SWITCH_TIMER)

//////////////////////////////////////////////////////////////////////////
//////                       GLFW platform API                      //////
//////////////////////////////////////////////////////////////////////////

void _glfwPlatformInitTimer(void)
{
}

// The system tick is the console's own 19.2 MHz counter, which keeps running
// while the application is suspended and costs no system call
//
uint64_t _glfwPlatformGetTimerValue(void)
{
    return armGetSystemTick();
}

uint64_t _glfwPlatformGetTimerFrequency(void)
{
    return armGetSystemTickFreq();
}

#endif // GLFW_BUILD_SWITCH_TIMER
