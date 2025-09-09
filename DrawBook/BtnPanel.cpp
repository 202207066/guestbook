#include "DrawBook.h"

extern Mode currMode;
extern COLORREF currColor;
extern int penSize;
extern int eraserSize;

LRESULT CALLBACK BtnPanelWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static HWND btns[8];
    switch (msg) {
    case WM_CREATE:
        btns[0] = CreateWindow(L"button", L"색상", WS_CHILD | WS_VISIBLE, 10, 10, 60, 30,
            hwnd, (HMENU)ID_BTN_COLOR, NULL, NULL);
        btns[1] = CreateWindow(L"button", L"펜굵기", WS_CHILD | WS_VISIBLE, 80, 10, 60, 30,
            hwnd, (HMENU)ID_BTN_PENSIZE, NULL, NULL);
        btns[2] = CreateWindow(L"button", L"지우개", WS_CHILD | WS_VISIBLE, 150, 10, 60, 30,
            hwnd, (HMENU)ID_BTN_ERASER, NULL, NULL);
        btns[3] = CreateWindow(L"button", L"지우개굵기", WS_CHILD | WS_VISIBLE, 220, 10, 80, 30,
            hwnd, (HMENU)ID_BTN_ERASERSIZE, NULL, NULL);
        btns[4] = CreateWindow(L"button", L"사각형", WS_CHILD | WS_VISIBLE, 310, 10, 60, 30,
            hwnd, (HMENU)ID_BTN_RECT, NULL, NULL);
        btns[5] = CreateWindow(L"button", L"삼각형", WS_CHILD | WS_VISIBLE, 380, 10, 60, 30,
            hwnd, (HMENU)ID_BTN_TRI, NULL, NULL);
        btns[6] = CreateWindow(L"button", L"원", WS_CHILD | WS_VISIBLE, 450, 10, 60, 30,
            hwnd, (HMENU)ID_BTN_CIRCLE, NULL, NULL);
        btns[7] = CreateWindow(L"button", L"직선", WS_CHILD | WS_VISIBLE, 520, 10, 60, 30,
            hwnd, (HMENU)ID_BTN_LINE, NULL, NULL);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_BTN_COLOR: {
            CHOOSECOLOR cc = { sizeof(cc) };
            static COLORREF custColors[16] = { 0 };
            cc.Flags = CC_ANYCOLOR | CC_RGBINIT | CC_FULLOPEN;
            cc.lpCustColors = custColors;
            cc.hwndOwner = hwnd;
            cc.rgbResult = currColor;
            if (ChooseColor(&cc))
                currColor = cc.rgbResult;
            currMode = PEN;
        } break;
        case ID_BTN_PENSIZE: {
            // 메시지박스 대신 사용자 입력 대화상자 필요. 임시로 8 고정
            penSize = 8;
            currMode = PEN;
        } break;
        case ID_BTN_ERASERSIZE:
            eraserSize = MessageBox(hwnd, L"지우개 크기를 40(크게)로 변경합니다.", L"확인", MB_OKCANCEL) == IDOK ? 40 : 20;
            currMode = ERASER;
            break;
        case ID_BTN_ERASER:
            currMode = ERASER;
            break;
        case ID_BTN_RECT:
            currMode = RECTANGLE;
            break;
        case ID_BTN_TRI:
            currMode = TRI;
            break;
        case ID_BTN_CIRCLE:
            currMode = CIRCLE;
            break;
        case ID_BTN_LINE:
            currMode = LINE;
            break;
        }
        return 0;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}
