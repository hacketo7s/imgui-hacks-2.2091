#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_win32.h>
#include <hook.h>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(
    HWND hWnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
);
WNDPROC wndProc_o = nullptr;

// function signatures
using wglSwapBuffers_t = BOOL(WINAPI*)(HDC);
wglSwapBuffers_t wglSwapBuffers_o = nullptr;

using pollEvents_t = void(*)(void*);
pollEvents_t pollEvents_o = nullptr;

using toggleFullScreen_t = void(*)(void*, bool, bool, bool);
toggleFullScreen_t toggleFullScreen_o = nullptr;

// impl
HINSTANCE globHinst_dll;
uintptr_t base_address = 0;

// state
bool showMenu = false;
bool initialized = false;

// hacks
bool noclip = false;
bool no_death_effect = false;
bool no_respawn_flash = false;
bool unlock_shops = false;
bool unlock_icons = false;
bool unlock_items = false;
float respawn_delay = 1;

// setups
extern void playlayer_setup();
extern void playerobject_setup();
extern void gamemanager_setup();

LRESULT CALLBACK wndProc_h(HWND hWnd, UINT uMsg, WPARAM wParam, 
                               LPARAM lParam) {
    if (uMsg == WM_KEYDOWN && wParam == VK_TAB) {
        showMenu = !showMenu;
        return 0;
    }

    if (ImGui_ImplWin32_WndProcHandler(hWnd, uMsg, wParam, lParam) && showMenu) {
        return true;
    }
    
    if (!initialized) {
        CallWindowProc(wndProc_o, hWnd, uMsg, wParam, lParam);
    }

    if (showMenu) {
        ImGuiIO& io = ImGui::GetIO();

        bool isMouseMsg = (uMsg >= WM_MOUSEFIRST && uMsg <= WM_MOUSELAST) || uMsg == WM_MOUSEWHEEL || uMsg == WM_MOUSEHWHEEL;
        bool isKeyMsg = (uMsg >= WM_KEYFIRST && uMsg <= WM_KEYLAST) || uMsg == WM_CHAR;

        if (io.WantCaptureMouse && isMouseMsg) {
            return 0;
        }

        if (io.WantCaptureKeyboard && isKeyMsg) {
            return 0;
        }
    }

    return CallWindowProc(wndProc_o, hWnd, uMsg, wParam, lParam);
}

BOOL WINAPI wglSwapBuffers_h(HDC hdc) {
    if (!initialized) {
        auto hwnd = WindowFromDC(hdc);
        wndProc_o = reinterpret_cast<WNDPROC>(SetWindowLongPtrA(
            hwnd,
            GWLP_WNDPROC,
            reinterpret_cast<LONG_PTR>(wndProc_h)
        ));

        ImGui::CreateContext();
        ImGui_ImplWin32_Init(hwnd);
        ImGui_ImplOpenGL3_Init("#version 130");
        initialized = true;
    }

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    ImGui::GetIO().MouseDrawCursor = showMenu;

    if (showMenu) {
        ImGui::Begin("imgui hacks", &showMenu);

        ImGui::Checkbox("Noclip", &noclip);
        ImGui::InputFloat("Respawn Delay", &respawn_delay, 0.5, 0.5);
        ImGui::Checkbox("No Death effect", &no_death_effect);
        ImGui::Checkbox("No Respawn flash", &no_respawn_flash);
        ImGui::Checkbox("Unlock Icons", &unlock_icons);
        ImGui::Checkbox("Unlock shops", &unlock_shops);
        ImGui::Checkbox("Unlock items (Includes practice music sync)", &unlock_items);

        ImGui::End();
        
    }
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    return wglSwapBuffers_o(hdc);
}

void toggleFullScreen_h(void* ts, bool fs, bool bl, bool fix) {
    showMenu = false;
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    initialized = false;
    toggleFullScreen_o(ts, fs, bl, fix);
}

DWORD WINAPI initThread(LPVOID lpParam) {
    if (MH_Initialize() != MH_OK) return 1;
    base_address = reinterpret_cast<uintptr_t>(GetModuleHandle(0));

    auto opengl = GetModuleHandle("opengl32.dll");
    auto wglSwapBuffers = GetProcAddress(opengl, "wglSwapBuffers"); 
    auto toggleFullScreen = GetProcAddress(globHinst_dll, "?toggleFullScreen@CCEGLView@cocos2d@@QEAAX_N00@Z");

    playlayer_setup();
    playerobject_setup();
    gamemanager_setup();
    
    HookProcAddress(wglSwapBuffers, wglSwapBuffers_h, wglSwapBuffers_o)
    HookProcAddress(toggleFullScreen, toggleFullScreen_h, toggleFullScreen_o)

    return 0;
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpvReserved) {
    switch (fdwReason) {
        case DLL_PROCESS_ATTACH:
            globHinst_dll = hinstDLL;
            DisableThreadLibraryCalls(hinstDLL);
            CreateThread(nullptr, 0, initThread, hinstDLL, 0, nullptr);
    }
    return TRUE;
}