// /**
//  * cl /TC /O2 /Wall /Zi /DEBUG /fsanitize=address,undefined windows\window.c /link user32.lib
//  */

#include <windows.h>

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR args, int nCmdShow) {
    HWND hwnd = CreateWindowEx(
        0,
        "STATIC",
        "",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 400, 300,
        NULL, NULL, hInst, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}



// #include <windows.h>

// int APIENTRY WinMain(HINSTANCE hInst, HINSTANCE hInstPrev, PSTR cmdline, int cmdshow)
// {
//     return MessageBox(NULL, "hello, world", "caption", MB_OK);
// }