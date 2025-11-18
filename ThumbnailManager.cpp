#include "pch.h"
#include "PublicFunction.h"
#include "ThumbnailManager.h"

#include <rapidjson/document.h>
#include <rapidjson/encodedstream.h>
#include <rapidjson/reader.h>
#include <rapidjson/writer.h>

ThumbnailManager::ThumbnailManager()
{
	// 加入默认简图...
	Reset();
}
ThumbnailManager::~ThumbnailManager()
{

}

ThumbnailManager* ThumbnailManager::GetInstance()
{
	static std::mutex s_mutex;
	static ThumbnailManager* lpInstance = nullptr;

	std::lock_guard<mutex> lock(s_mutex);
	if (lpInstance == nullptr)
	{
		lpInstance = new ThumbnailManager();
	}
	return lpInstance;
}

void ThumbnailManager::Reset()
{
	m_vecThumbnailGroups.clear();

	// 加入默认简图...
	XThumbnailGroup group;
	group.idx = 0;
	group.description = _T("默认常用");

	m_vecThumbnailGroups.push_back(group);
}

XThumbGrpId ThumbnailManager::AddThumbnailGroup(LPCTSTR lpGroupName)
{
	XThumbGrpId current_group_idx = 0;
	for (auto& group : m_vecThumbnailGroups)
	{
		current_group_idx = max(current_group_idx, group.idx);
	}
	current_group_idx++;

	XThumbnailGroup group;
	group.idx = current_group_idx;
	group.description = lpGroupName;

	m_vecThumbnailGroups.push_back(group);

	return current_group_idx;
}

XThumbnailGroup* ThumbnailManager::GetThumbnailGroup(XThumbGrpId idx)
{
	for (auto& group : m_vecThumbnailGroups)
	{
		if (group.idx == idx)
		{
			return &group;
		}
	}
	return nullptr;
}

bool ThumbnailManager::SetThumbnailGroupName(XThumbGrpId idx, LPCTSTR lpName)
{
	XThumbnailGroup* lpGroup =  GetThumbnailGroup(idx);
	if (lpGroup == nullptr)
	{
		return false;
	}

	lpGroup->description = lpName;

	return true; 
}

// 加入简图.
XThumbnailId ThumbnailManager::AddThumbnail(LPCTSTR classType, vector<XPoint>& points, LPCTSTR lpDescription, XThumbGrpId groupIdx)
{
	XThumbnailId thumbnailIdx = XThumbnailId_base_index;

	for (auto& group : m_vecThumbnailGroups)
	{
		for (auto& thumbnail : group.thumbnails)
		{
			thumbnailIdx = max(thumbnailIdx, thumbnail.idx);
		}
	}
	thumbnailIdx++;

	XThumbnailGroup* lpGroup =  GetThumbnailGroup(groupIdx);
	if (lpGroup == nullptr)
	{
		return false;
	}
	
	XThumbnail thumbnail;
	thumbnail.idx = thumbnailIdx;
	thumbnail.points = points;
	thumbnail.classType = classType;
	if (lpDescription != nullptr)
	{
		thumbnail.description = lpDescription;
	}
	else
	{
		//thumbnail.description.Format(_T("%d"), thumbnailIdx);
	}
	
	lpGroup->thumbnails.push_back(thumbnail);

	return true;
}

bool ThumbnailManager::SetThumbnail(XThumbnailId idx, vector<XPoint>& points, LPCTSTR lpDescription)
{
	//修改..
	XThumbnail* thumbnail = FindThumbnail(idx);
	if (thumbnail == nullptr)
	{
		return false;
	}
	if (!points.empty())
	{
		thumbnail->points = points;
	}
	if (lpDescription != nullptr)
	{
		thumbnail->description = lpDescription;
	}

	return true;
}

bool ThumbnailManager::SetThumbnailEndPoints(XThumbnailId idx, XEndPoints endpoints[2])
{
	XThumbnail* thumbnail = FindThumbnail(idx);
	if (thumbnail == nullptr)
	{
		return false;
	}
	thumbnail->endpoints[0] = endpoints[0];
	thumbnail->endpoints[1] = endpoints[1];

	return true;
}

XPoint* ThumbnailManager::GetThumbnailPoint(XThumbnailId idx, size_t pos)
{
	XThumbnail* lpGroup = FindThumbnail(idx);
	if (lpGroup == nullptr)
	{
		return nullptr;
	}
	if (pos >= lpGroup->points.size())
	{
		return nullptr;
	}
	return &lpGroup->points.at(pos);
}

bool ThumbnailManager::RemoveThumbnail(XThumbnailId thumbIdx)
{
	if (thumbIdx == 0)
	{
		return false;
	}
	for (auto& group : m_vecThumbnailGroups)
	{
		auto& thumbnails = group.thumbnails;
		for (auto iter = thumbnails.begin(); iter != thumbnails.end(); iter++)
		{
			if (thumbIdx != iter->idx)
			{
				continue;
			}
			// 移除
			iter = thumbnails.erase(iter);
			return true;
		}
	}

	return false;
}

bool ThumbnailManager::MoveThumbnailToGroup(XThumbnailId idx, XThumbGrpId groupId)
{

	XThumbnail* lpThumbnail = FindThumbnail(idx);
	if (lpThumbnail == nullptr)
	{
		return false;
	}

	XThumbnail copyItem = *lpThumbnail;
	XThumbnailGroup* lpGroup = GetThumbnailGroup(groupId);
	if (lpGroup == nullptr)
	{
		return false;
	}

	RemoveThumbnail(idx);

	lpGroup->thumbnails.push_back(copyItem);

	return true;
}

XThumbnail* ThumbnailManager::FindThumbnail(XThumbnailId idx)
{
	for (auto& group : m_vecThumbnailGroups)
	{
		for (auto iter = group.thumbnails.begin(); iter != group.thumbnails.end(); iter++)
		{
			if (idx != iter->idx)
			{
				continue;
			}
			return &(*iter);
		}
	}

	return nullptr;
}

bool ThumbnailManager::SerializeThumbnail(CString& strJsonUnicode)
{
	auto CStringToJsonValue = [](const CStringW& strUnicode, rapidjson::Document::AllocatorType& allocator)->rapidjson::Value {
		std::string utf8Str = wstring_to_utf8(strUnicode.GetString());
		return rapidjson::Value(utf8Str.c_str(), static_cast<rapidjson::SizeType>(utf8Str.size()), allocator);
	};

	rapidjson::Document doc(rapidjson::kArrayType);
	rapidjson::Document::AllocatorType& allocator = doc.GetAllocator();

	// 遍历组，直接添加到文档数组中
	for (auto& x : m_vecThumbnailGroups)
	{
		rapidjson::Value group(rapidjson::kObjectType);

		group.AddMember("idx", x.idx, allocator);
		group.AddMember("description", CStringToJsonValue(x.description, allocator), allocator);

		// 创建缩略图数组
		rapidjson::Value thumbnails(rapidjson::kArrayType);
		for (auto& t : x.thumbnails)
		{
			rapidjson::Value thumbnail(rapidjson::kObjectType);

			thumbnail.AddMember("idx", t.idx, allocator);
			thumbnail.AddMember("classType", CStringToJsonValue(t.classType, allocator), allocator);
			thumbnail.AddMember("description", CStringToJsonValue(t.description, allocator), allocator);

			// 创建点数组
			rapidjson::Value points(rapidjson::kArrayType);
			for (auto& p : t.points)
			{
				rapidjson::Value point(rapidjson::kObjectType);
				point.AddMember("x", p.x, allocator);
				point.AddMember("y", p.y, allocator);
				point.AddMember("position", p.position, allocator);
				point.AddMember("unit", p.unit, allocator);

				points.PushBack(point, allocator);
			}
			thumbnail.AddMember("points", points, allocator);

			// 创见 起始端头 和 终点端头 参数
			rapidjson::Value endpoints(rapidjson::kArrayType);

			rapidjson::Value endpoint_start(rapidjson::kObjectType);
			endpoint_start.AddMember("Type", t.endpoints[0].Type, allocator);
			endpoint_start.AddMember("Angle", t.endpoints[0].Angle, allocator);
			endpoint_start.AddMember("BuckRadius", t.endpoints[0].BuckRadius, allocator);
			endpoint_start.AddMember("BuckLength", t.endpoints[0].BuckLength, allocator);
			endpoint_start.AddMember("BendRoatAngle", t.endpoints[0].BendRoatAngle, allocator);

			rapidjson::Value endpoint_end(rapidjson::kObjectType);
			endpoint_end.AddMember("Type", t.endpoints[1].Type, allocator);
			endpoint_end.AddMember("Angle", t.endpoints[1].Angle, allocator);
			endpoint_end.AddMember("BuckRadius", t.endpoints[1].BuckRadius, allocator);
			endpoint_end.AddMember("BuckLength", t.endpoints[1].BuckLength, allocator);
			endpoint_end.AddMember("BendRoatAngle", t.endpoints[1].BendRoatAngle, allocator);

			// 加入端点参数.
			endpoints.PushBack(endpoint_start, allocator);
			endpoints.PushBack(endpoint_end, allocator);

			// 加入简图属性...
			thumbnail.AddMember("endpoints", endpoints, allocator);

			// 加入简图数组....
			thumbnails.PushBack(thumbnail, allocator);
		}
		group.AddMember("thumbnails", thumbnails, allocator);

		// 直接添加到文档数组
		doc.PushBack(group, allocator);
	}

	// 序列化为 JSON 字符串
	rapidjson::StringBuffer buffer;

	rapidjson::Writer<rapidjson::StringBuffer> writer(buffer);
	doc.Accept(writer);

	strJsonUnicode = utf8_to_wstring(buffer.GetString()).c_str();

	return true;
}

bool ThumbnailManager::DeserializeThumbnail(const CString& strJsonUnicode)
{
	// 清空现有数据
	Reset();

	std::string strJsonUtf8 = wstring_to_utf8(strJsonUnicode.GetString());

	rapidjson::Document doc;
	doc.Parse(strJsonUtf8.c_str());

	if (doc.HasParseError() || !doc.IsArray()) 
	{
		return false; // 解析失败或不是数组格式
	}

	// 辅助函数：将 UTF-8 字符串转换为 CString
	auto JsonValueToCString = [](const rapidjson::Value& value) -> CString 
	{
		if (value.IsString()) {
			// 将 UTF-8 转换为 Unicode
			return CString(utf8_to_wstring(value.GetString()).c_str());
		}
		return _T(""); // 返回空字符串
	};

	// 遍历 JSON 数组
	for (rapidjson::SizeType i = 0; i < doc.Size(); i++) 
	{
		const rapidjson::Value& groupValue = doc[i];

		if (!groupValue.IsObject()) 
		{
			continue; // 跳过非对象元素
		}

		// 解析组的基本信息
		XThumbnailGroup group;
		if (groupValue.HasMember("idx") && groupValue["idx"].IsInt())
		{
			group.idx = groupValue["idx"].GetInt();
		}

		// id 为 0 的 单独处理.
		XThumbnailGroup& refgroup = group.idx == 0 ? m_vecThumbnailGroups[0] : group;

		if (groupValue.HasMember("description") && groupValue["description"].IsString()) 
		{
			refgroup.description = JsonValueToCString(groupValue["description"]);
		}

		// 解析缩略图数组
		if (groupValue.HasMember("thumbnails") && groupValue["thumbnails"].IsArray()) 
		{
			const rapidjson::Value& thumbnailsArray = groupValue["thumbnails"];

			for (rapidjson::SizeType j = 0; j < thumbnailsArray.Size(); j++) {
				const rapidjson::Value& thumbnailValue = thumbnailsArray[j];

				if (!thumbnailValue.IsObject()) {
					continue;
				}

				// 解析简图基本信息
				XThumbnail thumbnail;
				if (thumbnailValue.HasMember("idx") && thumbnailValue["idx"].IsInt()) {
					thumbnail.idx = thumbnailValue["idx"].GetInt();
				}

				if (thumbnailValue.HasMember("classType") && thumbnailValue["classType"].IsString()) {
					thumbnail.classType = JsonValueToCString(thumbnailValue["classType"]);
				}

				if (thumbnailValue.HasMember("description") && thumbnailValue["description"].IsString()) {
					thumbnail.description = JsonValueToCString(thumbnailValue["description"]);
				}

				// 解析点数组
				if (thumbnailValue.HasMember("points") && thumbnailValue["points"].IsArray()) {
					const rapidjson::Value& pointsArray = thumbnailValue["points"];

					for (rapidjson::SizeType k = 0; k < pointsArray.Size(); k++) {
						const rapidjson::Value& pointValue = pointsArray[k];

						if (!pointValue.IsObject()) {
							continue;
						}

						// 解析点数据
						XPoint point;
						if (pointValue.HasMember("x") && pointValue["x"].IsNumber()) {
							point.x = pointValue["x"].GetFloat();
						}

						if (pointValue.HasMember("y") && pointValue["y"].IsNumber()) {
							point.y = pointValue["y"].GetFloat();
						}

						if (pointValue.HasMember("position") && pointValue["position"].IsNumber()) {
							point.position = pointValue["position"].GetInt();
						}

						if (pointValue.HasMember("unit") && pointValue["unit"].IsNumber()) {
							point.unit = pointValue["unit"].GetInt();
						}

						thumbnail.points.push_back(point);
					}
				}

				// 解析端点参数数组
				if (thumbnailValue.HasMember("endpoints") && thumbnailValue["endpoints"].IsArray()) {
					const rapidjson::Value& endpointsArray = thumbnailValue["endpoints"];

					int loop = std::min((int)endpointsArray.Size(), 2);
					for (rapidjson::SizeType k = 0; k < loop; k++) {
						
						auto &ep = thumbnail.endpoints[k];
						const rapidjson::Value& epValue = endpointsArray[k];

						if (!epValue.IsObject()) {
							continue;
						}

						if (epValue.HasMember("Type") && epValue["Type"].IsNumber()) {
							ep.Type = (XEndPointsTypeOptsValue)epValue["Type"].GetInt();
						}

						if (epValue.HasMember("Angle") && epValue["Angle"].IsNumber()) {
							ep.Angle = epValue["Angle"].GetFloat();
						}

						if (epValue.HasMember("BuckRadius") && epValue["BuckRadius"].IsNumber()) {
							ep.BuckRadius = epValue["BuckRadius"].GetFloat();
						}

						if (epValue.HasMember("BuckLength") && epValue["BuckLength"].IsNumber()) {
							ep.BuckLength = epValue["BuckLength"].GetFloat();
						}

						if (epValue.HasMember("BendRoatAngle") && epValue["BendRoatAngle"].IsNumber()) {
							ep.BendRoatAngle = epValue["BendRoatAngle"].GetFloat();
						}

					}
					// end for for....
				}

				refgroup.thumbnails.push_back(thumbnail);
			}
		}

		if (refgroup.idx != 0)
		{
			m_vecThumbnailGroups.push_back(group);
		}
	}

	return true;
}