package com.aidpro.nativebridge;

import android.app.Activity;
import android.opengl.GLES30;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.view.MotionEvent;

import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

public class MainActivity extends Activity {
    private GLSurfaceView view;

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        view = new GLSurfaceView(this);
        view.setEGLContextClientVersion(3);
        view.setRenderer(new GLSurfaceView.Renderer() {
            private int width, height;
            private long last;

            @Override
            public void onSurfaceCreated(GL10 gl, EGLConfig config) {
                AidProNative.nativeShutdown();
                AidProNative.nativeInit(view.getHolder().getSurface());
                last = System.nanoTime();
            }

            @Override
            public void onSurfaceChanged(GL10 gl, int w, int h) {
                width = w;
                height = h;
            }

            @Override
            public void onDrawFrame(GL10 gl) {
                long now = System.nanoTime();
                float delta = (now - last) / 1e9f;
                last = now;
                GLES30.glClear(GLES30.GL_COLOR_BUFFER_BIT);
                AidProNative.nativeFrame(width, height, delta);
            }
        });
        view.setOnTouchListener((v, e) -> {
            final float x = e.getX(), y = e.getY();
            final int action = e.getActionMasked();
            final boolean down = action != MotionEvent.ACTION_UP
                    && action != MotionEvent.ACTION_CANCEL;
            view.queueEvent(() -> AidProNative.nativeTouch(x, y, down));
            return true;
        });
        setContentView(view);
    }

    @Override
    protected void onResume() {
        super.onResume();
        view.onResume();
    }

    @Override
    protected void onPause() {
        view.onPause();
        super.onPause();
    }
}
