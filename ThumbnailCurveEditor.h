// CurveEditor.h
#pragma once
#include "XThumbnailDefine.h"
#include <gdiplus.h>

#define WM_THUMBNAIL_POINT_CHANGE   (WM_USER + 1010)
#define WM_THUMBNAIL_POINT_MOVING   (WM_USER + 1011)

class ThumbnailCurveEditor : public CWnd
{
    DECLARE_DYNAMIC(ThumbnailCurveEditor)
public:
    ThumbnailCurveEditor();
    virtual ~ThumbnailCurveEditor();

    // 创建控件
    BOOL Create(const CRect& rect, CWnd* pParentWnd, UINT nID);

    // 曲线操作接口
    //void AddPoint(int x, int y);
    void ClearPoints();

    // 设置多线段的 点.
    void SetThumbnail(const XTHUMBNAIL::XThumbnail* thumbnail);
    
    // 获取 当前简图属性..
    LPCTSTR GetDescription();
    std::vector<XTHUMBNAIL::XPoint>& GetPoints();

    // 获取具体的某一个点.
    XTHUMBNAIL::XPoint* GetPoint(const size_t index);

    // 设置某一个点.
    void SetPoint(size_t index, const XTHUMBNAIL::XPoint* p);

    // 设置 点 参数（计算方式） 并返回新的计算方式下 点的 横/纵 轴 的数值
    bool SetPointParameter(int32_t &x, int32_t &y, const size_t index, const uint8_t position, const uint8_t unit);

    // 设置标准化处理后的数值..
    bool SetPointNormalValue(const int32_t val, const XTHUMBNAIL::XAXIS axis);

    // 
    void GetClientDrawRect(CRect &drawRect);

protected:
    enum DRAGGING_MODE {
        NONE = 0,
        MOVE_POINT,
        MOVE_PLANE
    };

    // 原始的 归一化的点.
    CString m_strDescription;
    std::vector<XTHUMBNAIL::XPoint> m_vecOriPoints;

    // 转换程坐标值的点.
    std::vector<Gdiplus::Point> m_vecGdiPoints;
    DRAGGING_MODE m_DraggingMode;

    int m_nSelectedPoint;
    CPoint m_ptDragOffset;

    // 使用 绘图区域 需要刨除 边框的一部分。避免 折点 和线条 与边框重叠.
    constexpr static float margin_scale_h = 0.1F;
    constexpr static float margin_scale_v = 0.1F;

protected:
    ULONG_PTR m_GdiPlusToken;

protected:
    // 绘图辅助函数
    void DrawBackground(Gdiplus::Graphics& graphics, const CRect& clientRect);
    void DrawGrid(Gdiplus::Graphics& graphics, const CRect& area);

    void DrawThumbnailLine(Gdiplus::Graphics& graphics);

    int HitTest(CPoint point);
    void ConvertToGdiPoints();  // XPoints 转换程 窗口坐标.

    DECLARE_MESSAGE_MAP()
    afx_msg void OnPaint();
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    
};