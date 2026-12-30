#include <jni.h>
#include <android/native_window.h>
#include <android/native_window_jni.h>
#include <GLES3/gl3.h>
#include <string>
#include "imgui.h"
#include "imgui_impl_android.h"
#include "imgui_impl_opengl3.h"

static ANativeWindow* g_window = nullptr;
static bool g_ready = false;
static bool g_enabled = true;
static char g_status[128] = "Native module ready";

extern "C" JNIEXPORT jboolean JNICALL
Java_com_aidpro_nativebridge_AidProNative_nativeInit(JNIEnv* env, jclass, jobject surface) {
    if (g_ready) return JNI_TRUE;
    if (!surface) return JNI_FALSE;
    g_window = ANativeWindow_fromSurface(env, surface);
    if (!g_window) return JNI_FALSE;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 10.0f;
    style.FrameRounding = 6.0f;
    style.ScrollbarRounding = 8.0f;
    ImGui::GetIO().IniFilename = nullptr;

    if (!ImGui_ImplAndroid_Init(g_window)) {
        ImGui::DestroyContext();
        ANativeWindow_release(g_window);
        g_window = nullptr;
        return JNI_FALSE;
    }
    if (!ImGui_ImplOpenGL3_Init("#version 300 es")) {
        ImGui_ImplAndroid_Shutdown();
        ImGui::DestroyContext();
        ANativeWindow_release(g_window);
        g_window = nullptr;
        return JNI_FALSE;
    }
    g_ready = true;
    return JNI_TRUE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_aidpro_nativebridge_AidProNative_nativeFrame(JNIEnv*, jclass, jfloat width,
                                                       jfloat height, jfloat delta) {
    if (!g_ready) return;
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame();
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2(width, height);
    io.DeltaTime = delta > 0.0f ? delta : 1.0f / 60.0f;
    ImGui::NewFrame();

    if (g_enabled) {
        ImGui::SetNextWindowSize(ImVec2(320, 0), ImGuiCond_FirstUseEver);
        ImGui::Begin("AID PRO Native", &g_enabled);
        ImGui::TextUnformatted("C++ / Dear ImGui module");
        ImGui::Separator();
        ImGui::Text("Renderer: OpenGL ES 3");
        ImGui::Text("Status: %s", g_status);
        if (ImGui::Button("Test native action")) {
            snprintf(g_status, sizeof(g_status), "Button callback executed");
        }
        ImGui::End();
    }
    ImGui::Render();
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

extern "C" JNIEXPORT void JNICALL
Java_com_aidpro_nativebridge_AidProNative_nativeTouch(JNIEnv*, jclass, jfloat x,
                                                       jfloat y, jboolean down) {
    if (!g_ready) return;
    ImGuiIO& io = ImGui::GetIO();
    io.AddMousePosEvent(x, y);
    io.AddMouseButtonEvent(0, down == JNI_TRUE);
}

extern "C" JNIEXPORT void JNICALL
Java_com_aidpro_nativebridge_AidProNative_nativeShutdown(JNIEnv*, jclass) {
    if (!g_ready) return;
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplAndroid_Shutdown();
    ImGui::DestroyContext();
    if (g_window) ANativeWindow_release(g_window);
    g_window = nullptr;
    g_ready = false;
}
