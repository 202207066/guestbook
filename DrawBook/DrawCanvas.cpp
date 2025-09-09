// DrawCanvas.cpp
#include "DrawBook.h"

extern Mode currMode;
extern COLORREF currColor;
extern int penSize;
extern int eraserSize;
extern std::vector<ShapeInfo> shapes;

POINT startPt;
bool drawing = false;

// 도형 그리기 함수
void DrawShape(HDC hdc, const ShapeInfo& shape) {
    HPEN hPen = CreatePen(PS_SOLID, shape.penSize,
        shape.type == ERASER ? RGB(255, 255, 255) : shape.color);
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    switch (shape.type) {
    case RECTANGLE:
        Rectangle(hdc, shape.start.x, shape.start.y, shape.end.x, shape.end.y);
        break;
    case CIRCLE:
        Ellipse(hdc, shape.start.x, shape.start.y, shape.end.x, shape.end.y);
        break;
    case TRI: {
        POINT pts[3] = { {shape.start.x, shape.end.y},
                         {(shape.start.x + shape.end.x) / 2, shape.start.y},
                         {shape.end.x, shape.end.y} };
        Polygon(hdc, pts, 3);
        break;
    }
    case LINE:
        MoveToEx(hdc, shape.start.x, shape.start.y, NULL);
        LineTo(hdc, shape.end.x, shape.end.y);
        break;
    case PEN:
    case ERASER:
        // 자유선/지우개 구현 필요시 추가
        break;
    }
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
}

// 저장된 도형 모두 다시 그리기
void RedrawAllShapes(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);
    for (const auto& shape : shapes) {
        DrawShape(hdc, shape);
    }
    EndPaint(hWnd, &ps);
}

// 그리기 캔버스 윈도우 프로시저
LRESULT CALLBACK DrawCanvasWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_PAINT:
        RedrawAllShapes(hwnd);
        return 0;

    case WM_LBUTTONDOWN: {
        POINT pt = { LOWORD(lParam), HIWORD(lParam) };
        RECT rcDrawArea;
        GetClientRect(hwnd, &rcDrawArea);
        if (PtInRect(&rcDrawArea, pt)) {
            drawing = true;
            startPt = pt;
        }
        else {
            drawing = false;
        }
        return 0;
    }

    case WM_MOUSEMOVE: {
        if (wParam & MK_LBUTTON) {
            POINT curPt = { LOWORD(lParam), HIWORD(lParam) };
            RECT rcDrawArea;
            GetClientRect(hwnd, &rcDrawArea);

            if (PtInRect(&rcDrawArea, curPt)) {
                if (!drawing) {
                    startPt = curPt;
                    drawing = true;
                }

                HDC hdc = GetDC(hwnd);
                HPEN hPen = CreatePen(PS_SOLID,
                    currMode == ERASER ? eraserSize : penSize,
                    currMode == ERASER ? RGB(255, 255, 255) : currColor);
                HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
                MoveToEx(hdc, startPt.x, startPt.y, NULL);
                LineTo(hdc, curPt.x, curPt.y);
                SelectObject(hdc, hOldPen);
                DeleteObject(hPen);
                ReleaseDC(hwnd, hdc);

                shapes.push_back({ currMode, startPt, curPt,
                    currMode == ERASER ? RGB(255, 255, 255) : currColor,
                    currMode == ERASER ? eraserSize : penSize });
                startPt = curPt;
            }
            else {
                drawing = false;
            }
        }
        return 0;
    }

    case WM_LBUTTONUP:
        drawing = false;
        return 0;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}
