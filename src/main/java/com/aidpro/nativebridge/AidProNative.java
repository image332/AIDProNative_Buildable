package com.aidpro.nativebridge;

import android.view.Surface;

/**
 * Explicit in-process bridge for an app that owns its own OpenGL ES 3 surface.
 * This library does not inject into, hook, or modify another application's process.
 */
public final class AidProNative {
    static {
        System.loadLibrary("aidpro_native");
    }

    private AidProNative() {}

    public static native boolean nativeInit(Surface surface);
    public static native void nativeFrame(float width, float height, float deltaSeconds);
    public static native void nativeTouch(float x, float y, boolean pressed);
    public static native void nativeShutdown();
}
