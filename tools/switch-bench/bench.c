/* Switch GLFW benchmark: the same source is built against the devkitPro port
 * (GLFW 3.3) and against this fork's Switch backend, and run on a console.
 * Results go to sdmc:/switch/glfw-bench/<tag>.txt and to stderr.
 * The tag is the BENCH_TAG definition. */
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <switch.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

#ifndef BENCH_TAG
#define BENCH_TAG "bench"
#endif

#define FRAMES 600
#define LOOPS 20000

static FILE* out;

static void say(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
static void say(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    if (out)
        vfprintf(out, fmt, ap);
    va_end(ap);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

static double used_mib(void)
{
    u64 v = 0;
    svcGetInfo(&v, InfoType_UsedMemorySize, CUR_PROCESS_HANDLE, 0);
    return (double) v / (1024.0 * 1024.0);
}

static int cmp(const void* a, const void* b)
{
    double x = *(const double*) a, y = *(const double*) b;
    return (x > y) - (x < y);
}

static void frames(const char* name, int interval)
{
    static double t[FRAMES];
    glfwSwapInterval(interval);
    double last = glfwGetTime(), sum = 0.0;
    for (int i = 0; i < FRAMES; i++)
    {
        glClearColor((i & 63) / 63.f, 0.2f, 0.4f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(glfwGetCurrentContext());
        double now = glfwGetTime();
        t[i] = (now - last) * 1000.0;
        last = now;
        sum += t[i];
    }
    qsort(t, FRAMES, sizeof(double), cmp);
    say("%s: avg %.3f ms, min %.3f, p50 %.3f, p99 %.3f, max %.3f (%d frames)\n",
        name, sum / FRAMES, t[0], t[FRAMES / 2], t[(FRAMES * 99) / 100],
        t[FRAMES - 1], FRAMES);
}

int main(void)
{
    mkdir("sdmc:/switch/glfw-bench", 0755);
    int fd = open("sdmc:/switch/glfw-bench/" BENCH_TAG ".txt",
                  O_WRONLY | O_CREAT | O_TRUNC, 0644);
    out = fd >= 0 ? fdopen(fd, "w") : NULL;
    say("tag %s\n", BENCH_TAG);

    double m0 = used_mib();
    double t0 = glfwGetTime();
    if (!glfwInit())
    {
        say("glfwInit failed\n");
        return 1;
    }
    double t1 = glfwGetTime();
    double m1 = used_mib();
    say("glfwInit: %.3f ms, +%.3f MiB (base %.3f MiB)\n",
        (t1 - t0) * 1000.0, m1 - m0, m0);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    double t2 = glfwGetTime();
    GLFWwindow* window = glfwCreateWindow(1280, 720, "bench", NULL, NULL);
    if (!window)
    {
        say("glfwCreateWindow failed\n");
        return 1;
    }
    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);
    double t3 = glfwGetTime();
    double m2 = used_mib();
    int w, h;
    glfwGetFramebufferSize(window, &w, &h);
    say("window + context: %.3f ms, +%.3f MiB, framebuffer %dx%d\n",
        (t3 - t2) * 1000.0, m2 - m1, w, h);

    glClear(GL_COLOR_BUFFER_BIT);
    glfwSwapBuffers(window);
    double t4 = glfwGetTime();
    say("first swap: %.3f ms\n", (t4 - t3) * 1000.0);

    frames("clear+swap, interval 1", 1);
    frames("clear+swap, interval 0", 0);

    double a = glfwGetTime();
    for (int i = 0; i < LOOPS; i++)
        glfwPollEvents();
    double b = glfwGetTime();
    say("glfwPollEvents: %.3f us per call\n", (b - a) * 1e6 / LOOPS);

    GLFWgamepadstate state;
    a = glfwGetTime();
    int ok = 0;
    for (int i = 0; i < LOOPS; i++)
        ok += glfwGetGamepadState(GLFW_JOYSTICK_1, &state);
    b = glfwGetTime();
    say("glfwGetGamepadState: %.3f us per call (%d ok)\n",
        (b - a) * 1e6 / LOOPS, ok);

    int count;
    a = glfwGetTime();
    for (int i = 0; i < LOOPS; i++)
        glfwGetJoystickAxes(GLFW_JOYSTICK_1, &count);
    b = glfwGetTime();
    say("glfwGetJoystickAxes: %.3f us per call\n", (b - a) * 1e6 / LOOPS);

    double m3 = used_mib();
    say("memory after the run: %.3f MiB (+%.3f since the start)\n", m3, m3 - m0);

    glfwDestroyWindow(window);
    glfwTerminate();
    say("memory after terminate: %.3f MiB\n", used_mib());
    if (out)
        fclose(out);
    return 0;
}
