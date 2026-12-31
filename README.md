<p align="center">
  <img src="assets/icon.png" alt="Sky Wrapper (SW) icon" width="192"/>
</p>

# Sky Wrapper (SW)

![Build](https://img.shields.io/github/actions/workflow/status/Endiq-jar/RNW-Renderer/auto-build.yml?style=for-the-badge&logo=githubactions&label=Build)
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

## 🎯 Supported Minecraft versions

**Minecraft 1.17 → 26.4.1** (the plugin declares this range to the launcher via the Renderer Plugin V2 `minMCVer` / `maxMCVer` fields).

Why the range starts at 1.17: Minecraft 1.17 raised the rendering requirement to a desktop **OpenGL 3.2 core profile** context, and LWJGL only exposes its GL32 capabilities when the reported version string is ≥ 3.2. Sky Wrapper therefore targets **GL 3.2 by default on OpenGL ES 3 hardware** (previous forks targeted GL 3.1, which made every 1.17+ version fail at context creation with *"Asked for unsupported context version 3.2"*). `LIBGL_GL` still overrides the target when needed.

Versions older than 1.17 also work — the fixed-function-emulator, ARB-shader and GLSL-120 conversion paths are all compiled in — they're just outside the declared plugin range.

## 🏗️ Status

> 🚧 Sky Wrapper is currently in development.

Features and APIs may change as development continues.

## ⚡ Performance & thermals

Sky Wrapper ships with several fork-specific, performance-oriented defaults (compared to upstream Krypton Wrapper / NG-GL4ES):

- **Silenced per-call debug logging** — every per-frame `SHUT_LOGD`/`LOGD` call site (texture uploads, FBO rebinds, buffer binds, ...) is compiled out of release builds, removing repeated `printf`/log-file formatting work from the render loop. The one-line startup banner is kept.
- **Aggressive build optimization** — `-O3`, link-time optimization (IPO/LTO), section GC (`-ffunction-sections` + `-Wl,--gc-sections`), omitted frame pointers, `NDEBUG`.
- **Draw-call batching enabled by default on every GPU ("one big batch")** — vanilla Minecraft issues thousands of tiny consecutive draw calls per frame; Sky Wrapper merges consecutive compatible draws into fewer GPU submissions (upstream default was off), with a batch size limit of 10000 vertices so larger chunk draws and modded geometry qualify too.
- **Precompiled-shader cache (PSA) activated on Android** — shader compilation is one of the biggest sources of stutter and heat; Sky Wrapper falls back to `HOME`/`TMPDIR` when `LIBGL_PSA_FOLDER` is not set, so the cache actually persists on Android (upstream left this as a TODO).

Runtime overrides (set before the library loads):

| Env var | Effect |
| --- | --- |
| `LIBGL_BATCH=min-max` | Draw-call batching range; `0` disables batching |
| `LIBGL_BATCHVERTS=n` | Soft cap (vertices) for one pending batch; `0` = unlimited (default 2,000,000) |
| `LIBGL_PSA_FOLDER` | Writable folder for the precompiled-shader cache |
| `LIBGL_NOBANNER` | Hide the startup banner |
| `LIBGL_NOERROR` | `glGetError()` always returns `GL_NO_ERROR` (small speedup, less strict) |
| `LIBGL_NOPSA` | Disable the precompiled-shader cache |

### 🎛️ GPU vendor profiles

Sky Wrapper detects the GPU vendor at startup (`glGetString(GL_VENDOR)`) for driver-family workarounds. Draw-call batching is **on for every vendor** (limit 10000 vertices) — including PowerVR, where upstream kept it off:

| Vendor | Detected via | Batching default |
| --- | --- | --- |
| Mali (ARM) | `"ARM"` | on (10000) |
| Adreno | `"Qualcomm"` | on (10000) |
| PowerVR | `"Imagination Technologies"` | on (10000) |
| Unknown / other | — | on (10000) |

Existing upstream per-vendor behavior (e.g. the Mali framebuffer-unbind workaround, the 16-bit-depth preference on PowerVR) is kept unchanged. Every value can be overridden per launch with the environment variables above — `LIBGL_BATCH=0` restores fully unbatched rendering.

## 📊 Benchmarking

> [!IMPORTANT]
> Numbers below are **synthetic CPU micro-benchmarks** (allocator behavior in the batching hot loop, measured on the build machine, not a phone). They isolate the allocator/CPU overhead of one change and say nothing about GPU throughput. **No on-device numbers are claimed** - FPS, frame times, thermals and RAM must be measured on real hardware (see methodology below).

Measured (micro-benchmark, 20,000 draws × 600 indices, x86-64 / glibc):

| Pattern | CPU time |
| --- | --- |
| `malloc` + copy + `free` per draw (old) | 1.25–1.32 ms |
| reusable scratch buffer (new) | 0.86–0.90 ms |
| reduction | **~31%** of the measured allocator cost |

Estimated (engineering judgment, not measured): fewer driver round-trips from framebuffer-bind caching, fewer shader recompiles from the Android PSA cache, and bounded batch memory should show up as improved 1%-low frame times rather than large average-FPS gains on mid-range devices; the biggest gains are expected on low-end devices with slow CPUs.

Suggested on-device methodology (per GPU family: Mali, Adreno, PowerVR, low-RAM vs 4 GB+):

1. Average FPS and **1% low** (e.g. `OSRTT`/GameBench-style overlay or `dumpsys gfxinfo` frame stats).
2. Frame-time histogram, not just averages.
3. CPU/GPU utilization (`dumpsys cpuinfo`, GPU governor counters).
4. RSS/PSS before and after a 10-minute session (validates the batch cap and pooling).
5. Sustained performance: 30-minute session, record when throttling starts (validates thermal behavior).
6. Startup-to-menu and first-shader-compile time (validates the PSA cache; second run should be faster).
7. Compare `LIBGL_BATCH=0` vs default vs `LIBGL_BATCH=100-4000`, and `LIBGL_BATCHVERTS=0` vs default, on the same build.
8. Always validate the render output is unchanged (same scene screenshots) before trusting any FPS delta.

> [!NOTE]
> Real-world FPS and thermals depend on the device GPU/driver and the Minecraft version, renderer and mods used. There is no single universal "maximum FPS" configuration — the defaults above are a good baseline, and the overrides allow tuning per device and per modpack.

## 🧩 Mod compatibility

All shader-conversion backends from upstream are compiled in (glslang + SPIRV-Cross, the ARB vertex/fragment path, and the fixed-function pipeline emulator), and no compatibility feature is disabled by default. Upstream Krypton Wrapper 0.4.5 can run Minecraft with Sodium, Iris/OptiFine shader packs, and Modern UI (see upstream CHANGELOG), and Sky Wrapper keeps those code paths untouched.

For maximum compatibility with mods that do their own batching/culling in Java (e.g. Sodium), run with `LIBGL_BATCH=0`. If a mod misbehaves, try toggling `LIBGL_NOERROR=1` — strict mods may instead want error reporting left on.

## 📱 Android launcher plugin (renderer plugin APK)

The auto-build also produces a **renderer plugin APK** (`SkyWrapper-Plugin-universal-arm64-v8a-armeabi-v7a-x86_64.apk`) — the same plug-in format MobileGlues-style renderers use. It packages `libsw.so` for **arm64-v8a, armeabi-v7a and x86_64** and is discovered automatically by the launcher — no files to copy.

Compatible with:

- **Turtle Launcher**

(Announced via the standard `fclPlugin` / `zalithRendererPlugin` renderer-plugin meta-data keys, so any launcher that scans for those keys can pick it up too.)

What the manifest declares:

| Meta-data | Value |
|---|---|
| `renderer` | `Sky Wrapper:libsw.so:libsw.so` — libsw provides both the desktop-GL API and EGL in one library |
| `des` | Human-readable description for the launcher's renderer picker |
| `pojavEnv` / `boatEnv` | `POJAV_RENDERER=opengles2` — kept minimal on purpose; every `LIBGL_*` tuning knob stays available, so no mod-compatibility feature is disabled |
| `fclPlugin_V2` | Renderer Plugin V2 config (JSON): renderer id, GL/EGL library paths. `minMCVer`/`maxMCVer` are deliberately **unset** so every launcher offers the renderer unconditionally (supported range is 1.17 → 26.4.1, see the section above) |

Install: download the APK from CI artifacts (or a release), sideload it ("install unknown apps"), then open Turtle Launcher → **Settings → Renderer** → pick **Sky Wrapper**. The bundled app itself is a small info screen (version, packaged architectures, device status, library path) — it deliberately has no settings and no customization.

## 📦 CI artifacts

Every build names each library file with its platform and architecture:

| Artifact | Contents |
|---|---|
| `libsw-android-arm64-v8a` | `libsw-android-arm64-v8a.so` |
| `libsw-android-armeabi-v7a` | `libsw-android-armeabi-v7a.so` |
| `libsw-android-x86_64` | `libsw-android-x86_64.so` |
| `libsw-linux-x86_64` | `libsw-linux-x86_64.so` |
| `libsw-all-archs` | all four arch-named `.so` files in one download |
| `SkyWrapper-plugin-apk` | universal plugin APK (all three Android ABIs, ABI list in the file name) |

Tagged releases (`v*`) additionally package `SkyWrapper-<tag>-libs.zip` with all four arch-named libraries, the plugin APK and the docs.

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
