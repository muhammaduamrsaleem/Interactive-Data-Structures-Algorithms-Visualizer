// GPU (Direct2D) simple black-on-white renderer. The old GDI drawing calls are redirected here.
#pragma once
#include <d2d1.h>
#include <dwrite.h>
#include <math.h>
#pragma comment(lib, "d2d1")
#pragma comment(lib, "dwrite")
#pragma comment(lib, "gdi32")

static ID2D1Factory* gF; static IDWriteFactory* gW; static ID2D1HwndRenderTarget* g;
static ID2D1SolidColorBrush* gS;
static IDWriteTextFormat *gSans, *gMono, *gTitle, *gBody, *gSmall;
static COLORREF gFill = RGB(255,255,255); static POINT gPen; static RECT gLast; static int gLastTone;
static int gActive = 0;

// v = 0 is black, v = 1 is white
static ID2D1SolidColorBrush* Ink(float v, float a = 1) { gS->SetColor(D2D1::ColorF(v, v, v, a)); return gS; }

static void GfxBegin(HWND h) {
    if (!gF) {
        D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &gF);
        DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), (IUnknown**)&gW);
        gW->CreateTextFormat(L"Segoe UI", 0, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 15, L"en-us", &gSans);
        gW->CreateTextFormat(L"Consolas", 0, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13, L"en-us", &gMono);
        gW->CreateTextFormat(L"Segoe UI", 0, DWRITE_FONT_WEIGHT_LIGHT, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 36, L"en-us", &gTitle);
        gW->CreateTextFormat(L"Segoe UI", 0, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 16, L"en-us", &gBody);
        gW->CreateTextFormat(L"Segoe UI", 0, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 13, L"en-us", &gSmall);
    }
    RECT r; GetClientRect(h, &r); D2D1_SIZE_U sz = D2D1::SizeU(r.right, r.bottom);
    if (!g) {
        gF->CreateHwndRenderTarget(D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(), 96, 96),
                                   D2D1::HwndRenderTargetProperties(h, sz), &g);
        g->CreateSolidColorBrush(D2D1::ColorF(0,0,0), &gS);
    }
    if (g->GetPixelSize().width != sz.width || g->GetPixelSize().height != sz.height) g->Resize(sz);
    g->BeginDraw(); g->Clear(D2D1::ColorF(1, 1, 1));
}
static void GfxEnd() {
    if (g->EndDraw() == D2DERR_RECREATE_TARGET) { gS->Release(); g->Release(); g = 0; }
}
// 0 = normal (white), 1 = visited/front (light grey), 2 = highlighted (black)
static int Tone(COLORREF c) {
    if (c == RGB(255,215,0) || c == RGB(255,193,7)) return 2;
    return c == RGB(144,238,144) ? 1 : 0;
}
static void Shape(int l, int t, int r, int b, bool round) {
    int tone = Tone(gFill); bool empty = gFill == RGB(240,244,248);
    float rad = round ? (r - l) / 2.f : 5.f;
    D2D1_ROUNDED_RECT q = D2D1::RoundedRect(D2D1::RectF((float)l, (float)t, (float)r, (float)b), rad, rad);
    g->FillRoundedRectangle(q, Ink(tone == 2 ? 0.f : tone == 1 ? .82f : empty ? .96f : 1.f));
    g->DrawRoundedRectangle(q, Ink(0, empty ? .3f : 1.f), 1.5f);
    SetRect(&gLast, l, t, r, b); gLastTone = tone;
}
static void Line(int x, int y) {
    D2D1_POINT_2F a = D2D1::Point2F((float)gPen.x, (float)gPen.y), b = D2D1::Point2F((float)x, (float)y);
    g->DrawLine(a, b, Ink(0), 1.6f);
    gPen.x = x; gPen.y = y;
}
static void Text(const char* s, int n, float l, float t, float r, float b, bool center, float v) {
    wchar_t w[256]; int len = MultiByteToWideChar(CP_ACP, 0, s, n, w, 256);
    IDWriteTextFormat* f = (l >= 880 && t < 600 && t > 140) ? gMono : gSans;
    f->SetTextAlignment(center ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
    f->SetParagraphAlignment(center ? DWRITE_PARAGRAPH_ALIGNMENT_CENTER : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    g->DrawText(w, len, f, D2D1::RectF(l, t, r, b), Ink(v));
}
// Home page text: style 0 = big title, 1 = body, 2 = bold heading, 3 = small.
// v = ink strength (1 = black, lower = greyer). Wraps inside the rectangle.
static void Para(const char* s, float l, float t, float r, float b, int style, float v, bool center = false) {
    wchar_t w[512]; int len = MultiByteToWideChar(CP_ACP, 0, s, -1, w, 512) - 1;
    IDWriteTextFormat* f = style == 0 ? gTitle : style == 1 ? gBody : style == 2 ? gSans : gSmall;
    f->SetTextAlignment(center ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_LEADING);
    f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    g->DrawText(w, len, f, D2D1::RectF(l, t, r, b), Ink(1.f - v));
}
static void Label(int x, int y, const char* s, int n) {   // n is ignored: uses the real length
    Text(s, (int)strlen(s), (float)x, (float)y - 2, x + 600.f, y + 24.f, false, 0.f);
}
static void Boxed(const char* s, RECT* r) {
    bool inside = r->left == gLast.left && r->top == gLast.top && r->right == gLast.right;
    Text(s, (int)strlen(s), (float)r->left, (float)r->top, (float)r->right, (float)r->bottom, true, inside && gLastTone == 2 ? 1.f : 0.f);
}
// flat panel: grey level comes from the colour that was asked for (white = 255, light grey = 235...)
static void PanelC(const RECT* r, COLORREF c) {
    D2D1_RECT_F q = D2D1::RectF((float)r->left, (float)r->top, (float)r->right, (float)r->bottom);
    g->FillRectangle(q, Ink(GetRValue(c) / 255.f)); g->DrawRectangle(q, Ink(0, .25f), 1);
}
static void Panel(const RECT* r) { PanelC(r, RGB(255,255,255)); }
static void DrawButton(DRAWITEMSTRUCT* d) {
    bool on = (int)d->CtlID == 100 + gActive, down = (d->itemState & ODS_SELECTED) != 0;
    bool dark = on || down;
    HBRUSH b = CreateSolidBrush(dark ? RGB(0,0,0) : RGB(255,255,255));
    FillRect(d->hDC, &d->rcItem, b); DeleteObject(b);
    FrameRect(d->hDC, &d->rcItem, (HBRUSH)GetStockObject(BLACK_BRUSH));
    char s[64]; GetWindowTextA(d->hwndItem, s, 64);
    SetBkMode(d->hDC, TRANSPARENT); SetTextColor(d->hDC, dark ? RGB(255,255,255) : RGB(0,0,0));
    SelectObject(d->hDC, GetStockObject(DEFAULT_GUI_FONT));
    DrawTextA(d->hDC, s, -1, &d->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
static LRESULT CtlColor(WPARAM w) {
    SetTextColor((HDC)w, RGB(0,0,0)); SetBkColor((HDC)w, RGB(255,255,255));
    return (LRESULT)GetStockObject(WHITE_BRUSH);
}

#define CreateSolidBrush(c) ((HBRUSH)(UINT_PTR)((c) + 1))
#define SelectObject(h, b) ((HGDIOBJ)(UINT_PTR)(gFill = (COLORREF)((UINT_PTR)(b) ? (UINT_PTR)(b) - 1 : 0xFFFFFF), 0))
#define DeleteObject(b) ((void)0)
#define Rectangle(h, l, t, r, b) Shape(l, t, r, b, false)
#define Ellipse(h, l, t, r, b) Shape(l, t, r, b, true)
#define MoveToEx(h, px, py, p) (gPen.x = (px), gPen.y = (py))
#define LineTo(h, x, y) Line(x, y)
#define TextOutA(h, x, y, s, n) Label(x, y, s, n)
#define DrawTextA(h, s, n, r, f) Boxed(s, r)
#define FillRect(h, r, b) PanelC(r, (COLORREF)((UINT_PTR)(b) - 1))
#define SetTextColor(h, c) ((void)0)
#define SetBkMode(h, m) ((void)0)
