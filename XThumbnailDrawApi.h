#pragma once
#include "pch.h"
#include "XThumbnailDefine.h"
#include <gdiplus.h>

namespace XTHUMBNAIL
{
	// 向量加法
	inline GePoint3d add(const GePoint3d& a, const GePoint3d& b) {
		return { a[0] + b[0], a[1] + b[1], a[2] + b[2] };
	}

	// 向量减法
	inline GePoint3d subtract(const GePoint3d& a, const GePoint3d& b) {
		return { a[0] - b[0], a[1] - b[1], a[2] - b[2] };
	}

	// 向量数乘
	inline GePoint3d multiply(double scalar, const GePoint3d& v) {
		return { scalar * v[0], scalar * v[1], scalar * v[2] };
	}


    /**
     * 从归一的数值 转回 点在轴上的位置。
     * @param p 归一化处理的 点.（归一之后 在标准化处理.. 绝对值 或者 千分数）
     * @param bit 是什么轴.(横轴 还是 纵轴)
     * @param axis_size 轴的大小。
     * 
     * @return 返回 计算机 常用屏幕 2D 坐标下的 数值.
     */
    inline int convertToAxisValue(const XPoint &p, const XTHUMBNAIL::XAXIS &bit, const int32_t &axis_size)
    {
        const double& val = (bit == XTHUMBNAIL::XAXIS::horizontal) ? p.x : p.y;

        bool is_absolute = ((p.unit >> bit) & 0x01) == 0;       // 为 0: 绝对值。1: 百分比
        bool reverse_dir = ((p.position >> bit) & 0x01) != 0;   // 为 0: 正向,  1: 反向定位.
        if (reverse_dir)
        {
            // 反向定义.
            if (is_absolute)
            {
                return round(axis_size - val);
            }
            // 百分比...
            return round((1 - val/1000) * axis_size);
        }
        else
        {
            // 正向定义.
            if (is_absolute)
            {
                return round(val);
            }
            // 百分比...
            return round((val/1000) * axis_size);
        }

        return 0;
    }

	// 屏幕坐标转成 标准话处理后的 数值
	inline int convertToXPointValue(const Gdiplus::Point& p, 
									const XTHUMBNAIL::XAXIS& axis, 
									const int32_t& axis_size, 
									const int32_t axis_offset,
									const uint8_t position, 
									const uint8_t unit)
	{
		const int32_t& val = ((axis == XTHUMBNAIL::XAXIS::horizontal) ? p.X : p.Y) - axis_offset;

		bool is_absolute = ((unit >> axis) & 0x01) == 0;       // 为 0: 绝对值  1: 百分比
		bool reverse_dir = ((position >> axis) & 0x01) != 0;   // 为 0: 正定位  1: 反向定位.
		if (reverse_dir)
		{
			// 反向
			const int32_t reverseVal = axis_size - val;
			if (is_absolute)
			{
				return reverseVal;
			}
			return round((reverseVal / (double)axis_size) * 1000);
		}
		else
		{
			// 正向
			if (is_absolute)
			{
				return round(val);
			}
			return round((val / (double)axis_size) * 1000);
		}

		return 0;
	}

	//
	inline void scaleToNormalPoint(XPoint & xpt, const Gdiplus::Point & point, const CRect& rect)
	{
		xpt.x = convertToXPointValue(point, XTHUMBNAIL::XAXIS::horizontal, rect.Width(), rect.left, xpt.position, xpt.unit);
		xpt.y = convertToXPointValue(point, XTHUMBNAIL::XAXIS::vertical, rect.Height(), rect.top, xpt.position, xpt.unit);
	}

    /**
     * 在 屏幕2D坐标系下 缩放标准话的 点 到 指定 矩形内 
     * @param points 标准化的点.（固定值 或者 千分数）
     * @param rect 屏幕坐标系下的 矩形.
     * 
     * @return 返回 缩放后的 点 并 使用 GDI+ 的点存储。方便后续使用.
     */
    inline std::vector<Gdiplus::Point> scaleToRectangle(const std::vector<XPoint>& points, RECT& rect)
    {
        int cell_width = rect.right - rect.left;
        int cell_height = rect.bottom - rect.top;

        if (points.empty() || cell_width <= 0 || cell_height <= 0)
        {
            return {};
        }

        std::vector<Gdiplus::Point> points2d;
        points2d.reserve(points.size());

        // 计算实际的坐标数值...
        for (const auto& p : points)
        {
            Gdiplus::Point gidp2d;

            gidp2d.X = convertToAxisValue(p, XTHUMBNAIL::XAXIS::horizontal, cell_width);
            gidp2d.Y = convertToAxisValue(p, XTHUMBNAIL::XAXIS::vertical, cell_height);

            points2d.push_back({ rect.left + gidp2d.X, rect.top + gidp2d.Y });
        }
        xlog("");
        xlog("scaleToRectangle: {%d, %d, %d, %d, w:%d, h:%d}", rect.left, rect.top, rect.right, rect.bottom, cell_width, cell_height);
        for (int i = 0; i < points.size(); i++)
        {
            xlog("%d,%d -> %d,%d", points[i].x, points[i].y, points2d[i].X, points2d[i].Y);
        }

        return points2d;
    }


    // 边检测...
    inline int detectionRectEdge(const vector<GePoint3d>& pts, const GePoint3d& point, double eps = 1e-6)
    {
        // 假设 pts 顺序是 P0, P1, P2, P3 循环
        for (int i = 0; i < 4; i++)
        {
            GePoint3d A = pts[i];
            GePoint3d B = pts[(i + 1) % 4];
            GeSegment3d edge = GeSegment3d::create(A, B);

            GePoint3d projectPoint;
            double closestParam;
            edge.projectPointToSegment(projectPoint, closestParam, point);

            if (projectPoint.distance(point) > eps)
            {
                continue;
            }

			// 认为共线。
            return i;
        }

        return -1; // 不在任何边上
    }
    

    inline void CalculateRectangleUVAxes(const vector<GePoint3d>& rectanglePoints, GePoint3d& uAxis, GePoint3d& vAxis) 
    {
        if (rectanglePoints.size() < 2) 
        {
            uAxis = { 1, 0, 0 };
            vAxis = { 0, 1, 0 };
            return;
        }

        // U轴：矩形的第一条边
        uAxis = {
            rectanglePoints[1].x - rectanglePoints[0].x,
            rectanglePoints[1].y - rectanglePoints[0].y,
            rectanglePoints[1].z - rectanglePoints[0].z
        };

        // V轴：矩形的相邻边（从第一个点到第二个相邻点）
        int nextIndex = (rectanglePoints.size() > 2) ? 2 : (rectanglePoints.size() > 3) ? 3 : 1;

        GePoint3d tempVAxis = {
            rectanglePoints[nextIndex].x - rectanglePoints[0].x,
            rectanglePoints[nextIndex].y - rectanglePoints[0].y,
            rectanglePoints[nextIndex].z - rectanglePoints[0].z
        };

        // 确保UV轴正交（通过格拉姆-施密特正交化）
        double dotUV = uAxis.x * tempVAxis.x + uAxis.y * tempVAxis.y + uAxis.z * tempVAxis.z;
        double uLengthSq = uAxis.x * uAxis.x + uAxis.y * uAxis.y + uAxis.z * uAxis.z;

        if (uLengthSq > 1e-10) 
        {
            double scale = dotUV / uLengthSq;
            vAxis = {
                tempVAxis.x - scale * uAxis.x,
                tempVAxis.y - scale * uAxis.y,
                tempVAxis.z - scale * uAxis.z
            };
        }
        else 
        {
            vAxis = tempVAxis;
        }
    }

    inline vector<XPoint> _ApiProject3DTo2D(vector<GePoint3d>& points, const vector<GePoint3d>& rectangle)
    {
        if (rectangle.size() < 4) {
            // 如果矩形点不够，返回空或使用默认平面
            return {};
        }

        GePlane3d plane3d;
        plane3d.setByThreePoints(rectangle[0], rectangle[1], rectangle[2]);
        const GePoint3d& origin = plane3d.origin;
        const GePoint3d& normal = plane3d.normal;

        // 2. 基于矩形计算UV坐标系
        GePoint3d uAxis, vAxis;
        CalculateRectangleUVAxes(rectangle, uAxis, vAxis);

        // 归一化UV轴
        double uLength = std::sqrt(uAxis.x * uAxis.x + uAxis.y * uAxis.y + uAxis.z * uAxis.z);
        if (uLength > 1e-10) {
            uAxis.x /= uLength;
            uAxis.y /= uLength;
            uAxis.z /= uLength;
        }

        double vLength = std::sqrt(vAxis.x * vAxis.x + vAxis.y * vAxis.y + vAxis.z * vAxis.z);
        if (vLength > 1e-10) {
            vAxis.x /= vLength;
            vAxis.y /= vLength;
            vAxis.z /= vLength;
        }

        // 3. 计算矩形在UV坐标系中的边界
        vector<GePoint2d> rectUVs;
        for (auto& rectPoint : rectangle) {
            GePoint3d vecToPoint = {
                rectPoint.x - origin.x,
                rectPoint.y - origin.y,
                rectPoint.z - origin.z
            };

            double distance = vecToPoint.x * normal.x + vecToPoint.y * normal.y + vecToPoint.z * normal.z;

            GePoint3d projectedPoint = {
                rectPoint.x - distance * normal.x,
                rectPoint.y - distance * normal.y,
                rectPoint.z - distance * normal.z
            };

            GePoint3d vecToProjected = {
                projectedPoint.x - origin.x,
                projectedPoint.y - origin.y,
                projectedPoint.z - origin.z
            };

            double u = vecToProjected.x * uAxis.x + vecToProjected.y * uAxis.y + vecToProjected.z * uAxis.z;
            double v = vecToProjected.x * vAxis.x + vecToProjected.y * vAxis.y + vecToProjected.z * vAxis.z;

            rectUVs.push_back({ u, v });
        }

        // 4. 计算矩形的UV边界（用于标准化）
        double minU = std::numeric_limits<double>::max();
        double maxU = std::numeric_limits<double>::lowest();
        double minV = std::numeric_limits<double>::max();
        double maxV = std::numeric_limits<double>::lowest();

        for (auto& uv : rectUVs) {
            minU = std::min(minU, uv.x);
            maxU = std::max(maxU, uv.x);
            minV = std::min(minV, uv.y);
            maxV = std::max(maxV, uv.y);
        }

        // 5. 投影所有点到矩形平面并计算2D坐标
        vector<GePoint2d> vecPoint2ds;
        for (auto& point3d : points) {
            // 计算点到平面的投影
            GePoint3d vecToPoint = {
                point3d.x - origin.x,
                point3d.y - origin.y,
                point3d.z - origin.z
            };

            double distance = vecToPoint.x * normal.x + vecToPoint.y * normal.y + vecToPoint.z * normal.z;

            GePoint3d projectedPoint = {
                point3d.x - distance * normal.x,
                point3d.y - distance * normal.y,
                point3d.z - distance * normal.z
            };

            // 计算在矩形UV坐标系中的坐标
            GePoint3d vecToProjected = {
                projectedPoint.x - origin.x,
                projectedPoint.y - origin.y,
                projectedPoint.z - origin.z
            };

            double u = vecToProjected.x * uAxis.x + vecToProjected.y * uAxis.y + vecToProjected.z * uAxis.z;
            double v = vecToProjected.x * vAxis.x + vecToProjected.y * vAxis.y + vecToProjected.z * vAxis.z;

            vecPoint2ds.push_back({ u, v });
        }

        // 6. 标准化到矩形范围内
        double rangeU = maxU - minU;
        double rangeV = maxV - minV;

        if (rangeU < 1e-10) rangeU = 1.0;
        if (rangeV < 1e-10) rangeV = 1.0;

        vector<XPoint> vecNormalPoints;
        for (auto& point2d : vecPoint2ds) {
            // 相对于矩形边界进行标准化
            double normalizedX = (point2d.x - minU) / rangeU;
            double normalizedY = (point2d.y - minV) / rangeV;

            // 调整Y轴方向（2D坐标系Y轴向下）
            normalizedY = 1.0 - normalizedY;

            XPoint point;
            point.x = round(normalizedX * 1000);  // 千分数
            point.y = round(normalizedY * 1000);  // 千分数
            point.position = 0;
            point.unit = 0x01 + (0x01 << 1);

            vecNormalPoints.push_back(point);
        }

        return vecNormalPoints;
    }


	// 3D 转 2D
	inline vector<XPoint> _ApiProject3DTo2D(vector<GePoint3d>& points, const GePlane3d& plane3d)
	{
#if 1
        const GePoint3d& origin = plane3d.origin;
        const GePoint3d& normal = plane3d.normal;

        // 1. 改进的UV轴选择：构建真正的平面坐标系
        GePoint3d uAxis, vAxis;

        // 选择一个参考向量来构建UV坐标系
        GePoint3d refVector = { 1, 0, 0 };

        // 如果法线几乎平行于参考向量，选择另一个参考向量
        if (std::abs(normal.x * refVector.x + normal.y * refVector.y + normal.z * refVector.z) > 0.9) {
            refVector = { 0, 1, 0 };
        }

        // 计算U轴：参考向量在平面上的投影
        double dot = normal.x * refVector.x + normal.y * refVector.y + normal.z * refVector.z;
        uAxis = {
            refVector.x - dot * normal.x,
            refVector.y - dot * normal.y,
            refVector.z - dot * normal.z
        };

        // 归一化U轴
        double uLength = std::sqrt(uAxis.x * uAxis.x + uAxis.y * uAxis.y + uAxis.z * uAxis.z);
        if (uLength > 1e-10) {
            uAxis.x /= uLength;
            uAxis.y /= uLength;
            uAxis.z /= uLength;
        }
        else {
            // 如果U轴长度太小，使用备选方案
            if (std::abs(normal.y) > std::abs(normal.z)) {
                uAxis = { 0, 0, 1 };
            }
            else {
                uAxis = { 0, 1, 0 };
            }
        }

        // 计算V轴：法线与U轴的叉积
        vAxis = {
            normal.y * uAxis.z - normal.z * uAxis.y,
            normal.z * uAxis.x - normal.x * uAxis.z,
            normal.x * uAxis.y - normal.y * uAxis.x
        };

        // 归一化V轴
        double vLength = std::sqrt(vAxis.x * vAxis.x + vAxis.y * vAxis.y + vAxis.z * vAxis.z);
        if (vLength > 1e-10) {
            vAxis.x /= vLength;
            vAxis.y /= vLength;
            vAxis.z /= vLength;
        }

        // 2. 使用平面原点而不是第一个点作为参考点
        GePoint3d customOrigin = origin;

        // 初始化极值
        double minU = std::numeric_limits<double>::max();
        double maxU = std::numeric_limits<double>::lowest();
        double minV = std::numeric_limits<double>::max();
        double maxV = std::numeric_limits<double>::lowest();

        vector<GePoint2d> vecPoint2ds;

        for (auto& point3d : points)
        {
            // 计算点到平面的投影
            GePoint3d vecToPoint = {
                point3d.x - origin.x,
                point3d.y - origin.y,
                point3d.z - origin.z
            };

            double distance = vecToPoint.x * normal.x + vecToPoint.y * normal.y + vecToPoint.z * normal.z;

            GePoint3d projectedPoint = {
                point3d.x - distance * normal.x,
                point3d.y - distance * normal.y,
                point3d.z - distance * normal.z
            };

            // 相对于平面原点计算UV坐标
            GePoint3d vecToProjected = {
                projectedPoint.x - customOrigin.x,
                projectedPoint.y - customOrigin.y,
                projectedPoint.z - customOrigin.z
            };

            double u = vecToProjected.x * uAxis.x + vecToProjected.y * uAxis.y + vecToProjected.z * uAxis.z;
            double v = vecToProjected.x * vAxis.x + vecToProjected.y * vAxis.y + vecToProjected.z * vAxis.z;

            minU = std::min(minU, u);
            maxU = std::max(maxU, u);
            minV = std::min(minV, v);
            maxV = std::max(maxV, v);

            vecPoint2ds.push_back({ u, v });
        }

        // 3. 改进的标准化处理，处理极端情况
        double rangeU = maxU - minU;
        double rangeV = maxV - minV;

        // 防止除零
        if (rangeU < 1e-10) rangeU = 1.0;
        if (rangeV < 1e-10) rangeV = 1.0;

        vector<XPoint> vecNormalPoints;
        for (auto& point2d : vecPoint2ds)
        {
            double normalizedX = (point2d.x - minU) / rangeU;
            double normalizedY = (point2d.y - minV) / rangeV;

            // 根据2D坐标系习惯调整Y轴方向
            normalizedY = 1.0 - normalizedY;

            XPoint point;
            point.x = round(normalizedX * 1000);  // 千分数
            point.y = round(normalizedY * 1000);  // 千分数
            point.position = 0;
            point.unit = 0x01 + (0x01 << 1);

            vecNormalPoints.push_back(point);
        }

        return vecNormalPoints;
#else
		const GePoint3d& origin = plane3d.origin;
		const GePoint3d& normal = plane3d.normal;

		// 1. 根据法线方向确定 UV 轴
		GePoint3d uAxis, vAxis;
		double nx = std::abs(normal.x);
		double ny = std::abs(normal.y);
		double nz = std::abs(normal.z);

		if (ny >= nx && ny >= nz) {
			// 法线接近 Y 轴 → 平面接近 XZ 平面 → U=X, V=Z
			uAxis = { 1, 0, 0 };
			vAxis = { 0, 0, 1 };
		} else if (nx >= ny && nx >= nz) {
			// 法线接近 X 轴 → 平面接近 YZ 平面 → U=Y, V=Z
			uAxis = { 0, 1, 0 };
			vAxis = { 0, 0, 1 };
		} else {
			// 法线接近 Z 轴 → 平面接近 XY 平面 → U=X, V=Y
			uAxis = { 1, 0, 0 };
			vAxis = { 0, 1, 0 };
		}

		double uLength = std::sqrt(uAxis.x * uAxis.x + uAxis.y * uAxis.y + uAxis.z * uAxis.z);
		if (uLength > 0) {
			uAxis.x /= uLength;
			uAxis.y /= uLength;
			uAxis.z /= uLength;
		}

		double vLength = std::sqrt(vAxis.x * vAxis.x + vAxis.y * vAxis.y + vAxis.z * vAxis.z);
		if (vLength > 0) {
			vAxis.x /= vLength;
			vAxis.y /= vLength;
			vAxis.z /= vLength;
		}

		// 初始化到极值...
		double minU = std::numeric_limits<double>::max();
		double maxU = std::numeric_limits<double>::lowest();
		double minV = std::numeric_limits<double>::max();
		double maxV = std::numeric_limits<double>::lowest();

		vector<GePoint2d> vecPoint2ds;
		GePoint3d customOrigin = points.at(0);
		for (auto& point3d : points)
		{
			// 1. 计算点到平面的投影（垂直投影）
			GePoint3d vecToPoint = {
				point3d.x - origin.x,
				point3d.y - origin.y,
				point3d.z - origin.z
			};

			// 2. 计算点到平面的距离（沿法线方向）
			double distance =
				vecToPoint.x * normal.x +
				vecToPoint.y * normal.y +
				vecToPoint.z * normal.z;

			// 3. 投影点坐标（移除法线方向的分量）
			GePoint3d projectedPoint = {
				point3d.x - distance * normal.x,
				point3d.y - distance * normal.y,
				point3d.z - distance * normal.z
			};

			// 4. 计算投影点在UV坐标系中的坐标
			GePoint3d vecToProjected = {
				projectedPoint.x - customOrigin.x,
				projectedPoint.y - customOrigin.y,
				projectedPoint.z - customOrigin.z
			};

			double u = vecToProjected.x * uAxis.x + vecToProjected.y * uAxis.y + vecToProjected.z * uAxis.z;
			double v = vecToProjected.x * vAxis.x + vecToProjected.y * vAxis.y + vecToProjected.z * vAxis.z;

			minU = std::min(minU, u);
			maxU = std::max(maxU, u);
			minV = std::min(minV, v);
			maxV = std::max(maxV, v);

			// -v: 计算机 2d平面 和 3d平面 纵轴方向 方向习惯相反。
			// 3d 纵轴（例如 Z） 越朝上越大。2d 相反。（越小 越朝上，原点在左上角）
			// vecPoint2ds.push_back(GePoint2d::create(u, -v));
			vecPoint2ds.push_back({ u, v });
		}

		// 标准化处理.
		vector<XPoint> vecNormalPoints;
		for (auto& point2d : vecPoint2ds)
		{
			point2d.x = (point2d.x - minU) / (maxU - minU);
			point2d.y = 1 - ((point2d.y - minV) / (maxV - minV));

			XPoint point;
			point.x = round((point2d.x / uLength) * 1000);	// 千分数。
			point.y = round((point2d.y / vLength) * 1000);	// 千分数
			point.position = 0;								// 正向定位
			point.unit = 0x01 + (0x01 << 1);				// 默认单位 千分比

			vecNormalPoints.push_back(point);
		}

		return vecNormalPoints;

#endif
	}

	/**
	 * 2D 简图 恢复到 3D 平面内.
	 * @param xpoints 2d 简图折线点.
	 * @param rectangle 3D 的 配筋面区域.
	 * @param index 原点序号，即采用 rectangle 中 某个点为原点。
	 * 
	 * @return 3D 坐标系中的点.
	 */
	inline vector<GePoint3d> _Api2DPointToPlane3D(const std::vector<XPoint>& xpoints, const std::vector<GePoint3d> rectangle, const int index = 0)
	{
		// 这里断点测试 发现是 5个点。最后一个 和 第一个 一样。
		if (rectangle.size() < 4)
		{
			return {};
		}

		// 根据 index 选择 UV 坐标系的原点
		const GePoint3d& origin = rectangle[index];  // 新的原点

		// 计算 U 轴和 V 轴的邻接点（需根据 index 动态选择）
		int next_u = (index + 1) % 4;  // U 轴方向的下一个点
		int next_v = (index + 3) % 4;  // V 轴方向的下一个点（逆时针）

		const GePoint3d& p_u = rectangle[next_u];  // U 轴方向的点
		const GePoint3d& p_v = rectangle[next_v];  // V 轴方向的点

		// 计算轴向量和长度
		GeVec3d uVec = p_u - origin;  // U 轴向量
		GeVec3d vVec = p_v - origin;  // V 轴向量
		double axis_u = origin.distance(p_u);  // U 轴长度
		double axis_v = origin.distance(p_v);  // V 轴长度

		// 转换XPoints到2D坐标
		std::vector<GePoint2d> point2ds;
		for (auto& xp : xpoints)
		{
			GePoint2d p2d;
			p2d.x = convertToAxisValue(xp, XAXIS::horizontal, axis_u) / axis_u; // 归一化到[0,1]
			p2d.y = convertToAxisValue(xp, XAXIS::vertical, axis_v) / axis_v;   // 归一化到[0,1]
			point2ds.push_back(p2d);
		}

		// 转换到3D坐标
		std::vector<GePoint3d> points3D;
		points3D.reserve(point2ds.size());

		for (const auto& p : point2ds)
		{
			points3D.push_back(origin + uVec * p.x + vVec * p.y);
		}

		return points3D;
	}

    /**
     * 2D 线段恢复.
     */
    inline vector<GePoint3d> _Api2DLineToPlane3DByEdge( const std::vector<XPoint>& line2d, 
                                                        const std::vector<GePoint3d> rectangle, 
                                                        const GePoint3d edgePoint, 
                                                        const int32_t edgeIndex)
    {
        if (line2d.size() != 2 || rectangle.size() < 4 || edgeIndex < 0 || edgeIndex > 3)
        {
            return {};
        }

        // 1. 计算鼠标在边上的位置参数t [0,1]
        int edgeStart = edgeIndex;
        int edgeEnd = (edgeIndex + 1) % 4;
        GeVec3d edgeVec = rectangle[edgeEnd] - rectangle[edgeStart];
        double edgeLength = rectangle[edgeStart].distance(rectangle[edgeEnd]);
        if (edgeLength < 1e-10) 
        {
            return {};
        } 

        GeVec3d toEdgePoint = edgePoint - rectangle[edgeStart];
        double t = (toEdgePoint.x * edgeVec.x + toEdgePoint.y * edgeVec.y + toEdgePoint.z * edgeVec.z) / (edgeLength * edgeLength);
        t = std::max(0.0, std::min(1.0, t));

        // 2. 计算横线的基础位置
        GePoint3d lineBase = rectangle[edgeStart] + edgeVec * t;

        // 3. 计算垂直于边的方向
        int perpStart = (edgeIndex + 1) % 4;
        int perpEnd = (edgeIndex + 2) % 4;
        GeVec3d uVec = rectangle[perpEnd] - rectangle[perpStart];
        double uLength = rectangle[perpStart].distance(rectangle[perpEnd]);

        // 4. 转换坐标
        std::vector<GePoint3d> points3D;
        for (const auto& xp : line2d)
        {
            double u = convertToAxisValue(xp, XAXIS::horizontal, uLength) / uLength;

            // 横线应该精确在鼠标位置上，不应该有V轴偏移
            points3D.push_back(lineBase + uVec * u);
        }

        return points3D;

    }
}