<div align="center">

<picture>
  <source media="(prefers-color-scheme: light)" srcset=".github/readme/banner-light.webp">
  <img src=".github/readme/banner-dark.webp" alt="glfw: Boréale's fork of GLFW, for Aurore's desktop windows" width="760">
</picture>

</div>

# glfw

A fork of [GLFW](https://github.com/glfw/glfw), the C library that opens windows, creates OpenGL, OpenGL ES and Vulkan contexts and reads input on Windows, macOS and Linux (X11 and Wayland). The `aurore` branch is upstream's `master` plus what is listed below.

It exists for [Aurore](https://github.com/boreale-labs/Aurore), the UI library of [Boréale](https://boreale.dev/?utm_source=github&utm_medium=readme), which includes it as the submodule `library/lib/extern/glfw` and builds it on the desktop with `-DAURORE_WINDOW=GLFW` (Aurore's default there is SDL3). [PlayGuard](https://github.com/boreale-labs/PlayGuard) and [Pulka](https://github.com/boreale-labs/Pulka) get it through Aurore.

[![Build](https://github.com/boreale-labs/glfw/actions/workflows/build.yml/badge.svg)](https://github.com/boreale-labs/glfw/actions/workflows/build.yml)
[![status: internal fork](https://img.shields.io/badge/status-internal%20fork-orange)](README.md)
[![license: zlib/libpng](https://img.shields.io/badge/license-zlib%2Flibpng-blue.svg)](LICENSE.md)

[Changelog of the fork](CHANGELOG.md) · [GLFW documentation](https://www.glfw.org/docs/latest/) · [Upstream's README](docs/upstream-readme.md)

> [!NOTE]
> Looking for GLFW itself? Take it from [glfw/glfw](https://github.com/glfw/glfw). This fork follows Aurore's needs.

## What differs from upstream

The existing API is unchanged: code written for GLFW keeps building.

| Addition | Where | Origin |
|---|---|---|
| Input methods (IME): preedit text, candidate list and cursor area through callbacks | Windows, macOS, X11, Wayland | clear-code's work, upstream #2130 |
| Touch events, instead of emulated mouse clicks | Windows, X11, Wayland, Switch | xfangfang's work |
| Soft fullscreen: a window that covers the screen without a video mode switch | All platforms | xfangfang's work, from clear-code's |
| Rumble, `glfwSetJoystickRumble` | Windows (XInput), Linux (force feedback) | upstream #57, #1678 |
| Dark title bar | Windows | upstream #2228 |
| Colours of wide-gamut screens | macOS | xfangfang's work |
| Cursor shapes, window icon and cursor position through the recent protocols | Wayland | upstream #2825, #2686 |
| Nintendo Switch backend (libnx), `GLFW_BUILD_SWITCH` | Switch | devkitPro's port of GLFW 3.3 |

[`CHANGELOG.md`](CHANGELOG.md) details the input methods, the Switch backend and the fixes taken early, with their upstream numbers.

> [!WARNING]
> The Switch backend has not been run on a console yet. CI compiles it with devkitA64, and for the Switch 2 with [ounce-devkit](https://github.com/ouncebrew/ounce-devkit)'s libounce.

## Following upstream

- `master` mirrors `glfw/glfw` and takes no commit of ours. `aurore` contains all of it up to [`92dcf4c`](https://github.com/glfw/glfw/commit/92dcf4ce74f2e2554a98fea09be7c705c17daa5a) (2026-08-03, start of 3.6).
- Upstream's `master` is merged into `aurore`.
- Fixes from upstream pull requests and other forks are taken with `git cherry-pick -x`, so that each commit keeps its author and says where it comes from.

## Build

As GLFW, with CMake and the [same dependencies](https://www.glfw.org/docs/latest/compile.html). There are no submodules.

```sh
cmake -S . -B build -DGLFW_BUILD_TESTS=ON
cmake --build build
```

## Documentation

The fork's additions are documented with the rest in [`docs/`](docs/), input methods in [`docs/input.md`](docs/input.md). Upstream's README is kept in [`docs/upstream-readme.md`](docs/upstream-readme.md) (its links to files start from the root of the repository).

## Contributing

Pull requests go to the `aurore` branch and are merged with a **merge commit**, never squashed, so that the original authors and commits stay distinct. A change useful to every GLFW user belongs [upstream](https://github.com/glfw/glfw/blob/master/docs/CONTRIBUTING.md) first. Bugs of this fork go to [its issues](https://github.com/boreale-labs/glfw/issues), bugs GLFW has too to [GLFW's](https://github.com/glfw/glfw/issues).

## How it's made

[![Human-led, AI-assisted](https://raw.githubusercontent.com/boreale-labs/boreale/main/branding/badge-ai.svg)](https://boreale.dev/how/?utm_source=github&utm_medium=readme)

The fork is maintained by [JigSawFr](https://github.com/JigSawFr), a full-stack
engineer who has shipped production software for years, with AI coding
assistants as part of the toolbox.

- **I decide**: what is taken from upstream and other forks, and what ships.
- **AI helps write**: adapting patches, docs and tests.
- **I review everything**: every change is read, built and tested on the
  platforms before it reaches `aurore`.

The original GLFW code is the work of its authors; nothing here calls an AI service.

## License and credits

**zlib/libpng**, unchanged from GLFW: see [`LICENSE.md`](LICENSE.md). GLFW is the work of [many people](CONTRIBUTORS.md); this fork keeps their copyright and credits. The IME work comes from the clear-code fork and its contributors, touch input and soft fullscreen from xfangfang's. Modified source versions are marked as such, as the licence asks.

This fork is not affiliated with or endorsed by the GLFW project.
