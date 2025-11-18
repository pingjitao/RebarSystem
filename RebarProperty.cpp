#pragma once
#include"pch.h"
#include"TbdpLineRebar.h"
#include"RebarProperty.h"
#include "ReinGroupPropertyDlg.h"
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"
#include "ReinRorcementSetDialog.h"
#include "PublicFunction.h"

#include "RebarGroupManager.h"


using namespace ReinDataFun;
RebarProperty::RebarProperty()
{
}

RebarProperty::~RebarProperty()
{
}

void RebarProperty::OnPropertyGet(std::vector<BPEntityP> const& refps, PBBimUIProperyList& lst)
{
	//选择集中的对象的个数
	if (refps.size() == 0)
		return;
	BPEntityId eleId;
	std::vector<IBPObjectPtr> pbObjs;
	BPProjectP pProject = nullptr;

	std::set<uint64_t> groupIdSet;

	for (auto elementRef : refps)
	{
		if (NULL == pProject)
		{
			pProject = elementRef->getBPProject();
			if (pProject == NULL)
				continue;
		}
		// 加入 组id..
		groupIdSet.insert(RebarGroupManager::GetInstance()->FindRebarGroupId(elementRef->getEntityId()));

		IBPObjectPtr ptrPbObj = BPObjectExtensionManager::getInstance().getBPObject(*elementRef);
		if (!ptrPbObj.isValid())
			continue;
		pbObjs.push_back(ptrPbObj);
	}
	if (pbObjs.size() < 1)
		return;


	// 混合包含.需要关闭一些组功能...(例如排列，排层等...)
	const bool isMultiGroup = groupIdSet.size() > 1;

	PBBimUIPropertyItem properties[RebarGroupPropName::RebarGroupPropCount];

	for (int i = 0; i < pbObjs.size(); ++i)
	{
		IBPObjectPtr ptrObject = pbObjs.at(i);
		TbdpLineRebar* pRebar = dynamic_cast<TbdpLineRebar*>(ptrObject.get());
		if (NULL == pRebar)		
			continue;
		
		if (pRebar->m_eRebarType == Tbdp::RebarType::Single)
		{
			// ----------------------------------------名称---------------------------------------
			{
				CString strName = pRebar->m_strRebarName.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"名称", strName);
					properties[RebarPropName::ReinNameL].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::ReinNameL];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[RebarPropName::ReinNameL].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------前缀---------------------------------------
			{
				CString strName = pRebar->m_strPrefix.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"前缀", strName);
					properties[RebarPropName::PrefixL].swap(item);
				}
				else
				{ 
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::PrefixL];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[RebarPropName::PrefixL].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋类型---------------------------------------
			{
				int nReinType = pRebar->m_eRebarType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"直筋");
					if (0 == nReinType)
						listValue.m_sel = 0;
					else if (1 == nReinType)
						listValue.m_sel = 1;
					else if (2 == nReinType)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"钢筋类型", listValue);
					properties[RebarPropName::ReinTypeL].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::ReinTypeL];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinType)
							properties[RebarPropName::ReinTypeL].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋部位---------------------------------------			
			{
				CString strReinBody = pRebar->m_strRebarBody.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋部位", strReinBody);
					properties[RebarPropName::ReinBodyL].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::ReinBodyL];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strReinBody)
							properties[RebarPropName::ReinBodyL].setMultiValue(true);
					}
				}
			}
			
			// ----------------------------------------钢筋等级---------------------------------------
			{
				int nReinGrade = pRebar->m_eRebarGrade;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"HPB300");
					listValue.m_strs.push_back(L"HRB400");
					listValue.m_strs.push_back(L"HRB500");
					if (0 == nReinGrade)
						listValue.m_sel = 0;
					else if (1 == nReinGrade)
						listValue.m_sel = 1;
					else if (2 == nReinGrade)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"钢筋等级", listValue);
					properties[RebarPropName::ReinGradeL].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::ReinGradeL];
					if (!oldItem->multiValue())
					{
						int nOldReinGrade;
						oldItem->getValue(nOldReinGrade);
						if (nOldReinGrade != nReinGrade)
							properties[RebarPropName::ReinGradeL].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋ID---------------------------------------
			{
				int nID = pRebar->m_nID;//BPEntityUtil::getPrimaryEntityWithData(*pProject, pRebar->getDataKey(), pProject->getActiveModel()->getModelId()).getValue();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋ID", nID);
					properties[RebarPropName::RebarID].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::RebarID];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						int nOldID;
						oldItem->getValue(nOldID);
						if (nOldID != nID)
							properties[RebarPropName::RebarID].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------钢筋编号---------------------------------------
			{
				CString strOrder = pRebar->m_strOrder.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋编号", strOrder);
					properties[RebarPropName::Order].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::Order];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strOrder)
							properties[RebarPropName::Order].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋半径---------------------------------------
			{
				double dDiameter = pRebar->m_dDiameter;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋半径", dDiameter);
					properties[RebarPropName::Radius].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::Radius];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double nOlddDiameter;
						oldItem->getValue(nOlddDiameter);
						if (fabs(nOlddDiameter - dDiameter) > 1e-15)
							properties[RebarPropName::Radius].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点保护层厚度---------------------------------------
			{
				double dStartOffset = pRebar->m_dStartOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点保护层厚度", dStartOffset);
					properties[RebarPropName::StartOffsetL].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::StartOffsetL];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double nOldStartOffset;
						oldItem->getValue(nOldStartOffset);
						if (fabs(nOldStartOffset - dStartOffset) > 1e-15)
							properties[RebarPropName::StartOffsetL].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------止点保护层厚度---------------------------------------
			{
				double dEndOffset = pRebar->m_dEndOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"止点保护层厚度", dEndOffset);
					properties[RebarPropName::EndOffsetL].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::EndOffsetL];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double nOldEndOffset;
						oldItem->getValue(nOldEndOffset);
						if (fabs(nOldEndOffset - dEndOffset) > 1e-15)
							properties[RebarPropName::EndOffsetL].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋颜色---------------------------------------
			{
				COLORREF nColor = RGB(pRebar->m_nColor.m_rgb.red, pRebar->m_nColor.m_rgb.green, pRebar->m_nColor.m_rgb.blue);
				if (0 == i)
				{
					COLORREF SColor = nColor;
					PBBimUIPropertyItem item(L"钢筋颜色", SColor);
					properties[RebarPropName::Color].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::Color];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nColor)
							properties[RebarPropName::Color].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------单位重---------------------------------------
			{
				double dEndOffset = pRebar->m_dUnitWeight;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"单位重", dEndOffset);
					properties[RebarPropName::UnitWeight].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::UnitWeight];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double nOldEndOffset;
						oldItem->getValue(nOldEndOffset);
						if (fabs(nOldEndOffset - dEndOffset) > 1e-15)
							properties[RebarPropName::UnitWeight].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点端头形式---------------------------------------
			{
				int nSAngleType = pRebar->m_nSAngleType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"自定义");
					listValue.m_strs.push_back(L"直线连接");
					listValue.m_strs.push_back(L"90°弯钩连接");
					listValue.m_strs.push_back(L"135°弯钩连接");
					listValue.m_strs.push_back(L"180°弯钩连接");
					listValue.m_sel = nSAngleType;
					PBBimUIPropertyItem item(L"起点端头形式", listValue);
					properties[RebarPropName::SAngleType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::SAngleType];
					if (!oldItem->multiValue())
					{
						int nOldSAngleType;
						oldItem->getValue(nOldSAngleType);
						if (nOldSAngleType != nSAngleType)
							properties[RebarPropName::SAngleType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折角度---------------------------------------
			{
				double dSAngle = pRebar->m_dSAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折角度", dSAngle);
					properties[RebarPropName::SAngle].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::SAngle];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSAngle;
						oldItem->getValue(dOldSAngle);
						if (fabs(dOldSAngle - dSAngle) > 1e-15)
							properties[RebarPropName::SAngle].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折半径---------------------------------------
			{
				double dSBuckRadius = pRebar->m_dSBuckRadius;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折半径", dSBuckRadius);
					properties[RebarPropName::SBuckRadius].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::SBuckRadius];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckRadius;
						oldItem->getValue(dOldSBuckRadius);
						if (fabs(dOldSBuckRadius - dSBuckRadius) > 1e-15)
							properties[RebarPropName::SBuckRadius].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折后直段长度---------------------------------------
			{
				double dSBuckLength = pRebar->m_dSBuckLength;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折后直段长度", dSBuckLength);
					properties[RebarPropName::SBuckLength].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::SBuckLength];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckLength;
						oldItem->getValue(dOldSBuckLength);
						if (fabs(dOldSBuckLength - dSBuckLength) > 1e-15)
							properties[RebarPropName::SBuckLength].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点端头转角---------------------------------------
			{
				double dSBendRoatAngle = pRebar->m_dSBendRoatAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点端头转角", dSBendRoatAngle);
					properties[RebarPropName::SBendRoatAngle].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::SBendRoatAngle];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBendRoatAngle;
						oldItem->getValue(dOldSBendRoatAngle);
						if (fabs(dOldSBendRoatAngle - dSBendRoatAngle) > 1e-15)
							properties[RebarPropName::SBendRoatAngle].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点端头形式---------------------------------------
			{
				int nEAngleType = pRebar->m_nEAngleType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"自定义");
					listValue.m_strs.push_back(L"直线连接");
					listValue.m_strs.push_back(L"90°弯钩连接");
					listValue.m_strs.push_back(L"135°弯钩连接");
					listValue.m_strs.push_back(L"180°弯钩连接");
					listValue.m_sel = nEAngleType;
					PBBimUIPropertyItem item(L"终点端头形式", listValue);
					properties[RebarPropName::EAngleType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::EAngleType];
					if (!oldItem->multiValue())
					{
						int nOldSAngleType;
						oldItem->getValue(nOldSAngleType);
						if (nOldSAngleType != nEAngleType)
							properties[RebarPropName::EAngleType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折角度---------------------------------------
			{
				double dEAngle = pRebar->m_dEAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折角度", dEAngle);
					properties[RebarPropName::EAngle].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::EAngle];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEAngle;
						oldItem->getValue(dOldEAngle);
						if (fabs(dOldEAngle - dEAngle) > 1e-15)
							properties[RebarPropName::EAngle].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折半径---------------------------------------
			{
				double dEBuckRadius = pRebar->m_dEBuckRadius;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折半径", dEBuckRadius);
					properties[RebarPropName::EBuckRadius].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::EBuckRadius];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEBuckRadius;
						oldItem->getValue(dOldEBuckRadius);
						if (fabs(dOldEBuckRadius - dEBuckRadius) > 1e-15)
							properties[RebarPropName::EBuckRadius].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折后直段长度---------------------------------------
			{
				double dEBuckLength = pRebar->m_dEBuckLength;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折后直段长度", dEBuckLength);
					properties[RebarPropName::EBuckLength].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::EBuckLength];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEBuckLength;
						oldItem->getValue(dOldEBuckLength);
						if (fabs(dOldEBuckLength - dEBuckLength) > 1e-15)
							properties[RebarPropName::EBuckLength].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------止点端头转角---------------------------------------
			{
				double dEBendRoatAngle = pRebar->m_dEBendRoatAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"止点端头转角", dEBendRoatAngle);
					properties[RebarPropName::EBendRoatAngle].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarPropName::EBendRoatAngle];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEBendRoatAngle;
						oldItem->getValue(dOldEBendRoatAngle);
						if (fabs(dOldEBendRoatAngle - dEBendRoatAngle) > 1e-15)
							properties[RebarPropName::EBendRoatAngle].setMultiValue(true);
					}
				}
			}

			lst.AppendGroup(L"基础属性");
			int nIndex = 0;
			for (int i = 0; i < RebarPropName::StartOffsetL; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"轮廓参数");
			nIndex = RebarPropName::StartOffsetL;
			for (int i = nIndex; i < RebarPropName::SAngleType; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"端头参数");
			nIndex = RebarPropName::SAngleType;
			for (int i = nIndex; i < RebarPropName::RebarPropCount; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}
		}

		else if (pRebar->m_eRebarType == Tbdp::RebarType::Group)
		{
			BPEntityId EntID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pRebar->getDataKey(), pProject->getActiveModel()->getModelId());
			//::p3d::pset<BPEntityId> entityIdSet;
			//BPEntityUtil::getEntitiesWithData(entityIdSet, *pProject, pRebar->getDataKey());
			uint64_t nRebarGroupID = RebarGroupManager::GetInstance()->FindRebarGroupId(EntID);
			uint64_t nRebarGroupBodyID = RebarGroupManager::GetInstance()->GetRebarGroupBodyId(EntID);
			if (nRebarGroupID == 0)
			{
				return;
			}

			ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupID);

			if (!pData)
				return;

			//新增
			pData->ReferReinID = BPEntityId(pProject->getActiveModel()->getModelId(), pRebar->m_nReferRebar_entityId);
			pData->FaceID = BPEntityId(pProject->getActiveModel()->getModelId(), pRebar->m_nFaceID);
		

			// ----------------------------------------钢筋组名字---------------------------------------
			{
				if (pData->m_strGroupName.IsEmpty())
					pData->m_strGroupName = L"";
				CString strName = pData->m_strGroupName;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"名称", strName);
					item.setReadOnly(true);	// 名称只有查看.不能修改。 2025年9月17日 Huangmin
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::GroupName].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::GroupName];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[RebarGroupPropName::GroupName].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋组前缀---------------------------------------
			{
				CString strName = pData->m_strPrefix;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"前缀", strName);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::Prefix].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::Prefix];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);						
						if (wstrOld.c_str() != strName)
							properties[RebarGroupPropName::Prefix].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋组类型---------------------------------------
			{
				int nReinType = pData->m_eRebarType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"受力筋");
					if (0 == nReinType)
						listValue.m_sel = 0;
					else if (1 == nReinType)
						listValue.m_sel = 1;
					else if (2 == nReinType)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"钢筋类型", listValue);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::ReinType].swap(item);
				}
				else
				{					
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::ReinType];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinType)
							properties[RebarGroupPropName::ReinType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋组部位---------------------------------------
			{
				CString strReinBody = pData->m_strRebarBody;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋部位", strReinBody);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::ReinBody].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::ReinBody];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						wstring nOldReinType;
						oldItem->getValue(nOldReinType);
						if (nOldReinType.c_str() != strReinBody)
							properties[RebarGroupPropName::ReinBody].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋组等级---------------------------------------
			{
				int nReinGrade = pData->m_eRebarGrade;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"HPB300");
					listValue.m_strs.push_back(L"HRB400");
					listValue.m_strs.push_back(L"HRB500");
					if (0 == nReinGrade)
						listValue.m_sel = 0;
					else if(1 == nReinGrade)
						listValue.m_sel = 1;
					else if (2 == nReinGrade)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"钢筋等级", listValue);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::ReinGrade].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::ReinGrade];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinGrade)
							properties[RebarGroupPropName::ReinGrade].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------钢筋组编号---------------------------------------
			{
				CString strOrderG = pData->m_strOrderG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋编号", strOrderG);
					properties[RebarGroupPropName::OrderG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::OrderG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strOrderG)
							properties[RebarGroupPropName::OrderG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------直径---------------------------------------
			{
				double dReinRadius = pData->m_dReinRadiusRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"直径", dReinRadius);
					properties[RebarGroupPropName::ReinRadius].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::ReinRadius];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinRadius;
						oldItem->getValue(dOldReinRadius);
						if (fabs(dOldReinRadius - dReinRadius) > 0.0001)
							properties[RebarGroupPropName::ReinRadius].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------弯折半径---------------------------------------
			{
				double dReinBucking = pData->m_dReinBuckingRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"弯折半径", dReinBucking);
					properties[RebarGroupPropName::ReinBucking].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::ReinBucking];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinBucking;
						oldItem->getValue(dOldReinBucking);
						if (fabs(dOldReinBucking - dReinBucking) > 0.0001)
							properties[RebarGroupPropName::ReinBucking].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋颜色---------------------------------------
			{
				COLORREF nColor = RGB(pData->m_ColorRG.x, pData->m_ColorRG.y, pData->m_ColorRG.z);
				if (0 == i)
				{
					COLORREF SColor = nColor;
					PBBimUIPropertyItem item(L"颜色", SColor);
					properties[RebarGroupPropName::ReinColor].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::ReinColor];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nColor)
							properties[RebarGroupPropName::ReinColor].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------单位重---------------------------------------
			{
				double dReinBucking = pData->m_dUnitWeightG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"单位重", dReinBucking);
					properties[RebarGroupPropName::UnitWeightG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::UnitWeightG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinBucking;
						oldItem->getValue(dOldReinBucking);
						if (fabs(dOldReinBucking - dReinBucking) > 0.0001)
							properties[RebarGroupPropName::UnitWeightG].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------起点保护层---------------------------------------
			{
				double dStartOffset = pData->m_dStartOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点保护层", dStartOffset);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::StartOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::StartOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldStartOffset;
						oldItem->getValue(dOldStartOffset);
						if (fabs(dOldStartOffset - dStartOffset) > 0.0001)
							properties[RebarGroupPropName::StartOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点保护层---------------------------------------
			{
				double dEndOffset = pData->m_dEndOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点保护层", dEndOffset);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::EndOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::EndOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldEndOffset;
						oldItem->getValue(dOldEndOffset);
						if (fabs(dOldEndOffset - dEndOffset) > 0.0001)
							properties[RebarGroupPropName::EndOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面内偏移---------------------------------------
			{
				double dFaceOffset = pData->m_dFaceOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面内偏移", dFaceOffset);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);

					properties[RebarGroupPropName::FaceOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::FaceOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOffset;
						oldItem->getValue(dOldFaceOffset);
						if (fabs(dOldFaceOffset - dFaceOffset) > 0.0001)
							properties[RebarGroupPropName::FaceOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------创建方式---------------------------------------
			{
				int eCreateType = pData->m_eCreateTypeRG;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"按固定间距平均分布");
					listValue.m_strs.push_back(L"按钢筋数量平均分布");
					listValue.m_strs.push_back(L"按精确间距布置");
					listValue.m_sel = eCreateType;

					PBBimUIPropertyItem item(L"创建方式", listValue);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);

					properties[RebarGroupPropName::CreateType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::CreateType];
					if (!oldItem->multiValue())
					{
						int eOldCreateType;
						oldItem->getValue(eOldCreateType);
						if (eOldCreateType != eCreateType)
							properties[RebarGroupPropName::CreateType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋数量---------------------------------------
			{
				
				int nReinNum = pData->m_nReinNumRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋数量", nReinNum);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::ReinNum].swap(item);
					if (pData->m_eCreateTypeRG == 0)
						item.readOnly();
					
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::ReinNum];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						int nOldReinNum;
						oldItem->getValue(nOldReinNum);
						if (nOldReinNum != nReinNum)
							properties[RebarGroupPropName::ReinNum].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面内偏移---------------------------------------
			{
				double dFaceOffset = pData->m_dFaceOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面内偏移", dFaceOffset);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::FaceOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::FaceOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOffset;
						oldItem->getValue(dOldFaceOffset);
						if (fabs(dOldFaceOffset - dFaceOffset) > 0.0001)
							properties[RebarGroupPropName::FaceOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------固定间距数值---------------------------------------
			{
				double dGEOffset = pData->m_dGEOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"固定间距数值", dGEOffset);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::GEOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::GEOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldGEOffset;
						oldItem->getValue(dOldGEOffset);
						if (fabs(dOldGEOffset - dGEOffset) > 0.0001)
							properties[RebarGroupPropName::GEOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------组间排列---------------------------------------
			{
				CString strGroupOffset = pData->m_strGroupOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"组间排列", strGroupOffset);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::GroupOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::GroupOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						wstring nOldReinType;
						oldItem->getValue(nOldReinType);
						if (nOldReinType.c_str() != strGroupOffset)
							properties[RebarGroupPropName::GroupOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------排布角度---------------------------------------
			{
				double dLayerAngle = pData->m_dLayerAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"排布角度", dLayerAngle);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::LayerAngle].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::LayerAngle];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldLayerAngle;
						oldItem->getValue(dOldLayerAngle);
						if (fabs(dOldLayerAngle - dLayerAngle) > 0.0001)
							properties[RebarGroupPropName::LayerAngle].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋排数---------------------------------------
			{
				int nLayerNum = pData->m_nLayerNum;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋排数", nLayerNum);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::LayerNum].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::LayerNum];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						int nOldLayerNum;
						oldItem->getValue(nOldLayerNum);
						if (fabs(nOldLayerNum - nLayerNum) > 0.0001)
							properties[RebarGroupPropName::LayerNum].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------排布间距---------------------------------------
			{
				double dLayerOffset = pData->m_dLayerOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"排布间距", dLayerOffset);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::LayerOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::LayerOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldLayerOffset;
						oldItem->getValue(dOldLayerOffset);
						if (fabs(dOldLayerOffset - dLayerOffset) > 0.0001)
							properties[RebarGroupPropName::LayerOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------组间排列---------------------------------------
			{
				CString strLayerGroupOffset = pData->m_strLayerGroupOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"组间排列", strLayerGroupOffset);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::LayerGroupOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::LayerGroupOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						wstring strOldLayerGroupOffset;
						oldItem->getValue(strOldLayerGroupOffset);
						if (strOldLayerGroupOffset.c_str() != strLayerGroupOffset)
							properties[RebarGroupPropName::LayerGroupOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------排布调整---------------------------------------
			{
				int nLayerType = pData->m_nLayerType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"不调整");
					listValue.m_sel = nLayerType;
					PBBimUIPropertyItem item(L"排布调整", listValue);
					if (pData->StateStack.size() > 0 && pData->StateStack.top())
						item.setReadOnly(true);
					properties[RebarGroupPropName::LayerType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::LayerType];
					if (!oldItem->multiValue())
					{
						int nOldLayerType;
						oldItem->getValue(nOldLayerType);
						if (nOldLayerType != nLayerType)
							properties[RebarGroupPropName::LayerType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点端头形式---------------------------------------
			{
				int nSAngleType = pData->m_nSAngleType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"自定义");
					listValue.m_strs.push_back(L"直线连接");
					listValue.m_strs.push_back(L"90°弯钩连接");
					listValue.m_strs.push_back(L"135°弯钩连接");
					listValue.m_strs.push_back(L"180°弯钩连接");
					listValue.m_sel = nSAngleType;
					PBBimUIPropertyItem item(L"起点端头形式", listValue);
					if (pData->StateStack.size() > 0 && pData->StateStack.top() == 2)
						item.setReadOnly(true);
					properties[RebarGroupPropName::SAngleTypeG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::SAngleTypeG];
					if (!oldItem->multiValue())
					{
						int nOldSAngleType;
						oldItem->getValue(nOldSAngleType);
						if (nOldSAngleType != nSAngleType)
							properties[RebarGroupPropName::SAngleTypeG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折角度---------------------------------------
			{
				double dSAngle = pData->m_dSAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折角度", dSAngle);
					if (pData->StateStack.size() > 0 && pData->StateStack.top()==2)
						item.setReadOnly(true);
					properties[RebarGroupPropName::SAngleG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::SAngleG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSAngle;
						oldItem->getValue(dOldSAngle);
						if (fabs(dOldSAngle - dSAngle) > 1e-15)
							properties[RebarGroupPropName::SAngleG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折半径---------------------------------------
			{
				double dSBuckRadius =pData->m_dSBuckRadius;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折半径", dSBuckRadius);
					if (pData->StateStack.size() > 0 && pData->StateStack.top() == 2)
						item.setReadOnly(true);
					properties[RebarGroupPropName::SBuckRadiusG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::SBuckRadiusG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckRadius;
						oldItem->getValue(dOldSBuckRadius);
						if (fabs(dOldSBuckRadius - dSBuckRadius) > 1e-15)
							properties[RebarGroupPropName::SBuckRadiusG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折后直段长度---------------------------------------
			{
				double dSBuckLength = pData->m_dSBuckLength;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折后直段长度", dSBuckLength);
					properties[RebarGroupPropName::SBuckLengthG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::SBuckLengthG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckLength;
						oldItem->getValue(dOldSBuckLength);
						if (fabs(dOldSBuckLength - dSBuckLength) > 1e-15)
							properties[RebarGroupPropName::SBuckLengthG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点端头转角---------------------------------------
			{
				double dSBendRoatAngle = pData->m_dSBendRoatAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点端头转角", dSBendRoatAngle);
					if (pData->StateStack.size() > 0 && pData->StateStack.top() == 2)
						item.setReadOnly(true);
					properties[RebarGroupPropName::SBendRoatAngleG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::SBendRoatAngleG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBendRoatAngle;
						oldItem->getValue(dOldSBendRoatAngle);
						if (fabs(dOldSBendRoatAngle - dSBendRoatAngle) > 1e-15)
							properties[RebarGroupPropName::SBendRoatAngleG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点端头形式---------------------------------------
			{
				int nEAngleType =pData->m_nEAngleType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"自定义");
					listValue.m_strs.push_back(L"直线连接");
					listValue.m_strs.push_back(L"90°弯钩连接");
					listValue.m_strs.push_back(L"135°弯钩连接");
					listValue.m_strs.push_back(L"180°弯钩连接");
					listValue.m_sel = nEAngleType;
					PBBimUIPropertyItem item(L"终点端头形式", listValue);
					if (pData->StateStack.size() > 0 && pData->StateStack.top() == 2)
						item.setReadOnly(true);
					properties[RebarGroupPropName::EAngleTypeG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::EAngleTypeG];
					if (!oldItem->multiValue())
					{
						int nOldSAngleType;
						oldItem->getValue(nOldSAngleType);
						if (nOldSAngleType != nEAngleType)
							properties[RebarGroupPropName::EAngleTypeG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折角度---------------------------------------
			{
				double dEAngle =pData->m_dEAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折角度", dEAngle);
					if (pData->StateStack.size() > 0 && pData->StateStack.top() == 2)
						item.setReadOnly(true);
					properties[RebarGroupPropName::EAngleG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::EAngleG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEAngle;
						oldItem->getValue(dOldEAngle);
						if (fabs(dOldEAngle - dEAngle) > 1e-15)
							properties[RebarGroupPropName::EAngleG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折半径---------------------------------------
			{
				double dEBuckRadius =pData->m_dEBuckRadius;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折半径", dEBuckRadius);
					if (pData->StateStack.size() > 0 && pData->StateStack.top() == 2)
						item.setReadOnly(true);
					properties[RebarGroupPropName::EBuckRadiusG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::EBuckRadiusG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEBuckRadius;
						oldItem->getValue(dOldEBuckRadius);
						if (fabs(dOldEBuckRadius - dEBuckRadius) > 1e-15)
							properties[RebarGroupPropName::EBuckRadiusG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折后直段长度---------------------------------------
			{
				double dEBuckLength = pData->m_dEBuckLength;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折后直段长度", dEBuckLength);
					properties[RebarGroupPropName::EBuckLengthG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::EBuckLengthG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckLength;
						oldItem->getValue(dOldSBuckLength);
						if (fabs(dOldSBuckLength - dEBuckLength) > 1e-15)
							properties[RebarGroupPropName::EBuckLengthG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点端头转角---------------------------------------
			{
				double dEBendRoatAngle = pData->m_dEBendRoatAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点端头转角", dEBendRoatAngle);
					if (pData->StateStack.size() > 0 && pData->StateStack.top() == 2)
						item.setReadOnly(true);
					properties[RebarGroupPropName::EBendRoatAngleG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[RebarGroupPropName::EBendRoatAngleG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEBendRoatAngle;
						oldItem->getValue(dOldEBendRoatAngle);
						if (fabs(dOldEBendRoatAngle - dEBendRoatAngle) > 1e-15)
							properties[RebarGroupPropName::EBendRoatAngleG].setMultiValue(true);
					}
				}
			}

			// 关闭 排列。。
			properties[RebarGroupPropName::StartOffset].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::EndOffset].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::FaceOffset].setReadOnly(isMultiGroup);

			properties[RebarGroupPropName::CreateType].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::ReinNum].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::GEOffset].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::GroupOffset].setReadOnly(isMultiGroup);

			// 关闭 排层
			properties[RebarGroupPropName::LayerAngle].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::LayerNum].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::LayerOffset].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::LayerGroupOffset].setReadOnly(isMultiGroup);
			properties[RebarGroupPropName::LayerType].setReadOnly(isMultiGroup);

			CString strGroupName = pRebar->m_strPrefix.c_str();
			strGroupName += L"直筋组属性";
			lst.AppendGroup(strGroupName);
			int nIndex = 0;
			for (int i = 0; i < RebarGroupPropName::StartOffset; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"排列参数");
			nIndex = RebarGroupPropName::StartOffset;
			for (int i = nIndex; i < RebarGroupPropName::LayerAngle; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"排层参数");
			nIndex = RebarGroupPropName::LayerAngle;
			for (int i = nIndex; i < RebarGroupPropName::SAngleTypeG; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"端头参数");
			nIndex = RebarGroupPropName::SAngleTypeG;
			for (int i = nIndex; i < RebarGroupPropName::RebarGroupPropCount; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}
		}	//end for else if (pRebar->m_eRebarType == Tbdp::RebarType::Group)
	}	// end for
}

TIErrorStatus RebarProperty::OnPropertySet(std::vector<BPEntityP> const& refps, int index, PBBimUIPropertyItem const& item)
{
	BPProjectP pProject = NULL;
	std::vector<IBPObjectPtr> pbObjs;
	
	for (auto elementRef : refps)
	{
		if (NULL == pProject)
		{
			pProject = elementRef->getBPProject();
			if (pProject == NULL)
				continue;
		}
		IBPObjectPtr ptrPbObj = BPObjectExtensionManager::getInstance().getBPObject(*elementRef);
		if (!ptrPbObj.isValid())
			continue;
		pbObjs.push_back(ptrPbObj);
	}

	if (pbObjs.size() < 1)
		return TIErrorStatus::failed;

	// 做过参变的组 不再 进行参数调整。节约效率。目前采用改动最小的 方案.不调整 框架逻辑. 2025年9月27日
	std::set<uint64_t> groupIdSet;

	for (int indexGj = 0; indexGj < pbObjs.size(); ++indexGj)
	{
		IBPObjectPtr ptrObject = pbObjs.at(indexGj);
		TbdpLineRebar* pRebar = dynamic_cast<TbdpLineRebar*>(ptrObject.get());
		if (pRebar == NULL)
			continue;
		
		if (pRebar->m_eRebarType == 0)
		{
			switch (index)
			{ 
			case RebarPropName::RebarID:
			{
				int nID = 0;
				item.getValue(nID);
				pRebar->m_nID = nID;
				break;
			}
			case RebarPropName::Order:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pRebar->m_strOrder = wstr;
				break;
			}
			case RebarPropName::ReinGradeL:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);

				pRebar->m_eRebarGrade = (int)value.m_sel;
				double dDiameter = pRebar->m_dDiameter;
				string sReinGrade = OnGradeConversion(pRebar->m_eRebarGrade);
				double newSBendRoatAngle = ReinRorcementSetDialog::getInstance()->GetRadius(sReinGrade, dDiameter);
				pRebar->m_dSBuckRadius = newSBendRoatAngle * dDiameter * 2;
				pRebar->m_dEBuckRadius = newSBendRoatAngle * dDiameter * 2;
				break;
			}
			case RebarPropName::Radius:
			{
				double dRadius = 0;
				item.getValue(dRadius);
				pRebar->m_dDiameter = dRadius;
				string sReinGrade = OnGradeConversion(pRebar->m_eRebarGrade);
				double newSBendRoatAngle = ReinRorcementSetDialog::getInstance()->GetRadius(sReinGrade, dRadius);
				pRebar->m_dSBuckRadius = newSBendRoatAngle * dRadius * 2;
				pRebar->m_dEBuckRadius = newSBendRoatAngle * dRadius * 2;
				break;
			}
			case RebarPropName::Color:
			{
				COLORREF color;
				item.getValue(color);
				int b = (color >> 16) & 0xFF;
				int g = (color >> 8) & 0xFF;
				int r = color & 0xFF;
				pRebar->m_nColor = BIMBase::BPColorDef((double)r, (double)g, (double)b);
				break;
			}
			case RebarPropName::UnitWeight:
			{
				double dValue;
				item.getValue(dValue);
				pRebar->m_dUnitWeight = dValue;
				break;
			}
			case RebarPropName::SAngleType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pRebar->m_nSAngleType = (int)value.m_sel;
				break;
			}
			case RebarPropName::SAngle:
			{
				double dSAngle = 0.0;
				item.getValue(dSAngle);
				if (dSAngle > 0 && dSAngle < 180 && pRebar->m_nSAngleType == 0)
				{
					pRebar->m_dSAngle = dSAngle;
				}
				break;
			}
			case RebarPropName::SBuckRadius:
			{
				double dSBuckRadius = 0.0;
				item.getValue(dSBuckRadius);
				if (dSBuckRadius > 0)
				{
					pRebar->m_dSBuckRadius = dSBuckRadius;
				}
				break;
			}
			case RebarPropName::SBuckLength:
			{
				double dSBuckLength = 0.0;
				item.getValue(dSBuckLength);
				if (dSBuckLength > 0)
					pRebar->m_dSBuckLength = dSBuckLength;
				break;
			}
			case RebarPropName::SBendRoatAngle:
			{
				double dSBendRoatAngle = 0.0;
				item.getValue(dSBendRoatAngle);
				if (dSBendRoatAngle > -180 && dSBendRoatAngle < 180)
					pRebar->m_dSBendRoatAngle = dSBendRoatAngle;
				break;
			}
			case RebarPropName::EAngleType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pRebar->m_nEAngleType = (int)value.m_sel;
				break;
			}
			case RebarPropName::EAngle:
			{
				double dEAngle = 0.0;
				item.getValue(dEAngle);
				if (dEAngle > 0 && dEAngle < 180 && pRebar->m_nEAngleType == 0)
					pRebar->m_dEAngle = dEAngle;
				break;
			}
			case RebarPropName::EBuckRadius:
			{
				double dEBuckRadius = 0.0;
				item.getValue(dEBuckRadius);
				if (dEBuckRadius > 0)
					pRebar->m_dEBuckRadius = dEBuckRadius;
				break;
			}
			case RebarPropName::EBuckLength:
			{
				double dEBuckLength = 0.0;
				item.getValue(dEBuckLength);
				if (dEBuckLength > 0)
					pRebar->m_dEBuckLength = dEBuckLength;
				break;
			}
			case RebarPropName::EBendRoatAngle:
			{
				double dEBendRoatAngle = 0.0;
				item.getValue(dEBendRoatAngle);
				if (dEBendRoatAngle > -180 && dEBendRoatAngle < 180 )
					pRebar->m_dEBendRoatAngle = dEBendRoatAngle;
				break;
			}
			default:
				break;

			}

			pRebar->replaceInProject(*pProject);
		}
		else if (pRebar->m_eRebarType == 1)
		{
			BPEntityId EntID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pRebar->getDataKey(), pProject->getActiveModel()->getModelId());
#if 0
			CString strNodeNum;
			strNodeNum.Format(_T("%d"), pRebar->m_nReferRebar_entityId);
			CString strNode = pRebar->m_strPrefix + L"直筋";
			strNode += strNodeNum;

			HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
			if (!SelectItem)
				return TIErrorStatus();
			int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
			if (nLevel != 4)
				return TIErrorStatus();
			SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
			DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItem);
			ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
			if (!pData)
				return TIErrorStatus();
#else
			uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(EntID);
			if (nRebarGroupId <= 0)
			{
				continue;
			}

			if (groupIdSet.find(nRebarGroupId) != groupIdSet.end())
			{
				// 该组已经调整过...(不重复调整..)
				continue;
			}
			groupIdSet.insert(nRebarGroupId);
			// 统一检查 ... 去除后面的 每一个 case 检查...
			ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
			if (pData == nullptr)
			{
				continue;
			}
#endif
			switch (index)
			{
			case RebarGroupPropName::GroupName:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pData->m_strGroupName.Format(L"%s", wstr.c_str());
			}
			break;
			case RebarGroupPropName::OrderG:
			{
				std::wstring wstr;
				item.getValue(wstr);

				pData->m_strOrderG.Format(L"%s", wstr.c_str());
				for (auto iter_ID : pData->m_vecRebar)
				{
					TbdpLineRebar pbRebar;
					pbRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, iter_ID), *pProject));
					pbRebar.m_strOrder = pData->m_strOrderG.GetString();
					pbRebar.replaceInProject(*pProject);
				}
		
				break;
			}
			case RebarGroupPropName::Prefix:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pData->m_strPrefix.Format(L"%s", wstr.c_str());
			}
			break;
			case RebarGroupPropName::ReinType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pData->m_eRebarType = (int)value.m_sel;
			}
			break;
			case RebarGroupPropName::ReinBody:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pData->m_strRebarBody.Format(L"%s", wstr.c_str());
			}
			break;
			case RebarGroupPropName::ReinGrade:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);

				pData->m_eRebarGrade = (int)value.m_sel;
				double d_ReinRadius = pData->m_dReinRadiusRG;
				string sReinGrade = OnGradeConversion(pData->m_eRebarGrade);
				double newSBendRoatAngle = ReinRorcementSetDialog::getInstance()->GetRadius(sReinGrade, d_ReinRadius);
				pData->m_dSBuckRadius = newSBendRoatAngle * d_ReinRadius * 2;
				pData->m_dEBuckRadius = newSBendRoatAngle * d_ReinRadius * 2;

				for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
				{
					if (pProject->getEntityById(*it) == NULL)
					{
						it = pData->m_vecRebar.erase(it);
						continue;
					}
					TbdpLineRebar pbRebar;
					pbRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
					pbRebar.m_eRebarGrade = pData->m_eRebarGrade;
					pbRebar.replaceInProject(*pProject);
					it++;
				}
			}
			break;
			case RebarGroupPropName::ReinRadius:
			{
				double value;
				item.getValue(value);

				pData->m_dReinRadiusRG = value;
				string sReinGrade = OnGradeConversion(pData->m_eRebarGrade);
				double newSBendRoatAngle = ReinRorcementSetDialog::getInstance()->GetRadius(sReinGrade, value);
				pData->m_dSBuckRadius = newSBendRoatAngle * value * 2;
				pData->m_dEBuckRadius = newSBendRoatAngle * value * 2;

				for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
				{
					if (pProject->getEntityById(*it) == NULL)
					{
						it = pData->m_vecRebar.erase(it);
						continue;
					}
					TbdpLineRebar pbRebar;
					pbRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
					pbRebar.m_dDiameter = pData->m_dReinRadiusRG;
					pbRebar.m_dSBendRoatAngle = pData->m_dSBendRoatAngle;
					pbRebar.m_dEBendRoatAngle = pData->m_dEBendRoatAngle;

					pbRebar.replaceInProject(*pProject);
					it++;
				}
			}
			break;
			case RebarGroupPropName::ReinBucking:
			{
				double value;
				item.getValue(value);

				pData->m_dReinBuckingRG = value;
				for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
				{
					if (pProject->getEntityById(*it) == NULL)
					{
						it = pData->m_vecRebar.erase(it);
						continue;
					}
					TbdpLineRebar pbRebar;
					pbRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
					pbRebar.m_dRebarBucking = pData->m_dReinBuckingRG;
					pbRebar.replaceInProject(*pProject);
					it++;
				}
			}
			break;
			case RebarGroupPropName::ReinColor:
			{
				COLORREF color;
				item.getValue(color);
				int b = (color >> 16) & 0xFF;
				int g = (color >> 8) & 0xFF;
				int r = color & 0xFF;

				pData->m_ColorRG = GePoint3d::create((double)r, (double)g, (double)b);
				for (auto iter_ID : pData->m_vecRebar)
				{
					TbdpLineRebar pbRebar;
					pbRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, iter_ID), *pProject));
					pbRebar.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
					pbRebar.replaceInProject(*pProject);
				}
			}
			break;
			case RebarGroupPropName::UnitWeightG:
			{
				double value;
				item.getValue(value);
				pData->m_dUnitWeightG = value;
				for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
				{
					if (pProject->getEntityById(*it) == NULL)
					{
						it = pData->m_vecRebar.erase(it);
						continue;
					}
					TbdpLineRebar pbRebar;
					pbRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
					pbRebar.m_dUnitWeight = pData->m_dUnitWeightG;
					pbRebar.replaceInProject(*pProject);
					it++;
				}
			}
			break;
			case RebarGroupPropName::StartOffset:
			{
				double value;
				item.getValue(value);

				pData->m_dStartOffsetRG = value;
				vector<BPEntityId> vecRebar;
				if (ReinDataFun::isRecalculate(pData))
					ReinDataFun::ReinGroupPermute(vecRebar, pData);
			}
			break;
			case RebarGroupPropName::EndOffset:
			{
				double value;
				item.getValue(value);

				pData->m_dEndOffsetRG = value;
				vector<BPEntityId> vecRebar;
				if (ReinDataFun::isRecalculate(pData))
					ReinDataFun::ReinGroupPermute(vecRebar, pData);
			}
			break;
			case RebarGroupPropName::FaceOffset:
			{
				double value;
				item.getValue(value);

				pData->m_dFaceOffsetRG = value;
				vector<BPEntityId> vecRebar;
				if (ReinDataFun::isRecalculate(pData))
					ReinDataFun::ReinGroupPermute(vecRebar, pData);
			}
			break;
			case RebarGroupPropName::CreateType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);

				pData->m_eCreateTypeRG = (int)value.m_sel;
			}
			break;
			case RebarGroupPropName::ReinNum:
			{
				int value;
				item.getValue(value);
				int nOldReinNum = pData->m_nReinNumRG;
				
				if (pData && pData->m_eCreateTypeRG == 1)
				{					
					pData->m_nReinNumRG = value;
					vector<BPEntityId> vecRebar;
					ReinDataFun::ReinGroupPermute(vecRebar, pData);
				}
			}
			break;
			case RebarGroupPropName::GEOffset:
			{
				double value;
				item.getValue(value); 
				if (pData && pData->m_eCreateTypeRG == 0)
				{
					pData->m_dGEOffsetRG = value;
					vector<BPEntityId> vecRebar;
					ReinDataFun::ReinGroupPermute(vecRebar, pData);
				}
			}
			break;
			case RebarGroupPropName::GroupOffset:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData && pData->m_eCreateTypeRG == 2)
				{
					pData->m_strGroupOffsetRG.Format(L"%s", wstr.c_str());
					vector<BPEntityId> vecRebar;
					ReinDataFun::ReinGroupPermute(vecRebar, pData);
				}
				break;
			}

			case RebarGroupPropName::LayerAngle:
			{
				double dLayerAngle = 0.0;
				item.getValue(dLayerAngle);

				pData->m_dLayerAngle = dLayerAngle;
				vector<BPEntityId> vecRebar;
				ReinDataFun::ReinGroupPermute(vecRebar, pData);

				break;
			}
			case RebarGroupPropName::LayerNum:
			{
				int nLayerNum = 0.0;
				item.getValue(nLayerNum);

				pData->m_nLayerNum = nLayerNum;
				vector<BPEntityId> vecRebar;
				ReinDataFun::LayerRein(pData, 0);

				break;
			}
			case RebarGroupPropName::LayerOffset:
			{
				double dLayerOffset = 0.0;
				item.getValue(dLayerOffset);

				pData->m_dLayerOffset = dLayerOffset;
				vector<BPEntityId> vecRebar;
				ReinDataFun::LayerRein(pData, 0);
	
				break;
			}
			case RebarGroupPropName::LayerGroupOffset:
			{
				std::wstring wstr;
				item.getValue(wstr);

				pData->m_strLayerGroupOffset.Format(L"%s", wstr.c_str());
				vector<BPEntityId> vecRebar;
				ReinDataFun::LayerRein(pData, 1);

				break;
			}
			case RebarGroupPropName::LayerType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);

				pData->m_nLayerType = (int)value.m_sel;
				vector<BPEntityId> vecRebar;
				ReinDataFun::ReinGroupPermute(vecRebar, pData);

				break;
			}
			case RebarGroupPropName::SAngleTypeG:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);

				pData->m_nSAngleType = (int)value.m_sel;
				vector<BPEntityId> vecRebar;
				ReinDataFun::ReinGroupPermute(vecRebar, pData);
			
				break;
			}
			case RebarGroupPropName::SAngleG:
			{
				double dSAngle = 0.0;
				item.getValue(dSAngle);

				if (dSAngle > -180 && dSAngle < 180 && pData->m_nSAngleType == 0)
					pData->m_dSAngle = dSAngle;
			
				break;
			}
			case RebarGroupPropName::SBuckRadiusG:
			{
				double dSBuckRadius = 0.0;
				item.getValue(dSBuckRadius);

				if (dSBuckRadius > 0)
					pData->m_dSBuckRadius = dSBuckRadius;

				break;
			}
			case RebarGroupPropName::SBuckLengthG:
			{
				double dSBuckLength = 0.0;
				item.getValue(dSBuckLength);

				if (dSBuckLength > 0)
					pData->m_dSBuckLength = dSBuckLength;

				break;
			}
			case RebarGroupPropName::SBendRoatAngleG:
			{
				double dSBendRoatAngle = 0.0;
				item.getValue(dSBendRoatAngle);
				if (pData && dSBendRoatAngle >= -180 && dSBendRoatAngle <= 180)				
					pData->m_dSBendRoatAngle = dSBendRoatAngle;
				break;
			}
			case RebarGroupPropName::EAngleTypeG:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);

				pData->m_nEAngleType = (int)value.m_sel;
				vector<BPEntityId> vecRebar;
				ReinDataFun::ReinGroupPermute(vecRebar, pData);

				break;
			}
			case RebarGroupPropName::EAngleG:
			{
				double dEAngle = 0.0;
				item.getValue(dEAngle);

				if (dEAngle > -180 && dEAngle < 180 && pData->m_nEAngleType == 0)
					pData->m_dEAngle = dEAngle;

				break;
			}
			case RebarGroupPropName::EBuckRadiusG:
			{
				double dEBuckRadius = 0.0;
				item.getValue(dEBuckRadius);
				if (dEBuckRadius > 0)
					pData->m_dEBuckRadius = dEBuckRadius;
				break;
			}
			case RebarGroupPropName::EBuckLengthG:
			{
				double dEBuckLength = 0.0;
				item.getValue(dEBuckLength);
				if (dEBuckLength > 0)
					pData->m_dEBuckLength = dEBuckLength;
				break;
			}
			case RebarGroupPropName::EBendRoatAngleG:
			{
				double dEBendRoatAngle = 0.0;
				item.getValue(dEBendRoatAngle);
				if (pData && dEBendRoatAngle >= -180 && dEBendRoatAngle <= 180)				
					pData->m_dEBendRoatAngle = dEBendRoatAngle;				
				break;
			}
			default:
				break;

			}
			// 这里似乎没有必要。pData 本来就是取出来的
			// ReinBodyTreeDlg::getInstance()->m_tree.SetItemData(SelectItem, DWORD_PTR(pData));
		}
	}
	return TIErrorStatus::succeed;
}



class RebarPropertyFactory :public IToolInterfaceFactory
{
public:
	virtual IToolInterface* CreateInterface() override
	{
		RebarProperty* p = new RebarProperty();
		p->AddRef();
		return p;
	}
};

void LayerRein()
{
	if (!ReinDataFun::getCCLicense(L"布置钢筋"))
		return;

	HTREEITEM SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetSelectedItem();
	int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
	if (nLevel == 4)
		SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
	DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItem);
	ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
	if (pData)
	{
		if ((pData->m_nLayerNum > 1 && pData->m_dLayerOffset > 1e-5) || pData->m_strLayerGroupOffset.GetLength() >= 3)
		{
			for (int i = 0; i < pData->m_nLayerNum; i++)
			{

			}
		}
	}
}

void ChangeBendData()
{
	if (!ReinDataFun::getCCLicense(L"修改弯头数据"))
		return;

	if (BPSelectionSetManager::getInstance().getCount() != 1)
		return;

	BPEntityPtr selectEnt = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	PString pstrClassName;
	selectEnt->getClassName(pstrClassName);
	
	BPDataPtr entData = BPDataUtil::getDataOnEntity(*selectEnt);
	uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(selectEnt->getEntityId());
	ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
	if (pstrClassName == PBM_CLASS_LineRebar_W)
	{
		if ((pData->m_dSBuckRadius > 0 && pData->m_dSBuckLength > 0) || (pData->m_dEBuckRadius > 0 && pData->m_dEBuckLength > 0))
		{
			vector<BPEntityId> vecRebar;
			ReinDataFun::ReinGroupPermute(vecRebar, pData);
		}
	}
	else if (pstrClassName == PBM_CLASS_HoopRein_W)
	{
		if ((pData->m_dSBuckRadius > 0 && pData->m_dSBuckLength > 0) || (pData->m_dEBuckRadius > 0 && pData->m_dEBuckLength > 0))
		{
			vector<BPEntityId> vecRebar;
			ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
		}
	}
}

static RebarPropertyFactory s_RebarPropertyFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_Rebar, IToolNameProperty, &s_RebarPropertyFactory);
BPToolsManager::registerFun(L"LayerRein", &LayerRein);
BPToolsManager::registerFun(L"ChangeBendData", &ChangeBendData);
AutoDoRegisterFunctionsEnd


