#pragma once
#include <afxcview.h>
#include <gdiplus.h>
#include "XThumbnailDefine.h"

// CThumbnailTreeCtrl 类定义
class ThumbnailTreeCtrl : public CTreeCtrl
{
    DECLARE_DYNAMIC(ThumbnailTreeCtrl)

public:
    ThumbnailTreeCtrl();
    virtual ~ThumbnailTreeCtrl();

    // 传入屏幕坐标检测 选中的 ITEM
    HTREEITEM HitTestEx(CPoint &screenPoint);

protected:
    DECLARE_MESSAGE_MAP()
    // 处理自定义绘制通知
    afx_msg void OnCustomDraw(NMHDR* pNMHDR, LRESULT* pResult);
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);

protected:
    // 绘制第一层节点（仅文字）
    void DrawThumbnailGroupItem(NMTVCUSTOMDRAW* pNMTVCD);

    // 绘制第二层节点（缩略图+文字）
    void DrawThumbnailViewItem(NMTVCUSTOMDRAW* pNMTVCD);

    // 绘制缩略图背景
    void DrawThumbnailBackground(Gdiplus::Graphics &pGraphics, CRect& rect);

    // 绘制简图曲线...
    void DrawThumbnailLine(Gdiplus::Graphics& graphics, CRect& rect, const std::vector<XTHUMBNAIL::XPoint>& xps);

    // 绘制标题文字
    void DrawTitleText(Gdiplus::Graphics &graphics, CRect& rect, CString strText);

    // 绘制描述文字
    void DrawDescriptionText(Gdiplus::Graphics &graphics, CRect& rect, CString strText);

    //
    BOOL IsPointInCustomArea(HTREEITEM hItem, CPoint point);
public:
    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
};