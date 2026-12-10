#include <windows.h>
int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow){
    HWND hwnd = CreateWindowExW(
        0, L"STATIC", L"X-0",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        100, 100, 340, 370,
        NULL, NULL, hInstance, NULL);
    MessageBoxW(hwnd, L"window is ready", L"message", MB_OK);
    return 0;
}


