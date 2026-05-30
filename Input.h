#pragma once
#include <windows.h>
#include <cstring>

#include "Vector2.h"  // https://github.com/PhillipDaPaster/Vector/blob/main/Vector2.h

class Input {
public:
    static void HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);
    static void NewFrame();

    static bool IsKeyDown(int vk);
    static bool IsKeyPressed(int vk);
    static bool IsKeyReleased(int vk);

    static Vector2 GetMousePos(); // relative to monitor / display

private:
    static bool KeyState[256];     // true = held
    static bool KeyPressed[256];   // true = pressed once this frame
    static bool KeyReleased[256];  // true = released this frame

    static POINT MousePos; // only updates on movement through wndproc
};
