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

// The part of the Vulkan VK_NN_vi_surface extension that is used here; the
// internal Vulkan declarations do not carry it
#define SWITCH_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN 1000062000

typedef struct SwitchViSurfaceCreateInfo
{
    int         sType;
    const void* pNext;
    uint32_t    flags;
    void*       window;
} SwitchViSurfaceCreateInfo;

typedef VkResult (APIENTRY * PFN_vkCreateViSurfaceNN)(VkInstance,
                                                    const SwitchViSurfaceCreateInfo*,
                                                    const VkAllocationCallbacks*,
                                                    VkSurfaceKHR*);

// Crops the native window to the requested size and reports the new size.
// The compositor surface is always allocated at the largest size, and the
// visible part is the crop rectangle.
//
static GLFWbool resizeNativeWindow(_GLFWwindow* window, int width, int height)
{
    if (width > _GLFW_SWITCH_FB_WIDTH)
    {
        _glfwInputError(GLFW_INVALID_VALUE,
                        "Switch: Invalid width (%d > %d)",
                        width, _GLFW_SWITCH_FB_WIDTH);
        return GLFW_FALSE;
    }

    if (height > _GLFW_SWITCH_FB_HEIGHT)
    {
        _glfwInputError(GLFW_INVALID_VALUE,
                        "Switch: Invalid height (%d > %d)",
                        height, _GLFW_SWITCH_FB_HEIGHT);
        return GLFW_FALSE;
    }

    nwindowSetCrop(window->nx.nwin,
                   0, _GLFW_SWITCH_FB_HEIGHT - height,
                   width, _GLFW_SWITCH_FB_HEIGHT);

    window->nx.width = width;
    window->nx.height = height;

    _glfwInputFramebufferSize(window, width, height);
    _glfwInputWindowSize(window, width, height);
    _glfwInputWindowDamage(window);

    return GLFW_TRUE;
}

static GLFWbool createNativeWindow(_GLFWwindow* window,
                                   const _GLFWwndconfig* wndconfig)
{
    window->nx.nwin = nwindowGetDefault();
    nwindowSetDimensions(window->nx.nwin,
                         _GLFW_SWITCH_FB_WIDTH, _GLFW_SWITCH_FB_HEIGHT);

    return resizeNativeWindow(window, wndconfig->width, wndconfig->height);
}

// Returns the index of a touch id in the list, or -1
//
static int findTouch(const _GLFWtouchSwitch* touches, int count, u32 id)
{
    int i;

    for (i = 0;  i < count;  i++)
    {
        if (touches[i].id == id)
            return i;
    }

    return -1;
}

// Reads the touch screen and reports it two ways: the first finger drives
// the cursor and the left mouse button (as the devkitPro port always did),
// and, if the application asked for touch input, every finger is reported
// as a touch event
//
void _glfwUpdateTouchSwitch(void)
{
    int i;
    HidTouchScreenState state;
    _GLFWtouchSwitch current[_GLFW_SWITCH_MAX_TOUCHES];
    int count = 0;
    _GLFWwindow* window = _glfw.nx.window;

    if (!window)
        return;

    memset(&state, 0, sizeof(state));
    if (!hidGetTouchScreenStates(&state, 1))
        return;

    for (i = 0;  i < state.count && count < _GLFW_SWITCH_MAX_TOUCHES;  i++)
    {
        current[count].id = state.touches[i].finger_id;
        current[count].x = (double) state.touches[i].x /
            _GLFW_SWITCH_TOUCH_WIDTH * _glfw.nx.screenWidth;
        current[count].y = (double) state.touches[i].y /
            _GLFW_SWITCH_TOUCH_HEIGHT * _glfw.nx.screenHeight;
        count++;
    }

    // Mouse emulation
    if (count > 0)
    {
        window->nx.cursorX = current[0].x;
        window->nx.cursorY = current[0].y;
        _glfwInputCursorPos(window, current[0].x, current[0].y);

        if (window->mouseButtons[GLFW_MOUSE_BUTTON_LEFT] == GLFW_RELEASE)
            _glfwInputMouseClick(window, GLFW_MOUSE_BUTTON_LEFT, GLFW_PRESS, 0);
    }
    else if (window->mouseButtons[GLFW_MOUSE_BUTTON_LEFT] == GLFW_PRESS)
        _glfwInputMouseClick(window, GLFW_MOUSE_BUTTON_LEFT, GLFW_RELEASE, 0);

    // Touch events
    if (window->touchInput)
    {
        for (i = 0;  i < _glfw.nx.touchCount;  i++)
        {
            const _GLFWtouchSwitch* old = _glfw.nx.touches + i;
            if (findTouch(current, count, old->id) < 0)
                _glfwInputTouch(window, (int) old->id, GLFW_RELEASE, old->x, old->y);
        }

        for (i = 0;  i < count;  i++)
        {
            const int j = findTouch(_glfw.nx.touches, _glfw.nx.touchCount,
                                    current[i].id);
            if (j < 0)
            {
                _glfwInputTouch(window, (int) current[i].id, GLFW_PRESS,
                                current[i].x, current[i].y);
            }
            else if (_glfw.nx.touches[j].x != current[i].x ||
                     _glfw.nx.touches[j].y != current[i].y)
            {
                _glfwInputTouch(window, (int) current[i].id, GLFW_MOVE,
                                current[i].x, current[i].y);
            }
        }
    }

    memcpy(_glfw.nx.touches, current, count * sizeof(current[0]));
    _glfw.nx.touchCount = count;
}


//////////////////////////////////////////////////////////////////////////
//////                       GLFW platform API                      //////
//////////////////////////////////////////////////////////////////////////

GLFWbool _glfwCreateWindowSwitch(_GLFWwindow* window,
                                 const _GLFWwndconfig* wndconfig,
                                 const _GLFWctxconfig* ctxconfig,
                                 const _GLFWfbconfig* fbconfig)
{
    (void) fbconfig;

    if (_glfw.nx.window)
    {
        _glfwInputError(GLFW_PLATFORM_ERROR,
                        "Switch: Cannot create more than one window");
        return GLFW_FALSE;
    }

    if (!createNativeWindow(window, wndconfig))
        return GLFW_FALSE;

    if (ctxconfig->client != GLFW_NO_API)
    {
        if (ctxconfig->source == GLFW_NATIVE_CONTEXT_API ||
            ctxconfig->source == GLFW_EGL_CONTEXT_API)
        {
            if (!_glfwInitEGL())
                return GLFW_FALSE;
            if (!_glfwCreateContextEGL(window, ctxconfig, fbconfig))
                return GLFW_FALSE;
        }
        else
        {
            _glfwInputError(GLFW_API_UNAVAILABLE,
                            "Switch: OSMesa is not available");
            return GLFW_FALSE;
        }

        if (!_glfwRefreshContextAttribs(window, ctxconfig))
            return GLFW_FALSE;
    }

    _glfw.nx.window = window;
    return GLFW_TRUE;
}

void _glfwDestroyWindowSwitch(_GLFWwindow* window)
{
    if (window->context.destroy)
        window->context.destroy(window);

    if (_glfw.nx.window == window)
        _glfw.nx.window = NULL;

    // The next window starts with no fingers down
    _glfw.nx.touchCount = 0;
}

void _glfwSetWindowTitleSwitch(_GLFWwindow* window, const char* title)
{
    (void) window;
    (void) title;
}

void _glfwSetWindowIconSwitch(_GLFWwindow* window, int count, const GLFWimage* images)
{
    (void) window;
    (void) count;
    (void) images;
}

void _glfwSetWindowMonitorSwitch(_GLFWwindow* window, _GLFWmonitor* monitor,
                                 int xpos, int ypos, int width, int height,
                                 int refreshRate)
{
    (void) window;
    (void) monitor;
    (void) xpos;
    (void) ypos;
    (void) width;
    (void) height;
    (void) refreshRate;
}

void _glfwGetWindowPosSwitch(_GLFWwindow* window, int* xpos, int* ypos)
{
    (void) window;

    if (xpos)
        *xpos = 0;
    if (ypos)
        *ypos = 0;
}

void _glfwSetWindowPosSwitch(_GLFWwindow* window, int xpos, int ypos)
{
    (void) window;
    (void) xpos;
    (void) ypos;
}

void _glfwGetWindowSizeSwitch(_GLFWwindow* window, int* width, int* height)
{
    if (width)
        *width = window->nx.width;
    if (height)
        *height = window->nx.height;
}

void _glfwSetWindowSizeSwitch(_GLFWwindow* window, int width, int height)
{
    if (window->resizable)
        resizeNativeWindow(window, width, height);
}

void _glfwSetWindowSizeLimitsSwitch(_GLFWwindow* window,
                                    int minwidth, int minheight,
                                    int maxwidth, int maxheight)
{
    (void) window;
    (void) minwidth;
    (void) minheight;
    (void) maxwidth;
    (void) maxheight;
}

void _glfwSetWindowAspectRatioSwitch(_GLFWwindow* window, int n, int d)
{
    (void) window;
    (void) n;
    (void) d;
}

void _glfwGetFramebufferSizeSwitch(_GLFWwindow* window, int* width, int* height)
{
    // Applications rely on the framebuffer size being the window size
    _glfwGetWindowSizeSwitch(window, width, height);
}

void _glfwGetWindowFrameSizeSwitch(_GLFWwindow* window,
                                   int* left, int* top, int* right, int* bottom)
{
    (void) window;

    if (left)
        *left = 0;
    if (top)
        *top = 0;
    if (right)
        *right = 0;
    if (bottom)
        *bottom = 0;
}

void _glfwGetWindowContentScaleSwitch(_GLFWwindow* window,
                                      float* xscale, float* yscale)
{
    (void) window;

    if (xscale)
        *xscale = 1.f;
    if (yscale)
        *yscale = 1.f;
}

void _glfwIconifyWindowSwitch(_GLFWwindow* window)
{
    (void) window;
}

void _glfwRestoreWindowSwitch(_GLFWwindow* window)
{
    (void) window;
}

void _glfwMaximizeWindowSwitch(_GLFWwindow* window)
{
    (void) window;
}

GLFWbool _glfwWindowMaximizedSwitch(_GLFWwindow* window)
{
    (void) window;
    return GLFW_FALSE;
}

GLFWbool _glfwWindowHoveredSwitch(_GLFWwindow* window)
{
    (void) window;
    return _glfw.nx.focused;
}

GLFWbool _glfwFramebufferTransparentSwitch(_GLFWwindow* window)
{
    (void) window;
    return GLFW_FALSE;
}

void _glfwSetWindowResizableSwitch(_GLFWwindow* window, GLFWbool enabled)
{
    (void) window;
    (void) enabled;
}

void _glfwSetWindowDecoratedSwitch(_GLFWwindow* window, GLFWbool enabled)
{
    (void) window;
    (void) enabled;
}

void _glfwSetWindowFloatingSwitch(_GLFWwindow* window, GLFWbool enabled)
{
    (void) window;
    (void) enabled;
}

void _glfwSetWindowMousePassthroughSwitch(_GLFWwindow* window, GLFWbool enabled)
{
    (void) window;
    (void) enabled;
}

float _glfwGetWindowOpacitySwitch(_GLFWwindow* window)
{
    (void) window;
    return 1.f;
}

void _glfwSetWindowOpacitySwitch(_GLFWwindow* window, float opacity)
{
    (void) window;
    (void) opacity;
}

void _glfwSetRawMouseMotionSwitch(_GLFWwindow* window, GLFWbool enabled)
{
    (void) window;
    (void) enabled;
}

GLFWbool _glfwRawMouseMotionSupportedSwitch(void)
{
    return GLFW_FALSE;
}

void _glfwShowWindowSwitch(_GLFWwindow* window)
{
    (void) window;
}

void _glfwSetTouchInputSwitch(_GLFWwindow* window, GLFWbool enabled)
{
    (void) window;
    (void) enabled;

    // The touch screen is always read; the event pump checks the window
    // flag to decide whether to report fingers
}

GLFWbool _glfwTouchInputSupportedSwitch(void)
{
    return GLFW_TRUE;
}

void _glfwRequestWindowAttentionSwitch(_GLFWwindow* window)
{
    (void) window;
}

void _glfwHideWindowSwitch(_GLFWwindow* window)
{
    (void) window;
}

void _glfwFocusWindowSwitch(_GLFWwindow* window)
{
    (void) window;
}

GLFWbool _glfwWindowFocusedSwitch(_GLFWwindow* window)
{
    (void) window;

    // There is no input focus to lose: the application always has it
    return GLFW_TRUE;
}

GLFWbool _glfwWindowIconifiedSwitch(_GLFWwindow* window)
{
    (void) window;

    // Sent to the background, for instance by the Home button
    return !_glfw.nx.focused;
}

GLFWbool _glfwWindowVisibleSwitch(_GLFWwindow* window)
{
    (void) window;
    return _glfw.nx.focused;
}

void _glfwPollEventsSwitch(void)
{
    int events;

    if (!_glfw.nx.window)
        return;

    do
    {
        u32 msg;

        if (R_SUCCEEDED(appletGetMessage(&msg)))
        {
            // Returns false when the system asks the application to exit;
            // the hooks registered at init also run from here
            if (!appletProcessMessage(msg))
            {
                _glfwInputWindowCloseRequest(_glfw.nx.window);
                return;
            }
        }

        events = _glfw.nx.eventMask;
        _glfw.nx.eventMask = 0;

        if (events & _GLFW_SWITCH_EVENT_FOCUS_CHANGED)
        {
            _glfwInputWindowIconify(_glfw.nx.window, !_glfw.nx.focused);

            // In the background the system may suspend the application
            // when the Home button or sleep mode is used; while in
            // focus it must not
            if (_glfw.nx.focused)
                appletSetFocusHandlingMode(AppletFocusHandlingMode_NoSuspend);
            else
                appletSetFocusHandlingMode(AppletFocusHandlingMode_SuspendHomeSleepNotify);
        }

        if (events & _GLFW_SWITCH_EVENT_SCREEN_SIZE_CHANGED)
        {
            _glfwSetWindowSizeSwitch(_glfw.nx.window,
                                     _glfw.nx.screenWidth,
                                     _glfw.nx.screenHeight);
        }
    }
    while (events);

    _glfwUpdateJoysticksSwitch();
    _glfwUpdateTouchSwitch();
}

void _glfwWaitEventsSwitch(void)
{
    _glfwPollEventsSwitch();
}

void _glfwWaitEventsTimeoutSwitch(double timeout)
{
    (void) timeout;
    _glfwPollEventsSwitch();
}

void _glfwPostEmptyEventSwitch(void)
{
}

void _glfwGetCursorPosSwitch(_GLFWwindow* window, double* xpos, double* ypos)
{
    // The position of the first finger, the last time one was down
    if (xpos)
        *xpos = window->nx.cursorX;
    if (ypos)
        *ypos = window->nx.cursorY;
}

void _glfwSetCursorPosSwitch(_GLFWwindow* window, double x, double y)
{
    (void) window;
    (void) x;
    (void) y;
}

void _glfwSetCursorModeSwitch(_GLFWwindow* window, int mode)
{
    (void) window;
    (void) mode;
}

GLFWbool _glfwCreateCursorSwitch(_GLFWcursor* cursor, const GLFWimage* image,
                                 int xhot, int yhot)
{
    (void) cursor;
    (void) image;
    (void) xhot;
    (void) yhot;
    return GLFW_TRUE;
}

GLFWbool _glfwCreateStandardCursorSwitch(_GLFWcursor* cursor, int shape)
{
    (void) cursor;
    (void) shape;
    return GLFW_TRUE;
}

void _glfwDestroyCursorSwitch(_GLFWcursor* cursor)
{
    (void) cursor;
}

void _glfwSetCursorSwitch(_GLFWwindow* window, _GLFWcursor* cursor)
{
    (void) window;
    (void) cursor;
}

void _glfwSetClipboardStringSwitch(const char* string)
{
    (void) string;
}

const char* _glfwGetClipboardStringSwitch(void)
{
    return NULL;
}

void _glfwUpdatePreeditCursorRectangleSwitch(_GLFWwindow* window)
{
    (void) window;
}

void _glfwResetPreeditTextSwitch(_GLFWwindow* window)
{
    (void) window;
}

void _glfwSetTextInputFocusSwitch(_GLFWwindow* window, GLFWbool focused)
{
    (void) window;
    (void) focused;
}

void _glfwSetIMEStatusSwitch(_GLFWwindow* window, int active)
{
    (void) window;
    (void) active;
}

int _glfwGetIMEStatusSwitch(_GLFWwindow* window)
{
    (void) window;
    return GLFW_FALSE;
}

EGLenum _glfwGetEGLPlatformSwitch(EGLint** attribs)
{
    (void) attribs;

    // The default display is the only one; no eglGetPlatformDisplay needed
    return 0;
}

EGLNativeDisplayType _glfwGetEGLNativeDisplaySwitch(void)
{
    return EGL_DEFAULT_DISPLAY;
}

EGLNativeWindowType _glfwGetEGLNativeWindowSwitch(_GLFWwindow* window)
{
    return (EGLNativeWindowType) window->nx.nwin;
}

const char* _glfwGetScancodeNameSwitch(int scancode)
{
    (void) scancode;
    return "";
}

int _glfwGetKeyScancodeSwitch(int key)
{
    (void) key;
    return -1;
}

void _glfwGetRequiredInstanceExtensionsSwitch(char** extensions)
{
    if (!_glfw.vk.KHR_surface || !_glfw.vk.NN_vi_surface)
        return;

    extensions[0] = "VK_KHR_surface";
    extensions[1] = "VK_NN_vi_surface";
}

GLFWbool _glfwGetPhysicalDevicePresentationSupportSwitch(VkInstance instance,
                                                         VkPhysicalDevice device,
                                                         uint32_t queuefamily)
{
    (void) instance;
    (void) device;
    (void) queuefamily;

    // There is a single display and every graphics queue can present to it
    return GLFW_TRUE;
}

VkResult _glfwCreateWindowSurfaceSwitch(VkInstance instance,
                                        _GLFWwindow* window,
                                        const VkAllocationCallbacks* allocator,
                                        VkSurfaceKHR* surface)
{
    VkResult err;
    SwitchViSurfaceCreateInfo sci;
    PFN_vkCreateViSurfaceNN vkCreateViSurfaceNN;

    vkCreateViSurfaceNN = (PFN_vkCreateViSurfaceNN)
        vkGetInstanceProcAddr(instance, "vkCreateViSurfaceNN");
    if (!vkCreateViSurfaceNN)
    {
        _glfwInputError(GLFW_API_UNAVAILABLE,
                        "Switch: Vulkan instance missing VK_NN_vi_surface extension");
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }

    memset(&sci, 0, sizeof(sci));
    sci.sType = SWITCH_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN;
    sci.window = window->nx.nwin;

    err = vkCreateViSurfaceNN(instance, &sci, allocator, surface);
    if (err)
    {
        _glfwInputError(GLFW_PLATFORM_ERROR,
                        "Switch: Failed to create Vulkan surface: %s",
                        _glfwGetVulkanResultString(err));
    }

    return err;
}
