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

// Reads the focus state from the applet and flags a change for the event pump
//
static void refreshFocusState(void)
{
    const GLFWbool focused =
        appletGetFocusState() == AppletFocusState_InFocus ? GLFW_TRUE : GLFW_FALSE;

    if (focused != _glfw.nx.focused)
    {
        _glfw.nx.eventMask |= _GLFW_SWITCH_EVENT_FOCUS_CHANGED;
        _glfw.nx.focused = focused;
    }
}

// Reads the screen size from the operation mode (handheld or docked)
//
static void refreshScreenSize(void)
{
    _glfw.nx.eventMask |= _GLFW_SWITCH_EVENT_SCREEN_SIZE_CHANGED;

    switch (appletGetOperationMode())
    {
        default:
        case AppletOperationMode_Handheld:
            _glfw.nx.screenWidth = 1280;
            _glfw.nx.screenHeight = 720;
            break;
        case AppletOperationMode_Console:
            _glfw.nx.screenWidth = 1920;
            _glfw.nx.screenHeight = 1080;
            break;
    }
}

static void appletHookCallback(AppletHookType hook, void* param)
{
    (void) param;

    switch (hook)
    {
        case AppletHookType_OnFocusState:
            refreshFocusState();
            break;
        case AppletHookType_OnOperationMode:
            refreshScreenSize();
            break;
        default:
            break;
    }
}


//////////////////////////////////////////////////////////////////////////
//////                       GLFW platform API                      //////
//////////////////////////////////////////////////////////////////////////

GLFWbool _glfwConnectSwitch(int platformID, _GLFWplatform* platform)
{
    const _GLFWplatform nx =
    {
        .platformID = GLFW_PLATFORM_SWITCH,
        .init = _glfwInitSwitch,
        .terminate = _glfwTerminateSwitch,
        .getCursorPos = _glfwGetCursorPosSwitch,
        .setCursorPos = _glfwSetCursorPosSwitch,
        .setCursorMode = _glfwSetCursorModeSwitch,
        .setRawMouseMotion = _glfwSetRawMouseMotionSwitch,
        .rawMouseMotionSupported = _glfwRawMouseMotionSupportedSwitch,
        .createCursor = _glfwCreateCursorSwitch,
        .createStandardCursor = _glfwCreateStandardCursorSwitch,
        .destroyCursor = _glfwDestroyCursorSwitch,
        .setCursor = _glfwSetCursorSwitch,
        .getScancodeName = _glfwGetScancodeNameSwitch,
        .getKeyScancode = _glfwGetKeyScancodeSwitch,
        .setClipboardString = _glfwSetClipboardStringSwitch,
        .getClipboardString = _glfwGetClipboardStringSwitch,
        .updatePreeditCursorRectangle = _glfwUpdatePreeditCursorRectangleSwitch,
        .resetPreeditText = _glfwResetPreeditTextSwitch,
        .setTextInputFocus = _glfwSetTextInputFocusSwitch,
        .setIMEStatus = _glfwSetIMEStatusSwitch,
        .getIMEStatus = _glfwGetIMEStatusSwitch,
        .setTouchInput = _glfwSetTouchInputSwitch,
        .touchInputSupported = _glfwTouchInputSupportedSwitch,
        .initJoysticks = _glfwInitJoysticksSwitch,
        .terminateJoysticks = _glfwTerminateJoysticksSwitch,
        .pollJoystick = _glfwPollJoystickSwitch,
        .getMappingName = _glfwGetMappingNameSwitch,
        .updateGamepadGUID = _glfwUpdateGamepadGUIDSwitch,
        .freeMonitor = _glfwFreeMonitorSwitch,
        .getMonitorPos = _glfwGetMonitorPosSwitch,
        .getMonitorContentScale = _glfwGetMonitorContentScaleSwitch,
        .getMonitorWorkarea = _glfwGetMonitorWorkareaSwitch,
        .getVideoModes = _glfwGetVideoModesSwitch,
        .getVideoMode = _glfwGetVideoModeSwitch,
        .getGammaRamp = _glfwGetGammaRampSwitch,
        .setGammaRamp = _glfwSetGammaRampSwitch,
        .createWindow = _glfwCreateWindowSwitch,
        .destroyWindow = _glfwDestroyWindowSwitch,
        .setWindowTitle = _glfwSetWindowTitleSwitch,
        .setWindowIcon = _glfwSetWindowIconSwitch,
        .getWindowPos = _glfwGetWindowPosSwitch,
        .setWindowPos = _glfwSetWindowPosSwitch,
        .getWindowSize = _glfwGetWindowSizeSwitch,
        .setWindowSize = _glfwSetWindowSizeSwitch,
        .setWindowSizeLimits = _glfwSetWindowSizeLimitsSwitch,
        .setWindowAspectRatio = _glfwSetWindowAspectRatioSwitch,
        .getFramebufferSize = _glfwGetFramebufferSizeSwitch,
        .getWindowFrameSize = _glfwGetWindowFrameSizeSwitch,
        .getWindowContentScale = _glfwGetWindowContentScaleSwitch,
        .iconifyWindow = _glfwIconifyWindowSwitch,
        .restoreWindow = _glfwRestoreWindowSwitch,
        .maximizeWindow = _glfwMaximizeWindowSwitch,
        .showWindow = _glfwShowWindowSwitch,
        .hideWindow = _glfwHideWindowSwitch,
        .requestWindowAttention = _glfwRequestWindowAttentionSwitch,
        .focusWindow = _glfwFocusWindowSwitch,
        .setWindowMonitor = _glfwSetWindowMonitorSwitch,
        .windowFocused = _glfwWindowFocusedSwitch,
        .windowIconified = _glfwWindowIconifiedSwitch,
        .windowVisible = _glfwWindowVisibleSwitch,
        .windowMaximized = _glfwWindowMaximizedSwitch,
        .windowHovered = _glfwWindowHoveredSwitch,
        .framebufferTransparent = _glfwFramebufferTransparentSwitch,
        .getWindowOpacity = _glfwGetWindowOpacitySwitch,
        .setWindowResizable = _glfwSetWindowResizableSwitch,
        .setWindowDecorated = _glfwSetWindowDecoratedSwitch,
        .setWindowFloating = _glfwSetWindowFloatingSwitch,
        .setWindowOpacity = _glfwSetWindowOpacitySwitch,
        .setWindowMousePassthrough = _glfwSetWindowMousePassthroughSwitch,
        .pollEvents = _glfwPollEventsSwitch,
        .waitEvents = _glfwWaitEventsSwitch,
        .waitEventsTimeout = _glfwWaitEventsTimeoutSwitch,
        .postEmptyEvent = _glfwPostEmptyEventSwitch,
        .getEGLPlatform = _glfwGetEGLPlatformSwitch,
        .getEGLNativeDisplay = _glfwGetEGLNativeDisplaySwitch,
        .getEGLNativeWindow = _glfwGetEGLNativeWindowSwitch,
        .getRequiredInstanceExtensions = _glfwGetRequiredInstanceExtensionsSwitch,
        .getPhysicalDevicePresentationSupport = _glfwGetPhysicalDevicePresentationSupportSwitch,
        .createWindowSurface = _glfwCreateWindowSurfaceSwitch
    };

    // The Switch is the only platform of a libnx build, so there is nothing
    // to detect: the connection cannot fail
    (void) platformID;
    *platform = nx;
    return GLFW_TRUE;
}

GLFWbool _glfwInitSwitch(void)
{
    memset(&_glfw.nx, 0, sizeof(_glfw.nx));

    appletLockExit();
    appletSetFocusHandlingMode(AppletFocusHandlingMode_NoSuspend);
    appletHook(&_glfw.nx.hookCookie, appletHookCallback, NULL);
    _glfw.nx.hooked = GLFW_TRUE;

    // The flags are left set: the first poll applies the real screen size
    // to the window and reports the focus
    refreshFocusState();
    refreshScreenSize();

    // The first player's pad (any handheld or detached controller) and the
    // touch screen are polled by the event pump even if the application
    // never asks for a joystick
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&_glfw.nx.pad);
    hidInitializeTouchScreen();
    padUpdate(&_glfw.nx.pad);

    _glfwPollMonitorsSwitch();
    return GLFW_TRUE;
}

void _glfwTerminateSwitch(void)
{
    if (_glfw.nx.hooked)
    {
        appletUnhook(&_glfw.nx.hookCookie);
        appletUnlockExit();
    }

    memset(&_glfw.nx, 0, sizeof(_glfw.nx));
}
