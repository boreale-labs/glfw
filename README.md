<div align="center">

<img src=".github/readme/banner.png" alt="glfw" width="100%">

### glfw — GLFW with IME, touch and wide color

**GLFW fork · IME · touch · soft fullscreen · Aurore**

[![Build](https://github.com/boreale-labs/glfw/actions/workflows/build.yml/badge.svg)](https://github.com/boreale-labs/glfw/actions/workflows/build.yml)
[![status: internal fork](https://img.shields.io/badge/status-internal%20fork-orange)](README.md)
[![license: zlib/libpng](https://img.shields.io/badge/license-zlib%2Flibpng-blue.svg)](LICENSE.md)

</div>

---

This is a **fork of [GLFW](https://github.com/glfw/glfw)**, the C library for
creating windows and OpenGL, OpenGL ES and Vulkan contexts and reading input on
Windows, macOS, Linux (X11 and Wayland). The `aurore` branch is upstream 3.5.1
plus the 3.6 development line, with a few features upstream does not have. It
exists for [Aurore](https://github.com/boreale-labs/Aurore), the Switch-like
interface library of [Boréale](https://boreale.dev/?utm_source=github&utm_medium=readme),
which uses it as its desktop window backend.

> [!WARNING]
> **Not a replacement for GLFW.** Use [upstream](https://www.glfw.org/) unless you
> need what is listed below. This fork has **no Nintendo Switch backend** yet: on
> the console Aurore links devkitPro's GLFW 3.3 port.

## ✨ What the fork adds

- ⌨️ **Input methods (IME)** on Windows, macOS, X11 and Wayland: preedit text,
  candidate window and its position, input-mode switch (from the
  [clear-code](https://github.com/clear-code/glfw) work, upstream #2130)
- 👆 **Touch input** on Windows, X11 and Wayland, without mouse emulation when a
  touch screen is present
- 🖥️ **Soft fullscreen** mode on every platform
- 🌙 **Dark title bar** on Windows (upstream #2228)
- 🎨 **Wide color gamut** screens rendered correctly on macOS
- 🔄 **Tracks upstream**: `master` is merged in regularly; fixes and features from
  upstream pull requests and other forks are cherry-picked with `git cherry-pick -x`
  (original author and `cherry picked from` line kept)

The full list of API additions is in the [changelog since 3.5](#changelog-since-35).

## 📦 Use it

Build it like GLFW, with CMake (see the [compilation
guide](https://www.glfw.org/docs/latest/compile.html)); the dependencies are the
same. The repository has no submodules.

```sh
cmake -S . -B build -DGLFW_BUILD_TESTS=ON
cmake --build build
```

Aurore pulls it in as `library/lib/extern/glfw` and builds it with
`AURORE_WINDOW=GLFW` (SDL3 stays Aurore's default on desktop).

## 📖 Documentation

The [GLFW documentation](https://www.glfw.org/docs/latest/) covers everything
upstream; the sources are in [`docs/`](docs/). The additions of this fork are
documented in `docs/` too (input methods in `input.md`). For Aurore see the
[Boréale site](https://boreale.dev/?utm_source=github&utm_medium=readme).

## 🤝 Contributing

Pull requests go to the `aurore` branch and are **merged with a merge commit, not
squashed**, so the original authors and commits stay distinct. Changes that are
useful to everyone belong [upstream](https://github.com/glfw/glfw/blob/master/docs/CONTRIBUTING.md) first.
Bugs in this fork go to this repository's issues; bugs that also exist in
upstream GLFW go to the [GLFW tracker](https://github.com/glfw/glfw/issues).

## 🧭 How it's made

[![Human-led, AI-assisted](https://raw.githubusercontent.com/boreale-labs/boreale/main/branding/badge-ai.svg)](https://boreale.dev/how/?utm_source=github&utm_medium=readme)

The fork is maintained by [JigSawFr](https://github.com/JigSawFr), a full-stack
engineer who has shipped production software for years, with AI coding
assistants as part of the toolbox.

- **I decide**: what is taken from upstream and other forks, and what ships.
- **AI helps write**: adapting patches, docs and tests.
- **I review everything**: every change is read, built and tested on the
  platforms before it reaches `aurore`.

The original GLFW code is the work of its authors; nothing here calls an AI service.

## 📜 License and credits

**zlib/libpng**, unchanged from GLFW: see [`LICENSE.md`](LICENSE.md). GLFW is the
work of [many people](CONTRIBUTORS.md); this fork keeps their copyright and
credits, and the IME work comes from the clear-code fork and its contributors.
Modified source versions are marked as such, as the license asks. Part of
[Boréale](https://boreale.dev/?utm_source=github&utm_medium=readme) with
[PlayGuard](https://github.com/boreale-labs/PlayGuard),
[PlayShelf](https://github.com/boreale-labs/PlayShelf) and
[Aurore](https://github.com/boreale-labs/Aurore).

<sub>This fork is not affiliated with or endorsed by the GLFW project.</sub>


## Changelog since 3.5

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
