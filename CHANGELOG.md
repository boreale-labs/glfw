# Changelog of the Boréale fork

Changes of the `aurore` branch since GLFW 3.5. The upstream history is in
GLFW's [version history](https://www.glfw.org/changelog.html).

 - Added a Nintendo Switch backend (libnx), `GLFW_PLATFORM_SWITCH` platform ID and
   `GLFW_BUILD_SWITCH` CMake option, ported from the devkitPro port of GLFW 3.3 to
   the platform API: applet focus and dock events, gamepad, keys and touch input
   (touch events as well as mouse emulation), EGL contexts through the statically
   linked EGL, system tick timer.  Not yet run on a console
 - Added `GLFW_SWITCH_FORCE_EGL` CMake option (default on) to the Switch
   backend: EGL is referenced strongly and linked with glfw (`-lEGL -lglapi
   -ldrm_nouveau`), so that a context exists without the application naming
   EGL.  Turn it off for an application that never asks for an EGL context
 - Added `glfwSetJoystickRumble` function for the two rumble motors of a
   joystick (XInput on Windows, force feedback on Linux; not on macOS)
   (#57, #1678)
 - Added `glfwSetTextInputFocus` function to set application text input
   focus for input method handling (#2130)
 - Bugfix: `glfwWaitEvents` and `glfwWaitEventsTimeout` now return only once a
   GLFW event was received or the timeout expired, not for unrelated wakeups
   (#2792)
 - [Wayland, Win32] Bugfix: Text committed by the input method was dropped
   when the application only set a character-with-modifiers callback
 - [Wayland] Added cursor shapes through `cursor-shape-v1` (#2825)
 - [Wayland] Added `glfwSetWindowIcon` through `xdg-toplevel-icon-v1` (#2686)
 - [Linux] Removed the link-time dependency on Fontconfig used by the input
   method code
 - [Wayland] Implement `glfwSetCursorPos` using `pointer-warp-v1`
 - Added `glfwSetPreeditCandidateCallback` function and
   `GLFWpreeditcandidatefun` type for preedit candidates (#2130)
 - Added `glfwGetPreeditCandidate` function to get a preeidt candidate text
   (#2130)
 - Added `GLFW_MANAGE_PREEDIT_CANDIDATE` init hint for displaying preedit
   candidates on the application side (supported only on Windows currently)
   (#2130)
 - Added `glfwSetPreeditCallback` function and `GLFWpreeditfun` type for
   preedit of input method (#2130)
 - Added `glfwSetIMEStatusCallback` function and `GLFWimestatusfun` type for
   status of input method (#2130)
 - Added `glfwSetPreeditCursorRectangle` function to set the preedit cursor
   area that is used to decide the position of the candidate window of input
   method (#2130)
 - Added `glfwGetPreeditCursorRectangle` function to get the preedit cursor
   area (#2130)
 - Added `glfwResetPreeditText` function to reset preedit of input method
   (#2130)
 - Added `GLFW_IME` input mode for `glfwGetInputMode` and `glfwSetInputMode`
   (#2130)
 - Added `GLFW_X11_ONTHESPOT` init hint for using on-the-spot input method
   style on X11 (#2130)
 - [Cocoa] Bugfix: A monitor whose display ID changed kept the old ID, name and
   cached modes, making video mode and position queries fail (#2160)
 - [Cocoa] Bugfix: Full screen switched a Retina display in a scaled mode to
   another resolution and scale (#1264)
 - Bugfix: Fixed stale gamepad mapping data when parsing mappings
 - [Linux] Bugfix: Non-joystick input devices were incorrectly detected as
   joysticks on Raspberry PI OS (#2730)
 - Improved CMake reporting of missing X11 build dependencies (#2844)
