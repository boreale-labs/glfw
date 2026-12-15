# Changelog of the Boréale fork

Changes of the `aurore` branch since GLFW 3.5. The upstream history is in
GLFW's [version history](https://www.glfw.org/changelog.html).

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
