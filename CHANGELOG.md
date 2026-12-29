# Sky Wrapper (SW)

**Sky Wrapper (SW)** is a fork of **Krypton Wrapper (NG-GL4ES)** starting from **Release 0.4.5**, renamed and maintained by **Endiq**.

Build target: `sw` (`libsw.so`).

# R0.4.5-sw.1

Performance and thermal defaults (fork-specific, compared to upstream 0.4.5):

1. Compile out per-frame debug logging in release builds (`GL4ES_SILENCE_MESSAGES`), keeping the one-line startup banner.

2. Enable draw-call batching by default (`maxbatch = 4000`, `LIBGL_BATCH` overrides it).

3. Activate the precompiled-shader cache (PSA) on Android via a `LIBGL_PSA_FOLDER` > `HOME` > `TMPDIR` folder fallback (was an upstream TODO, so the cache silently never activated on Android).

4. Extra release-build optimization flags (`-fomit-frame-pointer`, `-fmerge-all-constants`, `NDEBUG`).

# R0.1.0

1. Completely be able to run Minecraft Sodium mod correctly.

2. Highly increase the performance when rendering Minecraft shaders with Optifine and Iris.

3. Highly increase the performance when running Minecraft Sodium mod.

4. Be able to run more and more Minecraft shaders with Iris.

5. Be able to run Minecraft Modern UI mod.

6. Fix the shadows problem in Minecraft Open4ES shaders.

7. Be able to render Minecraft water reflections with Iris and some shaders.

# R0.1.0 Preview 1 Dev-3

1. Fix some bugs when running Minecraft Sodium mod.

# R0.1.0 Preview 1 Dev-2

1. Almost be able to run Minecraft Sodium mod.

2. Be able to run Minecraft in all versions.

3. Be able to run some Minecraft shaders with Iris or Optifine.

4. Add OpenGL ES 3.x backend.
