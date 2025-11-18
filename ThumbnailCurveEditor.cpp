// CurveEditor.cpp
#include "pch.h"
#include "ThumbnailCurveEditor.h"
#include "XThumbnailDrawApi.h"

using namespace XTHUMBNAIL;

IMPLEMENT_DYNAMIC(ThumbnailCurveEditor, CWnd)

BEGIN_MESSAGE_MAP(ThumbnailCurveEditor, CWnd)
    ON_WM_PAINT()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
    ON_WM_SIZE()
    ON_WM_ERASEBKGND()
END_MESSAGE_MAP()

ThumbnailCurveEditor::ThumbnailCurveEditor()
    : m_DraggingMode(DRAGGING_MODE::NONE)
    , m_nSelectedPoint(-1)
{
    // 初始化 GDI。
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    
    Gdiplus::GdiplusStartup(&m_GdiPlusToken, &gdiplusStartupInput, NULL);
}

ThumbnailCurveEditor::~ThumbnailCurveEditor()
{
    Gdiplus::GdiplusShutdown(m_GdiPlusToken);
}

BOOL ThumbnailCurveEditor::Create(const CRect& rect, CWnd* pParentWnd, UINT nID)
{
    // 注册窗口类（可选，但推荐）
    CString strClassName = AfxRegisterWndClass(
        CS_HREDRAW | CS_VREDRAW,
        ::LoadCursor(NULL, IDC_ARROW),
        (HBRUSH)::GetStockObject(WHITE_BRUSH),
        NULL);

    return CWnd::Create(strClassName, _T("Curve Editor"),
        WS_CHILD | WS_VISIBLE | WS_BORDER,
        rect, pParentWnd, nID);
}

void ThumbnailCurveEditor::OnPaint()
{
    CPaintDC dc(this);

    // 双缓冲绘制
    CDC memDC;
    CRect clientRect;
    CBitmap memBitmap;
    CBitmap* pOldBitmap;

    GetClientRect(&clientRect);

    memDC.CreateCompatibleDC(&dc);
    memBitmap.CreateCompatibleBitmap(&dc, clientRect.Width(), clientRect.Height());
    pOldBitmap = memDC.SelectObject(&memBitmap);

    // 使用GDI+ Graphics对象
    Gdiplus::Graphics graphics(memDC);
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

    // 绘制背景（包含核心区域和网格）
    DrawBackground(graphics, clientRect);

    // 绘制曲线
    DrawThumbnailLine(graphics);

    // 输出到屏幕
    dc.BitBlt(0, 0, clientRect.Width(), clientRect.Height(), &memDC, 0, 0, SRCCOPY);

    memDC.SelectObject(pOldBitmap);
}

void ThumbnailCurveEditor::DrawBackground(Gdiplus::Graphics& graphics, const CRect& clientRect)
{
    // 绘制纯白背景
    Gdiplus::SolidBrush whiteBrush(Gdiplus::Color(255, 255, 255));
    graphics.FillRectangle(&whiteBrush,
        clientRect.left, clientRect.top,
        clientRect.Width(), clientRect.Height());

    // 计算核心区域（留出边距）
    CRect coreArea = clientRect;
    int margin_h = round(clientRect.Width() * margin_scale_h);
    int margin_v = round(clientRect.Height() * margin_scale_v);
    coreArea.InflateRect(-margin_h, -margin_v);

    // 绘制核心区域背景（使用更柔和的颜色）
    Gdiplus::Color coreBgColor(0x20, 0xE0, 0xE0, 0xE0); // 浅灰色，带透明度
    Gdiplus::SolidBrush coreBrush(coreBgColor);
    graphics.FillRectangle(&coreBrush,
        coreArea.left, coreArea.top,
        coreArea.Width(), coreArea.Height());

    // 绘制网格（使用更细的线条）
    DrawGrid(graphics, coreArea);
}

void ThumbnailCurveEditor::DrawGrid(Gdiplus::Graphics& graphics, const CRect& area)
{
    constexpr int grid_spacing = 20;
    // 使用浅灰色的细线绘制网格
    Gdiplus::Pen gridPen(Gdiplus::Color(0x60, 0xC0, 0xC0, 0xC0), 0.5f);

    // 水平线
    for (int y = area.top; y <= area.bottom; y += grid_spacing) {
        graphics.DrawLine(&gridPen, area.left, y, area.right, y);
    }

    // 垂直线
    for (int x = area.left; x <= area.right; x += grid_spacing) {
        graphics.DrawLine(&gridPen, x, area.top, x, area.bottom);
    }
}

void ThumbnailCurveEditor::DrawThumbnailLine(Gdiplus::Graphics & graphics)
{
    if (m_vecGdiPoints.empty())
    {
        return;
    }

    // 获取客户区大小
    CRect rect;
    GetClientRect(&rect);

    // 创建GDI+画笔和画刷
    Gdiplus::Pen curvePen(Gdiplus::Color(255, 0, 100, 200), 4.0f); // 曲线笔，宽度4
    Gdiplus::SolidBrush pointBrush(Gdiplus::Color(255, 255, 0, 0)); // 控制点画刷
    Gdiplus::Pen selectedPen(Gdiplus::Color(255, 0, 0, 0), 1.0f);  // 选中点边框笔

    // 绘制曲线
    if (m_vecGdiPoints.size() > 1)
    {
        graphics.DrawLines(&curvePen, &m_vecGdiPoints[0], (INT)m_vecGdiPoints.size());
    }

    // 绘制控制点
    for (size_t i = 0; i < m_vecGdiPoints.size(); ++i)
    {
        // 绘制控制点
        graphics.FillEllipse(&pointBrush,
            m_vecGdiPoints[i].X - 8, m_vecGdiPoints[i].Y - 8,
            16, 16);

        // 选中点特殊显示
        if ((int)i == m_nSelectedPoint)
        {
            graphics.DrawRectangle(&selectedPen,
                m_vecGdiPoints[i].X - 10, m_vecGdiPoints[i].Y - 10,
                20, 20);
        }
    }
}

void ThumbnailCurveEditor::OnLButtonDown(UINT nFlags, CPoint point)
{
    SetFocus();

    int index = HitTest(point);
    if (m_nSelectedPoint != index)
    {
        m_nSelectedPoint = index;

        Invalidate();

        CWnd *lpFather = GetParent();
        if (lpFather != nullptr)
        {
            lpFather->SendMessage(WM_THUMBNAIL_POINT_CHANGE, (WPARAM)this, (LPARAM)m_nSelectedPoint);
        }
    }
    
#if 1
    // 所有点禁止拖动。只能选择..
    // 只能通过修改 参数的方式 移动点.
    if (m_nSelectedPoint != -1)
    {
        // 点
        m_DraggingMode = DRAGGING_MODE::MOVE_POINT;
        auto& gdiPoint = m_vecGdiPoints[m_nSelectedPoint];
        m_ptDragOffset.x = point.x - gdiPoint.X;
        m_ptDragOffset.y = point.y - gdiPoint.Y;
        SetCapture();

        Invalidate();
    }
#endif

    CWnd::OnLButtonDown(nFlags, point);
}

void ThumbnailCurveEditor::OnLButtonUp(UINT nFlags, CPoint point)
{
    if (m_DraggingMode != DRAGGING_MODE::NONE)
    {
        m_DraggingMode = DRAGGING_MODE::NONE;
        ReleaseCapture();
    }

    CWnd::OnLButtonUp(nFlags, point);
}

void ThumbnailCurveEditor::OnMouseMove(UINT nFlags, CPoint point)
{
    if (m_DraggingMode != DRAGGING_MODE::NONE)
    {
        CRect rect;
        GetClientDrawRect(rect);

        // 移动点
        if (m_DraggingMode == DRAGGING_MODE::MOVE_POINT)
        {
            // 限制在客户区内
            point.x = max((int)rect.left , min((int)rect.right, (int)point.x));
            point.y = max((int)rect.top, min((int)rect.bottom, (int)point.y));

            Gdiplus::Point& gdipoint = m_vecGdiPoints[m_nSelectedPoint];

            gdipoint.X = point.x - m_ptDragOffset.x;
            gdipoint.Y = point.y - m_ptDragOffset.y;

            // 计算现在这个坐标在 XPoint 下面的数值。
            XTHUMBNAIL::XPoint &xpoint = m_vecOriPoints[m_nSelectedPoint];

            scaleToNormalPoint(xpoint, gdipoint, rect);

            CWnd* lpFather = GetParent();
            if (lpFather != nullptr)
            {
                lpFather->SendMessage(WM_THUMBNAIL_POINT_MOVING, (WPARAM)this, (LPARAM)m_nSelectedPoint);
            }
        }
        else
        {
            POINT offset = { point.x - m_ptDragOffset.x, point.y - m_ptDragOffset.y};
            // 移动面(实际就是移动所有点.)
            for (auto& p : m_vecGdiPoints)
            {
                p.X += offset.x;
                p.Y += offset.y;
            }
        }
        Invalidate();
    }
    
    CWnd::OnMouseMove(nFlags, point);
}

void ThumbnailCurveEditor::OnSize(UINT nType, int cx, int cy)
{
    CWnd::OnSize(nType, cx, cy);
    Invalidate();
}

int ThumbnailCurveEditor::HitTest(CPoint point)
{
    const int HIT_RADIUS = 6;

    for (size_t i = 0; i < m_vecGdiPoints.size(); ++i)
    {
        int dx = m_vecGdiPoints[i].X - point.x;
        int dy = m_vecGdiPoints[i].Y - point.y;

        if (dx * dx + dy * dy <= HIT_RADIUS * HIT_RADIUS)
        {
            return (int)i;
        }
    }
    return -1;
}
/*
void ThumbnailCurveEditor::AddPoint(int x, int y)
{
    CRect rect;
    GetClientRect(&rect);

    // 限制坐标
    x = max(0, min(rect.Width() - 1, x));
    y = max(0, min(rect.Height() - 1, y));

    m_points.push_back(CPoint(x, y));
    NormalizePoints();
}
*/
void ThumbnailCurveEditor::ClearPoints()
{
    m_vecGdiPoints.clear();
    Invalidate();
}

void ThumbnailCurveEditor::SetThumbnail(const XTHUMBNAIL::XThumbnail* thumbnail)
{
    m_nSelectedPoint = -1;

    m_vecOriPoints = thumbnail->points;
    m_strDescription = thumbnail->description;
    
    ConvertToGdiPoints();

    Invalidate();

    // 通知父窗口 清零点属性...
    CWnd* lpFather = GetParent();
    if (lpFather != nullptr)
    {
        lpFather->SendMessage(WM_THUMBNAIL_POINT_CHANGE, (WPARAM)this, (LPARAM)m_nSelectedPoint);
    }
}

LPCTSTR ThumbnailCurveEditor::GetDescription()
{
    return m_strDescription.GetString();
}

vector<XTHUMBNAIL::XPoint>& ThumbnailCurveEditor::GetPoints()
{
    return m_vecOriPoints;
}

XTHUMBNAIL::XPoint* ThumbnailCurveEditor::GetPoint(const size_t index)
{
    RECT tagRect;
    GetClientRect(&tagRect);

    if (index >= m_vecGdiPoints.size() || index >= m_vecOriPoints.size())
    {
        return nullptr;
    }
    // 当前坐标信息..
    Gdiplus::Point &gdiPoint = m_vecGdiPoints[index];

    return &(m_vecOriPoints.at(index));
}

void ThumbnailCurveEditor::SetPoint(size_t index, const XTHUMBNAIL::XPoint* point)
{
    if (nullptr == point)
    {
        return;
    }
    if (index >= m_vecGdiPoints.size())
    {
        return;
    }

    // 修改点信息..
    m_vecOriPoints[index] = *point;

    ConvertToGdiPoints();

    Invalidate();
}

void ThumbnailCurveEditor::GetClientDrawRect(CRect& drawRect)
{
    GetClientRect(&drawRect);

    // 距离边框的 值...
    int margin_h = round(drawRect.Width() * margin_scale_h);
    int margin_v = round(drawRect.Height() * margin_scale_v);
    drawRect.InflateRect(-margin_h, -margin_v);
}


bool ThumbnailCurveEditor::SetPointParameter(int32_t& x, int32_t& y, const size_t index, const uint8_t position, const uint8_t unit)
{
    if (index >= m_vecOriPoints.size() || index >= m_vecGdiPoints.size())
    {
        return false;
    }
    // 更新计算方式.
    XPoint& xpt = m_vecOriPoints[index];
    xpt.position = position;
    xpt.unit = unit;

    // 重新计算新
    CRect drawRect;
    GetClientDrawRect(drawRect);
    
    const Gdiplus::Point& point = m_vecGdiPoints[index];

    scaleToNormalPoint(xpt, point, drawRect);

    x = xpt.x;
    y = xpt.y;

    return true;
}


bool ThumbnailCurveEditor::SetPointNormalValue(const int32_t val, const XTHUMBNAIL::XAXIS axis)
{
    xlog("SetPointNormalValue val: %d, axis: %d", val, axis);
    if (m_nSelectedPoint < 0 || m_nSelectedPoint >= m_vecOriPoints.size())
    {
        xlog("SetPointNormalValue m_nSelectedPoint invalid, %d", m_nSelectedPoint);
        return false;
    }

    XTHUMBNAIL::XPoint &xpt = m_vecOriPoints[m_nSelectedPoint];
    if (axis == XTHUMBNAIL::XAXIS::horizontal)
    {
        xpt.x = val;
    }
    else if (axis == XTHUMBNAIL::XAXIS::vertical)
    {
        xpt.y = val;
    }

    ConvertToGdiPoints();

    Invalidate();

    return true;
}

void ThumbnailCurveEditor::ConvertToGdiPoints()
{
    m_vecGdiPoints.clear();

    RECT tagRect;
    GetClientRect(&tagRect);

    const int rectWidth = tagRect.right - tagRect.left;
    const int rectHeight = tagRect.bottom - tagRect.top;

    if (rectWidth <= 0 || rectHeight <= 0)
    {
        return;
    }

    // 距离边框的 值...
    int margin_h = round(rectWidth * margin_scale_h);
    int margin_v = round(rectHeight * margin_scale_v);

    ::InflateRect(&tagRect, -margin_h, -margin_v);

    m_vecGdiPoints = XTHUMBNAIL::scaleToRectangle(m_vecOriPoints, tagRect);
}


BOOL ThumbnailCurveEditor::OnEraseBkgnd(CDC* pDC)
{
    // TODO: 在此添加消息处理程序代码和/或调用默认值
    return TRUE;
    //return CWnd::OnEraseBkgnd(pDC);
}
