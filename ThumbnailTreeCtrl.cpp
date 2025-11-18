#include "pch.h"
#include "ThumbnailTreeCtrl.h"
#include "XThumbnailDrawApi.h"
#include "ThumbnailManager.h"

IMPLEMENT_DYNAMIC(ThumbnailTreeCtrl, CTreeCtrl)

ThumbnailTreeCtrl::ThumbnailTreeCtrl()
{
}

ThumbnailTreeCtrl::~ThumbnailTreeCtrl()
{
}

BEGIN_MESSAGE_MAP(ThumbnailTreeCtrl, CTreeCtrl)
    ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, &ThumbnailTreeCtrl::OnCustomDraw)
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()

void ThumbnailTreeCtrl::OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult)
{
    NMTVCUSTOMDRAW* pNMTVCD = reinterpret_cast<NMTVCUSTOMDRAW*>(pNMHDR);
    *pResult = CDRF_DODEFAULT;

    switch (pNMTVCD->nmcd.dwDrawStage)
    {
    case CDDS_PREPAINT:
        *pResult = CDRF_NOTIFYITEMDRAW;
        break;

    case CDDS_ITEMPREPAINT:
    {
        HTREEITEM hItem = (HTREEITEM)pNMTVCD->nmcd.dwItemSpec;
        HTREEITEM hParent = GetParentItem(hItem);

        if (hParent == NULL)
        {
            // 第一层节点
            DrawThumbnailGroupItem(pNMTVCD);
        }
        else
        {
            // 第二层节点
            DrawThumbnailViewItem(pNMTVCD);
        }
        *pResult = CDRF_SKIPDEFAULT;
        break;
    }
    }
}

void ThumbnailTreeCtrl::DrawThumbnailGroupItem(NMTVCUSTOMDRAW* pNMTVCD)
{
    CDC* pDC = CDC::FromHandle(pNMTVCD->nmcd.hdc);
    CRect rcItem;
    GetItemRect((HTREEITEM)pNMTVCD->nmcd.dwItemSpec, &rcItem, TRUE);

    // 扩展到 tree 的右边界。
    CRect rcClient;
    GetClientRect(&rcClient);
    rcItem.left = 0;
    rcItem.right = rcClient.right;  // 扩展到控件右边界

     // 获取项目文本
    HTREEITEM hCurrentItem = (HTREEITEM)pNMTVCD->nmcd.dwItemSpec;
    CString strText = GetItemText(hCurrentItem);

    // 设置更明显的背景色
    COLORREF clrText = RGB(50, 50, 50);      // 深灰色文字
    COLORREF clrBkgnd = RGB(235, 240, 245);  // 浅蓝灰色背景，更明显

     // 使用GDI+绘制
    Gdiplus::Graphics graphics(pDC->GetSafeHdc());
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

#if 1
    UINT uState = GetItemState(hCurrentItem, TVIS_SELECTED);
    if (uState & TVIS_SELECTED)
#else
    // 这种判断方式 失去焦点后 就无效了...
    if (pNMTVCD->nmcd.uItemState & CDIS_SELECTED)
#endif
    {
        clrText = RGB(255, 255, 255);     // 白色文字
        clrBkgnd = RGB(0, 120, 215);      // 蓝色高亮

        // 绘制背景色
        Gdiplus::SolidBrush backBrush(Gdiplus::Color(0x80, GetRValue(clrBkgnd), GetGValue(clrBkgnd), GetBValue(clrBkgnd)));
        graphics.FillRectangle(&backBrush, rcItem.left, rcItem.top, rcItem.Width(), rcItem.Height());
    }
    else
    {
        // 非选中状态使用更明显的渐变背景
        Gdiplus::LinearGradientBrush backBrush(
            Gdiplus::Point(rcItem.left, rcItem.top),
            Gdiplus::Point(rcItem.left, rcItem.bottom),
            Gdiplus::Color(255, 245, 248, 252),  // 更亮的顶部
            Gdiplus::Color(255, 225, 232, 240)   // 更暗的底部，增加对比度
        );
        graphics.FillRectangle(&backBrush, rcItem.left, rcItem.top, rcItem.Width(), rcItem.Height());

        // 添加细边框增强层次感
        Gdiplus::Pen borderPen(Gdiplus::Color(255, 210, 220, 230), 1.0f);
        graphics.DrawRectangle(&borderPen, rcItem.left, rcItem.top, rcItem.Width() - 1, rcItem.Height() - 1);
    }

    // 设置字体为默认字体
    static Gdiplus::Font fontGroup(L"Microsoft YaHei", 12, Gdiplus::FontStyleRegular, Gdiplus::UnitPoint);

    // 计算文本位置
    CRect rcText(rcItem);
    rcText.left += 2; // 左边留点空隙

    // 绘制文本
    Gdiplus::SolidBrush textBrush(Gdiplus::Color(GetRValue(clrText), GetGValue(clrText), GetBValue(clrText)));
    Gdiplus::StringFormat format;
    format.SetAlignment(Gdiplus::StringAlignmentNear);
    format.SetLineAlignment(Gdiplus::StringAlignmentCenter);

    CStringW strTextW(strText);
    graphics.DrawString(strTextW, strTextW.GetLength(), &fontGroup, 
                        Gdiplus::RectF(rcText.left, rcText.top, rcText.Width(), rcText.Height()), 
                        &format, &textBrush);
}

void ThumbnailTreeCtrl::DrawThumbnailViewItem(NMTVCUSTOMDRAW* pNMTVCD)
{
    CDC* pDC = CDC::FromHandle(pNMTVCD->nmcd.hdc);
    CRect rcItem;
    GetItemRect((HTREEITEM)pNMTVCD->nmcd.dwItemSpec, &rcItem, TRUE);

    // 扩展到 tree 的右边界
    CRect rcClient;
    GetClientRect(&rcClient);
    rcItem.left = 0;
    rcItem.right = rcClient.right;

    // ========== 创建内存DC进行双缓冲绘制 ==========
    CDC memDC;
    CBitmap memBitmap;
    CBitmap* pOldBitmap = NULL;
    CRect rcMemDC(0, 0, rcItem.Width(), rcItem.Height());   // 内存 DC 矩形..

    // 创建兼容的内存DC和位图
    memDC.CreateCompatibleDC(pDC);
    memBitmap.CreateCompatibleBitmap(pDC, rcMemDC.Width(), rcMemDC.Height());
    pOldBitmap = memDC.SelectObject(&memBitmap);
    

    // 在内存DC上使用背景色填充整个区域
    COLORREF clrDefaultBkgnd = GetSysColor(COLOR_WINDOW);
    memDC.FillSolidRect(0, 0, rcMemDC.Width(), rcMemDC.Height(), clrDefaultBkgnd);

    HTREEITEM hCurrentItem = (HTREEITEM)pNMTVCD->nmcd.dwItemSpec;
    if (hCurrentItem == nullptr)
    {
        if (pOldBitmap)
        {
            memDC.SelectObject(pOldBitmap);
        } 
        return;
    }

    XTHUMBNAIL::XThumbnailId idx = (XTHUMBNAIL::XThumbnailId)GetItemData(hCurrentItem);
    const XTHUMBNAIL::XThumbnail* lpThumbnail = ThumbnailManager::GetInstance()->GetThumbnail(idx);

    if (lpThumbnail == nullptr)
    {
        if (pOldBitmap) 
        {
            memDC.SelectObject(pOldBitmap);
        } 
        return;
    }

    // 分离标题和描述
    CString strTitle, strDescription;
    strTitle.Format(_T("Code: %u"), lpThumbnail->idx);
    strDescription = lpThumbnail->description;
    if (strDescription.IsEmpty())
    {
        strDescription = _T("没有简图描述");
    }

    // 设置背景颜色
    byte clrAlpha = 0xff;
    COLORREF clrBkgnd = pNMTVCD->clrTextBk;

    UINT uState = GetItemState(hCurrentItem, TVIS_SELECTED);
    if (uState & TVIS_SELECTED)
    {
        clrAlpha = 0x40;
        clrBkgnd = GetSysColor(COLOR_HIGHLIGHT);
    }

    // ========== 在内存DC上使用GDI+绘制 ==========
    Gdiplus::Graphics graphics(memDC.GetSafeHdc());
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

    // 在内存DC中使用相对坐标绘制背景
    Gdiplus::SolidBrush backBrush(Gdiplus::Color(clrAlpha, GetRValue(clrBkgnd), GetGValue(clrBkgnd), GetBValue(clrBkgnd)));
    graphics.FillRectangle(&backBrush, rcMemDC.left, rcMemDC.top, rcMemDC.Width(), rcMemDC.Height());

    // 计算相对于内存DC的绘制区域
    CRect coreArea(rcMemDC);
    coreArea.InflateRect(0, -5);

    // 绘制缩略图区域
    CRect rcThumbnail(coreArea);
    rcThumbnail.left += 20;
    rcThumbnail.right = rcThumbnail.left + 120;

    // 绘制简图...
    rcThumbnail.InflateRect(0, -5);
    DrawThumbnailLine(graphics, rcThumbnail, lpThumbnail->points);

    // 绘制文本区域
    CRect rcText(coreArea);
    rcText.left = rcThumbnail.right + 10;

    // 绘制标题
    DrawTitleText(graphics, rcText, strTitle);

    // 绘制描述
    DrawDescriptionText(graphics, rcText, strDescription);

    // 将内存DC内容一次性绘制到屏幕DC
    pDC->BitBlt(rcItem.left, rcItem.top, rcItem.Width(), rcItem.Height(), &memDC, 0, 0, SRCCOPY);

    // ========== 清理资源 ==========
    if (pOldBitmap)
    {
        memDC.SelectObject(pOldBitmap);
        memBitmap.DeleteObject();
    }
    memDC.DeleteDC();
#if 0
    CDC* pDC = CDC::FromHandle(pNMTVCD->nmcd.hdc);

    CRect rcItem;
    GetItemRect((HTREEITEM)pNMTVCD->nmcd.dwItemSpec, &rcItem, TRUE);

    // 扩展到 tree 的右边界。
    CRect rcClient;
    GetClientRect(&rcClient);    
    rcItem.right = rcClient.right;  // 扩展到控件右边界

    CRect clearRect(rcItem);
    clearRect.left = 0;

    // 使用背景色先填充整个区域，清除可能的默认绘制
    COLORREF clrDefaultBkgnd = GetSysColor(COLOR_WINDOW);
    pDC->FillSolidRect(clearRect, clrDefaultBkgnd);

    // 
    HTREEITEM hCurrentItem = (HTREEITEM)pNMTVCD->nmcd.dwItemSpec;
    if (hCurrentItem == nullptr)
    {
        return;
    }

    XTHUMBNAIL::XThumbnailId idx = (XTHUMBNAIL::XThumbnailId)GetItemData(hCurrentItem);
    const XTHUMBNAIL::XThumbnail *lpThumbnail = ThumbnailManager::GetInstance()->GetThumbnail(idx);

    if (lpThumbnail == nullptr)
    {
        return;
    }

    // 分离标题和描述
    CString strTitle, strDescription;
    strTitle.Format(_T("Code: %u"), lpThumbnail->idx);
    strDescription = lpThumbnail->description;
    if (strDescription.IsEmpty())
    {
        strDescription = _T("没有简图描述");
    }

    // 设置背景颜色
    byte clrAlpha = 0xff;
    COLORREF clrBkgnd = pNMTVCD->clrTextBk;
#if 1
    UINT uState = GetItemState(hCurrentItem, TVIS_SELECTED);
    if (uState & TVIS_SELECTED)
#else
    // 此方法 在 组件失去焦点后无法检测出 是否选中状态..
    if (pNMTVCD->nmcd.uItemState & CDIS_SELECTED)
#endif
    {
        clrAlpha = 0x40;
        clrBkgnd = GetSysColor(COLOR_HIGHLIGHT); // 活动选择
    }

    // 使用GDI+绘制
    Gdiplus::Graphics graphics(pDC->GetSafeHdc());
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAlias);

    // 填充整个项的背景
    CRect backRect(rcItem);
    backRect.left = 0;
    Gdiplus::SolidBrush backBrush(Gdiplus::Color(clrAlpha, GetRValue(clrBkgnd), GetGValue(clrBkgnd), GetBValue(clrBkgnd)));
    graphics.FillRectangle(&backBrush, backRect.left, backRect.top, backRect.Width(), backRect.Height());

    CRect coreArea(rcItem);
    coreArea.InflateRect(0, -5);

    // 绘制缩略图区域
    CRect rcThumbnail(coreArea);
    rcThumbnail.right = rcThumbnail.left + 120; // 缩略图宽度100像素
    // DrawThumbnailBackground(graphics, rcThumbnail);

    // 绘制简图...
    rcThumbnail.InflateRect(0, -5);
    DrawThumbnailLine(graphics, rcThumbnail, lpThumbnail->points);

    // 绘制文本区域
    CRect rcText(coreArea);
    rcText.left = rcThumbnail.right + 10; // 缩略图右边留10像素空隙

    // 绘制标题
    DrawTitleText(graphics, rcText, strTitle);

    // 绘制描述
    DrawDescriptionText(graphics, rcText, strDescription);
#endif
}

void ThumbnailTreeCtrl::DrawThumbnailBackground(Gdiplus::Graphics& graphics, CRect& rect)
{
    // 绘制带圆角的矩形背景
    Gdiplus::Color clrFill(230, 230, 230); // 浅灰色背景
    if (GetItemState((HTREEITEM)GetCurrentMessage()->lParam, TVIS_SELECTED) & TVIS_SELECTED)
    {
        clrFill = Gdiplus::Color(200, 200, 255); // 选中时浅蓝色背景
    }

    Gdiplus::SolidBrush brush(clrFill);
    Gdiplus::Pen pen(Gdiplus::Color(180, 180, 180), 1.0f);

    graphics.FillRectangle(&brush, rect.left, rect.top, rect.Width(), rect.Height());
    graphics.DrawRectangle(&pen, rect.left, rect.top, rect.Width(), rect.Height());
}

void ThumbnailTreeCtrl::DrawThumbnailLine(Gdiplus::Graphics& graphics, CRect& rect, const std::vector<XTHUMBNAIL::XPoint> &xps)
{
    std::vector<Gdiplus::Point> points = scaleToRectangle(xps, rect);

    Gdiplus::Pen pen(Gdiplus::Color(0xFF, 0x80, 0x80, 0x80), 2.0f);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    if (!points.empty())
    {
        graphics.DrawLines(&pen, points.data(), static_cast<INT>(points.size()));
    }
}

void ThumbnailTreeCtrl::DrawTitleText(Gdiplus::Graphics& graphics, CRect& rect, CString strText)
{
    if (strText.IsEmpty())
    {
        return;
    }

    // 创建大字体
    static Gdiplus::Font fontTitle(L"Microsoft YaHei", 8, Gdiplus::FontStyleRegular, Gdiplus::UnitPoint);
    
    // 设置文本颜色
    Gdiplus::Color clrText(0, 0, 0); // 黑色
    if (GetItemState((HTREEITEM)GetCurrentMessage()->lParam, TVIS_SELECTED) & TVIS_SELECTED)
    {
        clrText = Gdiplus::Color(255, 255, 255); // 选中时白色
    }

    // 绘制标题
    Gdiplus::SolidBrush textBrush(clrText);
    Gdiplus::StringFormat format;
    format.SetAlignment(Gdiplus::StringAlignmentNear);
    format.SetLineAlignment(Gdiplus::StringAlignmentNear);
    format.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
    format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);

    // 计算文本高度
    Gdiplus::RectF layoutRect(0, 0, rect.Width(), rect.Height());
    Gdiplus::RectF boundingBox;
    CStringW strTextW(strText);
    graphics.MeasureString(strTextW, strTextW.GetLength(), &fontTitle, layoutRect, &boundingBox);
    int height = static_cast<int>(boundingBox.Height);

    graphics.DrawString(strTextW, strTextW.GetLength(),&fontTitle,
                        Gdiplus::RectF(rect.left, rect.top, rect.Width(), rect.Height()),
                        &format, &textBrush);

    // 缩小矩形范围 到 留白区域...
    constexpr static int font_vertical_space = 2;
    rect.top += (height + font_vertical_space);
}

void ThumbnailTreeCtrl::DrawDescriptionText(Gdiplus::Graphics &graphics, CRect& rect, CString strText)
{
    if (strText.IsEmpty())
    {
        return;
    }

    // 创建小字体
    static Gdiplus::Font fontDesc(L"Microsoft YaHei", 8, Gdiplus::FontStyleRegular, Gdiplus::UnitPoint);

    // 设置文本颜色
    Gdiplus::Color clrText(100, 100, 100); // 灰色
    if (GetItemState((HTREEITEM)GetCurrentMessage()->lParam, TVIS_SELECTED) & TVIS_SELECTED)
    {
        clrText = Gdiplus::Color(220, 220, 220); // 选中时浅灰色
    }

    // 绘制描述
    Gdiplus::SolidBrush textBrush(clrText);
    Gdiplus::StringFormat format;
    format.SetAlignment(Gdiplus::StringAlignmentNear);
    format.SetLineAlignment(Gdiplus::StringAlignmentNear);
    format.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);

    CStringW strTextW(strText);
    graphics.DrawString(strTextW, strTextW.GetLength(), &fontDesc,
                        Gdiplus::RectF(rect.left, rect.top, rect.Width(), rect.Height()),
                        &format, &textBrush);
}
/*
BOOL ThumbnailTreeCtrl::IsPointInCustomArea(HTREEITEM hItem, CPoint point)
{
    CRect itemRect;
    GetItemRect(hItem, &itemRect, FALSE);

    // 根据你的自绘逻辑计算自定义区域
    CRect customRect = itemRect;
    customRect.left += 50;  // 示例：从第50像素开始
    customRect.right = customRect.left + 400; // 宽度100像素

    return customRect.PtInRect(point);
}
*/

HTREEITEM ThumbnailTreeCtrl::HitTestEx(CPoint& clientPoint)
{
    UINT flags = 0;
    HTREEITEM hItem = HitTest(clientPoint, &flags);
    if (hItem != NULL && (flags & (TVHT_ONITEM | TVHT_ONITEMRIGHT)))
    {
        /*
        if (IsPointInCustomArea(hItem, clientPoint))
        {
            // 自定义区域点击处理
            return hItem;
        }
        */
        return hItem;
    }

    return nullptr;
}

void ThumbnailTreeCtrl::OnLButtonDown(UINT nFlags, CPoint point)
{
    // TODO: 在此添加消息处理程序代码和/或调用默认值
    HTREEITEM hItem = HitTestEx(point);
    if (hItem != nullptr)
    {
        SelectItem(hItem);
    }

    CTreeCtrl::OnLButtonDown(nFlags, point);
}


void ThumbnailTreeCtrl::OnLButtonDblClk(UINT nFlags, CPoint point)
{
    // TODO: 在此添加消息处理程序代码和/或调用默认值
    HTREEITEM hItem = HitTestEx(point);
    if (hItem != nullptr)
    {
        Expand(hItem, TVE_TOGGLE);
    }

    // CTreeCtrl::OnLButtonDblClk(nFlags, point);
}
