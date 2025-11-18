#pragma once

#include "XThumbnailDefine.h"

using namespace XTHUMBNAIL;

class ThumbnailManager
{
public:
	// 单例类
	static ThumbnailManager* GetInstance();

	// 加入简图分组.
	XThumbGrpId AddThumbnailGroup(LPCTSTR lpGroupName);

	// 加入简图.
	XThumbnailId AddThumbnail(LPCTSTR classType, vector<XPoint>& points, LPCTSTR lpDescription = nullptr, XThumbGrpId groupIdx = 0);

	// 查找简图分组.
	XThumbnailGroup* GetThumbnailGroup(XThumbGrpId idx);

	// 更新简图组 名称
	bool SetThumbnailGroupName(XThumbGrpId idx, LPCTSTR lpName);

	// 用于显示数据支撑.
	const vector<XThumbnailGroup>& GetThumbnailGroupList() { return m_vecThumbnailGroups; }

	// 获取简图信息...
	const XThumbnail* GetThumbnail(XThumbnailId idx) { return FindThumbnail(idx); }

	// 获取简图的 弯折点.
	XPoint* GetThumbnailPoint(XThumbnailId idx, size_t pos);

	// 修改
	bool SetThumbnail(XThumbnailId idx, vector<XPoint>& points, LPCTSTR lpDescription = nullptr);

	// 修改端头参数...
	bool SetThumbnailEndPoints(XThumbnailId idx, XEndPoints endpoints[2]);
	
	// 移除简图.. 注意这里是 简图idx，不要和 分组 idx 搞混.
	bool RemoveThumbnail(XThumbnailId idx);

	// 移动简图到其他组。
	bool MoveThumbnailToGroup(XThumbnailId idx, XThumbGrpId groupId);

	// 序列化 简图数据.
	bool SerializeThumbnail(CString& strJsonUnicode);

	// 从 strJsonUnicode 解析...
	bool DeserializeThumbnail(const CString& strJsonUnicode);


private:
	void Reset();

	// 获取简图结构.
	XThumbnail* FindThumbnail(XThumbnailId idx);

	vector<XThumbnailGroup> m_vecThumbnailGroups;

private:
	ThumbnailManager();
	~ThumbnailManager();
};

