#pragma once

#include <stdint.h>
#include <cstring>
#include <vector>
#include <afxstr.h>

namespace XTHUMBNAIL
{
	// 简图数据管理..
	typedef uint8_t		XThumbGrpId;	// 0 - 256
	typedef uint16_t	XThumbnailId;	// 1000 + 

	constexpr uint16_t XThumbnailId_base_index = 1000;

	inline bool IsThumbGrpId(XThumbGrpId idx)
	{
		return idx <= 256;
	}

	inline bool IsThumbnailId(XThumbnailId idx)
	{
		return idx > XThumbnailId_base_index;
	}

	// 坐标轴 的 一些标志位存储 bit 位
	enum XAXIS :uint8_t
	{
		// 距离边距定位
		horizontal = 0,
		vertical = 1
	};

#pragma warning(push)
#pragma warning(disable: 26812)
	// 端头形式备选项 属性定义.
	enum XEndPointsTypeOptsValue
	{
		XEndPoints_Type_opt_Custom = 0,
		XEndPoints_Type_opt_Line,
		XEndPoints_Type_opt_90,
		XEndPoints_Type_opt_135,
		XEndPoints_Type_opt_180,
	};

	// 端头参数属性定义...
	enum XEndPointsProperties {
		XEndPointsProp_range_begin = 0,
		
		// 起点端头
		XEndPointsPropType_start,			// 起点形式
		XEndPointsPropAngle_start,			// 起点弯折角度
		XEndPointsPropBuckRadius_start,		// 起点弯折半径
		XEndPointsPropBuckLength_start,		// 起点弯折长度
		XEndPointsPropBendRoatAngle_start,	// 起点端头转角

		// 终点端头
		XEndPointsPropType_end,				// 终点形式
		XEndPointsPropAngle_end,			// 终点弯折角度
		XEndPointsPropBuckRadius_end,		// 终点弯折半径
		XEndPointsPropBuckLength_end,		// 终点弯折长度
		XEndPointsPropBendRoatAngle_end,	// 终点端头转角

		XEndPointsProp_range_end
	};
#pragma warning(pop)

	struct XEndPoints_TypeOption
	{
		const LPCTSTR name;

		const XEndPointsTypeOptsValue value = XEndPoints_Type_opt_Custom;

		XEndPoints_TypeOption(LPCTSTR n, XEndPointsTypeOptsValue v):name(n), value(v){}
	};

	// 端头形式 选项...(注意!!! 和 钢筋属性设置必须保持一致...必须使用该数组初始化 下拉选项)
	const std::vector<XEndPoints_TypeOption> XEndPointsTypeOptions = {
		{ _T("自定义"), XEndPointsTypeOptsValue::XEndPoints_Type_opt_Custom },
		{ _T("直线连接"), XEndPointsTypeOptsValue::XEndPoints_Type_opt_Line },
		{ _T("90°弯钩连接"), XEndPointsTypeOptsValue::XEndPoints_Type_opt_90 },
		{ _T("135°弯钩连接"), XEndPointsTypeOptsValue::XEndPoints_Type_opt_135 },
		{ _T("180°弯钩连接"), XEndPointsTypeOptsValue::XEndPoints_Type_opt_180 }
	};

	// 根据 value 查找 对用的字符串 (注意！！！ 这里查找不到将返回 默认值（第0个选项，自定义），而不是 nullptr)
	inline LPCTSTR FindXEndPointsTypeOptText(XEndPointsTypeOptsValue value)
	{
		// 连接类型选项..
		const std::vector<XEndPoints_TypeOption>& options = XTHUMBNAIL::XEndPointsTypeOptions;

		auto iter = std::find_if(options.begin(), options.end(),
			[value](const XEndPoints_TypeOption& opt)->bool {
				return opt.value == value;
			});

		if (iter == options.end())
		{
			// 查找不到这里返回默认值...
			return options[0].name;
		}

		return iter->name;
	}

	inline XEndPointsTypeOptsValue FindXEndPointsTypeOptValue(LPCTSTR lpText)
	{
		// 连接类型选项..
		const std::vector<XEndPoints_TypeOption>& options = XTHUMBNAIL::XEndPointsTypeOptions;

		auto iter = std::find_if(options.begin(), options.end(),
			[lpText](const XEndPoints_TypeOption& opt)->bool {
				return _tcsicmp(opt.name, lpText) == 0;
			});

		if (iter == options.end())
		{
			// 查找不到这里返回默认值...
			return options[0].value;
		}

		return iter->value;
	}

	inline CString ToEndPointsValueText(double value) {
		CString str;
		str.Format(_T("%.2f"), value);
		return std::move(str);
	}


	// 端头参数...
	struct XEndPoints {
		// 连接类型
		XEndPointsTypeOptsValue Type = XEndPointsTypeOptsValue::XEndPoints_Type_opt_Custom;
		double Angle = 0.0;				// 弯折角度
		double BuckRadius = 0.0;		// 弯折半径
		double BuckLength = 0.0;		// 弯折长度
		double BendRoatAngle = 0.0;		// 端头转角
	};

	// 简图使用的坐标点.
	struct XPoint {
		int32_t x = 0;	// 整数。要么时固定值(单位是:mm), 要么就是千分数(‰).
		int32_t y = 0;	// 
		
		// 使用的定位方式	0:正向;		1:反向
		uint8_t position = 0;
		// 使用的单位.	0:固定值;	1:所在面的 千分比(保留小数点后3位)
		uint8_t unit = 0;
	};

	// 具体某一个简图
	struct XThumbnail
	{
		XThumbnailId idx;					// 编号.
		std::vector<XPoint> points;			// 数据点.

		CString description;				// 描述名称.
		CString classType;					// 钢筋类型
		
		XEndPoints endpoints[2];			// 端头参数... 0: start, 1: end
	};

	// 简图组
	struct XThumbnailGroup
	{
		XThumbGrpId idx;	// 唯一序号.

		CString description;

		std::vector<XThumbnail> thumbnails;
	};

}