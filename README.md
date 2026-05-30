
# example usage
```cpp
LRESULT WINAPI WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    Input::HandleMessage(msg, wParam, lParam); 

      switch (msg) {
        case WM_DESTROY:
            ::PostQuitMessage(0);
            return 0;
      }

    return ::DefWindowProcW(hwnd, msg, wparam, lparam);
}

```

# call this once per frame either where your gui is rendered or your dx11 setup / hook is 
```cpp
Input::NewFrame();
```
