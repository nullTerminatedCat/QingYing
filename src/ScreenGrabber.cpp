#include "ScreenGrabber.h"

#include <QGuiApplication>
#include <QScreen>
#include <QtGui/qscreen_platform.h>

namespace ScreenGrabber {
CursorSnapshot CursorSnapshot::current()
{
    CURSORINFO ci{};
    ci.cbSize = sizeof(ci);
    if (!GetCursorInfo(&ci) || !(ci.flags & CURSOR_SHOWING)) return {};
    ICONINFO ii{};
    if (!GetIconInfo(ci.hCursor, &ii)) return {};
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    return {ci.hCursor, QPoint(ci.ptScreenPos.x - int(ii.xHotspot), ci.ptScreenPos.y - int(ii.yHotspot))};
}

void CursorSnapshot::draw(HDC dc, const QPoint& origin) const
{
    if (!handle) return;
    const QPoint pos = topLeft - origin;
    DrawIconEx(dc, pos.x(), pos.y(), handle, 0, 0, 0, nullptr, DI_NORMAL);
}

QImage grab(const QRect& r, const CursorSnapshot& cursor)
{
    if (r.isEmpty()) return {};
    HDC screen = GetDC(nullptr);
    HDC mem = CreateCompatibleDC(screen);
    BITMAPINFO bi{};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = r.width();
    bi.bmiHeader.biHeight = -r.height();
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    HBITMAP bmp = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    QImage out;
    if (bmp && bits) {
        HGDIOBJ old = SelectObject(mem, bmp);
        BitBlt(mem, 0, 0, r.width(), r.height(), screen, r.x(), r.y(), SRCCOPY | CAPTUREBLT);
        cursor.draw(mem, r.topLeft());
        GdiFlush();
        QImage view(static_cast<const uchar*>(bits), r.width(), r.height(), r.width() * 4, QImage::Format_RGB32);
        out = view.copy();
        SelectObject(mem, old);
        DeleteObject(bmp);
    }
    DeleteDC(mem);
    ReleaseDC(nullptr, screen);
    return out;
}

QRect monitorRect(QScreen* screen)
{
    if (auto* ni = screen->nativeInterface<QNativeInterface::QWindowsScreen>()) {
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(ni->handle(), &mi))
            return QRect(mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left,
                         mi.rcMonitor.bottom - mi.rcMonitor.top);
    }
    const QRect g = screen->geometry();
    const qreal d = screen->devicePixelRatio();
    return QRect(g.topLeft(), (QSizeF(g.size()) * d).toSize());
}
}
