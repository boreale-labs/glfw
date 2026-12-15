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

#include <switch.h>

#define GLFW_SWITCH_WINDOW_STATE            _GLFWwindowSwitch nx;
#define GLFW_SWITCH_LIBRARY_WINDOW_STATE    _GLFWlibrarySwitch nx;
#define GLFW_SWITCH_MONITOR_STATE
#define GLFW_SWITCH_CURSOR_STATE
#define GLFW_SWITCH_JOYSTICK_STATE
#define GLFW_SWITCH_LIBRARY_JOYSTICK_STATE

#define _GLFW_SWITCH_EVENT_FOCUS_CHANGED        0x01
#define _GLFW_SWITCH_EVENT_SCREEN_SIZE_CHANGED  0x02

// The largest framebuffer the console can scan out (docked mode)
#define _GLFW_SWITCH_FB_WIDTH   1920
#define _GLFW_SWITCH_FB_HEIGHT  1080

// Touch screen size in touch coordinates (always the handheld panel)
#define _GLFW_SWITCH_TOUCH_WIDTH    1280
#define _GLFW_SWITCH_TOUCH_HEIGHT   720

// The touch screen reports at most 16 simultaneous fingers
#define _GLFW_SWITCH_MAX_TOUCHES    16

// One finger on the touch screen, in window coordinates
//
typedef struct _GLFWtouchSwitch
{
    u32     id;
    double  x, y;
} _GLFWtouchSwitch;

// Switch-specific per-window data
//
typedef struct _GLFWwindowSwitch
{
    NWindow*    nwin;
    int         width, height;
    double      cursorX, cursorY;
} _GLFWwindowSwitch;

// Switch-specific global data
//
typedef struct _GLFWlibrarySwitch
{
    _GLFWwindow*    window;
    _GLFWjoystick*  joystick;
    PadState        pad;
    AppletHookCookie hookCookie;
    GLFWbool        hooked;
    // Written by the applet hook, read and cleared by the event pump
    int             eventMask;
    GLFWbool        focused;
    int             screenWidth, screenHeight;
    // Touches seen at the last update, to report presses and releases
    _GLFWtouchSwitch touches[_GLFW_SWITCH_MAX_TOUCHES];
    int             touchCount;
} _GLFWlibrarySwitch;

GLFWbool _glfwConnectSwitch(int platformID, _GLFWplatform* platform);
GLFWbool _glfwInitSwitch(void);
void _glfwTerminateSwitch(void);

void _glfwPollMonitorsSwitch(void);
void _glfwUpdateJoysticksSwitch(void);
void _glfwUpdateTouchSwitch(void);

void _glfwFreeMonitorSwitch(_GLFWmonitor* monitor);
void _glfwGetMonitorPosSwitch(_GLFWmonitor* monitor, int* xpos, int* ypos);
void _glfwGetMonitorContentScaleSwitch(_GLFWmonitor* monitor, float* xscale, float* yscale);
void _glfwGetMonitorWorkareaSwitch(_GLFWmonitor* monitor, int* xpos, int* ypos, int* width, int* height);
GLFWvidmode* _glfwGetVideoModesSwitch(_GLFWmonitor* monitor, int* found);
GLFWbool _glfwGetVideoModeSwitch(_GLFWmonitor* monitor, GLFWvidmode* mode);
GLFWbool _glfwGetGammaRampSwitch(_GLFWmonitor* monitor, GLFWgammaramp* ramp);
void _glfwSetGammaRampSwitch(_GLFWmonitor* monitor, const GLFWgammaramp* ramp);

GLFWbool _glfwCreateWindowSwitch(_GLFWwindow* window, const _GLFWwndconfig* wndconfig, const _GLFWctxconfig* ctxconfig, const _GLFWfbconfig* fbconfig);
void _glfwDestroyWindowSwitch(_GLFWwindow* window);
void _glfwSetWindowTitleSwitch(_GLFWwindow* window, const char* title);
void _glfwSetWindowIconSwitch(_GLFWwindow* window, int count, const GLFWimage* images);
void _glfwSetWindowMonitorSwitch(_GLFWwindow* window, _GLFWmonitor* monitor, int xpos, int ypos, int width, int height, int refreshRate);
void _glfwGetWindowPosSwitch(_GLFWwindow* window, int* xpos, int* ypos);
void _glfwSetWindowPosSwitch(_GLFWwindow* window, int xpos, int ypos);
void _glfwGetWindowSizeSwitch(_GLFWwindow* window, int* width, int* height);
void _glfwSetWindowSizeSwitch(_GLFWwindow* window, int width, int height);
void _glfwSetWindowSizeLimitsSwitch(_GLFWwindow* window, int minwidth, int minheight, int maxwidth, int maxheight);
void _glfwSetWindowAspectRatioSwitch(_GLFWwindow* window, int n, int d);
void _glfwGetFramebufferSizeSwitch(_GLFWwindow* window, int* width, int* height);
void _glfwGetWindowFrameSizeSwitch(_GLFWwindow* window, int* left, int* top, int* right, int* bottom);
void _glfwGetWindowContentScaleSwitch(_GLFWwindow* window, float* xscale, float* yscale);
void _glfwIconifyWindowSwitch(_GLFWwindow* window);
void _glfwRestoreWindowSwitch(_GLFWwindow* window);
void _glfwMaximizeWindowSwitch(_GLFWwindow* window);
GLFWbool _glfwWindowMaximizedSwitch(_GLFWwindow* window);
GLFWbool _glfwWindowHoveredSwitch(_GLFWwindow* window);
GLFWbool _glfwFramebufferTransparentSwitch(_GLFWwindow* window);
void _glfwSetWindowResizableSwitch(_GLFWwindow* window, GLFWbool enabled);
void _glfwSetWindowDecoratedSwitch(_GLFWwindow* window, GLFWbool enabled);
void _glfwSetWindowFloatingSwitch(_GLFWwindow* window, GLFWbool enabled);
void _glfwSetWindowMousePassthroughSwitch(_GLFWwindow* window, GLFWbool enabled);
float _glfwGetWindowOpacitySwitch(_GLFWwindow* window);
void _glfwSetWindowOpacitySwitch(_GLFWwindow* window, float opacity);
void _glfwSetRawMouseMotionSwitch(_GLFWwindow* window, GLFWbool enabled);
GLFWbool _glfwRawMouseMotionSupportedSwitch(void);
void _glfwShowWindowSwitch(_GLFWwindow* window);
void _glfwSetTouchInputSwitch(_GLFWwindow* window, GLFWbool enabled);
GLFWbool _glfwTouchInputSupportedSwitch(void);
void _glfwRequestWindowAttentionSwitch(_GLFWwindow* window);
void _glfwHideWindowSwitch(_GLFWwindow* window);
void _glfwFocusWindowSwitch(_GLFWwindow* window);
GLFWbool _glfwWindowFocusedSwitch(_GLFWwindow* window);
GLFWbool _glfwWindowIconifiedSwitch(_GLFWwindow* window);
GLFWbool _glfwWindowVisibleSwitch(_GLFWwindow* window);
void _glfwPollEventsSwitch(void);
void _glfwWaitEventsSwitch(void);
void _glfwWaitEventsTimeoutSwitch(double timeout);
void _glfwPostEmptyEventSwitch(void);
void _glfwGetCursorPosSwitch(_GLFWwindow* window, double* xpos, double* ypos);
void _glfwSetCursorPosSwitch(_GLFWwindow* window, double x, double y);
void _glfwSetCursorModeSwitch(_GLFWwindow* window, int mode);
GLFWbool _glfwCreateCursorSwitch(_GLFWcursor* cursor, const GLFWimage* image, int xhot, int yhot);
GLFWbool _glfwCreateStandardCursorSwitch(_GLFWcursor* cursor, int shape);
void _glfwDestroyCursorSwitch(_GLFWcursor* cursor);
void _glfwSetCursorSwitch(_GLFWwindow* window, _GLFWcursor* cursor);
void _glfwSetClipboardStringSwitch(const char* string);
const char* _glfwGetClipboardStringSwitch(void);
void _glfwUpdatePreeditCursorRectangleSwitch(_GLFWwindow* window);
void _glfwResetPreeditTextSwitch(_GLFWwindow* window);
void _glfwSetTextInputFocusSwitch(_GLFWwindow* window, GLFWbool focused);
void _glfwSetIMEStatusSwitch(_GLFWwindow* window, int active);
int _glfwGetIMEStatusSwitch(_GLFWwindow* window);
EGLenum _glfwGetEGLPlatformSwitch(EGLint** attribs);
EGLNativeDisplayType _glfwGetEGLNativeDisplaySwitch(void);
EGLNativeWindowType _glfwGetEGLNativeWindowSwitch(_GLFWwindow* window);
const char* _glfwGetScancodeNameSwitch(int scancode);
int _glfwGetKeyScancodeSwitch(int key);
void _glfwGetRequiredInstanceExtensionsSwitch(char** extensions);
GLFWbool _glfwGetPhysicalDevicePresentationSupportSwitch(VkInstance instance, VkPhysicalDevice device, uint32_t queuefamily);
VkResult _glfwCreateWindowSurfaceSwitch(VkInstance instance, _GLFWwindow* window, const VkAllocationCallbacks* allocator, VkSurfaceKHR* surface);

GLFWbool _glfwInitJoysticksSwitch(void);
void _glfwTerminateJoysticksSwitch(void);
GLFWbool _glfwPollJoystickSwitch(_GLFWjoystick* js, int mode);
const char* _glfwGetMappingNameSwitch(void);
void _glfwUpdateGamepadGUIDSwitch(char* guid);
