#pragma once
#include <QImage>
#include <QRect>
#include <windows.h>

class QScreen;

namespace ScreenGrabber {
// 同一次截图的所有显示器共用一份指针位置，避免移动时重复捕获。
struct CursorSnapshot {
    HCURSOR handle = nullptr; // 系统持有，仅在本次抓取时使用
    QPoint topLeft;           // 虚拟桌面物理坐标，已扣除热点偏移

    static CursorSnapshot current();
    void draw(HDC dc, const QPoint& origin) const;
};

// 以物理像素抓取桌面区域（GDI BitBlt，含分层窗口）
QImage grab(const QRect& physicalRect, const CursorSnapshot& cursor = {});
// 显示器的物理像素矩形
QRect monitorRect(QScreen* screen);
}
