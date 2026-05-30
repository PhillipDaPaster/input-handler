#include "input.h"

bool Input::KeyState[256]{};
bool Input::KeyPressed[256]{};
bool Input::KeyReleased[256]{};
POINT Input::MousePos{};

void Input::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        // --- Keyboard ---
        case WM_KEYDOWN:
        case WM_SYSKEYDOWN:
            if (wParam < 256) {
                if (!KeyState[wParam])
                    KeyPressed[wParam] = true;
                KeyState[wParam] = true;
            }
            break;
        case WM_KEYUP:
        case WM_SYSKEYUP:
            if (wParam < 256) {
                KeyState[wParam] = false;
                KeyReleased[wParam] = true;
            }
            break;

            // --- Mouse buttons ---
        case WM_LBUTTONDOWN:
            KeyState[VK_LBUTTON] = true;
            KeyPressed[VK_LBUTTON] = true;
            break;
        case WM_LBUTTONUP:
            KeyState[VK_LBUTTON] = false;
            KeyReleased[VK_LBUTTON] = true;
            break;
        case WM_RBUTTONDOWN:
            KeyState[VK_RBUTTON] = true;
            KeyPressed[VK_RBUTTON] = true;
            break;
        case WM_RBUTTONUP:
            KeyState[VK_RBUTTON] = false;
            KeyReleased[VK_RBUTTON] = true;
            break;
        case WM_MBUTTONDOWN:
            KeyState[VK_MBUTTON] = true;
            KeyPressed[VK_MBUTTON] = true;
            break;
        case WM_MBUTTONUP:
            KeyState[VK_MBUTTON] = false;
            KeyReleased[VK_MBUTTON] = true;
            break;

            // --- Mouse 4 & 5 ---
        case WM_XBUTTONDOWN: {
            WORD button = GET_XBUTTON_WPARAM(wParam);
            if (button == XBUTTON1) {
                KeyState[VK_XBUTTON1] = true;
                KeyPressed[VK_XBUTTON1] = true;
            }
            else if (button == XBUTTON2) {
                KeyState[VK_XBUTTON2] = true;
                KeyPressed[VK_XBUTTON2] = true;
            }
            break;
        }

        case WM_XBUTTONUP: {
            WORD button = GET_XBUTTON_WPARAM(wParam);
            if (button == XBUTTON1) {
                KeyState[VK_XBUTTON1] = false;
                KeyReleased[VK_XBUTTON1] = true;
            }
            else if (button == XBUTTON2) {
                KeyState[VK_XBUTTON2] = false;
                KeyReleased[VK_XBUTTON2] = true;
            }
            break;
        }

                         // --- Mouse movement ---
        case WM_MOUSEMOVE:
            MousePos = { (LONG)(SHORT)LOWORD(lParam), (LONG)(SHORT)HIWORD(lParam) }; 
            break;

        default:
            break;
    }
}

void Input::NewFrame() {
    for (int i = 0; i < 256; i++) {
        bool down = GetAsyncKeyState(i) & 0x8000;
        KeyPressed[i] = down && !KeyState[i];
        KeyReleased[i] = !down && KeyState[i];
        KeyState[i] = down;
    }
}

bool Input::IsKeyDown(int vk) {
    return vk >= 0 && vk < 256 && KeyState[vk];
}

bool Input::IsKeyPressed(int vk) {
    return vk >= 0 && vk < 256 && KeyPressed[vk];
}

bool Input::IsKeyReleased(int vk) {
    return vk >= 0 && vk < 256 && KeyReleased[vk];
}

Vector2 Input::GetMousePos() { // relative to monitor / display
    POINT p;
    GetCursorPos(&p);
    ScreenToClient(GetForegroundWindow(), &p);
    return Vector2(static_cast<float>(p.x), static_cast<float>(p.y));
}

