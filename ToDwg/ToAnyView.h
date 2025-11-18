#pragma once
struct Point2d
{
	double x = 0, y = 0;
	Point2d() = default;
	Point2d(double _x, double _y) : x(_x), y(_y) {}
};
struct Line2d
{
	Point2d s, e;
	Line2d() = default;
	Line2d(const Point2d& _s, const Point2d& _e) : s(_s), e(_e) {}
};
struct ArbitraryView
{
	GeMatrix4d worldToLocal;   // 4×4 世界 → 视图（平行投影）
};



class ToAnyView
{
protected:

	virtual ~ToAnyView();

public:
	ToAnyView();
	static void AnyView(GePoint3d pt1, GePoint3d pt2, GePoint3d pt3);
};
