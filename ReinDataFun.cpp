#pragma once
#include "pch.h"
#include <chrono>
#include <iomanip>
#include "TbdpLineRebar.h"
#include "TbdpHoopRebar.h"
#include "TbdpPointRebar.h"
#include "ReinforcementFace.h"

#include "ReinDataFun.h"
#include "adsarxfunc/ADSARXFUN.h"

#include "ParametricDesign/ParametricDesignModel/ParametricDesignModelAPI.h"
#include "ParametricDesign/ParametricDesignModel/PBPrSection.h"
#include "ParametricDesign/ParametricDesignTool/PBUserToolBase.h"
#include "ParametricDesign/ParametricDesignTool/ButtonEventUtil.h"
#include "ParametricDesign/ParametricCore/SelPolyfaceInfo.h"
#include "ParametricDesign/ParametricCore/PrRectPlacePts.h"

#include "TBDP/Core/TbdpAlgorithm/TbLineString.h"
#include "TBDP/Core/TbdpGeoAlignment/LinearElementUtil.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"

#include "ReinBodyTreeDlg.h"

#include "RebarGroupManager.h"


using namespace ReinDataFun;
using namespace TbdpAlgorithm;
using namespace TbdpGeoAlignment;

bool ReinDataFun::getCCLicense(wstring strName)
{
	return true;
	if (strName.length() <= 0)
		return false;

	int nProductID = 6013;
	wstring strVersion = L"1.0";
	if (!CCLicenseHelper::ProductCanUse(nProductID, strVersion))
		return false;
	CCLicenseHelper::SendLog(nProductID, strVersion, strName);
	return true;
}

bool ReinDataFun::UpdataReinGroupState(ReinGroupData* pOldData, int nState)
{
	if (pOldData == NULL)
		return false;
	BPProjectP pProject = BIMBase::Core::BPApplication::getInstance().getProjectManager()->getMainProject();
	ReinBodyTreeDlg* TreeDlg = ReinBodyTreeDlg::getInstance();

	switch (nState)
	{
	case 1://裁剪完
	{
		//把数据替换装入vecCuttingData
		for (auto iter_Id : pOldData->m_vecRebar)
		{
			BPEntityPtr pbEntityPtr = pProject->getEntityById(iter_Id);
			if (pbEntityPtr == NULL)
				return false;
			TbdpLineRebar pbRebar;
			pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pbEntityPtr));
			segLine pbLine;
			pbLine.nModelID = pbEntityPtr->getEntityId().m_modelId.getValue();
			pbLine.nEntityID = pbEntityPtr->getEntityId().m_entityId;
			pbLine.ptStart = pbRebar.m_ptStart;
			pbLine.ptEnd = pbRebar.m_ptEnd;
			pOldData->vecCuttingData.push_back(pbLine);
			pbEntityPtr->deleteFromModel();
		}
		break;
	}
	case 2://搭接完
	{
		//把数据替换装入vecLinkData
		for (auto iter_Id : pOldData->m_vecRebar)
		{
			BPEntityPtr pbEntityPtr = pProject->getEntityById(iter_Id);
			if (pbEntityPtr == NULL)
				return false;
			TbdpLineRebar pbRebar;
			pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pbEntityPtr));
			segLine pbLine;
			pbLine.nModelID = pbEntityPtr->getEntityId().m_modelId.getValue();
			pbLine.nEntityID = pbEntityPtr->getEntityId().m_entityId;
			pbLine.ptStart = pbRebar.m_ptStart;
			pbLine.ptEnd = pbRebar.m_ptEnd;
			pOldData->vecLinkData.push_back(pbLine);
			pbEntityPtr->deleteFromModel();
		}
		break;
	}
	default:
		return false;
	}

	pOldData->StateStack.push(nState);//当前操作压栈
	return true;
}

CString ReinDataFun::getStrPrefixByStack_Top(int nState)
{
	switch (nState)
	{
	case 0:
		return NULL;
	case 1:
		return L"裁剪";
	case 2:
		return L"搭接";
	default:
		break;
	}
	return CString();
}

//钢筋组状态撤销
bool ReinDataFun::RevokeReinGroupState(ReinGroupData* pData, BPDataPtr RebarData)
{
	//判断是否有状态栈
	if (pData->StateStack.empty())
		return false;

	//获取项目
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();

	//先实例化直筋数据
	TbdpLineRebar rebar;
	rebar.initFromData(*RebarData);

	//判断钢筋组类型
	switch (pData->StateStack.top())
	{
	case GeometryState::CuttingChange: //裁剪完的状态
	{
		
	}
	break;
	case GeometryState::LinkChange: //搭接完的状态
	{

	}
	break;
	case GeometryState::EncryptionChange: //加密完的状态
	{
		//复制直筋数据
		TbdpLineRebar rebarTemp;
		rebarTemp = rebar;
		//修改标识前缀
		rebarTemp.m_strPrefix = L"";
		//修改直径
		rebarTemp.m_dDiameter = pData->m_dReinRadiusRG; //此时的直径实际上为半径

		/*   获取树节点数据   */
		BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
		if (pProjectManager == nullptr)
			return FALSE;
		BPEntityPtr pSelEnt = BPSelectionSetManager::getInstance().getEntityByIndex(0);
		//获取当前模型空间
		PModelId curModelId = pSelEnt->getBPModel()->getModelId();
		if (pSelEnt.isNull())
			return FALSE;
		//获取类名
		Utf8String className = BPDataUtil::getDataOnEntity(*pSelEnt)->getClassName();
		CString strNodeNum;
		//实例化直筋
		TbdpLineRebar pbRebar;
		pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));
		strNodeNum.Format(_T("%d"), pbRebar.m_nReferRebar_entityId);
		CString strNode = pbRebar.m_strPrefix.c_str();
		CString strNode2 = L"直筋";
		strNode2 += strNodeNum;
		strNode += strNode2;
		//获取树上的节点（item）
		HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
		if (!SelectItem)
			return false;
		//获取层级（再次验证是否为树的第四层）
		int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
		if (nLevel != 4)
			return false;
		HTREEITEM SelectItemParent = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
		//获取树上挂载的实体数据
		DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItemParent);
		//转换实体数据集
		ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
		if (!pData)
			return false;


		//先销毁实体
		//根据加密直筋数据源创建实体
		for (auto it : pData->ReinGroupJMDataMap)
		{
			//创建实体id
			BPEntityId tempEntityIdJM(curModelId, it.first);
			//删除实体模型
			pProject->getEntityById(tempEntityIdJM)->deleteFromModel();
			//删除钢筋组中所存的实体id
			pData->m_vecRebar.erase(std::remove(pData->m_vecRebar.begin(), pData->m_vecRebar.end(), tempEntityIdJM), pData->m_vecRebar.end());
		}
		//添加实体
		//根据原数据还原实体
		for (auto it : pData->OrgDatamap)
		{
			//拷贝实体数据
			TbdpLineRebar rebarTempY;
			rebarTempY = rebarTemp;
			//修改起止点
			rebarTempY.m_ptStart = it.second.ptStart; //起
			rebarTempY.m_ptEnd = it.second.ptEnd; //止
			//添加到项目中
			P3DStatus status = rebarTempY.addToProject(*pProject, curModelId);
			if (status != SUCCESS)
				return false;
			//获取实体id
			BPDataKey datakeyY = rebarTempY.getDataKey();
			BPEntityId entityId_tbdpRebarY = BPEntityUtil::getPrimaryEntityWithData(*pProject, datakeyY, curModelId);
			//塞入钢筋组中所存的实体id
			pData->m_vecRebar.push_back(entityId_tbdpRebarY);
		}

		//先清空源数据
		pData->OrgDatamap.clear();
		//清空加密数据
		pData->ReinGroupJMDataMap.clear();
		//对树进行数据清除
		pData->ReinGroupJMDatas.clear(); //ReinGroupData树节点中的加密部分赋空

		//更新树节点
		//更新钢筋组数据
		ReinBodyTreeDlg::getInstance()->m_tree.SetItemData(SelectItemParent, DWORD_PTR(pData));
		//更新节点名
		CString strNode3 = L"直筋";
		strNode3 += strNodeNum;
		ReinBodyTreeDlg::getInstance()->m_tree.SetItemText(SelectItem, strNode3); //修改树节点名
	}
	break;
	default:
		return false;
		break;
	}
	//撤销状态栈
	pData->StateStack.pop();
	return true;
}

bool ReinDataFun::AddRebarIDToReinforcement(BPEntityId rebarID)
{
	HTREEITEM selectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetSelectedItem();
	if (GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, selectItem) != 4)
		return false;

	HTREEITEM ReinforcementItem = OnGetRootNode(ReinBodyTreeDlg::getInstance()->m_tree, selectItem);
	DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(ReinforcementItem);
	/*
	ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
	pData->vecRebars.push_back(rebarID);
	ReinBodyTreeDlg::getInstance()->m_tree.SetItemData(ReinforcementItem, DWORD_PTR(pData));
	*/
	return true;
}

bool ReinDataFun::DeleteRebarIDFromReinforcement(BPEntityId rebarID, HTREEITEM Item)
{
	HTREEITEM ReinforcementItem = OnGetRootNode(ReinBodyTreeDlg::getInstance()->m_tree, Item);
	DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(ReinforcementItem);
	ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
	pData->vecRebars.erase(std::remove(pData->vecRebars.begin(), pData->vecRebars.end(), rebarID), pData->vecRebars.end());
	ReinBodyTreeDlg::getInstance()->m_tree.SetItemData(ReinforcementItem, DWORD_PTR(pData));

	return true;
			
}

bool ReinDataFun::GetReinforcementRebarGroupItems(vector<HTREEITEM>& RebarGroupItems, HTREEITEM ReinforcementItem)
{
	ReinBodyTreeDlg* treeDlg = ReinBodyTreeDlg::getInstance();
	std::vector<HTREEITEM> vecItems;
	TraverseNodesAtDepth(treeDlg->m_tree, ReinforcementItem, 4, 1, RebarGroupItems);
	for (auto it = RebarGroupItems.begin(); it != RebarGroupItems.end();)
	{
		if (treeDlg->m_tree.GetItemText(treeDlg->m_tree.GetParentItem(treeDlg->m_tree.GetParentItem(*it))) == L"配筋组")
		{
			++it; // 保留此项，移动到下一项
			continue;
		}
		it = RebarGroupItems.erase(it);
	}

	return true;
}

bool ReinDataFun::initReinGroupData(BPEntityPtr inRebarEntPtr, ReinGroupData* outDataPtr)
{
	if (!inRebarEntPtr.isValid())
	{
		return false;
	}

	BPDataPtr dataPrtr = BPDataUtil::getDataOnEntity(*inRebarEntPtr);
	p3d::PString pstrName;
	inRebarEntPtr->getClassName(pstrName);
	outDataPtr->m_strClassName = pstrName.c_str();
	if (pstrName == PBM_CLASS_LineRebar_W)
	{
		TbdpLineRebar rein;
		rein.initFromData(*dataPrtr);
		outDataPtr->m_strPrefix = rein.m_strPrefix.c_str();// 基础属性
		outDataPtr->m_eRebarType = RebarType::Group;
		outDataPtr->m_strRebarBody = rein.m_strRebarBody.c_str();
		outDataPtr->m_eRebarGrade = rein.m_eRebarGrade;
		outDataPtr->m_dReinRadiusRG = rein.m_dDiameter;
		outDataPtr->m_dReinBuckingRG = rein.m_dRebarBucking;
		outDataPtr->m_ColorRG = Tbdp::Color_ColorToPoint(rein.m_nColor);

		// 偏移参数
		outDataPtr->m_dStartOffsetRG = rein.m_dStartOffset;
		outDataPtr->m_dEndOffsetRG = rein.m_dEndOffset;
		outDataPtr->m_dFaceOutOffsetRG = rein.m_dFaceOutOffset;

		// 起始端参数
		outDataPtr->m_nSAngleType = rein.m_nSAngleType;
		outDataPtr->m_dSAngle = rein.m_dSAngle;
		outDataPtr->m_dSBuckRadius = rein.m_dSBuckRadius;
		outDataPtr->m_dSBuckLength = rein.m_dSBuckLength;
		outDataPtr->m_dSBendRoatAngle = rein.m_dSBendRoatAngle;

		// 终止端参数
		outDataPtr->m_nEAngleType = rein.m_nEAngleType;
		outDataPtr->m_dEAngle = rein.m_dEAngle;
		outDataPtr->m_dEBuckRadius = rein.m_dEBuckRadius;
		outDataPtr->m_dEBuckLength = rein.m_dEBuckLength;
		outDataPtr->m_dEBendRoatAngle = rein.m_dEBendRoatAngle;
	}
	else if (pstrName == PBM_CLASS_HoopRein_W)
	{
		TbdpHoopRebar pbHoopRein;
		pbHoopRein.initFromData(*dataPrtr);
		outDataPtr->m_strGroupName = pbHoopRein.m_strRebarName.c_str();
		outDataPtr->m_strPrefix = pbHoopRein.m_strPrefix.c_str();
		outDataPtr->m_eRebarType = pbHoopRein.m_eForceType;
		outDataPtr->m_strRebarBody = pbHoopRein.m_strRebarBody.c_str();
		outDataPtr->m_eRebarGrade = pbHoopRein.m_eRebarGrade;
		outDataPtr->m_dReinRadiusRG = pbHoopRein.m_dDiameter;
		outDataPtr->m_dReinBuckingRG = pbHoopRein.m_dRebarBucking;
		outDataPtr->m_ColorRG = Tbdp::Color_ColorToPoint(pbHoopRein.m_nColor);

		outDataPtr->m_dFaceOffsetRG = pbHoopRein.m_dFaceOffset;
		outDataPtr->m_dFaceOutOffsetRG = pbHoopRein.m_dFaceOutOffset;

		// 起始端参数
		outDataPtr->m_nSAngleType = pbHoopRein.m_nSAngleType;
		outDataPtr->m_dSAngle = pbHoopRein.m_dSAngle;
		outDataPtr->m_dSBuckRadius = pbHoopRein.m_dSBuckRadius;
		outDataPtr->m_dSBuckLength = pbHoopRein.m_dSBuckLength;

		// 终止端参数
		outDataPtr->m_nEAngleType = pbHoopRein.m_nEAngleType;
		outDataPtr->m_dEAngle = pbHoopRein.m_dEAngle;
		outDataPtr->m_dEBuckRadius = pbHoopRein.m_dEBuckRadius;
		outDataPtr->m_dEBuckLength = pbHoopRein.m_dEBuckLength;

		// 端头错位类型
		outDataPtr->m_eBendMissType = pbHoopRein.m_eBendMissType;
	}
	else if (pstrName == PBM_CLASS_PointRebar_W)
	{
		TbdpPointRebar pbPointRein;
		pbPointRein.initFromData(*dataPrtr);

		// 基础属性
		outDataPtr->m_strGroupName = pbPointRein.m_strRebarName.c_str();
		outDataPtr->m_strPrefix = pbPointRein.m_strPrefix.c_str();
		outDataPtr->m_eRebarType = pbPointRein.m_eForceType;
		outDataPtr->m_strRebarBody = pbPointRein.m_strRebarBody.c_str();
		outDataPtr->m_eRebarGrade = pbPointRein.m_eRebarGrade;
		outDataPtr->m_dReinRadiusRG = pbPointRein.m_dDiameter;
		outDataPtr->m_dReinBuckingRG = pbPointRein.m_dRebarBucking;
		outDataPtr->m_ColorRG = Tbdp::Color_ColorToPoint(pbPointRein.m_nColor);

		// 偏移参数
		outDataPtr->m_dStartOffsetRG = pbPointRein.m_dStartOffset;
		outDataPtr->m_dEndOffsetRG = pbPointRein.m_dEndOffset;
		outDataPtr->m_dFaceOffsetRG = pbPointRein.m_dFaceOffset;
		outDataPtr->m_dFaceOutOffsetRG = pbPointRein.m_dFaceOutOffset;
	}
	else
	{
		return false;
	}
	return true;
}

bool ReinDataFun::initRebarDataFromGroup(BPEntityPtr lpEntity, const ReinGroupData* lpGroupData)
{
	if (lpEntity == nullptr || lpGroupData == nullptr)
	{
		return false;
	}

	BPDataPtr lpEntityData = BPDataUtil::getDataOnEntity(*lpEntity);
	p3d::PString strEntityClassName;
	lpEntity->getClassName(strEntityClassName);

	if (strEntityClassName == PBM_CLASS_LineRebar_W)
	{
		TbdpLineRebar lineRebar;
		lineRebar.initFromData(*lpEntityData);

		lineRebar.m_eRebarType = RebarType::Group;
		lineRebar.m_strPrefix = lpGroupData->m_strPrefix;
		lineRebar.m_strRebarBody = lpGroupData->m_strRebarBody;
		lineRebar.m_eRebarGrade = lpGroupData->m_eRebarGrade;
		lineRebar.m_dDiameter = lpGroupData->m_dReinRadiusRG;
		lineRebar.m_dRebarBucking = lpGroupData->m_dReinBuckingRG;
		//lineRebar.m_ColorRG = Tbdp::Color_ColorToPoint(lpGroupData->m_nColor);
		lineRebar.m_nColor.SetColors(
			(BYTE)lpGroupData->m_ColorRG.x, 
			(BYTE)lpGroupData->m_ColorRG.y, 
			(BYTE)lpGroupData->m_ColorRG.y,
			0);

		// 偏移参数
		lineRebar.m_dStartOffset = lpGroupData->m_dStartOffsetRG;
		lineRebar.m_dEndOffset = lpGroupData->m_dEndOffsetRG;
		lineRebar.m_dFaceOutOffset = lpGroupData->m_dFaceOutOffsetRG;

		// 起始端参数
		lineRebar.m_nSAngleType = lpGroupData->m_nSAngleType;
		lineRebar.m_dSAngle = lpGroupData->m_dSAngle;
		lineRebar.m_dSBuckRadius = lpGroupData->m_dSBuckRadius;
		lineRebar.m_dSBuckLength = lpGroupData->m_dSBuckLength;
		lineRebar.m_dSBendRoatAngle = lpGroupData->m_dSBendRoatAngle;

		// 终止端参数
		lineRebar.m_nEAngleType = lpGroupData->m_nEAngleType;
		lineRebar.m_dEAngle = lpGroupData->m_dEAngle;
		lineRebar.m_dEBuckRadius = lpGroupData->m_dEBuckRadius;
		lineRebar.m_dEBuckLength = lpGroupData->m_dEBuckLength;
		lineRebar.m_dEBendRoatAngle = lpGroupData->m_dEBendRoatAngle;

		lineRebar.replaceInProject(*lpEntity->getBPProject());
	}
	else if (strEntityClassName == PBM_CLASS_HoopRein_W)
	{
		TbdpHoopRebar hoopRebar;
		hoopRebar.initFromData(*lpEntityData);

		hoopRebar.m_eRebarType = RebarType::Group;
		hoopRebar.m_strRebarName = lpGroupData->m_strGroupName;
		hoopRebar.m_strPrefix = lpGroupData->m_strPrefix;
		//钢筋类型定义
		hoopRebar.m_eForceType = lpGroupData->m_eRebarType;
		
		hoopRebar.m_strRebarBody = lpGroupData->m_strRebarBody;
		hoopRebar.m_eRebarGrade = lpGroupData->m_eRebarGrade;
		hoopRebar.m_dDiameter = lpGroupData->m_dReinRadiusRG;
		hoopRebar.m_dRebarBucking = lpGroupData->m_dReinBuckingRG;
		hoopRebar.m_nColor.SetColors(
			(BYTE)lpGroupData->m_ColorRG.x,
			(BYTE)lpGroupData->m_ColorRG.y,
			(BYTE)lpGroupData->m_ColorRG.y,
			0);

		hoopRebar.m_dFaceOffset = lpGroupData->m_dFaceOffsetRG;
		hoopRebar.m_dFaceOutOffset = lpGroupData->m_dFaceOutOffsetRG;

		// 起始端参数
		hoopRebar.m_nSAngleType = lpGroupData->m_nSAngleType;
		hoopRebar.m_dSAngle = lpGroupData->m_dSAngle;
		hoopRebar.m_dSBuckRadius = lpGroupData->m_dSBuckRadius;
		hoopRebar.m_dSBuckLength = lpGroupData->m_dSBuckLength;

		// 终止端参数
		hoopRebar.m_nEAngleType = lpGroupData->m_nEAngleType;
		hoopRebar.m_dEAngle = lpGroupData->m_dEAngle;
		hoopRebar.m_dEBuckRadius = lpGroupData->m_dEBuckRadius;
		hoopRebar.m_dEBuckLength = lpGroupData->m_dEBuckLength;

		// 端头错位类型
		hoopRebar.m_eBendMissType = lpGroupData->m_eBendMissType;

		hoopRebar.replaceInProject(*lpEntity->getBPProject());
	}
	else if (strEntityClassName == PBM_CLASS_PointRebar_W)
	{
		TbdpPointRebar pointRebar;
		pointRebar.initFromData(*lpEntityData);

		pointRebar.m_eRebarType = RebarType::Group;
		// 基础属性
		pointRebar.m_strRebarName = lpGroupData->m_strGroupName;
		pointRebar.m_strPrefix = lpGroupData->m_strPrefix;
		pointRebar.m_eForceType = lpGroupData->m_eRebarType;
		pointRebar.m_strRebarBody = lpGroupData->m_strRebarBody;
		pointRebar.m_eRebarGrade = lpGroupData->m_eRebarGrade;
		pointRebar.m_dDiameter = lpGroupData->m_dReinRadiusRG;
		pointRebar.m_dRebarBucking = lpGroupData->m_dReinBuckingRG;

		pointRebar.m_nColor.SetColors(
			(BYTE)lpGroupData->m_ColorRG.x,
			(BYTE)lpGroupData->m_ColorRG.y,
			(BYTE)lpGroupData->m_ColorRG.y,
			0);

		// 偏移参数
		pointRebar.m_dStartOffset = lpGroupData->m_dStartOffsetRG;
		pointRebar.m_dEndOffset = lpGroupData->m_dEndOffsetRG;
		pointRebar.m_dFaceOffset = lpGroupData->m_dFaceOffsetRG;
		pointRebar.m_dFaceOutOffset = lpGroupData->m_dFaceOutOffsetRG;

		pointRebar.replaceInProject(*lpEntity->getBPProject());
	}
	else
	{
		return false;
	}

	return true;
}

BPEntityId ReinDataFun::getEntityIdbyData(BPProjectP pProject, BPDataKey dataKey)
{
	std::set<BPEntityId> entityIdSet;
	BPDataUtil::getAllBindingEntityFromData(entityIdSet, dataKey, pProject);
	if (entityIdSet.size() == 1)
		for (auto iterEntityID : entityIdSet)
			return iterEntityID;
	
}

ReinGroupData* getGroupDataByEntityId()
{
	return nullptr;
}

ReinGroupData* ReinDataFun::getGroupDataByEntityId(CString strClassName,int nReferRebar_entityId)
{
	CString strNodeNum;
	strNodeNum.Format(_T("%d"), nReferRebar_entityId);
	CString strNode = strClassName + strNodeNum;

	HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
	if (!SelectItem)
		return NULL;
	int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
	if (nLevel != 4)
		return NULL;
	SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
	DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItem);
	ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
	if (!pData)
		return NULL;
	return pData;
}

bool ReinDataFun::findSolidFace(GePlane3d& plane, GeRotMatrix& rot, BPBaseButtonEventCP ev, vector<IBPObjectPtr>& vecObject, BPEntity& entity, GeCurveArrayPtr ptrCurveArray)
{
	SelPolyfaceInfo selFaceInfo;
	if (!ButtonEventUtil::getSelectFaceInfo(selFaceInfo, ev) || !selFaceInfo.getFacePlane(plane))
		return false;

	GeTransform trans = GeTransform::createIdentityMatrix();
	if (!selFaceInfo.getTransform(trans))
		return false;

	trans.getMatrix(rot);

	entity = *(selFaceInfo.m_pEntity);

	//选择参考混凝土
	IBPObjectPtr ptrObject = BPObjectExtensionManager::getInstance().getBPObject(*selFaceInfo.m_pEntity);
	if (ptrObject.isNull())
		return false;

	PrRectPlacePts rectPlacePts;
	selFaceInfo.getRectPlacePts(rectPlacePts);
	IGeCurveBasePtr ptrCurveBase = rectPlacePts.GetRectCurve();
	if (ptrCurveBase.isValid())
	{
		ptrCurveArray->add(ptrCurveBase);
	}

	auto it = std::find_if(vecObject.begin(), vecObject.end(), [&](const IBPObjectPtr& tmp) { return ptrObject->getDataKey() == tmp->getDataKey(); });
	if (it == vecObject.end())
		vecObject.push_back(ptrObject);

	return true;
}

void ReinDataFun::TransViewByRotMatrixAndEntity(const GeRotMatrix& rot, BPEntity entity, GePoint3d ptCenter)
{
	BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (pViewPort == NULL)
		return;

	GeRotMatrix rotNew = rot;
	rotNew.setByInverse(rot);
	pViewPort->setRotMatrix(rotNew);

	BPEntityArray entityArray;
	entityArray.insert(entity);
	pViewPort->zoomToEntity(entityArray);
	
	GePoint3d TempPtCenter;
	pViewPort->getCenter(TempPtCenter);
	GeVec3d vecTemp = GeVec3d::createByStartEnd(TempPtCenter, ptCenter);
	GePoint3d TempPtOrigin;
	pViewPort->getOrigin(TempPtOrigin);
	double dDistance = TempPtOrigin.distance(TempPtCenter);

	GePoint3d  lastOrigin = GePoint3d::create(
		TempPtOrigin.x + vecTemp.x,
		TempPtOrigin.y + vecTemp.y,
		TempPtOrigin.z + vecTemp.z);
	pViewPort->setOrigin(lastOrigin);

	pViewPort->forceHealImmediate();

	return;
}

void ReinDataFun::getPointFromCurveArray(GeCurveArrayR path, GeCurveArrayCR loop, pvector<GePoint3d>& vecLineStringPoints)
{
	int nCurarySize = loop.size();
	for (int i = 0; i < nCurarySize; i++)
	{
		IGeCurveBasePtr ptrCurve = loop.at(i);
		if (IGeCurveBase::CURVE_BASE_TYPE_CurveArray == ptrCurve->getCurveBaseType())
		{
			GeCurveArrayCP pCv = ptrCurve->getChildCurveArrayCP();
			getPointFromCurveArray(path, *pCv, vecLineStringPoints);
		}
		else if (IGeCurveBase::CURVE_BASE_TYPE_LineString == ptrCurve->getCurveBaseType())
		{
			pvector<GePoint3d> const* TempvecLineStringPoints = ptrCurve->getLineStringCP();
			if (TempvecLineStringPoints == NULL) continue;
			int nPoints = TempvecLineStringPoints->size();
			if (nPoints <= 0) continue;
			for (int j = 0; j < nPoints - 1; j++)
			{
				GeSegment3d curveSegment;
				ptrCurve->getSegmentInLineString(curveSegment, j);
				if (curveSegment.getLength() <= 0.001) continue;
				auto it = TempvecLineStringPoints->at(j);
				vecLineStringPoints.push_back(it);
			}
		}
		else
		{
			GePoint3d dStart, dEnd;
			ptrCurve->getStartEndPoint(dStart, dEnd);
			path.push_back(ptrCurve);
			vecLineStringPoints.push_back(dStart);
			vecLineStringPoints.push_back(dEnd);
		}
	}
}

void ReinDataFun::hideModelAllEntity(BPEntityPtr ptrEntity, int viewIndex, int eHideType)
{
	if (ptrEntity == NULL)
		return;
	BPModelBaseP pModle = ptrEntity->getBPModel();
	if (pModle == nullptr)
		return;
	PModelId modelidd = pModle->getModelId();
	BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getViewport(viewIndex);
	if (pViewPort == NULL)
		return;
	::p3d::pset<::BIMBase::BPEntityId> entities;
	BPEntityUtil::getAllVisibleEntities(entities, *pViewPort);
	BIMBase::Core::BPViewShowUtil::showEntities(entities, viewIndex, true);
	if (eHideType == 1)
	{
		BIMBase::Core::BPViewShowUtil::hideEntities(entities, viewIndex, true);

		entities.clear();
		entities.insert(ptrEntity->getEntityId());
		BIMBase::Core::BPViewShowUtil::showEntities(entities, viewIndex, true);
	}
	pViewPort->forceHealImmediate();
}

int ReinDataFun::getFaceRange3d(TbdpRebarFace& face, vector<GePoint3d>& vecRectPts)
{
	if (!face.isValidDataKey())
		return 0;
	BPModelBaseP ptrModel = face.getProject()->getActiveModel();
	if (ptrModel == NULL)
		return 0;

	BPGraphicsPtr ptrGraphics = ptrModel->createPhysicalGraphics();
	if (ptrGraphics.isNull())
		return 0;
	GeVec3d vecNormal = GeVec3d::create(face.m_VecNormal);
	vecNormal.normalize();
	vector<GePoint3d> vecPtFaceOutLine;
	for (auto& iter_pt : face.m_vecPtFaceOutLine)//由于face的m_vecPtFaceOutLine是偏移后才造型的，这里进行偏移。
		vecPtFaceOutLine.push_back(GePoint3d::create(
			iter_pt.x + face.m_VecNormal.x * face.m_dOffset,
			iter_pt.y + face.m_VecNormal.y * face.m_dOffset,
			iter_pt.z + face.m_VecNormal.z * face.m_dOffset));

	GeVec3d vec01 = GeVec3d::createByStartEndNormalize(vecPtFaceOutLine[0], vecPtFaceOutLine[1]);
	GeVec3d vec02 = GeVec3d::createByStartEndNormalize(vecPtFaceOutLine[0], vecPtFaceOutLine[2]);
	GeVec3d vecU = vec01 ^ vecNormal;
	vecU.normalize();
	GeVec3d vecV = vecU ^ vecNormal;
	vecV.normalize();

	GeVec3d vecTmp01 = GeVec3d::createByStartEnd(vecPtFaceOutLine[0], vecPtFaceOutLine[1]);
	double UCoord = vecTmp01 * vecU;
	double VCoord = vecTmp01 * vecV;
	double Umax, Umin, Vmax, Vmin;
	Umax = UCoord; Umin = UCoord; Vmax = VCoord; Vmin = VCoord;
	for (auto &itet_pt : vecPtFaceOutLine)
	{
		GeVec3d vec0i = GeVec3d::createByStartEnd(vecPtFaceOutLine[0], itet_pt);
		double UCoord = vec0i * vecU;
		double VCoord = vec0i * vecV;
		if (UCoord < Umin) Umin = UCoord;
		if (UCoord > Umax) Umax = UCoord;
		if (VCoord < Vmin) Vmin = VCoord;
		if (VCoord > Vmax) Vmax = VCoord;
	}
	GeTransform tran = face.getTransform();
	GePoint3d ptUiVi = GePoint3d::create(
		vecPtFaceOutLine[0].x + Umin * vecU.x + Vmin * vecV.x,
		vecPtFaceOutLine[0].y + Umin * vecU.y + Vmin * vecV.y,
		vecPtFaceOutLine[0].z + Umin * vecU.z + Vmin * vecV.z);
	tran.multiply(ptUiVi);
	vecRectPts.push_back(ptUiVi);
	GePoint3d ptUaVi = GePoint3d::create(
		vecPtFaceOutLine[0].x + Umax * vecU.x + Vmin * vecV.x,
		vecPtFaceOutLine[0].y + Umax * vecU.y + Vmin * vecV.y,
		vecPtFaceOutLine[0].z + Umax * vecU.z + Vmin * vecV.z);
	tran.multiply(ptUaVi);
	vecRectPts.push_back(ptUaVi);
	GePoint3d ptUaVa = GePoint3d::create(
		vecPtFaceOutLine[0].x + Umax * vecU.x + Vmax * vecV.x,
		vecPtFaceOutLine[0].y + Umax * vecU.y + Vmax * vecV.y,
		vecPtFaceOutLine[0].z + Umax * vecU.z + Vmax * vecV.z);
	tran.multiply(ptUaVa);
	vecRectPts.push_back(ptUaVa);
	GePoint3d ptUiVa = GePoint3d::create(
		vecPtFaceOutLine[0].x + Umin * vecU.x + Vmax * vecV.x,
		vecPtFaceOutLine[0].y + Umin * vecU.y + Vmax * vecV.y,
		vecPtFaceOutLine[0].z + Umin * vecU.z + Vmax * vecV.z);
	tran.multiply(ptUiVa);
	vecRectPts.push_back(ptUiVa);

	BIMBase::BPColorDef nColorDef(255, 0, 0);
	UInt32 nColor = BPColorUtil::getEntityColor(nColorDef, *face.getProject(), true);
	BPSymbology symbColor;
	symbColor.style = 5;
	symbColor.weight = 5;
	symbColor.color = nColor; //颜色

	GeSegment3d LineInfo1 = GeSegment3d::create(ptUiVi, ptUaVi);
	IGeCurveBasePtr Line1 = IGeCurveBase::createSegment(LineInfo1);
	if (p3d::P3DStatus::SUCCESS != ptrGraphics->addGeCurve(*Line1, symbColor))
		return 0;

	GeSegment3d LineInfo2 = GeSegment3d::create(ptUaVi, ptUaVa);
	IGeCurveBasePtr Line2 = IGeCurveBase::createSegment(LineInfo2);
	if (p3d::P3DStatus::SUCCESS != ptrGraphics->addGeCurve(*Line2, symbColor))
		return 0;

	GeSegment3d LineInfo3 = GeSegment3d::create(ptUaVa, ptUiVa);
	IGeCurveBasePtr Line3 = IGeCurveBase::createSegment(LineInfo3);
	if (p3d::P3DStatus::SUCCESS != ptrGraphics->addGeCurve(*Line3, symbColor))
		return 0;

	GeSegment3d LineInfo4 = GeSegment3d::create(ptUiVa, ptUiVi);
	IGeCurveBasePtr Line4 = IGeCurveBase::createSegment(LineInfo4);
	if (p3d::P3DStatus::SUCCESS != ptrGraphics->addGeCurve(*Line4, symbColor))
		return 0;

	int nRetID = ptrGraphics->save().getValue();
	if (nRetID <= 0)
	{
		AfxMessageBox(L"ptrGraphics->finish() != p3d::P3DStatus::SUCCESS");
		return 0;
	}
	return nRetID;
}

bool ReinDataFun::findIntersection(GeSegment3d& seg1, GeSegment3d& seg2, GePoint3d& intersection)
{
	double denominator = (seg1.point[1].x - seg1.point[0].x) * (seg2.point[1].y - seg2.point[0].y) -
		(seg1.point[1].y - seg1.point[0].y) * (seg2.point[1].x - seg2.point[0].x);
	if (denominator == 0)
		return false;

	double t = ((seg2.point[0].x - seg1.point[0].x) * (seg2.point[1].y - seg2.point[0].y) -
		(seg2.point[0].y - seg1.point[0].y) * (seg2.point[1].x - seg2.point[0].x)) / denominator;
	double s = ((seg1.point[0].x - seg2.point[0].x) * (seg1.point[1].y - seg1.point[0].y) -
		(seg1.point[0].y - seg2.point[0].y) * (seg1.point[1].x - seg1.point[0].x)) / denominator;
	if (t >= 0 && t <= 1 && s >= 0 && s <= 1)
	{
		double pt_x = seg1.point[0].x + t * (seg1.point[1].x - seg1.point[0].x);
		double pt_y = seg1.point[0].y + t * (seg1.point[1].y - seg1.point[0].y);
		double pt_z = seg1.point[0].z + t * (seg1.point[1].z - seg1.point[0].z);

		intersection = GePoint3d::create(pt_x, pt_y, pt_z);
		return true;
	}
	else
		return false;
}

bool ReinDataFun::layoutReinToPlane(ReinGroupData* pData,vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein, GeSegment3d& seg, double dFaceOffset, double dOffsetDis, double dStartOffset, double dEndtOffset, PModelId modelId)
{
	if (dOffsetDis <= 0.001 || seg.point[0].distance(seg.point[1]) <= dOffsetDis)
		return false;

	BPProjectP  project = rein.getProject();

	GeSegment3d segRein;
	segRein.setStartPoint(rein.m_ptStart);
	segRein.setEndPoint(rein.m_ptEnd);
	GePoint3d ptTemp;
	double closestParam;
	segRein.projectPointToSegment(ptTemp, closestParam, seg.point[0]);
	double dPtToReinLength = ptTemp.distance(seg.point[0]);
	double dVecLength = seg.point[0].distance(seg.point[1]);
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(seg.point[0], seg.point[1]);
	int nIdex = 0;
	vector<GePoint3d> vecPtFaceOutLine;
	for (auto &iter_pt : reinFace.m_vecPtFaceOutLine)
		vecPtFaceOutLine.push_back(GePoint3d::create(
			iter_pt.x + reinFace.m_VecNormal.x * reinFace.m_dOffset,
			iter_pt.y + reinFace.m_VecNormal.y * reinFace.m_dOffset,
			iter_pt.z + reinFace.m_VecNormal.z * reinFace.m_dOffset));

	TbdpLineRebar pbRein;
	pbRein.initFromData(*rein.getData(*project));
	GeVec3d vecReinStartToSegStart = GeVec3d::createByStartEnd(pbRein.m_ptStart, seg.point[0]);
	pbRein.m_ptStart = rein.m_ptStart + vecReinStartToSegStart;
	pbRein.m_ptEnd = rein.m_ptEnd + vecReinStartToSegStart;

	for (int i = 0; dPtToReinLength + dOffsetDis * i < dVecLength; i++)
	{
		/*
		TbdpLineRebar pbRein;
		pbRein.initFromData(*rein.getData(*project));
		*/
		pbRein.m_ptStart = GePoint3d::create(
			rein.m_ptStart.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.z + vecSE.z * (dFaceOffset + dOffsetDis * i));
		pbRein.m_ptEnd = GePoint3d::create(
			rein.m_ptEnd.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.z + vecSE.z * (dFaceOffset + dOffsetDis * i));

		GeSegment3d segTempRein = GeSegment3d::create(pbRein.m_ptStart, pbRein.m_ptEnd);
		for (int i = 0; i < vecPtFaceOutLine.size(); ++i)
		{
			GePoint3d pt1 = vecPtFaceOutLine[i];
			GePoint3d pt2 = vecPtFaceOutLine[(i + 1) % vecPtFaceOutLine.size()];

			GeSegment3d segFace = GeSegment3d::create(pt1, pt2);
			GePoint3d ptRein, ptFace;
			double dRein, dFace;
			bool dget = GeSegment3d::getIntersectPointOfTwoSegments(dRein, dFace, ptRein, ptFace, segTempRein, segFace);
			if (dget && dRein >= 0 && dRein <= 1 && dFace >= 0 && dFace <= 1)
			{
				if (nIdex == 0)
					pbRein.m_ptStart = ptRein;
				else if (nIdex == 1)
					pbRein.m_ptEnd = ptRein;

				nIdex++;
				if (nIdex >= 2)
					break;
			}
		}
		if (nIdex >= 2)
		{
			double dStarrtLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dEndtOffset;
			double dEndLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dStartOffset;
			GePoint3d ptMId = GePoint3d::create(
				(pbRein.m_ptStart.x + pbRein.m_ptEnd.x) / 2,
				(pbRein.m_ptStart.y + pbRein.m_ptEnd.y) / 2,
				(pbRein.m_ptStart.z + pbRein.m_ptEnd.z) / 2);
			GeVec3d  vecMS = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptStart);
			GeVec3d  vecME = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptEnd);
			pbRein.m_ptEnd = GePoint3d::create(
				ptMId.x + dStarrtLength * vecMS.x,
				ptMId.y + dStarrtLength * vecMS.y,
				ptMId.z + dStarrtLength * vecMS.z);
			pbRein.m_ptStart = GePoint3d::create(
				ptMId.x + dEndLength * vecME.x,
				ptMId.y + dEndLength * vecME.y,
				ptMId.z + dEndLength * vecME.z);

			pbRein.m_nSAngleType = pData->m_nSAngleType;
			pbRein.m_dSAngle = pData->m_dSAngle;
			pbRein.m_dSBuckRadius = pData->m_dSBuckRadius;
			pbRein.m_dSBuckLength = pData->m_dSBuckLength;
			pbRein.m_dSBendRoatAngle = pData->m_dSBendRoatAngle;

			pbRein.m_nEAngleType = pData->m_nEAngleType;
			pbRein.m_dEAngle = pData->m_dEAngle;
			pbRein.m_dEBuckRadius = pData->m_dEBuckRadius;
			pbRein.m_dEBuckLength = pData->m_dEBuckLength;
			pbRein.m_dEBendRoatAngle = pData->m_dEBendRoatAngle;

			pbRein.m_nReferRebar_modelId = rein.m_nReferRebar_modelId;
			pbRein.m_nReferRebar_entityId = rein.m_nReferRebar_entityId;

			pbRein.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
			pbRein.m_eShowType = pData->m_eShowType;
			pbRein.addToProject(*project, modelId);
			std::set<BPEntityId> entityIdSet;
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbRein.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
			if (entityIdSet.size() == 1)
				for (auto iterEntityID : entityIdSet)
					vecRebar.push_back(iterEntityID);
		}
		nIdex = 0;
	}
	if (vecRebar.size() <= 1)
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请检查布置方向！"));
	return true;
}

bool ReinDataFun::layoutReinToPlane(ReinGroupData* pData, vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein, GeSegment3d& seg, double dFaceOffset, int nReinNum, double dStartOffset, double dEndtOffset, PModelId modelId)
{
	if (nReinNum <= 0)
		return false;

	BPProjectP  project = rein.getProject();

	GeSegment3d segRein;
	segRein.setStartPoint(rein.m_ptStart);
	segRein.setEndPoint(rein.m_ptEnd);
	GePoint3d ptTemp;
	double closestParam;
	segRein.projectPointToSegment(ptTemp, closestParam, seg.point[0]);
	double dPtToReinLength = ptTemp.distance(seg.point[0]);
	double dVecLength = seg.point[0].distance(seg.point[1]);
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(seg.point[0], seg.point[1]);
	int nIdex = 0;
	vector<GePoint3d> vecPtFaceOutLine;
	for (auto iter_pt : reinFace.m_vecPtFaceOutLine)
		vecPtFaceOutLine.push_back(GePoint3d::create(
			iter_pt.x + reinFace.m_VecNormal.x * reinFace.m_dOffset,
			iter_pt.y + reinFace.m_VecNormal.y * reinFace.m_dOffset,
			iter_pt.z + reinFace.m_VecNormal.z * reinFace.m_dOffset));
	double dOffsetDis = (dVecLength - dFaceOffset) / nReinNum - 1;
	for (int i = 0; i < nReinNum; i++)
	{
		TbdpLineRebar pbRein;
		pbRein.initFromData(*rein.getData(*project));
		pbRein.m_ptStart = GePoint3d::create(
			rein.m_ptStart.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.z + vecSE.z * (dFaceOffset + dOffsetDis * i));
		pbRein.m_ptEnd = GePoint3d::create(
			rein.m_ptEnd.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.z + vecSE.z * (dFaceOffset + dOffsetDis * i));

		GeSegment3d segTempRein = GeSegment3d::create(pbRein.m_ptStart, pbRein.m_ptEnd);
		for (int i = 0; i < vecPtFaceOutLine.size(); ++i)
		{
			GePoint3d pt1 = vecPtFaceOutLine[i];
			GePoint3d pt2 = vecPtFaceOutLine[(i + 1) % vecPtFaceOutLine.size()];

			GeSegment3d segFace = GeSegment3d::create(pt1, pt2);
			GePoint3d ptRein, ptFace;
			double dRein, dFace;
			bool dget = GeSegment3d::getIntersectPointOfTwoSegments(dRein, dFace, ptRein, ptFace, segTempRein, segFace);
			if (dget && dRein >= 0 && dRein <= 1 && dFace >= 0 && dFace <= 1)
			{
				if (nIdex == 0)
					pbRein.m_ptStart = ptRein;
				else if (nIdex == 1)
					pbRein.m_ptEnd = ptRein;

				nIdex++;
				if (nIdex >= 2)
					break;
			}
		}
		if (nIdex >= 2)
		{
			double dStarrtLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dEndtOffset;
			double dEndLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dStartOffset;
			GePoint3d ptMId = GePoint3d::create(
				(pbRein.m_ptStart.x + pbRein.m_ptEnd.x) / 2,
				(pbRein.m_ptStart.y + pbRein.m_ptEnd.y) / 2,
				(pbRein.m_ptStart.z + pbRein.m_ptEnd.z) / 2);
			GeVec3d  vecMS = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptStart);
			GeVec3d  vecME = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptEnd);
			pbRein.m_ptStart = GePoint3d::create(
				ptMId.x + dStarrtLength * vecMS.x,
				ptMId.y + dStarrtLength * vecMS.y,
				ptMId.z + dStarrtLength * vecMS.z);
			pbRein.m_ptEnd = GePoint3d::create(
				ptMId.x + dEndLength * vecME.x,
				ptMId.y + dEndLength * vecME.y,
				ptMId.z + dEndLength * vecME.z);

			pbRein.m_nSAngleType = pData->m_nSAngleType;
			pbRein.m_dSAngle = pData->m_dSAngle;
			pbRein.m_dSBuckRadius = pData->m_dSBuckRadius;
			pbRein.m_dSBuckLength = pData->m_dSBuckLength;
			pbRein.m_dSBendRoatAngle = pData->m_dSBendRoatAngle;

			pbRein.m_nEAngleType = pData->m_nEAngleType;
			pbRein.m_dEAngle = pData->m_dEAngle;
			pbRein.m_dEBuckRadius = pData->m_dEBuckRadius;
			pbRein.m_dEBuckLength = pData->m_dEBuckLength;
			pbRein.m_dEBendRoatAngle = pData->m_dEBendRoatAngle;

			pbRein.m_nReferRebar_modelId = rein.m_nReferRebar_modelId;
			pbRein.m_nReferRebar_entityId = rein.m_nReferRebar_entityId;

			pbRein.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
			pbRein.m_eShowType = pData->m_eShowType;
			pbRein.addToProject(*project, modelId);
			std::set<BPEntityId> entityIdSet;
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbRein.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
			if (entityIdSet.size() == 1)
				for (auto iterEntityID : entityIdSet)
					vecRebar.push_back(iterEntityID);
		}
		nIdex = 0;
	}
	if (vecRebar.size() <= 1)
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请检查布置方向！"));
	return true;
}

bool ReinDataFun::layoutReinToPlane(ReinGroupData* pData, vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein, GeSegment3d& seg, double dFaceOffset, CString strGroupOffsetRG, double dStartOffset, double dEndtOffset, PModelId modelId)
{
	if (strGroupOffsetRG.GetLength() <= 2)
		return false;
	int starPos = strGroupOffsetRG.Find(_T('*'));
	if (starPos == -1 || starPos == 0 || starPos == strGroupOffsetRG.GetLength() - 1)
		return false;

	CString strOffsetDis = strGroupOffsetRG.Left(starPos);
	CString strReinNum = strGroupOffsetRG.Mid(starPos + 1);
	double dOffsetDis = _ttof(strOffsetDis.GetString());
	int nReinNum = _ttoi(strReinNum.GetString());

	BPProjectP  project = rein.getProject();
	GeSegment3d segRein;
	segRein.setStartPoint(rein.m_ptStart);
	segRein.setEndPoint(rein.m_ptEnd);
	GePoint3d ptTemp;
	double closestParam;
	segRein.projectPointToSegment(ptTemp, closestParam, seg.point[0]);
	double dPtToReinLength = ptTemp.distance(seg.point[0]);
	double dVecLength = seg.point[0].distance(seg.point[1]);

	if (dOffsetDis * nReinNum + dFaceOffset > dVecLength)
	{
		AfxMessageBox(L"当前参数已超过钢筋布置范围，请重新输入参数");
		return false;
	}
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(seg.point[0], seg.point[1]);
	int nIdex = 0;
	vector<GePoint3d> vecPtFaceOutLine;
	for (auto iter_pt : reinFace.m_vecPtFaceOutLine)
		vecPtFaceOutLine.push_back(GePoint3d::create(
			iter_pt.x + reinFace.m_VecNormal.x * reinFace.m_dOffset,
			iter_pt.y + reinFace.m_VecNormal.y * reinFace.m_dOffset,
			iter_pt.z + reinFace.m_VecNormal.z * reinFace.m_dOffset));

	for (int i = 0; i < nReinNum; i++)
	{
		TbdpLineRebar pbRein;
		pbRein.initFromData(*rein.getData(*project));
		pbRein.m_ptStart = GePoint3d::create(
			rein.m_ptStart.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.z + vecSE.z * (dFaceOffset + dOffsetDis * i));
		pbRein.m_ptEnd = GePoint3d::create(
			rein.m_ptEnd.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.z + vecSE.z * (dFaceOffset + dOffsetDis * i));

		GeSegment3d segTempRein = GeSegment3d::create(pbRein.m_ptStart, pbRein.m_ptEnd);
		for (int i = 0; i < vecPtFaceOutLine.size(); ++i)
		{
			GePoint3d pt1 = vecPtFaceOutLine[i];
			GePoint3d pt2 = vecPtFaceOutLine[(i + 1) % vecPtFaceOutLine.size()];

			GeSegment3d segFace = GeSegment3d::create(pt1, pt2);
			GePoint3d ptRein, ptFace;
			double dRein, dFace;
			bool dget = GeSegment3d::getIntersectPointOfTwoSegments(dRein, dFace, ptRein, ptFace, segTempRein, segFace);
			if (dget && dRein >= 0 && dRein <= 1 && dFace >= 0 && dFace <= 1)
			{
				if (nIdex == 0)
					pbRein.m_ptStart = ptRein;
				else if (nIdex == 1)
					pbRein.m_ptEnd = ptRein;

				nIdex++;
				if (nIdex >= 2)
					break;
			}
		}
		if (nIdex >= 2)
		{
			double dStarrtLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dEndtOffset;
			double dEndLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dStartOffset;
			GePoint3d ptMId = GePoint3d::create(
				(pbRein.m_ptStart.x + pbRein.m_ptEnd.x) / 2,
				(pbRein.m_ptStart.y + pbRein.m_ptEnd.y) / 2,
				(pbRein.m_ptStart.z + pbRein.m_ptEnd.z) / 2);
			GeVec3d  vecMS = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptStart);
			GeVec3d  vecME = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptEnd);
			pbRein.m_ptStart = GePoint3d::create(
				ptMId.x + dStarrtLength * vecMS.x,
				ptMId.y + dStarrtLength * vecMS.y,
				ptMId.z + dStarrtLength * vecMS.z);
			pbRein.m_ptEnd = GePoint3d::create(
				ptMId.x + dEndLength * vecME.x,
				ptMId.y + dEndLength * vecME.y,
				ptMId.z + dEndLength * vecME.z);

			pbRein.m_nSAngleType = pData->m_nSAngleType;
			pbRein.m_dSAngle = pData->m_dSAngle;
			pbRein.m_dSBuckRadius = pData->m_dSBuckRadius;
			pbRein.m_dSBuckLength = pData->m_dSBuckLength;
			pbRein.m_dEBendRoatAngle = pData->m_dEBendRoatAngle;

			pbRein.m_nEAngleType = pData->m_nEAngleType;
			pbRein.m_dEAngle = pData->m_dEAngle;
			pbRein.m_dEBuckRadius = pData->m_dEBuckRadius;
			pbRein.m_dEBuckLength = pData->m_dEBuckLength;
			pbRein.m_dEBendRoatAngle = pData->m_dEBendRoatAngle;

			pbRein.m_nReferRebar_modelId = rein.m_nReferRebar_modelId;
			pbRein.m_nReferRebar_entityId = rein.m_nReferRebar_entityId;

			pbRein.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
			pbRein.m_eShowType = pData->m_eShowType;
			pbRein.addToProject(*project, modelId);
			std::set<BPEntityId> entityIdSet;
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbRein.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
			if (entityIdSet.size() == 1)
				for (auto iterEntityID : entityIdSet)
					vecRebar.push_back(iterEntityID);
		}
		nIdex = 0;
	}
	if (vecRebar.size() <= 1)
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请检查布置方向！"));
	return true;
}

bool ReinDataFun::ReinGroupPermute(vector<BPEntityId>& vecRebar, ReinGroupData* pData)
{
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return false;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return false;
	TbdpRebarFace reinFace;
	TbdpLineRebar rein;

	if (pData->m_vecRebar.size() < 1)
	{
		xlog("不能对空的钢筋组执行步筋操作....");
		return false;
	}

	// 确定参考钢筋...
	//const BPEntityId referEntityId = pData->m_vecRebar.front();
	pData->ReferReinID = pData->m_vecRebar.front();

	BPEntityPtr tempEnt;
	BPEntityPtr tempFace = pProject->getEntityById(pData->FaceID);
	BPEntityPtr tempReferRein = pProject->getEntityById(pData->ReferReinID);

	auto lpFaceData = BPDataUtil::getDataOnEntity(*tempFace);
	auto lpBodyData = BPDataUtil::getDataOnEntity(*tempReferRein);
	if (pData->FaceID.m_entityId > 0 && 
		pData->ReferReinID.m_entityId > 0 && 
		tempFace != NULL && tempReferRein != NULL && 
		BPDataUtil::getDataOnEntity(*tempFace) && 
		BPDataUtil::getDataOnEntity(*tempReferRein))
	{
		tempEnt = pProject->getEntityById(pData->ReferReinID);
		reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempFace));
		rein.initFromData(*BPDataUtil::getDataOnEntity(*tempReferRein));
	}
	else
	{
		std::vector<AdsEntity> arrEnt;
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择对应的配筋面和作为偏移基准的钢筋："));
		BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
		if (pViewPort == nullptr)
			return false;
		::p3d::pset<::BIMBase::BPEntityId> entities;
		for (int i = 0; i < 2; i++)
		{
			getEntity("选择对应的配筋面和作为偏移基准的钢筋", arrEnt);
			if (arrEnt.size() != 1)
				return false;

			tempEnt = pProject->getEntityById(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
			PString pstrClassName;
			tempEnt->getClassName(pstrClassName);
			if (pstrClassName == PBM_CLASS_ReinforcementFace_W)
			{
				reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));
				pData->FaceID = BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId));
			}
			else if (pstrClassName == PBM_CLASS_LineRebar_W)
			{
				rein.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));
				pData->ReferReinID = BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId));
			}
			entities.insert(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
			BIMBase::Core::BPViewShowUtil::hideEntities(entities, pViewPort->getViewNumber(), true);
			arrEnt.clear();
			pViewPort->forceHealImmediate();
		}
		BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
		pViewPort->forceHealImmediate();
	}
	vector<GePoint3d> vecRectPts;
	vecRectPts.clear();
	int nEntityID = getFaceRange3d(reinFace, vecRectPts);
	double  dDiagonallineLength = 0.0;
	for (auto &iter_pt : vecRectPts)
		if (vecRectPts[0].distance(iter_pt) > dDiagonallineLength)
			dDiagonallineLength = vecRectPts[0].distance(iter_pt);
	GePoint3d ptReinMid = GePoint3d::create(
		(rein.m_ptStart.x + rein.m_ptEnd.x) / 2,
		(rein.m_ptStart.y + rein.m_ptEnd.y) / 2,
		(rein.m_ptStart.z + rein.m_ptEnd.z) / 2);
	GeVec3d vecMS = GeVec3d::createByStartEndNormalize(ptReinMid, rein.m_ptStart);
	rein.m_ptStart = GePoint3d::create(
		ptReinMid.x + vecMS.x * 0.5 * dDiagonallineLength,
		ptReinMid.y + vecMS.y * 0.5 * dDiagonallineLength,
		ptReinMid.z + vecMS.z * 0.5 * dDiagonallineLength);
	GeVec3d vecME = GeVec3d::createByStartEndNormalize(ptReinMid, rein.m_ptEnd);
	rein.m_ptEnd = GePoint3d::create(
		ptReinMid.x + vecME.x * 0.5 * dDiagonallineLength,
		ptReinMid.y + vecME.y * 0.5 * dDiagonallineLength,
		ptReinMid.z + vecME.z * 0.5 * dDiagonallineLength);

	GeSegment3d seg;
	//选择点
	double point1[3];
	getPoint(nullptr, "选择排列起点", point1);
	seg.setStartPoint(GePoint3d::create(point1[0], point1[1], point1[2]));
	double point2[3];
	getPoint(nullptr, "选择排列终点", point2);
	seg.setEndPoint(GePoint3d::create(point2[0], point2[1], point2[2]));

	PModelId modelId = tempEnt->getBPModel()->getModelId();
	BPProjectP project = rein.getProject();

	switch (pData->m_eCreateTypeRG)
	{
	case 0:
	{
		bool bCreatr = ReinDataFun::layoutReinToPlane(pData, vecRebar, reinFace, rein, seg, pData->m_dFaceOffsetRG, pData->m_dGEOffsetRG, pData->m_dStartOffsetRG, pData->m_dEndOffsetRG, modelId);
		if (bCreatr)
		{
			// 移除之前的钢筋...
			if (pData->m_vecRebar.size() > 0)
			{
				for (auto Rebariter : pData->m_vecRebar)
				{
					project->getEntityById(Rebariter)->deleteFromModel();
				}
			}
			pData->m_vecRebar.clear();
			UpdateRebarOffset(pData, vecRebar,project);
			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(pData->nRebarGroupId, vecRebar);
		}
		BPEntityId ReferenceLineID = BPEntityId(reinFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		reinFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();

		break;
	}
	case 1:
	{
		bool bCreatr = ReinDataFun::layoutReinToPlane(pData, vecRebar, reinFace, rein, seg, pData->m_dFaceOffsetRG, pData->m_nReinNumRG, pData->m_dStartOffsetRG, pData->m_dEndOffsetRG, modelId);
		if (bCreatr)
		{
			if (pData->m_vecRebar.size() > 0)
			{
				for (auto Rebariter : pData->m_vecRebar)
				{
					project->getEntityById(Rebariter)->deleteFromModel();
				}
			}
			pData->m_vecRebar.clear();
			UpdateRebarOffset(pData,vecRebar, project);
			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(pData->nRebarGroupId, vecRebar);
		}
		BPEntityId ReferenceLineID = BPEntityId(reinFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		reinFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();

		break;
	}
	case 2:
	{
		bool bCreatr = ReinDataFun::layoutReinToPlane(pData,vecRebar, reinFace, rein, seg, pData->m_dFaceOffsetRG, pData->m_strGroupOffsetRG, pData->m_dStartOffsetRG, pData->m_dEndOffsetRG, modelId);
		if (bCreatr)
		{
			if (pData->m_vecRebar.size() > 0)
			{
				for (auto Rebariter : pData->m_vecRebar)
				{
					project->getEntityById(Rebariter)->deleteFromModel();
				}
			}
			pData->m_vecRebar.clear();
			UpdateRebarOffset(pData,vecRebar, project);
			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(pData->nRebarGroupId, vecRebar);
		}
		BPEntityId ReferenceLineID = BPEntityId(reinFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		reinFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();

		break;
	}
	default:
	{
		return false;
		break;
	}
	}
	return true;
}

bool ReinDataFun::layoutHoopReinToPlaneByOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& hoopRein, segLine seg, ReinGroupData* pData, PModelId modelId)
{
	double dOffsetDis = pData->m_dGEOffsetRG;
	double dFaceOutOffset = pData->m_dFaceOutOffsetRG;
	if (fabs(dOffsetDis) <= 0.001 || seg.ptStart.distance(seg.ptEnd) <= dOffsetDis)
		return false;
	BPProjectP  project = hoopRein.getProject();
	
	GeVec3d vecReinFace = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);	
	GePlane3d geFace(reinFace.m_ptOrigin, vecReinFace);	
	GePoint3d ptStart,retPoint;
	ptStart = GePoint3d::create(seg.ptStart.x, seg.ptStart.y, seg.ptStart.z);
	bool getShadow = geFace.projectPointToPlane(ptStart, retPoint);
	if (!getShadow)
		return false;

	double dLength_pt2Shadow = retPoint.distance(seg.ptStart);
	GeVec3d vecF2LineS = GeVec3d::createByStartEndNormalize(retPoint, seg.ptStart);

	GeVec3d vecLine = GeVec3d::createByStartEndNormalize(seg.ptStart, seg.ptEnd);
	double dAngel_F2L = vecReinFace.getAngleTo(vecLine);
	if ((fabs(cos(dAngel_F2L) - 1) > 1e-5 && (fabs(cos(dAngel_F2L) + 1) > 1e-5)))
		return false;
		
	double dSegLength = seg.ptStart.distance(seg.ptEnd);
	double dInitLength = /*dLength_pt2Shadow + */  dFaceOutOffset;
	GeVec3d vecN_Face = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);
	for (int i = 0; fabs(dInitLength + dOffsetDis * i) < dSegLength; i++)
	{
		TbdpHoopRebar pbhoop;
		pbhoop.initFromData(*hoopRein.getData(*project));
		for (int j = 0; j < pbhoop.m_vecPoints.size(); j++)
		{
			pbhoop.m_vecPoints[j] = GePoint3d::create(
				pbhoop.m_vecPoints[j].x + ((dInitLength + i * dOffsetDis) * vecN_Face.x),
				pbhoop.m_vecPoints[j].y + ((dInitLength + i * dOffsetDis) * vecN_Face.y),
				pbhoop.m_vecPoints[j].z + ((dInitLength + i * dOffsetDis) * vecN_Face.z));
		}

		pbhoop.m_nSAngleType = pData->m_nSAngleType;
		pbhoop.m_dSAngle = pData->m_dSAngle;
		pbhoop.m_dSBuckRadius = pData->m_dSBuckRadius;
		pbhoop.m_dSBuckLength = pData->m_dSBuckLength;

		pbhoop.m_nEAngleType = pData->m_nEAngleType;
		pbhoop.m_dEAngle = pData->m_dEAngle;
		pbhoop.m_dEBuckRadius = pData->m_dEBuckRadius;
		pbhoop.m_dEBuckLength = pData->m_dEBuckLength;

		pbhoop.m_eBendMissType = pData->m_eBendMissType;
		pbhoop.m_nReferRebar_modelId = hoopRein.m_nReferRebar_modelId;
		pbhoop.m_nReferRebar_entityId = hoopRein.m_nReferRebar_entityId;

		pbhoop.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
		pbhoop.m_eShowType = pData->m_eShowType;
		pbhoop.addToProject(*project, modelId);
		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
		if (entityIdSet.size() == 1)
			for (auto iterEntityID : entityIdSet)
				vecRebar.push_back(iterEntityID);
	}
	return true;
}

bool ReinDataFun::layoutHoopReinToPlaneByReinNum(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& hoopRein, segLine seg, ReinGroupData* pData, PModelId modelId)
{
	int nReinNum = pData->m_nReinNumRG;
	double dFaceOutOffset = pData->m_dFaceOutOffsetRG;

	if (nReinNum <= 0)
		return false;
	BPProjectP  project = hoopRein.getProject();

	GeVec3d vecReinFace = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);
	GeVec3d vecN_Face = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);

	double dsegLength = seg.ptStart.distance(seg.ptEnd);
	double dOffsetDis = (dsegLength - dFaceOutOffset) / nReinNum - 1;
	for (int i = 0; i < nReinNum; i++)
	{
		TbdpHoopRebar pbhoop;
		pbhoop.initFromData(*hoopRein.getData(*project));
		for (int j = 0; j < pbhoop.m_vecPoints.size(); j++)
		{
			pbhoop.m_vecPoints[j] = GePoint3d::create(
				pbhoop.m_vecPoints[j].x + ((dFaceOutOffset + i * dOffsetDis) * vecN_Face.x),
				pbhoop.m_vecPoints[j].y + ((dFaceOutOffset + i * dOffsetDis) * vecN_Face.y),
				pbhoop.m_vecPoints[j].z + ((dFaceOutOffset + i * dOffsetDis) * vecN_Face.z));
		}
		pbhoop.m_nSAngleType = pData->m_nSAngleType;
		pbhoop.m_dSAngle = pData->m_dSAngle;
		pbhoop.m_dSBuckRadius = pData->m_dSBuckRadius;
		pbhoop.m_dSBuckLength = pData->m_dSBuckLength;

		pbhoop.m_nEAngleType = pData->m_nEAngleType;
		pbhoop.m_dEAngle = pData->m_dEAngle;
		pbhoop.m_dEBuckRadius = pData->m_dEBuckRadius;
		pbhoop.m_dEBuckLength = pData->m_dEBuckLength;

		pbhoop.m_eBendMissType = pData->m_eBendMissType;

		pbhoop.m_nReferRebar_modelId = hoopRein.m_nReferRebar_modelId;
		pbhoop.m_nReferRebar_entityId = hoopRein.m_nReferRebar_entityId;

		pbhoop.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
		pbhoop.m_eShowType = pData->m_eShowType;
		pbhoop.addToProject(*project, modelId);
		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
		if (entityIdSet.size() == 1)
			for (auto iterEntityID : entityIdSet)
				vecRebar.push_back(iterEntityID);
	}
	return true;
}

bool ReinDataFun::layoutHoopReinToPlaneByGroupOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& hoopRein, segLine seg, ReinGroupData* pData, PModelId modelId)
{
	CString strGroupOffset = pData->m_strGroupOffsetRG;
	double dFaceOutOffset = pData->m_dFaceOutOffsetRG;
	if (strGroupOffset.GetLength() <= 2)
		return false;

	int starPos = strGroupOffset.Find(_T('*'));
	if (starPos == -1 || starPos == 0 || starPos == strGroupOffset.GetLength() - 1)
		return false;

	CString strOffsetDis = strGroupOffset.Left(starPos);
	CString strReinNum = strGroupOffset.Mid(starPos + 1);
	double dOffsetDis = _ttof(strOffsetDis.GetString());
	int nReinNum = _ttoi(strReinNum.GetString());

	BPProjectP  project = hoopRein.getProject();
	GeSegment3d segRein;
	segRein.setStartPoint(seg.ptStart);
	segRein.setEndPoint(seg.ptEnd);
	double dVecLength = seg.ptStart.distance(seg.ptEnd);
	if (dOffsetDis * nReinNum + dFaceOutOffset > dVecLength)
	{
		AfxMessageBox(L"当前参数已超过钢筋布置范围，请重新输入参数");
		return false;
	}

	GeVec3d vecN_Face = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);
	for (int i = 0; i < nReinNum; i++)
	{
		TbdpHoopRebar pbhoop;
		pbhoop.initFromData(*hoopRein.getData(*project));
		for (int j = 0; j < pbhoop.m_vecPoints.size(); j++)
		{
			pbhoop.m_vecPoints[j] = GePoint3d::create(
				pbhoop.m_vecPoints[j].x + ((dFaceOutOffset + i * dOffsetDis) * vecN_Face.x),
				pbhoop.m_vecPoints[j].y + ((dFaceOutOffset + i * dOffsetDis) * vecN_Face.y),
				pbhoop.m_vecPoints[j].z + ((dFaceOutOffset + i * dOffsetDis) * vecN_Face.z));
		}
		pbhoop.m_nSAngleType = pData->m_nSAngleType;
		pbhoop.m_dSAngle = pData->m_dSAngle;
		pbhoop.m_dSBuckRadius = pData->m_dSBuckRadius;
		pbhoop.m_dSBuckLength = pData->m_dSBuckLength;

		pbhoop.m_nEAngleType = pData->m_nEAngleType;
		pbhoop.m_dEAngle = pData->m_dEAngle;
		pbhoop.m_dEBuckRadius = pData->m_dEBuckRadius;
		pbhoop.m_dEBuckLength = pData->m_dEBuckLength;

		pbhoop.m_eBendMissType = pData->m_eBendMissType;

		pbhoop.m_nReferRebar_modelId = hoopRein.m_nReferRebar_modelId;
		pbhoop.m_nReferRebar_entityId = hoopRein.m_nReferRebar_entityId;

		pbhoop.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
		pbhoop.m_eShowType = pData->m_eShowType;
		pbhoop.addToProject(*project, modelId);
		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
		if (entityIdSet.size() == 1)
			for (auto iterEntityID : entityIdSet)
				vecRebar.push_back(iterEntityID);
	}
	return true;
}


bool ReinDataFun::HoopReinGroupPermute(vector<BPEntityId>& vecRebar, ReinGroupData* pData)
{
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return false;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return false;
	TbdpRebarFace reinFace;
	TbdpHoopRebar pbHoop;

	if (pData->m_vecRebar.size() < 1)
	{
		xlog("不能对空的钢筋组执行步筋操作....");
		return false;
	}

	// 确定参考钢筋...
	pData->ReferReinID = pData->m_vecRebar.front();

	BPEntityPtr tempEnt;
	BPEntityPtr tempFace = pProject->getEntityById(pData->FaceID);
	BPEntityPtr tempReferRein = pProject->getEntityById(pData->ReferReinID);
#if 1
	// 改为分开判断。。方便查看 失败的步骤....
	if (pData->FaceID.m_entityId <= 0 || pData->ReferReinID.m_entityId <= 0 || tempFace == NULL || tempReferRein == NULL)
	{
		return false;
	}
	BPDataPtr lpFaceData = BPDataUtil::getDataOnEntity(*tempFace);
	BPDataPtr lpReferRebarData = BPDataUtil::getDataOnEntity(*tempReferRein);
	if (!lpFaceData.isValid())
	{
		return false;
	}
	if (!lpReferRebarData.isValid())
	{
		return false;
	}

	tempEnt = pProject->getEntityById(pData->ReferReinID);
	reinFace.initFromData(*lpFaceData);
	pbHoop.initFromData(*lpReferRebarData);
#else
	if (pData->FaceID.m_entityId > 0 && pData->ReferReinID.m_entityId > 0 && tempFace != NULL && tempReferRein != NULL && BPDataUtil::getDataOnEntity(*tempFace) && BPDataUtil::getDataOnEntity(*tempReferRein))
	{
		tempEnt = pProject->getEntityById(pData->ReferReinID);
		reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempFace));
		pbHoop.initFromData(*BPDataUtil::getDataOnEntity(*tempReferRein));
	}
	else
		return false;
#endif
	vector<GePoint3d> vecRectPts;
	vecRectPts.clear();
	int nEntityID = getFaceRange3d(reinFace, vecRectPts);

	segLine seg;
	//选择点
	double point1[3];
	getPoint(nullptr, "选择排列起点", point1);
	seg.ptStart = (GePoint3d::create(point1[0], point1[1], point1[2]));
	double point2[3];
	getPoint(nullptr, "选择排列终点", point2);
	seg.ptEnd = (GePoint3d::create(point2[0], point2[1], point2[2]));

	PModelId modelId = tempEnt->getBPModel()->getModelId();
	BPProjectP  project = pbHoop.getProject();

	switch (pData->m_eCreateTypeRG)
	{
	case 0:
	{
		bool bCreate = ReinDataFun::layoutHoopReinToPlaneByOffset(vecRebar, reinFace, pbHoop, seg, pData, modelId);
		if (bCreate)
		{
#if  1
			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(pData->nRebarGroupId, vecRebar);
#else
			if (pData->m_vecRebar.size() > 0)
				for (auto Rebariter : pData->m_vecRebar)
					project->getEntityById(Rebariter)->deleteFromModel();

			pData->m_vecRebar.clear();
			for (auto Rebariter : vecRebar)
				pData->m_vecRebar.push_back(Rebariter);

			pData->m_nReinNumRG = pData->m_vecRebar.size();
#endif
			
		}
		BPEntityId ReferenceLineID = BPEntityId(reinFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		reinFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();
		break;
	}
	case 1:
	{
		bool bCreate = layoutHoopReinToPlaneByReinNum(vecRebar, reinFace, pbHoop, seg, pData, modelId);
		if (bCreate)
		{
#if 1
			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(pData->nRebarGroupId, vecRebar);
#else

			if (pData->m_vecRebar.size() > 0)
				for (auto Rebariter : pData->m_vecRebar)
					project->getEntityById(Rebariter)->deleteFromModel();

			pData->m_vecRebar.clear();
			for (auto Rebariter : vecRebar)
				pData->m_vecRebar.push_back(Rebariter);

			pData->m_nReinNumRG = pData->m_vecRebar.size();
#endif
		}
		BPEntityId ReferenceLineID = BPEntityId(reinFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		reinFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();
		break;
	}
	case 2:
	{
		bool bCreate = layoutHoopReinToPlaneByGroupOffset(vecRebar, reinFace, pbHoop, seg, pData, modelId);
		if (bCreate)
		{
#if 1
			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(pData->nRebarGroupId, vecRebar);
#else
			if (pData->m_vecRebar.size() > 0)
				for (auto Rebariter : pData->m_vecRebar)
					project->getEntityById(Rebariter)->deleteFromModel();

			pData->m_vecRebar.clear();
			for (auto Rebariter : vecRebar)
				pData->m_vecRebar.push_back(Rebariter);

			pData->m_nReinNumRG = pData->m_vecRebar.size();
#endif		
		}
		BPEntityId ReferenceLineID = BPEntityId(reinFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		reinFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();
		break;
	}
	default:
		return false;
	}
	return true;
}

bool ReinDataFun::GradualHoopReinGroupPermute(vector<BPEntityId>& vecRebar, ReinGroupData* pData)
{
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return false;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return false;
	TbdpRebarFace reinFace;
	TbdpHoopRebar pbHoop;
	
	if (pData->m_vecRebar.size() < 1)
	{
		xlog("不能对空的钢筋组执行步筋操作....");
		return false;
	}
	// 确定参考钢筋...
	pData->ReferReinID = pData->m_vecRebar.front();

	BPEntityPtr tempEnt;
	BPEntityPtr tempFace = pProject->getEntityById(pData->FaceID);
	BPEntityPtr tempReferRein = pProject->getEntityById(pData->ReferReinID);
	if (pData->FaceID.m_entityId > 0 && pData->ReferReinID.m_entityId > 0 && tempFace != NULL && tempReferRein != NULL/* && BPDataUtil::getDataOnEntity(*tempFace) && BPDataUtil::getDataOnEntity(*tempReferRein)*/)
	{
		tempEnt = pProject->getEntityById(pData->ReferReinID);
		reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempFace));
		pbHoop.initFromData(*BPDataUtil::getDataOnEntity(*tempReferRein));
	}
	else
		return false;
	PModelId ModelID = tempReferRein->getBPModel()->getModelId();
	BPEntityPtr EntBodyPtr = pProject->getEntityById(pData->BodyID);
	GeVec3d vecface = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);
	BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*EntBodyPtr);
	p3d::pvector<p3d::PolyfaceHandlePtr> meshData;
	bool bConvert = SolidCore::BPMeshMeans::convertToMesh(meshData, ReinBodyGraphic);
	if (!bConvert)
	{
		AfxMessageBox(L"配筋体转换失败！");
		return false;
	}

	double dOffset = pData->m_dGEOffsetRG;
	double dFaceOffset = pData->m_dFaceOffsetRG;
	double dFaceOutOffset = pData->m_dFaceOutOffsetRG;
	vector<BPEntityId> vecEntityID;
	p3d::GeCurveArrayPtr TempProfiles;
	p3d::GeCurveArrayPtr profiles;
	pvector<GePoint3d> vecLineStringPoints;
	pvector<GeCurveArrayPtr> intersections;
	bool bGetFaceVec = false;
	int nReferRebar_modelId = 0;
	int nReferRebar_entityId = 0;
	for (int i = 1; ; i++)
	{
		intersections.clear();
		vecLineStringPoints.clear();
		GePoint3d origin = reinFace.m_ptOrigin + vecface * (dOffset * i + dFaceOutOffset);
		GePlane3d plane = GePlane3d::createByOriginAndNormal(origin, vecface);
		P3DStatus stu_Intersection = p3d::platform::P3DMeshSolidMeans::getIntersectionsOfPlaneAndPolyfaces(intersections, plane.origin, plane.normal, meshData);
		if (stu_Intersection != SUCCESS)
			break;
		for (auto iter_Curarr : intersections)
			ReinDataFun::getPointFromCurveArray(*TempProfiles, *iter_Curarr, vecLineStringPoints);
		if (vecLineStringPoints.size() == 0 && !bGetFaceVec)
		{
			bGetFaceVec = true;
			vecface = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);
			i--;
			continue;
		}
		if (vecLineStringPoints.size() == 0)
		{
			break;
		}
		if (i != 1)
		{
			plane.approximatePlaneByPoints(vecLineStringPoints);
			if (plane.origin.distance(reinFace.m_ptOrigin) < 1e-5)
				break;
		}

		//旋转平面		
		vector<TbPoint3d> vecTPpoints;
		GeVec3d vec_Z = GeVec3d::create(0, 0, 1);
		GePoint3d ptOrg = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, plane.origin);

		for (auto iter_pt : vecLineStringPoints)
		{
			GePoint3d ptRoat = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, iter_pt);
			TbPoint3d tpPoint(ptRoat.x, ptRoat.y, ptRoat.z);
			vecTPpoints.push_back(tpPoint);
		}

		GePoint3d ptFirst = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, vecLineStringPoints.front());
		TbPoint3d tpPoint(ptFirst.x, ptFirst.y, ptFirst.z);
		vecTPpoints.push_back(tpPoint);

		shared_ptr<TbLineString> vecLinesSPtr = TbLineString::CreateByQueue(vecTPpoints, true);
		double dOrgArea = vecLinesSPtr->GetArea();
		vecLinesSPtr->Offset(dFaceOffset);
		double dNowArea = vecLinesSPtr->GetArea();
		if (dOrgArea < dNowArea)
		{
			vecLinesSPtr->Offset(-2 * dFaceOffset);
		}

		TbdpHoopRebar pbHoop;
		pbHoop.m_eRebarType = Tbdp::RebarType::Group;
		pbHoop.m_bIsGradual = true;
		for (auto tpPoint : vecLinesSPtr->GetVertexes())
		{
			GePoint3d tempPoint = GePoint3d::create(tpPoint.X(), tpPoint.Y(), tpPoint.Z());
			GePoint3d ptRoat = rotatePointToXOYPlane(ptOrg, vec_Z, plane.normal, tempPoint);
			pbHoop.m_vecPoints.push_back(ptRoat);
		}

		if (pbHoop.addToProject(*pProject, ModelID) != SUCCESS)
			AfxMessageBox(L"Add to paoject failed");

		BPEntityId hoopID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pbHoop.getDataKey(), ModelID);
		if (vecEntityID.size() == 0)
		{
			nReferRebar_modelId = hoopID.m_modelId.getValue();
			nReferRebar_entityId = hoopID.m_entityId;
		}
		vecEntityID.push_back(hoopID);
		pbHoop.m_nID = hoopID.getValue();
		pbHoop.m_nFaceID = pData->FaceID.m_entityId;
		pbHoop.m_strPrefix = L"渐变";
		pbHoop.m_nReferRebar_modelId = nReferRebar_modelId;
		pbHoop.m_nReferRebar_entityId = nReferRebar_entityId;
		pbHoop.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
		pbHoop.replaceInProject(*pProject);

		if (TempProfiles != NULL)
			TempProfiles->clear();
	}
	if (vecEntityID.size() == 0)
	{
		AfxMessageBox(L"创建渐变箍筋组失败！");
		return false;
	}

	if (pData->m_vecRebar.size() > 0)
		for (auto Rebariter : pData->m_vecRebar)
			pProject->getEntityById(Rebariter)->deleteFromModel();
	for (auto iter_RebarID : vecEntityID)
		pData->m_vecRebar.push_back(iter_RebarID);

	CString strOrg, strNow;
	CString strNode = L"渐变箍筋";
	CString strID;
	strID.Format(_T("%d"), pData->ReferReinID.m_entityId);
	strOrg = strNode + strID;
	strID.Format(_T("%d"), nReferRebar_entityId);
	strNow = strNode + strID;
	HTREEITEM  item = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strOrg, 4);
	ReinBodyTreeDlg::getInstance()->m_tree.SetItemText(item, strNow);
	pData->ReferReinID = vecEntityID[0];
	return true;
}

bool ReinDataFun::isRecalculate(ReinGroupData* pData)
{
	if (pData == NULL)
		return false;
	switch (pData->m_eCreateTypeRG)
	{
	case 0:
	{
		if (pData->m_dGEOffsetRG <= 0.001)
			return false;
		break;
	}
	case 1:
	{
		if (pData->m_nReinNumRG <= 0)
			return false;
		break;
	}
	case 2:
	{
		if (pData->m_strGroupOffsetRG.GetLength() <= 3)
			return false;
		break;
	}
	default:
	{
		return false;
		break;
	}
	}
	return true;
}

GePoint3d ReinDataFun::getPointByVecAndDistance(GePoint3d ptOrg, GeVec3d VecDir, double dDistance)
{
	GePoint3d retPoint = GePoint3d::create(0, 0, 0);
	if (dDistance <= 0.001 || VecDir.isZero())
		return retPoint;
	retPoint = GePoint3d::create(
		ptOrg.x + dDistance * VecDir.x,
		ptOrg.y + dDistance * VecDir.y,
		ptOrg.z + dDistance * VecDir.z);
	return retPoint;
}

GeCurveArrayPtr ReinDataFun::CreateReinBend(GePoint3d ptStart, GePoint3d ptEnd, GeVec3d vecFace, double dAngle, double dRadius, double dSBuckLength, GeVec3d& vecECir, GePoint3d& ptLast, double dBendRoatAngle)
{
	const double Length = ptStart.distance(ptEnd);
	if (Length < 1e-6 || dRadius > Length / 2.0 || dSBuckLength <= 0)
		return nullptr;

	vecFace.normalize();
	GeVec3d vecRein = GeVec3d::createByStartEndNormalize(ptStart, ptEnd);
	GeVec3d v = vecRein ^ vecFace;
	v.normalize();

	//弯头直线向量
	GeVec3d vecTemp = (vecFace ^ vecRein) * sin(dAngle);
	GeVec3d vecNewLine = vecRein * cos(dAngle) + vecTemp;
	vecNewLine.normalize();

	// 1/2弯折角度
	GePoint3d ptBendEnd = ptEnd;
	GeVec3d vecAngle_2 = vecNewLine + (-vecRein);
	vecAngle_2.normalize();
	double dAngleR2L = (-vecRein).getAngleTo(vecAngle_2);
	double dLength_EO = dRadius / sin(dAngleR2L);

	// 两个切点及其角平分线上的圆弧点(三点画弧)
	double dLength_ER = dRadius / tan(dAngleR2L);
	GePoint3d ptArc_inR = ptEnd + (-vecRein) * dLength_ER;
	GePoint3d ptArc_inL = ptEnd + vecNewLine * dLength_ER;
	GePoint3d ptArc_inAngle = ptEnd + vecAngle_2 * (dLength_EO - dRadius);

	// 平移
	GeVec3d vecMove = -vecRein;
	vecMove.normalize();
	ptArc_inR = ptArc_inR - vecMove * dLength_ER;
	ptArc_inL = ptArc_inL - vecMove * dLength_ER;
	ptArc_inAngle = ptArc_inAngle - vecMove * dLength_ER;

	// 计算旋转后的方向向量
	GeVec3d vecNewLineRotated = vecNewLine; // 默认值（无旋转时使用原方向）
	if (dBendRoatAngle)
	{
		// 先旋转关键点
		ptArc_inR = rotatePoint(ptArc_inR, ptStart, vecRein, dBendRoatAngle);
		ptArc_inL = rotatePoint(ptArc_inL, ptStart, vecRein, dBendRoatAngle);
		ptArc_inAngle = rotatePoint(ptArc_inAngle, ptStart, vecRein, dBendRoatAngle);

		// 计算旋转后的方向向量（核心修改）
		GePoint3d vecDirPoint = ptArc_inR + vecNewLine; // 将方向向量转换为点
		GePoint3d vecDirPointRotated = rotatePoint(vecDirPoint, ptStart, vecRein, dBendRoatAngle);
		vecNewLineRotated = vecDirPointRotated - ptArc_inR; // 转换回向量
		vecNewLineRotated.normalize();
	}

	// 圆弧（三点构造法）
	GeEllipse3d arcGeometry = GeEllipse3d::createByPointsOnEllipse(ptArc_inR, ptArc_inAngle, ptArc_inL);
	if (!arcGeometry.isValidNum())
		return nullptr;
	IGeCurveBasePtr pArc = IGeCurveBase::createEllipse(arcGeometry);

	// 延长线段（使用旋转后的方向向量）
	GePoint3d ptArcEnd = ptArc_inL + vecNewLineRotated * dSBuckLength;
	IGeCurveBasePtr pExtendLine = IGeCurveBase::createSegment(
		GeSegment3d::create(ptArc_inL, ptArcEnd)
	);

	GeCurveArrayPtr pComposite = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Open);
	pComposite->push_back(pArc);
	pComposite->push_back(pExtendLine);

	vecECir = GeVec3d::createByStartEndNormalize(ptArcEnd, ptArc_inL);
	ptLast = ptArcEnd;
	return pComposite;
}

void ReinDataFun::LayerRein(ReinGroupData* pData, int nType)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;

	TbdpRebarFace reinFace;
	reinFace.initFromData(*BPDataUtil::getDataOnEntity(*pProject->getEntityById(pData->FaceID)));
	BPModelBaseP pModle = pProject->getEntityById(pData->FaceID)->getBPModel();
	if (pModle == nullptr)
		return;
	PModelId modelid = pModle->getModelId();
	int nLayerNum = 0;
	double dLayerOffset = 0.0;
	if (nType == 0 || nType == 1)
	{
		nLayerNum = pData->m_nLayerNum;
		dLayerOffset = pData->m_dLayerOffset;
	}
	else  if (nType == 2)
	{
		if (pData->m_strLayerGroupOffset.GetLength() <= 2)
			return;
		int starPos = pData->m_strLayerGroupOffset.Find(_T('*'));
		if (starPos == -1 || starPos == 0 || starPos == pData->m_strLayerGroupOffset.GetLength() - 1)
			return;

		CString strOffsetDis = pData->m_strLayerGroupOffset.Left(starPos);
		CString strReinNum = pData->m_strLayerGroupOffset.Mid(starPos + 1);
		dLayerOffset = _ttof(strOffsetDis.GetString());
		nLayerNum = _ttoi(strReinNum.GetString());
	}

	if (dLayerOffset <= 0 || nLayerNum < 1)
	{
		// 等于 1 要清除..
		return;
	}
		
	if (pData->m_vecLayerRebar.size() > 0)
	{
		for (auto Rebariter : pData->m_vecLayerRebar)
			pProject->getEntityById(Rebariter)->deleteFromModel();
		pData->m_vecLayerRebar.clear();
	}

	dLayerOffset = dLayerOffset - 2 * dLayerOffset;
	double dTempOffset = dLayerOffset;
	for (int i = 1; i < nLayerNum; i++)
	{
		dTempOffset = dLayerOffset + (i - 1) * dLayerOffset;
		for (auto iter_Rein : pData->m_vecRebar)
		{			
			TbdpLineRebar pbRebar;
			pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pProject->getEntityById(iter_Rein)));
			reinFace.m_VecNormal;
			pbRebar.m_ptStart = pbRebar.m_ptStart + reinFace.m_VecNormal * dTempOffset;
			pbRebar.m_ptEnd = pbRebar.m_ptEnd + reinFace.m_VecNormal * dTempOffset;
			pbRebar.m_nReferRebar_modelId = pData->ReferReinID.m_modelId.getValue();
			pbRebar.m_nReferRebar_entityId = pData->ReferReinID.m_entityId;
			pbRebar.addToProject(*pProject, modelid);
			std::set<BPEntityId> entityIdSet;
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbRebar.getDataKey(), pProject);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
			if (entityIdSet.size() == 1)
				for (auto iterEntityID : entityIdSet)
					pData->m_vecLayerRebar.push_back(iterEntityID);
		}
	}

}

GePoint3d ReinDataFun::rotatePoint(const GePoint3d& point, const GePoint3d& center, const GeVec3d& axis, double angle)
{
	// 计算相对向量
	double vx = point.x - center.x;
	double vy = point.y - center.y;
	double vz = point.z - center.z;

	// 计算旋转角度的三角函数值
	double cosA = cos(angle);
	double sinA = sin(angle);

	// 计算点积 (n·v)
	double dot = axis.x * vx + axis.y * vy + axis.z * vz;

	// 计算叉积 (n×v)
	double crossX = axis.y * vz - axis.z * vy;
	double crossY = axis.z * vx - axis.x * vz;
	double crossZ = axis.x * vy - axis.y * vx;

	// 应用罗德里格斯公式
	double vx_new = vx * cosA + crossX * sinA + axis.x * dot * (1 - cosA);
	double vy_new = vy * cosA + crossY * sinA + axis.y * dot * (1 - cosA);
	double vz_new = vz * cosA + crossZ * sinA + axis.z * dot * (1 - cosA);

	// 返回旋转后的绝对坐标
	GePoint3d ptRet = GePoint3d::create(center.x + vx_new, center.y + vy_new, center.z + vz_new);
	return ptRet;
}

GePoint3d ReinDataFun::rotatePointToXOYPlane(GePoint3d& ptOrg, GeVec3d vecFace, GeVec3d vecNow, GePoint3d ptIn)
{
	GeVec3d vecK = vecFace ^ vecNow;
	double dRoatAngle = vecFace.getAngleTo(vecNow);

	GeTransform rotationTransform;
	if (fabs(vecK.magnitude()) > 1e-10)
	{
		vecK.normalize();
		rotationTransform = GeTransform::createByAxisAndRotationAngle(GeRay3d(ptOrg, vecK), dRoatAngle);
	}
	else
		rotationTransform.setByIdentityMatrix();

	GePoint3d ptRet;
	rotationTransform.multiply(ptRet, ptIn);
	return ptRet;
}

bool ReinDataFun::GetTemplateDataByName(CString strName, CString strIniPath, RebarTemplate* pbTemp)
{
	if (strName.GetLength() <= 0)
		return false;
	pbTemp->m_strTemplateName = strName;
	pbTemp->m_nRebarType = GetPrivateProfileInt(pbTemp->m_strTemplateName, _T("RebarType"), 0, strIniPath);
	pbTemp->m_nCreateType = GetPrivateProfileInt(pbTemp->m_strTemplateName, _T("CreateType"), 0, strIniPath);
	pbTemp->m_nReinNum = GetPrivateProfileInt(pbTemp->m_strTemplateName, _T("ReinNum"), 0, strIniPath);
	pbTemp->m_dGEOffset = GetPrivateProfileDouble(pbTemp->m_strTemplateName, _T("GEOffset"), 0, strIniPath);
	pbTemp->m_strGroupOffset = GetinifileString(pbTemp->m_strTemplateName, _T("GroupOffset"), 0, strIniPath);
	pbTemp->m_nOrderType = GetPrivateProfileInt(pbTemp->m_strTemplateName, _T("OrderType"), 0, strIniPath);

	return true;
}

bool ReinDataFun::initReinGroupDataFromTemplateData(ReinGroupData* pData, RebarTemplate* pbTemp)
{
	if (pData == NULL || pbTemp == NULL)
		return false;
	if (pbTemp->m_nRebarType == 0)
		pData->m_strClassName = PBM_CLASS_LineRebar_W;
	else if (pbTemp->m_nRebarType == 1)
		pData->m_strClassName = PBM_CLASS_HoopRein_W;
	if (pbTemp->m_nRebarType == 2)
		pData->m_strClassName = PBM_CLASS_PointRebar_W;
	pData->m_eCreateTypeRG = pbTemp->m_nCreateType;
	pData->m_nReinNumRG = pbTemp->m_nReinNum;
	pData->m_dGEOffsetRG = pbTemp->m_dGEOffset;
	pData->m_strGroupOffsetRG = pbTemp->m_strGroupOffset;

	return true;
}

bool ReinDataFun::GenericLineRebarToPlane(BPEntityPtr FaceEntPtr, RebarTemplate* pbTemp)
{
	if (pbTemp->m_nRebarType != 0)
		return false;

	BPProjectP pProject = FaceEntPtr->getBPProject();
	TbdpRebarFace pbFace;
	pbFace.initFromData(*BPDataUtil::getDataOnEntity(*FaceEntPtr));

	// 获取面包围盒
	vector<GePoint3d> vecRectPts;
	vecRectPts.clear();
	int nEntityID = ReinDataFun::getFaceRange3d(pbFace, vecRectPts);
	BPEntityId ReferenceLineID = BPEntityId(pProject->getActiveModel()->getModelId(), nEntityID);
	pProject->getEntityById(ReferenceLineID)->deleteFromModel();

	TbdpLineRebar pbLineRebar;
	GeVec3d vecOrder;
	GeSegment3d seg;
	pbLineRebar.m_eRebarType = RebarType::Group;
	pbLineRebar.m_nFaceID = FaceEntPtr->getEntityId().m_entityId;
	pbLineRebar.m_ptStart = vecRectPts[0];
	if (pbTemp->m_nArrangeType == 0)// 长边
	{
		pbLineRebar.m_ptEnd = vecRectPts[0].distance(vecRectPts[1]) > vecRectPts[0].distance(vecRectPts[3]) ? vecRectPts[1] : vecRectPts[3];
		if (pbTemp->m_nOrderType == 0)// 降序
		{
			seg.setEndPoint(vecRectPts[0]);
			if (pbLineRebar.m_ptEnd.distance(vecRectPts[1]) <= 1e-5)
			{
				vecOrder = GeVector3d::createByStartEndNormalize(vecRectPts[3], vecRectPts[0]);
				seg.setStartPoint(vecRectPts[3]);
			}
			else
			{
				vecOrder = GeVector3d::createByStartEndNormalize(vecRectPts[1], vecRectPts[0]);
				seg.setStartPoint(vecRectPts[1]);
			}
		}
		else if (pbTemp->m_nOrderType == 1)
		{
			seg.setStartPoint(vecRectPts[0]);
			if (pbLineRebar.m_ptEnd.distance(vecRectPts[1]) <= 1e-5)
			{
				vecOrder = GeVector3d::createByStartEndNormalize(vecRectPts[0], vecRectPts[3]);
				seg.setEndPoint(vecRectPts[3]);
			}
			else
			{
				vecOrder = GeVector3d::createByStartEndNormalize(vecRectPts[0], vecRectPts[1]);
				seg.setEndPoint(vecRectPts[1]);
			}
		}
	}
	else if (pbTemp->m_nArrangeType == 1)// 短边
	{
		pbLineRebar.m_ptEnd = vecRectPts[0].distance(vecRectPts[1]) < vecRectPts[0].distance(vecRectPts[3]) ? vecRectPts[1] : vecRectPts[3];
		if (pbTemp->m_nOrderType == 0)// 降序
		{

		}
		else if (pbTemp->m_nOrderType == 1)
		{

		}
	}
	pbLineRebar.addToProject(*pProject, pProject->getActiveModel()->getModelId());
	
	ReinGroupData data;
	bool bInit = initReinGroupDataFromTemplateData(&data, pbTemp);
	if (!bInit)
		return false;
	BPEntityId bodyID = BPEntityId(FaceEntPtr->getBPModel()->getModelId(), pbFace.m_nReinforcementBodyID);
	uint64_t GroupID = RebarGroupManager::GetInstance()->AddGroup(bodyID, data);
	
	BIMBase::PModelId modelId = FaceEntPtr->getBPModel()->getModelId();
	vector<BPEntityId> vecRebar;
	switch (pbTemp->m_nCreateType)
	{
	case 0:
	{
		bool bCreatr = ReinDataFun::layoutReinToPlane(&data, vecRebar, pbFace, pbLineRebar, seg, data.m_dFaceOffsetRG, data.m_dGEOffsetRG, data.m_dStartOffsetRG, data.m_dEndOffsetRG, modelId);
		if (bCreatr)
		{
			if (data.m_vecRebar.size() > 0)// 移除之前的钢筋...
			{
				for (auto Rebariter : data.m_vecRebar)
				{
					pProject->getEntityById(Rebariter)->deleteFromModel();
				}
			}
			data.m_vecRebar.clear();

			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(GroupID, vecRebar);
		}
		BPEntityId ReferenceLineID = BPEntityId(pbFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		pbFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();

		break;
	}
	case 1:
	{
		bool bCreatr = ReinDataFun::layoutReinToPlane(&data, vecRebar, pbFace, pbLineRebar, seg, data.m_dFaceOffsetRG, data.m_nReinNumRG, data.m_dStartOffsetRG, data.m_dEndOffsetRG, modelId);
		if (bCreatr)
		{
			if (data.m_vecRebar.size() > 0)
			{
				for (auto Rebariter : data.m_vecRebar)
				{
					pProject->getEntityById(Rebariter)->deleteFromModel();
				}
			}
			data.m_vecRebar.clear();

			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(GroupID, vecRebar);
		}
		BPEntityId ReferenceLineID = BPEntityId(pbFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		pbFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();

		break;
	}
	case 2:
	{
		bool bCreatr = ReinDataFun::layoutReinToPlane(&data, vecRebar, pbFace, pbLineRebar, seg, data.m_dFaceOffsetRG, data.m_strGroupOffsetRG, data.m_dStartOffsetRG, data.m_dEndOffsetRG, modelId);
		if (bCreatr)
		{
			if (data.m_vecRebar.size() > 0)
			{
				for (auto Rebariter : data.m_vecRebar)
				{
					pProject->getEntityById(Rebariter)->deleteFromModel();
				}
			}
			data.m_vecRebar.clear();
			RebarGroupManager::GetInstance()->SetRebarGroupEntityList(data.nRebarGroupId, vecRebar);
		}
		BPEntityId ReferenceLineID = BPEntityId(pbFace.getProject()->getActiveModel()->getModelId(), nEntityID);
		pbFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();

		break;
	}
	default:
	{
		return false;
		break;
	}
	}

	// 处理节点数据
	ReinBodyTreeDlg* dlgPtr = ReinBodyTreeDlg::getInstance();
	HTREEITEM bodyItem = dlgPtr->FindReinBodyTreeNode(bodyID);
	HTREEITEM hChild = dlgPtr->m_tree.GetChildItem(bodyItem);
	while (hChild != NULL)
	{
		// 处理当前子节点
		CString strText = dlgPtr->m_tree.GetItemText(hChild);
		if (strText == L"配筋组")
		{
			strText.Format(_T("配筋组#%d"), GroupID);
			HTREEITEM hItem = dlgPtr->m_tree.InsertItem(strText, hChild, TVI_FIRST);
			auto lpNodeData = new ReinGroupIdx();
			lpNodeData->nRebarGroupId = GroupID;
			dlgPtr->m_tree.SetItemData(hItem, (DWORD_PTR)lpNodeData);
			break;
		}
		hChild = dlgPtr->m_tree.GetNextSiblingItem(hChild);// 获取下一个兄弟节点
	}	
	return true;
}

CString ReinDataFun::GetTime()
{
	auto now = std::chrono::system_clock::now();
	auto time_t = std::chrono::system_clock::to_time_t(now);

	std::tm time_info;
	localtime_s(&time_info, &time_t); 

	std::stringstream ss;
	ss << std::put_time(&time_info, "%m-%d-%H-%M-%S");

	CString strRet;
	strRet.Format(_T("%hs"), ss.str().c_str());
	return strRet;
}

CString ReinDataFun::GetinifileString(LPCTSTR lpszSection, LPCTSTR lpszKey, LPCTSTR lpszDefault, LPCTSTR lpszFileName)
{
	TCHAR szBuffer[256];
	DWORD dwSize = ::GetPrivateProfileString(lpszSection, lpszKey, lpszDefault, szBuffer, 256, lpszFileName);
	return CString(szBuffer);
}

double ReinDataFun::GetPrivateProfileDouble(LPCTSTR lpszSection, LPCTSTR lpszKey, double fDefault, LPCTSTR lpszIniPath)
{
	TCHAR szBuffer[256];
	DWORD dwRet = GetPrivateProfileString(lpszSection, lpszKey, _T(""), szBuffer, 256, lpszIniPath);
	if (dwRet == 0)
	{
		return fDefault;
	}
	return _tstof(szBuffer);
}

bool ReinDataFun::ExportTemplataToinifile(const ReinGroupData* pData)
{
	if (pData == NULL)
		return false;

	// 获取通用模板文件路径
	CString strIniPath;
	TCHAR path[MAX_PATH];
	if (GetModuleFileName(NULL, path, MAX_PATH) < 0)
		return false;
	// 提取目录部分（去掉可执行文件名）
	CString strFullPath(path);
	int nLastSlash = strFullPath.ReverseFind(_T('\\'));
	if (nLastSlash != -1)
	{
		CString strAppDir = strFullPath.Left(nLastSlash + 1);
		strIniPath.Format(_T("%sTBDP\\Rebar\\res\\GenericFace.ini"), strAppDir);
	}

	CString strSection, strKey, strValue;
	strSection = L"模板" + ReinDataFun::GetTime();

	strKey = L"RebarType";
	if (pData->m_strClassName == PBM_CLASS_LineRebar_W)
		strValue = L"0";
	if (pData->m_strClassName == PBM_CLASS_HoopRein_W)
		strValue = L"1";
	if (pData->m_strClassName == PBM_CLASS_PointRebar_W)
		strValue = L"2";
	WritePrivateProfileString(strSection, strKey, strValue, strIniPath);

	strKey = L"CreateType";
	strValue.Format(_T("%d"), pData->m_eCreateTypeRG);
	WritePrivateProfileString(strSection, strKey, strValue, strIniPath);

	strKey = L"ReinNum";
	strValue.Format(_T("%d"), pData->m_nReinNumRG);
	WritePrivateProfileString(strSection, strKey, strValue, strIniPath);

	strKey = L"GEOffset";
	strValue.Format(_T("%f"), pData->m_dGEOffsetRG);
	WritePrivateProfileString(strSection, strKey, strValue, strIniPath);

	strKey = L"GroupOffset";
	strValue = pData->m_strGroupOffsetRG; 
	WritePrivateProfileString(strSection, strKey, strValue, strIniPath);

	strKey = L"RebarGrade";
	strValue = L"HPB300";
	WritePrivateProfileString(strSection, strKey, strValue, strIniPath);
}

vector<BPEntityId> ReinDataFun::GetAllRebarID()
{
	BPProjectP pProject = BIMBase::Core::BPApplication::getInstance().getProjectManager()->getMainProject();
	pvector<BPEntityPtr>* vecBPEntityPtr = pProject->getActiveModel()->getGraphicEntitys();
	vector<BPEntityId> vecRebar;
	for (auto entityItem : *vecBPEntityPtr)
	{
		p3d::PString pstrName;
		entityItem->getClassName(pstrName);
		if (pstrName == PBM_CLASS_LineRebar_W || pstrName == PBM_CLASS_HoopRein_W || pstrName == PBM_CLASS_PointRebar_W)
		{
			BPEntityId EntityId = entityItem->getEntityId();
			vecRebar.push_back(EntityId);
		}
	}
	return vecRebar;
}

vector<RebarGroupData> ReinDataFun::GetAllRebarGroupName()
{
	vector<ReinGroupData*> vecReinGroupData = RebarGroupManager::GetInstance()->GetAllRebarGroupData();
	vector<RebarGroupData> vecRebarGroupData;
	for (auto it : vecReinGroupData)
	{
		if (it)
		{
			RebarGroupData rebarGroupData;
			rebarGroupData.ID = it->nRebarGroupId;
			rebarGroupData.GroupName = it->m_strGroupName;
			vecRebarGroupData.push_back(rebarGroupData);
		}
	}
	return vecRebarGroupData;
}

vector<SteelBar> ReinDataFun::GetAllRebarGroupDetailsData(vector<BPEntityId>& vecEntityId)
{
	m_mapTbdpRebarGroup.clear();
	vector< SteelBar>vecRebarList;
	for (auto it : vecEntityId)
	{
		RebarGroupManager* pop = RebarGroupManager::GetInstance();
		uint64_t ReberGroupID = pop->FindRebarGroupId(it);

		// 如果不存在，则插入
		if (m_mapTbdpRebarGroup.find(ReberGroupID) == m_mapTbdpRebarGroup.end())
		{
			ReinGroupData* ReinGroupdata = pop->GetRebarGroupData(ReberGroupID);
			if (ReinGroupdata)
			{
				m_mapTbdpRebarGroup[ReberGroupID] = ReinGroupdata;
				BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
				if (pProjectManager == nullptr)
					return vecRebarList;
				BPProjectP pProject = pProjectManager->getMainProject();
				BPEntityPtr iterEnt = pProject->getEntityById(ReinGroupdata->m_vecRebar[0]);
				BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*iterEnt);
				if (ReinBodyGraphic == NULL) continue;
				double dLength = 0.0;
				double dUnitWeight = 0.0;
				int iRebarGrade = -1;
				CString strRebarName;
				int iID;
				for (auto& iter : *ReinBodyGraphic)
				{
					GeCurveArrayP curvearry = iter->getAsGeCurveArrayP();
					if (curvearry == nullptr) continue;
					dLength += curvearry->getLength();//长度
				}

				if (ReinGroupdata->m_strClassName == PBM_CLASS_LineRebar_W)
				{
					TbdpLineRebar iterRebar;
					iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
					if (iterRebar.m_eShowType == 1)
					{
						iterRebar.m_eShowType = 0;
					}
					iterRebar.replaceInProject(*pProject);
					dUnitWeight = iterRebar.m_dUnitWeight;//单位重
					iRebarGrade = iterRebar.m_eRebarGrade;
					strRebarName = iterRebar.m_strRebarName.c_str();
					iID = iterRebar.m_nID;
				}

				else if (ReinGroupdata->m_strClassName == PBM_CLASS_HoopRein_W)
				{
					TbdpHoopRebar iterRebar;
					iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
					if (iterRebar.m_eShowType == 1)
					{
						iterRebar.m_eShowType = 0;
					}
					iterRebar.replaceInProject(*pProject);
					dUnitWeight = iterRebar.m_dUnitWeight;//单位重
					iRebarGrade = iterRebar.m_eRebarGrade;
					strRebarName = iterRebar.m_strRebarName.c_str();
					iID = iterRebar.m_nID;
				}

				else if (ReinGroupdata->m_strClassName == PBM_CLASS_PointRebar_W)
				{
					TbdpPointRebar iterRebar;
					iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
					if (iterRebar.m_eShowType == 1)
					{
						iterRebar.m_eShowType = 0;
					}
					iterRebar.replaceInProject(*pProject);
					dUnitWeight = iterRebar.m_dUnitWeight;//单位重
					iRebarGrade = iterRebar.m_eRebarGrade;
					strRebarName = iterRebar.m_strRebarName.c_str();
					iID = iterRebar.m_nID;
				}
				SteelBar SteelBarItem;
				SteelBarItem.num = ReinGroupdata->m_nReinNumRG;//数量
				SteelBarItem.entityID = iterEnt->getEntityId();//id
				SteelBarItem.Order = ReinGroupdata->m_strOrderG;//编号
				SteelBarItem.diameter = ReinGroupdata->m_dReinRadiusRG;//半径

				if (iRebarGrade == 0)
				{
					SteelBarItem.grade = L"HPB300";
				}
				else if (iRebarGrade == 1)
				{
					SteelBarItem.grade = L"HRB400";
				}
				else
				{
					SteelBarItem.grade = L"HRB500";
				}
				SteelBarItem.name = strRebarName;
				SteelBarItem.length = static_cast<int>(dLength); // 直接丢弃小数部分;
				SteelBarItem.unitWeight = dUnitWeight;
				double dtotalLengthM = dLength * ReinGroupdata->m_nReinNumRG / 1000; //总长
				SteelBarItem.totalLength = dtotalLengthM;
				SteelBarItem.totalWeight = dUnitWeight * dtotalLengthM; //总重
				vecRebarList.push_back(SteelBarItem);
			}
		}
	}
	return vecRebarList;
}


void ReinDataFun::UpdateRebarOffset(ReinGroupData* pData, vector<BPEntityId>& vecRebar, BPProjectP project)
{
	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	HTREEITEM hSeItem = TempDlg->m_tree.GetSelectedItem();
	HTREEITEM hRootItem = OnGetRootNode(TempDlg->m_tree, hSeItem);
	DWORD_PTR RootData = TempDlg->m_tree.GetItemData(hRootItem);
	ReinforcementBodyData* TempData = reinterpret_cast<ReinDataFun::ReinforcementBodyData*>(RootData);
	pData->m_dStartOffsetRG = _ttof(TempData->m_strProtectiveLayer);
	pData->m_dEndOffsetRG = _ttof(TempData->m_strProtectiveLayer);

	for (auto item : vecRebar)
	{
		BPEntityPtr iterEnt = project->getEntityById(item);
		PString pstrClassName;
		iterEnt->getClassName(pstrClassName);
		if (pstrClassName == PBM_CLASS_LineRebar_W)
		{
			TbdpLineRebar iterRebar;
			iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			iterRebar.m_dStartOffset = _ttof(TempData->m_strProtectiveLayer);
			iterRebar.m_dEndOffset = _ttof(TempData->m_strProtectiveLayer);
			iterRebar.replaceInProject(*project);
		}
	}
}
CString ReinDataFun::GetTextAfterLastDash(const CString& input)
{
	int lastDashPos = input.ReverseFind('-');
	if (lastDashPos == -1) {
		return input; // 没有找到"-"
	}
	return input.Mid(lastDashPos + 1);
}
void Show2D_or_3D()
{
	if (!ReinDataFun::getCCLicense(L"钢筋二三维切换"))
		return;

	int nNNum = BPSelectionSetManager::getInstance().getCount();
	if (nNNum == 0)
	{
		AfxMessageBox(L"请选择实体！");
		return;
	}
	for (int i = 0; i < nNNum; i++)
	{
		BPEntityPtr EntPtr = BPSelectionSetManager::getInstance().getEntityByIndex(i);
		if (!EntPtr)
			return;
		BPProjectP pProject = EntPtr->getBPProject();
		PString pstrClassName;
		EntPtr->getClassName(pstrClassName);

		BPDataPtr dataPtr = BPDataUtil::getDataOnEntity(*EntPtr); 
		if (!dataPtr)
		{
			AfxMessageBox(L"所选实体数据无效！");
			return;
		}
		if (pstrClassName == PBM_CLASS_LineRebar_W)
		{
			TbdpLineRebar tempRebar;
			tempRebar.initFromData(*dataPtr);
#if 1
			tempRebar.m_eShowType = 1 - tempRebar.m_eShowType;
			tempRebar.replaceInProject(*pProject);
#else
			if (tempRebar.m_eRebarType == RebarType::Group)
			{
				ReinGroupData* pData = NULL;
				ReinBodyTreeDlg* treeDlgPtr = ReinBodyTreeDlg::getInstance();
				HTREEITEM seleItem = treeDlgPtr->m_tree.GetSelectedItem();
				int nLevel = GetTreeNodeLevel(&treeDlgPtr->m_tree, seleItem);
				if (nLevel == 3)
				{
					CString strItem = treeDlgPtr->m_tree.GetItemText(treeDlgPtr->m_tree.GetParentItem(seleItem));
					if (strItem != L"配筋组")
					{
						AfxMessageBox(L"请选择配筋组节点！");
						return;
					}
					DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(seleItem);
					pData = reinterpret_cast<ReinGroupData*>(dwData);
				}
				else if (nLevel == 4)
				{
					CString strItem = treeDlgPtr->m_tree.GetItemText(treeDlgPtr->m_tree.GetParentItem(treeDlgPtr->m_tree.GetParentItem(seleItem)));
					if (strItem != L"配筋组")
					{
						AfxMessageBox(L"请选择配筋组节点！");
						return;
					}
					DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(treeDlgPtr->m_tree.GetParentItem(seleItem));
					pData = reinterpret_cast<ReinGroupData*>(dwData);
				}
				else
				{
					BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"二三维切换失败！请重试"));
					return;
				}
				if (pData->m_nLayerNum > 1)
				{
					for (auto iter_ID : pData->m_vecLayerRebar)
					{
						TbdpLineRebar pbRebar;
						BPEntityPtr pbEnt = pProject->getEntityById(iter_ID);
						if (!pbEnt)
							continue;
						pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pbEnt));
						pbRebar.m_eShowType = 1 - pbRebar.m_eShowType;
						pbRebar.replaceInProject(*pProject);
					}

				}
				//else if (pData->m_nLayerNum == 1)
				//{
				for (auto iter_ID : pData->m_vecRebar)
				{
					TbdpLineRebar pbRebar;
					BPEntityPtr pbEnt = pProject->getEntityById(iter_ID);
					if (!pbEnt)
						continue;
					pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pbEnt));
					pbRebar.m_eShowType = 1 - pbRebar.m_eShowType;
					pbRebar.replaceInProject(*pProject);
				}
				//}
			}
			else
			{
				tempRebar.m_eShowType = 1 - tempRebar.m_eShowType;
				tempRebar.replaceInProject(*pProject);
			}
#endif
		}
		else if (pstrClassName == PBM_CLASS_HoopRein_W)
		{
			TbdpHoopRebar tempHoop;
			tempHoop.initFromData(*dataPtr);
#if 1
			tempHoop.m_eShowType = 1 - tempHoop.m_eShowType;
			tempHoop.replaceInProject(*pProject);
#else
			if (tempHoop.m_eRebarType == RebarType::Group) //组
			{
				ReinGroupData* pData = NULL;
				ReinBodyTreeDlg* treeDlgPtr = ReinBodyTreeDlg::getInstance();
				HTREEITEM seleItem = treeDlgPtr->m_tree.GetSelectedItem();
				int nLevel = GetTreeNodeLevel(&treeDlgPtr->m_tree, seleItem);
				if (nLevel == 3)
				{
					CString strItem = treeDlgPtr->m_tree.GetItemText(treeDlgPtr->m_tree.GetParentItem(seleItem));
					if (strItem != L"配筋组")
					{
						AfxMessageBox(L"请选择配筋组节点！");
						return;
					}
					DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(seleItem);
					pData = reinterpret_cast<ReinGroupData*>(dwData);
				}
				else if (nLevel == 4)
				{
					CString strItem = treeDlgPtr->m_tree.GetItemText(treeDlgPtr->m_tree.GetParentItem(treeDlgPtr->m_tree.GetParentItem(seleItem)));
					if (strItem != L"配筋组")
					{
						AfxMessageBox(L"请选择配筋组节点！");
						return;
					}
					DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(treeDlgPtr->m_tree.GetParentItem(seleItem));
					pData = reinterpret_cast<ReinGroupData*>(dwData);
				}
				else
				{
					AfxMessageBox(L"请选择配筋组节点！");
					return;
				}
				if (!pData)
				{
					AfxMessageBox(L"请选择配筋组节点！");
					return;
				}
				for (auto iter_ID : pData->m_vecRebar)
				{
					TbdpHoopRebar pbHoop;
					BPEntityPtr pbEnt = pProject->getEntityById(iter_ID);
					if (!pbEnt)
						continue;
					pbHoop.initFromData(*BPDataUtil::getDataOnEntity(*pbEnt));
					pbHoop.m_eShowType = 1 - pbHoop.m_eShowType;
					pbHoop.replaceInProject(*pProject);
				}
			}
			else
			{
				tempHoop.m_eShowType = 1 - tempHoop.m_eShowType;
				tempHoop.replaceInProject(*pProject);
			}
#endif
		}
		else if (pstrClassName == PBM_CLASS_PointRebar_W)
		{
			TbdpPointRebar tempPointRebar;
			tempPointRebar.initFromData(*dataPtr);
#if 1
			tempPointRebar.m_eShowType = 1 - tempPointRebar.m_eShowType;
			tempPointRebar.replaceInProject(*pProject);
#else
			if (tempPointRebar.m_eRebarType == RebarType::Group) //组
			{
				ReinGroupData* pData = NULL;
				ReinBodyTreeDlg* treeDlgPtr = ReinBodyTreeDlg::getInstance();
				HTREEITEM seleItem = treeDlgPtr->m_tree.GetSelectedItem();
				int nLevel = GetTreeNodeLevel(&treeDlgPtr->m_tree, seleItem);
				if (nLevel == 3)
				{
					CString strItem = treeDlgPtr->m_tree.GetItemText(treeDlgPtr->m_tree.GetParentItem(seleItem));
					if (strItem != L"配筋组")
					{
						AfxMessageBox(L"请选择配筋组节点！");
						return;
					}
					DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(seleItem);
					pData = reinterpret_cast<ReinGroupData*>(dwData);
				}
				else if (nLevel == 4)
				{
					CString strItem = treeDlgPtr->m_tree.GetItemText(treeDlgPtr->m_tree.GetParentItem(treeDlgPtr->m_tree.GetParentItem(seleItem)));
					if (strItem != L"配筋组")
					{
						AfxMessageBox(L"请选择配筋组节点！");
						return;
					}
					DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(treeDlgPtr->m_tree.GetParentItem(seleItem));
					pData = reinterpret_cast<ReinGroupData*>(dwData);
				}
				else
				{
					AfxMessageBox(L"请选择配筋组节点！");
					return;
				}
				if (!pData)
				{
					AfxMessageBox(L"请选择配筋组节点！");
					return;
				}
				for (auto iter_ID : pData->m_vecRebar)
				{
					TbdpPointRebar pbPointRebar;
					BPEntityPtr pbEnt = pProject->getEntityById(iter_ID);
					if (!pbEnt)
						continue;
					pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*pbEnt));
					pbPointRebar.m_eShowType = 1 - pbPointRebar.m_eShowType;
					pbPointRebar.replaceInProject(*pProject);
				}
			}
			else
			{
				tempPointRebar.m_eShowType = 1 - tempPointRebar.m_eShowType;
				tempPointRebar.replaceInProject(*pProject);
			}
#endif
		}
		else
		{
			AfxMessageBox(L"请选择钢筋类实体！");
			return;
		}

	}
}
//获取钢筋长度
double CalculateGraphicsLength(BPEntityId entity)
{
	RebarGroupManager* pop = RebarGroupManager::GetInstance();
	if (pop == nullptr) {
		return 0.0;
	}

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
	{
		return 0.0;
	}

	BPProjectP pProject = pProjectManager->getMainProject();
	BPEntityPtr iterEnt = pProject->getEntityById(entity);
	if (iterEnt.isNull())
	{  
		return 0.0;
	}

	BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*iterEnt);
	double dLength = 0.0;

	//获取曲线长度
	for (auto& iter : *ReinBodyGraphic)
	{
		GeCurveArrayP curveArray = iter->getAsGeCurveArrayP();
		dLength += curveArray->getLength();//长度
	}
	return dLength;
}
// 获取圆心
GePoint3d GetCricleCenterTest(GePoint3d point1, GePoint3d point2)
{
	//圆心
	GePoint3d centerPoint = GePoint3d::create(point2.x - point1.x, point2.y - point1.y, point2.z - point1.z);
	centerPoint.x += point1.x;
	centerPoint.y += point1.y;
	centerPoint.z += point1.z;

	return centerPoint;
}

//获取法向量
GeVec3d GetFAVecTest(GePoint3d point1, GePoint3d point2, GePoint3d pointCenter)
{
	//向量1
	GeVec3d vec1 = GeVec3d::create(point1.x - pointCenter.x, point1.y - pointCenter.y, point1.z - pointCenter.z);
	//向量2
	GeVec3d vec2 = GeVec3d::create(point2.x - pointCenter.x, point2.y - pointCenter.y, point2.z - pointCenter.z);

	//最终向量
	GeVec3d vec = GeVec3d::create(vec1.x * vec2.x, vec1.y * vec2.y, vec1.z * vec2.z);

	return vec;
}

void TestGetRebarData()
{
	vector<BPEntityId> vecBPEntityId = GetAllRebarID();//测试获取全部钢筋id
	vector<RebarGroupData> vecRebarGroupData = GetAllRebarGroupName();//测试获取全部组数据
	vector<SteelBar> vecSteelRebarInfo = GetAllRebarGroupDetailsData(vecBPEntityId);//测试获取指定钢筋id数据
}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("Show2D_or_3D"), &Show2D_or_3D);
BPToolsManager::registerFun(_T("TestGetRebarData"), &TestGetRebarData);
AutoDoRegisterFunctionsEnd

