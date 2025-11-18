#include "pch.h"
#include "ThumbnailListCtrl.h"
#include "XThumbnailDrawApi.h"

// 实现文件
IMPLEMENT_DYNAMIC(ThumbnailListCtrl, CListBox)

BEGIN_MESSAGE_MAP(ThumbnailListCtrl, CListBox)
    ON_WM_DRAWITEM_REFLECT()
END_MESSAGE_MAP()


ThumbnailListCtrl::ThumbnailListCtrl()
{
    // 初始化GDI+
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    Gdiplus::GdiplusStartup(&m_GdiPlusToken, &gdiplusStartupInput, NULL);
}

ThumbnailListCtrl::~ThumbnailListCtrl()
{
    ResetContent();

    // 清理GDI+
    Gdiplus::GdiplusShutdown(m_GdiPlusToken);
}

void ThumbnailListCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{
    ASSERT(lpDrawItemStruct->CtlType == ODT_LISTBOX);

    XThumbnail* pData = (XThumbnail*)GetItemDataPtr(lpDrawItemStruct->itemID);
    if (pData == (XThumbnail*)-1 || pData == nullptr)
    {
        return; // 无数据时跳过
    }
    CString strDescription;
    strDescription.Format(_T("%u"), pData->idx);
    
    // GDI+
    // 创建内存DC
    CDC memDC;
    CBitmap memBitmap;
    CRect rect(lpDrawItemStruct->rcItem);

    CDC* pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
    memDC.CreateCompatibleDC(pDC);
    memBitmap.CreateCompatibleBitmap(pDC, rect.Width(), rect.Height());
    CBitmap* pOldBitmap = memDC.SelectObject(&memBitmap);


    // 在内存DC上绘制
    {
        // 创建Graphics对象
        Gdiplus::Graphics graphics(memDC);
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

        // 保存原始颜色
        COLORREF crOldTextColor = ::GetTextColor(lpDrawItemStruct->hDC);
        COLORREF crOldBkColor = ::GetBkColor(lpDrawItemStruct->hDC);

        // 绘制背景色
        memDC.FillSolidRect(0, 0, rect.Width(), rect.Height(), crOldBkColor);
        
        // 定义常量
        constexpr int margin = 10;
        constexpr int textMargin = 5;

        // 核心区域
        RECT coreRect = lpDrawItemStruct->rcItem;
        ::OffsetRect(&coreRect, -rect.left, -rect.top); // 转换为内存DC坐标
        ::InflateRect(&coreRect, -margin, -margin);

        // 计算文字区域
        Gdiplus::Font font(lpDrawItemStruct->hDC);
        Gdiplus::StringFormat format;
        format.SetAlignment(Gdiplus::StringAlignmentCenter);

        Gdiplus::RectF textBounds;
        graphics.MeasureString(strDescription, strDescription.GetLength(), &font,
            Gdiplus::RectF(0, 0, static_cast<Gdiplus::REAL>(coreRect.right - coreRect.left), FLT_MAX),
            &format, &textBounds);

        int nTextAreaHeight = static_cast<int>(textBounds.Height) + 2 * textMargin;
        coreRect.bottom -= nTextAreaHeight;

        // 绘制选中背景
        if (lpDrawItemStruct->itemState & ODS_SELECTED)
        {
            Gdiplus::SolidBrush highlightBrush(Gdiplus::Color::MakeARGB(0x80, 0xA7, 0xC7, 0xE7));
            graphics.FillRectangle(&highlightBrush,
                coreRect.left, coreRect.top,
                coreRect.right - coreRect.left,
                coreRect.bottom - coreRect.top);
        }

        // 绘制图形
        constexpr int thumbnailMargin = 20;
        RECT thumnailRect = coreRect;
        ::InflateRect(&thumnailRect, -thumbnailMargin, -thumbnailMargin);
        std::vector<Gdiplus::Point> points = scaleToRectangle(pData->points, thumnailRect);

        // 创建抗锯齿画笔
        Gdiplus::Pen pen(Gdiplus::Color(255, 0xC2, 0x18, 0x07), 3.0f);
        pen.SetLineJoin(Gdiplus::LineJoinRound);

        // 绘制折线
        if (!points.empty()) {
            graphics.DrawLines(&pen, points.data(), static_cast<INT>(points.size()));
        }

        // 绘制文本
        Gdiplus::RectF textArea(
            static_cast<Gdiplus::REAL>(coreRect.left),
            static_cast<Gdiplus::REAL>(coreRect.bottom),
            static_cast<Gdiplus::REAL>(coreRect.right - coreRect.left),
            static_cast<Gdiplus::REAL>(nTextAreaHeight)
        );

        Gdiplus::SolidBrush textBrush(Gdiplus::Color::MakeARGB(255,
            GetRValue(crOldTextColor),
            GetGValue(crOldTextColor),
            GetBValue(crOldTextColor)));

        graphics.DrawString(strDescription, -1, &font, textArea, &format, &textBrush);
    }

    // 将内存DC内容复制到屏幕DC
    pDC->BitBlt(rect.left, rect.top, rect.Width(), rect.Height(), &memDC, 0, 0, SRCCOPY);

    // 清理资源
    memDC.SelectObject(pOldBitmap);
    memBitmap.DeleteObject();
    memDC.DeleteDC();
}

void ThumbnailListCtrl::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
{
	// 固定高度。。。
	lpMeasureItemStruct->itemHeight = 100;
}

void ThumbnailListCtrl::SetDataProvider(std::vector<XThumbnail> &thumbnails)
{
    ResetContent();
   
    int nIndex = 0;
    for (auto& x : thumbnails)
    {
        nIndex = AddString(_T(""));
        xlog("%d", nIndex);
        // 分配内存并存储数据
        XThumbnail *data = new XThumbnail();
        *data = x;
        // 添加到ListBox
        SetItemDataPtr(nIndex, data);
    }
    Invalidate();
}

// 重写销毁时清理内存
void ThumbnailListCtrl::ResetContent()
{
    // 释放所有自定义数据
    for (int i = 0; i < GetCount(); i++) 
    {
        XThumbnail* pData = (XThumbnail*)GetItemDataPtr(i);
        if (pData != (XThumbnail*)-1)
        {
            delete pData;
            pData = nullptr;
        }
    }
    CListBox::ResetContent();
}

void ThumbnailListCtrl::PreSubclassWindow()
{
    // TODO: 在此添加专用代码和/或调用基类

    CListBox::PreSubclassWindow();

    // 确保设置正确的样式
    DWORD dwStyle = GetStyle();
    if (!(dwStyle & (LBS_OWNERDRAWVARIABLE | LBS_OWNERDRAWFIXED)))
    {
        ModifyStyle(0, LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOTIFY | WS_VSCROLL | LBS_NOINTEGRALHEIGHT);
    }

    SetItemHeight(0, 200); // 设置项目高度
}