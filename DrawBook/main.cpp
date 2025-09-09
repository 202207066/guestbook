#include "main.h"

#include "DrawBook.h"

// 전역 변수 초기화
Mode currMode = PEN;
COLORREF currColor = RGB(0, 0, 0);
int penSize = 2;
int eraserSize = 20;
std::vector<ShapeInfo> shapes;

LRESULT CALLBACK MainWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK BtnPanelWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK DrawCanvasWndProc(HWND, UINT, WPARAM, LPARAM);

const wchar_t* MAIN_WND_CLASS = L"MainWindowClass";
const wchar_t* BTN_PANEL_CLASS = L"ButtonPanelClass";
const wchar_t* DRAW_CANVAS_CLASS = L"DrawCanvasClass";

HWND hBtnPanel = NULL;
HWND hDrawCanvas = NULL;

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow) {
    WNDCLASS wc = { 0 };
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = MAIN_WND_CLASS;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClass(&wc);

    WNDCLASS wcBtn = { 0 };
    wcBtn.lpfnWndProc = BtnPanelWndProc;
    wcBtn.hInstance = hInst;
    wcBtn.lpszClassName = BTN_PANEL_CLASS;
    wcBtn.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClass(&wcBtn);

    WNDCLASS wcDraw = { 0 };
    wcDraw.lpfnWndProc = DrawCanvasWndProc;
    wcDraw.hInstance = hInst;
    wcDraw.lpszClassName = DRAW_CANVAS_CLASS;
    wcDraw.hCursor = LoadCursor(NULL, IDC_ARROW);
    wcDraw.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClass(&wcDraw);

    HWND hWndMain = CreateWindow(MAIN_WND_CLASS, L"분리된 그림판", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600, NULL, NULL, hInst, NULL);

    ShowWindow(hWndMain, nCmdShow);
    UpdateWindow(hWndMain);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

LRESULT CALLBACK MainWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        RECT rc;
        GetClientRect(hWnd, &rc);

        hBtnPanel = CreateWindow(BTN_PANEL_CLASS, NULL, WS_CHILD | WS_VISIBLE,
            0, 0, rc.right, 50, hWnd, NULL, NULL, NULL);

        hDrawCanvas = CreateWindow(DRAW_CANVAS_CLASS, NULL, WS_CHILD | WS_VISIBLE | WS_BORDER,
            0, 50, rc.right, rc.bottom - 50, hWnd, NULL, NULL, NULL);
    }
                  return 0;

    case WM_SIZE: {
        RECT rc;
        GetClientRect(hWnd, &rc);
        if (hBtnPanel)
            MoveWindow(hBtnPanel, 0, 0, rc.right, 50, TRUE);
        if (hDrawCanvas)
            MoveWindow(hDrawCanvas, 0, 50, rc.right, rc.bottom - 50, TRUE);
    }
                return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProc(hWnd, msg, wParam, lParam);
    }
}
