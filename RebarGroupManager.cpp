#include "pch.h"
#include "RebarGroupManager.h"

#include <mutex>
#include "XLogger.h"

RebarGroupManager* RebarGroupManager::GetInstance()
{
	static std::mutex s_mutex;
	static RebarGroupManager* lpInstance = nullptr;

	std::lock_guard<mutex> lock(s_mutex);
	if (lpInstance == nullptr)
	{
		lpInstance = new RebarGroupManager();
	}
	return lpInstance;
}

RebarGroupManager::RebarGroupManager()
{

}

RebarGroupManager::~RebarGroupManager()
{

}

uint64_t RebarGroupManager::CreateBodyNodeRoot(BPEntityId bodyId)
{
	if (!bodyId.isValid())
	{
		xlog("错误, 加入钢筋组 配筋体节点 id 无效");
		return 0;
	}

	auto iter = m_EntityGroupIdMap.find(bodyId);
	if (iter != m_EntityGroupIdMap.end())
	{
		// 已经存在。
		return 0;
	}
	
	ReinDataFun::ReinGroupData data;
	data.BodyID = bodyId;
	data.FaceID.invalidate();
	data.ReferReinID.invalidate();

	uint64_t rootId = m_RebarGroupTreeSet.addNode(0, _T("BodyRoot"), 0);

	m_EntityGroupIdMap[bodyId] = rootId;

	return rootId;
}

uint64_t RebarGroupManager::AddGroup(BPEntityId bodyId, ReinDataFun::ReinGroupData& data, uint64_t groupId)
{
	if (!bodyId.isValid())
	{
		xlog("错误, 加入钢筋组 配筋体节点 id 无效");
		return 0;
	}
	
	uint64_t parentId = FindRebarGroupId(bodyId);
	if (parentId == 0)
	{
		//配筋体 还没有 建立组。这里自动创建。
		parentId = CreateBodyNodeRoot(bodyId);
		if (parentId == 0)
		{
			xlog("配筋体根节点创建失败!");
			return 0;
		}
	}

	// 已经存在该实体id，但不是 配筋体id。出现严重逻辑错误.
	if (!IsReinBodyRootId(bodyId))
	{
		return 0;
	}
	// parent 即配筋体节点 id..
	return AddGroup(parentId, data, groupId);
}

uint64_t RebarGroupManager::AddGroup(uint64_t parent, ReinDataFun::ReinGroupData& data, uint64_t groupId)
{
	CString strName = data.m_strGroupName;
	if(parent == 0)
	{
		xlog("错误，新增组节点 父节点 id 无效");
		return 0;
	}
	uint64_t nGroupId = m_RebarGroupTreeSet.addNode(parent, strName, groupId);
	if (nGroupId == 0)
	{
		return 0;
	}

	if (!SetRebarGroupData(nGroupId, data))
	{
		return 0;
	}
	return nGroupId;
}

bool RebarGroupManager::IsReinBodyRootId(BPEntityId entityId)
{
	uint64_t nGroupId = FindRebarGroupId(entityId);
	xlog("call IsReinBodyRootId: %d, %llu, group id: %llu", entityId.m_modelId, entityId.m_entityId, nGroupId);
	if (nGroupId == 0)
	{
		return false;
	}
	return m_RebarGroupTreeSet.IsRootId(nGroupId);
}

LPCTSTR RebarGroupManager::GetGroupName(uint64_t idx)
{
	return m_RebarGroupTreeSet.getNodeName(idx);
}

bool RebarGroupManager::SetGroupName(uint64_t idx, LPCTSTR lpName)
{
	ReinDataFun::ReinGroupData* lpGroupData = m_RebarGroupTreeSet.getNodeData(idx);
	if (lpGroupData == nullptr)
	{
		return false;
	}

	lpGroupData->m_strGroupName = lpName;

	return true;
}

bool RebarGroupManager::RemoveGroup(uint64_t idx)
{
	// 检查是否根节点。这里的根节点实际上是 配筋体 节点.
	if (m_RebarGroupTreeSet.IsRootId(idx))
	{
		return false;
	}

	auto* reinGroupData = GetRebarGroupData(idx);
	if (reinGroupData != nullptr)
	{
		auto &rebars = reinGroupData->m_vecRebar;
		// 移除钢筋实体...
		for (auto& id : rebars)
		{
			BPEntityPtr lpEntity = BPProject::getActiveProject()->getEntityById(id);
			if (lpEntity == nullptr || !lpEntity->isValid())
			{
				continue;
			}
			lpEntity->deleteFromModel();
		}

		// 移除关联表信息...
		RemoveEntityGroupIdMapRelate(idx);
	}
	
	return m_RebarGroupTreeSet.remove(idx);
}

bool RebarGroupManager::HasGroupChildren(uint64_t idx)
{
	return m_RebarGroupTreeSet.hasChildren(idx);
}

bool RebarGroupManager::GetGroupChildrens(uint64_t groupIdx, vector<uint64_t>& childs)
{
	if (groupIdx <= 0)
	{
		return false;
	}
	if (!m_RebarGroupTreeSet.getChildrens(groupIdx, childs))
	{
		return false;
	}
	return true;
}

bool RebarGroupManager::RemoveEntityFromGroup(BPEntityId entityId)
{
	uint64_t nRebarGroupId = 0;
	auto iter = m_EntityGroupIdMap.find(entityId);
	if (iter == m_EntityGroupIdMap.end())
	{
		return false;
	}
	nRebarGroupId = iter->second;
	// 这里移除的是 该钢筋所属组的 关联信息.
	m_EntityGroupIdMap.erase(iter);

	//从钢筋组 的数据结构 里移除自己的关联信息
	if (nRebarGroupId > 0)
	{
		auto *lpGroupData = GetRebarGroupData(nRebarGroupId);

		if (lpGroupData != nullptr)
		{
			auto& rebars = lpGroupData->m_vecRebar;
			auto iter_rabars = std::find_if(
				rebars.begin(), rebars.end(),
				[&entityId](auto& x)->bool
				{
					return entityId == x;
				});
			if (iter_rabars != rebars.end())
			{
				rebars.erase(iter_rabars);
			}

			lpGroupData->m_nReinNumRG = rebars.size();
		}
	}
	
	// 更新钢筋数据...
	SetRebarGroupStatusByEntityIds(vector<BPEntityId>(1, entityId), RebarType::Single);

	return true;
}

bool RebarGroupManager::SetRebarGroupData(uint64_t groupIdx, ReinDataFun::ReinGroupData& data)
{
	// 暂时这样处理。 优化的事情延后。 2025年9月8日 By HuangMin
	RemoveEntityGroupIdMapRelate(groupIdx);

	// 保存自身id...
	data.nRebarGroupId = groupIdx;
	data.m_strGroupName = m_RebarGroupTreeSet.getNodeName(groupIdx);
	// 兼容处理。。很多以前的函数还需要参考钢筋 这个变量。
	if (data.m_vecRebar.size() > 0)
	{
		data.ReferReinID = data.m_vecRebar[0];
	}

	// 写入....
	if (!m_RebarGroupTreeSet.setNodeData(groupIdx, data))
	{
		return false;
	}

	// 建立 3D 实体id  到 分组的管理映射表...
	auto& newRebars = data.m_vecRebar;
	for (auto& x : newRebars)
	{
		m_EntityGroupIdMap[x] = groupIdx;
	}

	return true;
}

ReinDataFun::ReinGroupData* RebarGroupManager::GetRebarGroupData(uint64_t groupIdx)
{
	return m_RebarGroupTreeSet.getNodeData(groupIdx);
}

bool RebarGroupManager::GetRebarGroupEntitiesRecursion(uint64_t groupIdx, OUT vector<BPEntityId> &entities, int32_t max_depth)
{
	if (max_depth <= 0)
	{
		return false;
	}

	// 获取本节点自己的...
	vector<BPEntityId> vecGroupEntityIds;
	GetRebarGroupEntityList(groupIdx, vecGroupEntityIds);
	if (!vecGroupEntityIds.empty())
	{
		entities.insert(entities.end(), vecGroupEntityIds.begin(), vecGroupEntityIds.end());
	}

	// 递归获取子节点...
	vector<uint64_t> childIdxs;
	GetGroupChildrens(groupIdx, childIdxs);

	for (uint64_t& idx : childIdxs)
	{
		GetRebarGroupEntitiesRecursion(idx, entities, max_depth - 1);
	}

	return true;
}

uint64_t RebarGroupManager::FindRebarGroupId(BPEntityId rebarEntityId)
{
	auto iter = m_EntityGroupIdMap.find(rebarEntityId);
	if (iter == m_EntityGroupIdMap.end())
	{
		return 0;
	}
	return iter->second;
}

uint64_t RebarGroupManager::GetRebarGroupBodyId(BPEntityId rebarEntityId)
{
	uint64_t nGroupId = FindRebarGroupId(rebarEntityId);

	return m_RebarGroupTreeSet.getParentTopId(nGroupId);
}

uint64_t RebarGroupManager::GetRebarGroupBodyId(uint64_t groupId)
{
	return m_RebarGroupTreeSet.getParentTopId(groupId);
}

bool RebarGroupManager::SetRebarGroupEntityList(uint64_t groupIdx, vector<BPEntityId>& vecRebars)
{
	RemoveEntityGroupIdMapRelate(groupIdx);

	auto* lpRebarGroupData = GetRebarGroupData(groupIdx);

	if (lpRebarGroupData == nullptr)
	{
		return false;
	}

	vector<BPEntityId>& vecGroupRebarIds = lpRebarGroupData->m_vecRebar;

	// 当前没有钢筋。。需要初始化组的 一些数据...
	lpRebarGroupData->ReferReinID.invalidate();
	lpRebarGroupData->BodyID.invalidate();
	lpRebarGroupData->FaceID.invalidate();

	// 如果新的 钢筋 有效...
	if (vecRebars.size() > 0)
	{
		lpRebarGroupData->ReferReinID = vecRebars.front();
		lpRebarGroupData->FaceID = CalcFaceIdByRebarId(lpRebarGroupData->ReferReinID);
		lpRebarGroupData->BodyID = CalcReinBodyIdByFaceId(lpRebarGroupData->FaceID);
	}
	
	vecGroupRebarIds = vecRebars;
	
	for (auto &x : vecGroupRebarIds)
	{
		m_EntityGroupIdMap[x] = groupIdx;
	}

	lpRebarGroupData->m_nReinNumRG = vecGroupRebarIds.size();
	

	return true;
}

bool RebarGroupManager::GetRebarGroupEntityList(uint64_t groupIdx, OUT vector<BPEntityId>& vecRebars)
{
	vecRebars.clear();

	auto* reinGroupData = GetRebarGroupData(groupIdx);

	if (reinGroupData == nullptr)
	{
		return false;
	}

	vecRebars = reinGroupData->m_vecRebar;

	return true;
}

bool RebarGroupManager::AppendRebarGroupEntityList(uint64_t groupIdx, vector<BPEntityId>& vecRebars)
{
	auto* lpRebarGroupData = GetRebarGroupData(groupIdx);

	if (lpRebarGroupData == nullptr)
	{
		return false;
	}

	// 需要从原组中移除(如果存在组)....
	for (auto& id : vecRebars)
	{
		auto iter = m_EntityGroupIdMap.find(id);
		if (iter == m_EntityGroupIdMap.end())
		{
			continue;
		}
		uint64_t oriGroupId = iter->second;

		auto *data = m_RebarGroupTreeSet.getNodeData(oriGroupId);
		if (data != nullptr)
		{
			vector<BPEntityId>& entities = data->m_vecRebar;
			auto iter_entId = std::find_if(
				entities.begin(), entities.end(),
				[&id](BPEntityId& x)->bool {
					return x == id;
				});
			if (iter_entId != entities.end())
			{
				entities.erase(iter_entId);
			}
		}
		m_EntityGroupIdMap.erase(iter);
	}

	vector<BPEntityId>& vecGroupRebarIds = lpRebarGroupData->m_vecRebar;

	if (vecGroupRebarIds.empty())
	{
		// 当前没有钢筋。。需要初始化组的 一些数据...
		lpRebarGroupData->ReferReinID.invalidate();
		lpRebarGroupData->BodyID.invalidate();
		lpRebarGroupData->FaceID.invalidate();

		// 如果新的 钢筋 有效...
		if (vecRebars.size() > 0)
		{
			lpRebarGroupData->ReferReinID = vecRebars.front();
			lpRebarGroupData->FaceID = CalcFaceIdByRebarId(lpRebarGroupData->ReferReinID);
			lpRebarGroupData->BodyID = CalcReinBodyIdByFaceId(lpRebarGroupData->FaceID);
		}
	}
	vecGroupRebarIds.insert(vecGroupRebarIds.end(), vecRebars.begin(), vecRebars.end());

	for (auto& x : vecGroupRebarIds)
	{
		m_EntityGroupIdMap[x] = groupIdx;
	}

	lpRebarGroupData->m_nReinNumRG = vecGroupRebarIds.size();

	SetRebarGroupStatusByEntityIds(vecRebars, RebarType::Group);

	return true;
}

void RebarGroupManager::RemoveEntityGroupIdMapRelate(uint64_t groupIdx)
{
	auto* reinGroupData = GetRebarGroupData(groupIdx);
	if (reinGroupData == nullptr)
	{
		return;
	}
	// 移除组关联状态...
	auto& rebars = reinGroupData->m_vecRebar;
	for (auto& x : rebars)
	{
		auto iter = m_EntityGroupIdMap.find(x);
		if (iter == m_EntityGroupIdMap.end())
		{
			continue;
		}
		m_EntityGroupIdMap.erase(iter);
	}

	// 重置状态为 single
	SetRebarGroupStatusByEntityIds(rebars, RebarType::Single);

	rebars.clear();
}

uint64_t RebarGroupManager::GetRebarGroupParentId(uint64_t groupIdx)
{
	return m_RebarGroupTreeSet.getParentId(groupIdx);
}


uint64_t RebarGroupManager::MergeRebarGroup(uint64_t parent, LPCTSTR groupName, vector<uint64_t> &vecGroupIds)
{
	if (vecGroupIds.empty())
	{
		return 0;
	}
	uint64_t parentId = m_RebarGroupTreeSet.getParentId(vecGroupIds.front());
	if (parentId == 0)
	{
		return 0;
	}

	for (auto& x : vecGroupIds)
	{
		if (m_RebarGroupTreeSet.getParentId(x) != parentId)
		{
			// 父节点不一致...
			return 0;
		}
	}

	// 获取第一个子组数据 清理后 赋值给 组合节点.
	ReinDataFun::ReinGroupData *lpNodeData = m_RebarGroupTreeSet.getNodeData(vecGroupIds.front());
	if (lpNodeData == nullptr)
	{
		xlog("获取钢筋组数据为空。");
		return false;
	}

	// 合并后还有一个 组数据需要赋值(这里要 除去 钢筋 实体id 集合... 那个是 下级组的。)
	ReinDataFun::ReinGroupData combineData;
	combineData = *lpNodeData;

	// 开始清理 3D模型实体 相关数据
	combineData.m_strGroupName = groupName;
	combineData.m_vecRebar.clear();				// 所有的钢筋 id
#if 0
	combineData.m_vecLayerRebar.clear();		// 暂时无用。
	combineData.m_vecReinGroupData.clear();		// 合并拆分使用.

	// combineData.StateStack;//状态栈
	combineData.OrgDatamap.clear();			//源数据
	combineData.CuttingDatamap.clear();
	combineData.LinkDatamap.clear();

	//钢筋组加密状态集
	combineData.ReinGroupJMDataMap.clear();
	//钢筋组加密实体数据集
	combineData.ReinGroupJMDatas.clear();

	combineData.vecOrgData.clear();//源数据
	combineData.vecCuttingData.clear();
	combineData.vecLinkData.clear();
#endif

	// 检验通过...
	// 共同父节点下 新建一个组...
	uint64_t nMergeGroupId = AddGroup(parentId, combineData);
	if (nMergeGroupId == 0)
	{
		return 0;
	}
	for (uint64_t& idx : vecGroupIds)
	{
		xlog("设置组（%lu）的父节点为：%u", idx, nMergeGroupId);
		// 设置他们新的父节点。(内部会自动将父节点 加入 自己)
		m_RebarGroupTreeSet.setNodeParent(idx, nMergeGroupId);
	}

	vector<uint64_t> childrens;
	m_RebarGroupTreeSet.getChildrens(nMergeGroupId, childrens);
	xlog("合并后的组{%llu} children 大小: %u", nMergeGroupId, childrens.size());

	return nMergeGroupId;
}


bool RebarGroupManager::SplitRebarGroup(uint64_t groupId)
{
	if (groupId == 0)
	{
		return false;
	}
	// 根节点无法拆分
	if (m_RebarGroupTreeSet.IsRootId(groupId))
	{
		xlog("根节点无法拆分...");
		return false;
	}
	
	if (!m_RebarGroupTreeSet.hasChildren(groupId))
	{
		xlog("节点[%llu]没有子节点...", groupId);
		return false;
	}

	// 自己组的 钢筋 变为 单钢筋...
	ReinDataFun::ReinGroupData* lpGroupData = GetRebarGroupData(groupId);
	if (lpGroupData != nullptr)
	{
		vector<BPEntityId> &vecRebars = lpGroupData->m_vecRebar;
		SetRebarGroupStatusByEntityIds(vecRebars, RebarType::Single);
	}
	return m_RebarGroupTreeSet.remove(groupId);
}

bool RebarGroupManager::GetRebarSetsByBodyId(BPEntityId bodyId, OUT vector<BPEntityId> &vecRebarEntities)
{
	vecRebarEntities.clear();

	auto iter = m_EntityGroupIdMap.find(bodyId);
	if (iter == m_EntityGroupIdMap.end())
	{
		return false;
	}
	vector<uint64_t> vecChildIds;
	if (!m_RebarGroupTreeSet.getChildrens(iter->second, vecChildIds))
	{
		return false;
	}

	for (uint64_t &groupId : vecChildIds)
	{
		GetRebarGroupEntitiesRecursion(groupId, vecRebarEntities);
	}

	return true;
}

bool RebarGroupManager::GetRebarSetsByBodyFaceId(BPEntityId faceId, OUT vector<BPEntityId> &vecRebarEntities)
{
	vecRebarEntities.clear();
	
	BPEntityId bodyId = CalcReinBodyIdByFaceId(faceId);

	p3d::PString strClassName;
	vector<BPEntityId> vecBodyEntityIds;
	GetRebarSetsByBodyId(bodyId, vecBodyEntityIds);
	for (auto& x : vecBodyEntityIds)
	{
		BPEntityPtr lpEntity = BPProject::getActiveProject()->getEntityById(x);
		IBPObjectPtr ptrPbObj = BPObjectExtensionManager::getInstance().getBPObject(*lpEntity);
		if (ptrPbObj == nullptr)
		{
			continue;
		}

		lpEntity->getClassName(strClassName);
		if (strClassName == _T(PBM_CLASS_LineRebar))
		{
			TbdpLineRebar* lpLineRebar = dynamic_cast<TbdpLineRebar*>(ptrPbObj.get());
			if (lpLineRebar->m_nFaceID == faceId.m_entityId)
			{
				vecRebarEntities.push_back(lpEntity->getEntityId());
			}
		}
		else if (strClassName == _T(PBM_CLASS_HoopRein))
		{
			TbdpHoopRebar* lpHoopRebar = dynamic_cast<TbdpHoopRebar*>(ptrPbObj.get());
			if (lpHoopRebar->m_nFaceID == faceId.m_entityId)
			{
				vecRebarEntities.push_back(lpEntity->getEntityId());
			}
		}
		else if (strClassName == _T(PBM_CLASS_PointRebar))
		{
			TbdpPointRebar* lpPointRebar = dynamic_cast<TbdpPointRebar*>(ptrPbObj.get());
			if (lpPointRebar->m_nFaceID == faceId.m_entityId)
			{
				vecRebarEntities.push_back(lpEntity->getEntityId());
			}
		}
	}
	return true;
}

vector<ReinDataFun::ReinGroupData*> RebarGroupManager::GetAllRebarGroupData()
{
	return m_RebarGroupTreeSet.getAllNodeData();
}

BPEntityId RebarGroupManager::GetReinBodyIdByFaceId(BPEntityId faceId)
{
	return CalcReinBodyIdByFaceId(faceId);
}

BPEntityId RebarGroupManager::CalcReinBodyIdByFaceId(BPEntityId faceId)
{
	TbdpRebarFace rebarFace;
	BPEntityPtr lpFaceEntity = BPProject::getActiveProject()->getEntityById(faceId);
	rebarFace.initFromData(*BPDataUtil::getDataOnEntity(*lpFaceEntity));

	//
	const int32_t nModelId = lpFaceEntity->getBPModel()->getModelId().m_id;
	
	// 构建 bodyId
	return BPEntityId(nModelId, rebarFace.m_nReinforcementBodyID);
}

BPEntityId RebarGroupManager::CalcFaceIdByRebarId(BPEntityId reabrId)
{
	BPEntityId faceId;
	faceId.invalidate();


	p3d::PString strClassName;
	BPEntityPtr lpEntity = BPProject::getActiveProject()->getEntityById(reabrId);
	const PModelId modelId = lpEntity->getEntityId().m_modelId;

	lpEntity->getClassName(strClassName);
	if (strClassName == _T(PBM_CLASS_LineRebar))
	{
		TbdpLineRebar rebar;
		rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
		faceId = BPEntityId(modelId, rebar.m_nFaceID);
	}
	else if (strClassName == _T(PBM_CLASS_HoopRein))
	{
		TbdpHoopRebar rebar;
		rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
		faceId = BPEntityId(modelId, rebar.m_nFaceID);
	}
	else if (strClassName == _T(PBM_CLASS_PointRebar))
	{
		TbdpPointRebar rebar;
		rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
		faceId = BPEntityId(modelId, rebar.m_nFaceID);
	}

	return faceId;
}

void RebarGroupManager::SetRebarGroupStatusByEntityIds(vector<BPEntityId> vecIds, RebarType type)
{
	p3d::PString strClassName;
	for (auto& entityId : vecIds)
	{
		BPEntityPtr lpEntity = BPProject::getActiveProject()->getEntityById(entityId);
		lpEntity->getClassName(strClassName);
		if (strClassName == _T(PBM_CLASS_LineRebar))
		{
			TbdpLineRebar rebar;
			rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
			rebar.m_eRebarType = type;
			rebar.replaceInProject(*lpEntity->getBPProject());
		}
		else if (strClassName == _T(PBM_CLASS_HoopRein))
		{
			TbdpHoopRebar rebar;
			rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
			rebar.m_eRebarType = type;
			rebar.replaceInProject(*lpEntity->getBPProject());
		}
		else if (strClassName == _T(PBM_CLASS_PointRebar))
		{
			TbdpPointRebar rebar;
			rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
			rebar.m_eRebarType = type;
			rebar.replaceInProject(*lpEntity->getBPProject());
		}
	}
}