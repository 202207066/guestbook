#pragma once

#include "resource.h"

#pragma once
#include <windows.h>
#include <vector>

enum Mode { PEN, ERASER, RECTANGLE, CIRCLE, TRI, LINE };

struct ShapeInfo {
    Mode type;
    POINT start;
    POINT end;
    COLORREF color;
    int penSize;
};

// 버튼 ID 정의
#define ID_BTN_COLOR 101
#define ID_BTN_PENSIZE 102
#define ID_BTN_ERASER 103
#define ID_BTN_ERASERSIZE 104
#define ID_BTN_RECT 105
#define ID_BTN_TRI 106
#define ID_BTN_CIRCLE 107
#define ID_BTN_LINE 108

extern Mode currMode;
extern COLORREF currColor;
extern int penSize;
extern int eraserSize;
extern std::vector<ShapeInfo> shapes;
