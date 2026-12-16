// Link check for the Switch backend: this program only uses GLFW and names no
// EGL function.  CI checks that the linked ELF holds a defined, not weak,
// eglGetDisplay, i.e. that the context code made it into the binary.

#include <GLFW/glfw3.h>

int main(void)
{
    if (!glfwInit())
        return 1;

    GLFWwindow* window = glfwCreateWindow(1280, 720, "egl-check", NULL, NULL);
    if (window)
        glfwMakeContextCurrent(window);

    glfwTerminate();
    return 0;
}
