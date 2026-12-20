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

#if defined(GLFW_BUILD_SWITCH_MODULE)

#include <string.h>

// internal.h maps these names to the dynamically loaded pointers; here the
// real, statically linked functions are wanted
#undef eglGetConfigAttrib
#undef eglGetConfigs
#undef eglGetDisplay
#undef eglGetError
#undef eglInitialize
#undef eglTerminate
#undef eglBindAPI
#undef eglCreateContext
#undef eglDestroySurface
#undef eglDestroyContext
#undef eglCreateWindowSurface
#undef eglCreatePbufferSurface
#undef eglMakeCurrent
#undef eglSwapBuffers
#undef eglSwapInterval
#undef eglQueryString
#undef eglGetProcAddress

// There is no dynamic loader on the console: the EGL entry points are linked
// in statically.
//
// By default (GLFW_SWITCH_FORCE_EGL) they are strong references, so that the
// linker pulls the members of libEGL out of the archive and an application
// that only calls glfwCreateWindow gets a working context without naming EGL
// itself.  A weak reference does not do that: it leaves the symbol undefined
// and no context can be created.
//
// With GLFW_SWITCH_FORCE_EGL=OFF they are weak, so that an application which
// never asks for an EGL context (deko3d, for instance) links without libEGL,
// and _glfwInitEGL then reports that EGL is not available instead of failing
// to link.  Such an application links EGL itself if it wants it.
//
#if defined(_GLFW_SWITCH_FORCE_EGL)
 #define SWITCH_EGL_WEAK
#else
 #define SWITCH_EGL_WEAK __attribute__((weak))
#endif

#define SWITCH_EGL_API(ret, name, args) \
    extern ret name args SWITCH_EGL_WEAK;

SWITCH_EGL_API(int, eglGetConfigAttrib, (void*, void*, int, int*))
SWITCH_EGL_API(int, eglGetConfigs, (void*, void**, int, int*))
SWITCH_EGL_API(void*, eglGetDisplay, (void*))
SWITCH_EGL_API(int, eglGetError, (void))
SWITCH_EGL_API(int, eglInitialize, (void*, int*, int*))
SWITCH_EGL_API(int, eglTerminate, (void*))
SWITCH_EGL_API(int, eglBindAPI, (unsigned int))
SWITCH_EGL_API(void*, eglCreateContext, (void*, void*, void*, const int*))
SWITCH_EGL_API(int, eglDestroySurface, (void*, void*))
SWITCH_EGL_API(int, eglDestroyContext, (void*, void*))
SWITCH_EGL_API(void*, eglCreateWindowSurface, (void*, void*, void*, const int*))
SWITCH_EGL_API(void*, eglCreatePbufferSurface, (void*, void*, const int*))
SWITCH_EGL_API(int, eglMakeCurrent, (void*, void*, void*, void*))
SWITCH_EGL_API(int, eglSwapBuffers, (void*, void*))
SWITCH_EGL_API(int, eglSwapInterval, (void*, int))
SWITCH_EGL_API(const char*, eglQueryString, (void*, int))
SWITCH_EGL_API(void*, eglGetProcAddress, (const char*))

typedef struct SwitchSymbol
{
    const char* name;
    GLFWproc    address;
} SwitchSymbol;

#define SWITCH_SYMBOL(name) { #name, (GLFWproc) name }

static const SwitchSymbol eglSymbols[] =
{
    SWITCH_SYMBOL(eglGetConfigAttrib),
    SWITCH_SYMBOL(eglGetConfigs),
    SWITCH_SYMBOL(eglGetDisplay),
    SWITCH_SYMBOL(eglGetError),
    SWITCH_SYMBOL(eglInitialize),
    SWITCH_SYMBOL(eglTerminate),
    SWITCH_SYMBOL(eglBindAPI),
    SWITCH_SYMBOL(eglCreateContext),
    SWITCH_SYMBOL(eglDestroySurface),
    SWITCH_SYMBOL(eglDestroyContext),
    SWITCH_SYMBOL(eglCreateWindowSurface),
    SWITCH_SYMBOL(eglCreatePbufferSurface),
    SWITCH_SYMBOL(eglMakeCurrent),
    SWITCH_SYMBOL(eglSwapBuffers),
    SWITCH_SYMBOL(eglSwapInterval),
    SWITCH_SYMBOL(eglQueryString),
    SWITCH_SYMBOL(eglGetProcAddress),
};

// The only "module" is the statically linked EGL; its handle is just a marker
//
static int eglModule;


//////////////////////////////////////////////////////////////////////////
//////                       GLFW platform API                      //////
//////////////////////////////////////////////////////////////////////////

void* _glfwPlatformLoadModule(const char* path)
{
    (void) path;

    // EGL is present if its entry point was linked; any other library (the
    // client API libraries, for instance) is resolved through
    // eglGetProcAddress instead
#if !defined(_GLFW_SWITCH_FORCE_EGL)
    if (!eglGetDisplay)
        return NULL;
#endif

    return &eglModule;
}

void _glfwPlatformFreeModule(void* module)
{
    (void) module;
}

GLFWproc _glfwPlatformGetModuleSymbol(void* module, const char* name)
{
    size_t i;

    if (module != &eglModule)
        return NULL;

    for (i = 0;  i < sizeof(eglSymbols) / sizeof(eglSymbols[0]);  i++)
    {
        if (strcmp(eglSymbols[i].name, name) == 0)
            return eglSymbols[i].address;
    }

    return NULL;
}

#endif // GLFW_BUILD_SWITCH_MODULE
