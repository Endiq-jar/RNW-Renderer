# Sky Wrapper (SW)

![Downloads](https://img.shields.io/github/downloads/Endiq-jar/RNW-Renderer/total?style=for-the-badge&logo=github)
![Release](https://img.shields.io/github/v/release/Endiq-jar/RNW-Renderer?style=for-the-badge)
![License](https://img.shields.io/github/license/Endiq-jar/RNW-Renderer?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Android-3DDC84?style=for-the-badge&logo=android)
![Last Commit](https://img.shields.io/github/last-commit/Endiq-jar/RNW-Renderer?style=for-the-badge)

A high-performance OpenGL translation layer for Minecraft: Java Edition.

**Sky Wrapper** *(aka SW)* is developed and maintained by **Endiq**, and is a fork of
[Krypton Wrapper (NG-GL4ES)](https://github.com/BZLZHH/NG-GL4ES), which is itself a fork from
[gl4es](https://github.com/ptitSeb/gl4es) and [gl4es-114-extra](https://github.com/PojavLauncherTeam/gl4es-114-extra).

## ✨ Features

1. Capability to handle more advanced shaders;
2. Capability to run Minecraft in almost all versions;
3. More advanced OpenGL features;
4. Android and mobile-focused optimizations;
5. Modular and fork-friendly design.

## 🎯 Goals

Sky Wrapper aims to be more than just an FPS booster.

The goal is to create a renderer that is:

- Fast
- Stable
- Lightweight
- Compatible
- Easy to modify
- Easy to fork

## 🏗️ Status

> 🚧 Sky Wrapper is currently in development.

Features and APIs may change as development continues.

## ⚡ Performance & thermals

Sky Wrapper ships with several fork-specific, performance-oriented defaults (compared to upstream Krypton Wrapper / NG-GL4ES):

- **Silenced per-call debug logging** — every per-frame `SHUT_LOGD`/`LOGD` call site (texture uploads, FBO rebinds, buffer binds, ...) is compiled out of release builds, removing repeated `printf`/log-file formatting work from the render loop. The one-line startup banner is kept.
- **Aggressive build optimization** — `-O3`, link-time optimization (IPO/LTO), section GC (`-ffunction-sections` + `-Wl,--gc-sections`), omitted frame pointers, `NDEBUG`.
- **Draw-call batching enabled by default** — vanilla Minecraft issues thousands of tiny consecutive draw calls per frame; Sky Wrapper merges consecutive compatible draws into fewer GPU submissions (upstream default was off).
- **Precompiled-shader cache (PSA) activated on Android** — shader compilation is one of the biggest sources of stutter and heat; Sky Wrapper falls back to `HOME`/`TMPDIR` when `LIBGL_PSA_FOLDER` is not set, so the cache actually persists on Android (upstream left this as a TODO).

Runtime overrides (set before the library loads):

| Env var | Effect |
| --- | --- |
| `LIBGL_BATCH=min-max` | Draw-call batching range; `0` disables batching |
| `LIBGL_PSA_FOLDER` | Writable folder for the precompiled-shader cache |
| `LIBGL_NOBANNER` | Hide the startup banner |
| `LIBGL_NOERROR` | `glGetError()` always returns `GL_NO_ERROR` (small speedup, less strict) |
| `LIBGL_NOPSA` | Disable the precompiled-shader cache |

> [!NOTE]
> Real-world FPS and thermals depend on the device GPU/driver and the Minecraft version, renderer and mods used. There is no single universal "maximum FPS" configuration — the defaults above are a good baseline, and the overrides allow tuning per device and per modpack.

## 🧩 Mod compatibility

All shader-conversion backends from upstream are compiled in (glslang + SPIRV-Cross, the ARB vertex/fragment path, and the fixed-function pipeline emulator), and no compatibility feature is disabled by default. Upstream Krypton Wrapper 0.4.5 can run Minecraft with Sodium, Iris/OptiFine shader packs, and Modern UI (see upstream CHANGELOG), and Sky Wrapper keeps those code paths untouched.

For maximum compatibility with mods that do their own batching/culling in Java (e.g. Sodium), run with `LIBGL_BATCH=0`. If a mod misbehaves, try toggling `LIBGL_NOERROR=1` — strict mods may instead want error reporting left on.

## 🤝 Contributing

Contributions, optimizations, bug fixes, and experiments are welcome.

If you want to build your own version of Sky Wrapper, feel free to fork the project and modify it to fit your needs.

## 📜 License

[gl4es](https://github.com/ptitSeb/gl4es): MIT License
[gl4es-114-extra](https://github.com/PojavLauncherTeam/gl4es-114-extra): MIT License
[Krypton Wrapper (NG-GL4ES)](https://github.com/BZLZHH/NG-GL4ES) (for modified code): MIT License
Sky Wrapper (SW) (for modified code): MIT License
License file: [LICENSE](LICENSE).

## 🧩 Third-party components

**SPIRV-Cross** by **KhronosGroup** - [Apache License 2.0](https://github.com/KhronosGroup/SPIRV-Cross/blob/master/LICENSE): [github](https://github.com/KhronosGroup/SPIRV-Cross)
**glslang** by **KhronosGroup** - [Various Licenses](https://github.com/KhronosGroup/glslang/blob/main/LICENSE.txt): [github](https://github.com/KhronosGroup/glslang)
**cJSON** by **DaveGamble** - [MIT License](https://github.com/DaveGamble/cJSON/blob/master/LICENSE): [github](https://github.com/DaveGamble/cJSON)
Some code is from MobileGlues.

## 💙 Acknowledgements

**ptitSeb (gl4es)**: [paypal](https://paypal.me/0ptitSeb)
**PojavLauncherTeam (gl4es-114-extra)**: [patreon](https://patreon.com/pojavlauncher)
**BZLZHH (Krypton Wrapper / NG-GL4ES)**: [github](https://github.com/BZLZHH/NG-GL4ES)
