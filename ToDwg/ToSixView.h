#pragma once

struct Point2d
{
    double x = 0;
    double y = 0;
    Point2d() = default;
    Point2d(double _x, double _y) : x(_x), y(_y) {}
};
struct Line2d
{
    Point2d s;
    Point2d e;
    Line2d() = default;
    Line2d(const Point2d& _s, const Point2d& _e) : s(_s), e(_e) {}
};

struct Arc2d
{
    Point2d center;   //圆心
    double   radius = 0;
    Point2d  pt_start;   //起点坐标
    Point2d  pt_center;  //圆心坐标
    Point2d  pt_end;    //终点坐标
    double   startAngle = 0;  // 起始角度
    double   sweepAngle = 0;  // 扫掠角度
};

enum class ViewType
{
    Front,  // -Y
    Back,   // +Y
    Left,   // -X
    Right,  // +X
    Top,    // +Z
    Bottom  // -Z
};

struct RebarView2D
{
    ViewType view;
    std::vector<Line2d> lines;
    std::vector<Arc2d>  arcs;
};



class ToSixView
{
protected:

    virtual ~ToSixView();

public:
    ToSixView();

    // 原有的投影函数
    static Point2d Project(const GePoint3d p3, ViewType vt);

    // 新增的基于自定义平面的投影函数
    static Point2d Project(const GePoint3d p3, const GePoint3d& planeOrigin, const GeVec3d& planeXAxis, const GeVec3d& planeYAxis);

    // 原有的创建六视图函数
    static void ToSixView::CreateSixView(int iType, const pset<BPEntityId> entitySet, bool Convert = false);

    // 新增的基于自定义平面创建六视图函数
    static void CreateSixView(int iType, const pset<BPEntityId> entitySet, const GePoint3d& p1, const GePoint3d& p2, const GePoint3d& p3, const GePoint3d& p4, bool Convert = false);

    static WCharCP GetViewTypeName(int iType);
    static WCharCP GetViewTypeCaption(int iType);

};