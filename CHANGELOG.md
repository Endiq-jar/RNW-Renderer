# Sky Wrapper (SW)

**Sky Wrapper (SW)** is a fork of **Krypton Wrapper (NG-GL4ES)** starting from **Release 0.4.5**, renamed and maintained by **Endiq**.

Build target: `sw` (`libsw.so`).

# R0.4.5-sw.1

Performance and thermal defaults (fork-specific, compared to upstream 0.4.5):

1. Compile out per-frame debug logging in release builds (`GL4ES_SILENCE_MESSAGES`), keeping the one-line startup banner.

2. Enable draw-call batching by default (`maxbatch = 4000`, `LIBGL_BATCH` overrides it).

3. Activate the precompiled-shader cache (PSA) on Android via a `LIBGL_PSA_FOLDER` > `HOME` > `TMPDIR` folder fallback (was an upstream TODO, so the cache silently never activated on Android).

4. Extra release-build optimization flags (`-fomit-frame-pointer`, `-fmerge-all-constants`, `NDEBUG`).

# R0.4.5-sw.2

Driver-overhead reductions inside the frame loop:

1. Framebuffer state caching: redundant `glBindFramebuffer` calls of the already-bound framebuffer (very common per frame) no longer reach the driver, and the `glGetError` round-trip that followed each bind is skipped when nothing was bound. Read and draw framebuffer bindings are tracked separately and the cache is invalidated on context state changes and framebuffer deletion.

2. Allocation-free draw batching: per-context reusable index scratch buffer and a quads->triangles index table (upstream used function-statics shared across contexts), plus a bounded renderlist struct pool, remove most per-draw `malloc`/`memcpy`/`free` churn from the frame loop.

3. Lazy CPU shadow copies for buffer objects: uniform / copy / texture-buffer / indirect buffers no longer duplicate every upload into a CPU-side shadow; the shadow is materialized on first CPU access (map, readback, buffer copy) and read back from the real ES buffer when possible. Array/element buffers (draw path) and pixel pack/unpack buffers (texture paths) keep eager shadows, and mapping/readback/emulation behavior is unchanged.

# R0.4.5-sw.3

Hardware profiles and batch bounds:

1. GPU vendor detection extended: Adreno/Qualcomm GPUs are now detected (`VEND_QUALCOMM`, previously only Mali/ARM and PowerVR/Imagination were recognized).

2. Vendor-aware batching defaults (still fully overridable with `LIBGL_BATCH`): PowerVR keeps batching **off** (conservative - old PowerVR GLES drivers are the most fragile); Mali, Adreno and unknown vendors default to batching on (4000).

3. Soft pending-batch cap (`LIBGL_BATCHVERTS`, default 2,000,000 vertices, 0 = unlimited): a run of compatible draws can no longer grow one batch without bound - past the cap the batch is drawn and a new one starts. Bounds memory use and frame latency; render order is unchanged, so correctness is preserved. The cap applies to the single-draw entry points (`glDrawArrays`, `glDrawElements`, `glDrawRangeElements` and friends); `glMultiDraw*` calls accumulate within one call as before.

4. Texture upload staging reuse: the `glTexSubImage2D` pixel-unpack row-fixup path reuses a per-context grow-only staging buffer instead of a fresh `malloc`/`free` per upload. The `glTexImage2D`/`glTexSubImage2D` format-conversion buffers were deliberately left untouched - their aliasing rules (`conv`/`pixels`/`datab` pointers) are intricate and the risk/benefit is poor since Minecraft mostly uploads textures at startup, not per frame.

# R0.4.5-sw.4

Shader cache persistence (faster loading and less stutter on every session after the first):

1. The precompiled-shader archive (PSA) is now flushed to disk periodically during the session (every 16 newly compiled program binaries) instead of only at clean shutdown. Android host processes are typically *killed* (launcher swipe-away, low-memory killer), so the shutdown path never ran and the entire shader-compile cost of a session was lost - every session paid full shader compilation (load time, hitching, heat). Stale entries (e.g. after a driver update) self-heal: a failed binary load falls back to normal compilation and replaces the entry.

2. PSA writes are atomic: content is written to `<cache>.tmp` and `rename()`d over the real file only when complete, so a process killed mid-write can no longer leave a truncated/corrupt cache. Write failures keep the dirty state and are retried.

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
