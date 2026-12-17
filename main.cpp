#include <windows.h>
#include <algorithm>

HWND buttons[9];
char current = 'X';
char board[9] = { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' };
int lines[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},   
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},   
    {0, 4, 8}, {2, 4, 6}              
};

int screenW = GetSystemMetrics(SM_CXSCREEN);
int screenH = GetSystemMetrics(SM_CYSCREEN);
int winW = screenW / 4;     // Set window width to 1/4 of screen width
int winH = screenH / 2;     // Set window height to 1/2 of screen height
int x = (screenW - winW) / 2;        // Calculate x position to center the window
int y = (screenH - winH) / 2;        // Calculate y position to center the window

bool checkWin(char player) {
    for (int k = 0; k < 8; k++) {
        int a = lines[k][0];
        int b = lines[k][1];
        int c = lines[k][2];

        if (board[a] == player && board[b] == player && board[c] == player) {
            return true;
        }
    }
    return false;
}


LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
   if (msg == WM_CREATE) {
        RECT rc;
        GetClientRect(hwnd, &rc);

        int cellWidth  = (rc.right-20) / 3;
        int cellHeight = (rc.bottom-20) / 3;

        int fontSize = std::min(cellWidth, cellHeight) / 2;

        HFONT hFont = CreateFontW(
            fontSize,
            0, 0, 0,
            FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY,
            DEFAULT_PITCH,
            L"Arial"
        );
        
        for (int i = 0; i < 9; i++) {
            int row = i / 3;
            int col = i % 3;
            buttons[i] =  CreateWindowW(
                        L"BUTTON", L"",
                        WS_CHILD | WS_VISIBLE,
                        20 + col * cellWidth, 20 + row * cellHeight, cellWidth - 20, cellHeight - 20,
                        hwnd, (HMENU)(INT_PTR)(100 + i), NULL, NULL);
             SendMessage(buttons[i], WM_SETFONT, (WPARAM)hFont, TRUE);
        }
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);
        if (id >= 100 && id <= 108) {
            int i = id - 100;

            wchar_t text[2];
            GetWindowTextW(buttons[i], text, 2);
            if (text[0] != 0) {
                return 0;       
            }

            wchar_t symbol[2] = { (wchar_t)current, 0 };
            SetWindowTextW(buttons[i], symbol);
            board[i] = current;

            if (checkWin(current)) {
                if (current == 'X') {
                    MessageBoxW(hwnd, L"X-მა", L"მოიგო", MB_OK);
                } else {
                    MessageBoxW(hwnd, L"O-მა", L"მოიგო", MB_OK);
                }
                return 0;
            }

            if (current == 'X') {
                current = 'O';
            } else {
                current = 'X';
            }
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}


int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow){
    WNDCLASSW wc = {};
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance; 
    wc.lpszClassName = L"manWin";
    wc.hbrBackground = CreateSolidBrush(RGB(55, 157, 161));
    wc.hCursor       = LoadCursor(NULL, IDC_HAND);
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0, L"manWin", L"  Game X-O",
        WS_OVERLAPPEDWINDOW,
        x, y, winW, winH,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}


