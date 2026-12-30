# AID PRO Native (ndk-build)

This is a reusable Android native library skeleton using C++17, Dear ImGui,
Android's native-window backend, and the OpenGL ES 3 backend.

## Build layout
- `src/main/jni/Android.mk` — ndk-build module definition
- `src/main/jni/Application.mk` — ABI / API / STL settings
- `src/main/jni/native.cpp` — native ImGui and JNI implementation
- `src/main/java/.../AidProNative.java` — the only Java bridge file
- `src/main/jni/imgui/` — Dear ImGui core and Android/OpenGL3 backend sources

## Build
Run ndk-build from the Android NDK with this folder as the JNI project:
`ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=src/main/jni/Android.mk NDK_APPLICATION_MK=src/main/jni/Application.mk`

The output is `libs/arm64-v8a/libaidpro_native.so`.

## Host-app integration requirement
The host app must package the `.so` in `lib/arm64-v8a/`, load it with
`System.loadLibrary("aidpro_native")`, and own an OpenGL ES 3 rendering surface.
Call `nativeInit(surface)` only after the host's EGL/OpenGL context is current;
call `nativeFrame(width, height, deltaSeconds)` on that GL render thread each
frame; forward touch coordinates with `nativeTouch`; call `nativeShutdown()`
before destroying the GL context.

A `.so` cannot independently draw an overlay in an unrelated app merely by
being copied or loaded. Android app sandboxing means this library works only
when the target app explicitly integrates and invokes the bridge. This project
contains no process injection, memory patching, symbol hooking, or bypass code.

## Verification note
The source archive and required file layout were checked. An Android NDK build
was not run in this environment, so no compiled `.so` is included and build
success is not claimed. Dear ImGui sources are included from the supplied
reference project; retain their upstream license notice in the source files.
