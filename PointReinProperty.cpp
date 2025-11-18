#pragma once

#include "pch.h"
#include "PointReinProperty.h"
#include "ReinGroupPropertyDlg.h"
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"
#include "PublicFunction.h"

#include "RebarGroupManager.h"

using namespace ReinDataFun;

PointReinProperty::PointReinProperty()
{
}

PointReinProperty::~PointReinProperty()
{
}

//获取属性并且在属性框显示
void PointReinProperty::OnPropertyGet(std::vector<BPEntityP> const& refps, PBBimUIProperyList& lst)
{
	//选择集中的对象的个数
	if (refps.size() == 0)
		return;
	BPEntityId eleId;
	std::vector<IBPObjectPtr> pbObjs;
	BPProjectP pProject = nullptr;

	//获取选中的工程文件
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
		return;
	PBBimUIPropertyItem properties[PointReinPropName::PointReinPropCount];
	for (int i = 0; i < pbObjs.size(); ++i)
	{
		IBPObjectPtr ptrObject = pbObjs.at(i);
		TbdpPointRebar* pPtRebar = dynamic_cast<TbdpPointRebar*>(ptrObject.get());
		if (NULL == pPtRebar)
			continue;
		if (pPtRebar->m_eRebarType == RebarType::Single)
		{
			// ----------------------------------------名称----------------------------------------
			{
				CString strName = pPtRebar->m_strRebarName.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"名称", strName);
					properties[PointReinPropName::ReinName].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::ReinName];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[PointReinPropName::ReinName].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------前缀----------------------------------------
			{
				CString strPrefix = pPtRebar->m_strPrefix.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"前缀", strPrefix);
					properties[PointReinPropName::Prefix].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::Prefix];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strPrefix)
							properties[PointReinPropName::Prefix].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋类型---------------------------------------
			{
				int nReinType = pPtRebar->m_eForceType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"受力筋");
					listValue.m_strs.push_back(L"箍筋");
					if (0 == nReinType)
						listValue.m_sel = 0;
					else
						listValue.m_sel = 1;
					PBBimUIPropertyItem item(L"钢筋类型", listValue);
					properties[PointReinPropName::ForceType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::ForceType];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinType)
							properties[PointReinPropName::ForceType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋部位---------------------------------------
			{
				CString strReinBody = pPtRebar->m_strRebarBody.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋部位", strReinBody);
					properties[PointReinPropName::ReinBody].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::ReinBody];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						wstring nOldReinType;
						oldItem->getValue(nOldReinType);
						if (nOldReinType.c_str() != strReinBody)
							properties[PointReinPropName::ReinBody].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋等级---------------------------------------
			{
				int nReinGrade = pPtRebar->m_eRebarGrade;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"HPB300");
					listValue.m_strs.push_back(L"HPB400");
					listValue.m_strs.push_back(L"HPB500");
					if (0 == nReinGrade)
						listValue.m_sel = 0;
					else if (1 == nReinGrade)
						listValue.m_sel = 1;
					else if (2 == nReinGrade)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"钢筋等级", listValue);
					properties[PointReinPropName::ReinGrade].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::ReinGrade];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinGrade)
							properties[PointReinPropName::ReinGrade].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋ID---------------------------------------
			{
				int nID = pPtRebar->m_nID;//BPEntityUtil::getPrimaryEntityWithData(*pProject, pRebar->getDataKey(), pProject->getActiveModel()->getModelId()).getValue();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋ID", nID);
					properties[PointReinPropName::ID].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::ID];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						int nOldID;
						oldItem->getValue(nOldID);
						if (nOldID != nID)
							properties[PointReinPropName::ID].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------钢筋编号---------------------------------------
			{
				CString strOrder = pPtRebar->m_strOrder.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋编号", strOrder);
					properties[PointReinPropName::Order].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::Order];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strOrder)
							properties[PointReinPropName::Order].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------直径---------------------------------------
			{
				double dReinRadius = pPtRebar->m_dDiameter;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"直径", dReinRadius);
					properties[PointReinPropName::Diameter].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::Diameter];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinRadius;
						oldItem->getValue(dOldReinRadius);
						if (fabs(dOldReinRadius - dReinRadius) > 0.0001)
							properties[PointReinPropName::Diameter].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------弯折半径---------------------------------------
			{
				double dReinBucking = pPtRebar->m_dRebarBucking;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"弯折半径", dReinBucking);
					properties[PointReinPropName::ReinBucking].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::ReinBucking];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinBucking;
						oldItem->getValue(dOldReinBucking);
						if (fabs(dOldReinBucking - dReinBucking) > 0.0001)
							properties[PointReinPropName::ReinBucking].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋颜色---------------------------------------
			{
				COLORREF nColor = RGB(pPtRebar->m_nColor.m_rgb.red, pPtRebar->m_nColor.m_rgb.green, pPtRebar->m_nColor.m_rgb.blue);
				if (0 == i)
				{
					COLORREF SColor = nColor;
					PBBimUIPropertyItem item(L"颜色", SColor);
					properties[PointReinPropName::ReinColor].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::ReinColor];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nColor)
							properties[PointReinPropName::ReinColor].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------单位重---------------------------------------
			{
				double dUnitWeight = pPtRebar->m_dUnitWeight;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"单位重", dUnitWeight);
					properties[PointReinPropName::UnitWeight].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::UnitWeight];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double nOlddUnitWeight;
						oldItem->getValue(nOlddUnitWeight);
						if (fabs(nOlddUnitWeight - dUnitWeight) > 1e-15)
							properties[PointReinPropName::UnitWeight].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------起点保护层---------------------------------------
			{
				double dStartOffset = pPtRebar->m_dStartOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点保护层", dStartOffset);
					properties[PointReinPropName::StartOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::StartOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldStartOffset;
						oldItem->getValue(dOldStartOffset);
						if (fabs(dOldStartOffset - dStartOffset) > 0.0001)
							properties[PointReinPropName::StartOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点保护层---------------------------------------
			{
				double dEndOffset = pPtRebar->m_dEndOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点保护层", dEndOffset);
					properties[PointReinPropName::EndOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::EndOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldEndOffset;
						oldItem->getValue(dOldEndOffset);
						if (fabs(dOldEndOffset - dEndOffset) > 0.0001)
							properties[PointReinPropName::EndOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面内偏移---------------------------------------
			{
				double dFaceOffset = pPtRebar->m_dFaceOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面内偏移", dFaceOffset);
					properties[PointReinPropName::FaceOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::FaceOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOffset;
						oldItem->getValue(dOldFaceOffset);
						if (fabs(dOldFaceOffset - dFaceOffset) > 0.0001)
							properties[PointReinPropName::FaceOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面外偏移---------------------------------------
			{
				double dFaceOutOffset = pPtRebar->m_dFaceOutOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面外偏移", dFaceOutOffset);
					properties[PointReinPropName::FaceOutOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinPropName::FaceOutOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOutOffset;
						oldItem->getValue(dOldFaceOutOffset);
						if (fabs(dOldFaceOutOffset - dFaceOutOffset) > 0.0001)
							properties[PointReinPropName::FaceOutOffset].setMultiValue(true);
					}
				}
			}

			lst.AppendGroup(L"基础属性");
			int nIndex = 0;
			for (int i = 0; i < PointReinPropName::StartOffset; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"轮廓参数");
			nIndex = PointReinPropName::StartOffset;
			for (int i = nIndex; i < PointReinPropName::PointReinPropCount; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

		}
		else if (pPtRebar->m_eRebarType == RebarType::Group)
		{
			BPEntityId EntID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pPtRebar->getDataKey(), pProject->getActiveModel()->getModelId());
#if 1
			uint64_t nRebarGroupID = RebarGroupManager::GetInstance()->FindRebarGroupId(EntID);
			if (nRebarGroupID <= 0)
			{
				return;
			}
			ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupID);
#else
			CString strNodeNum;
			strNodeNum.Format(_T("%d"), pPtRebar->m_nReferRebar_entityId);
			CString strNode = L"点筋";
			strNode += strNodeNum;

			HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
			if (!SelectItem)
				return;
			int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
			if (nLevel != 4)
				return;
			SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
			DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItem);
			ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
#endif
			if (!pData)
				return;
		
			//新增
			pData->ReferReinID = BPEntityId(pProject->getActiveModel()->getModelId(), pPtRebar->m_nReferRebar_entityId);
			pData->FaceID = BPEntityId(pProject->getActiveModel()->getModelId(), pPtRebar->m_nFaceID);

			// ----------------------------------------钢筋组名字---------------------------------------
			{
				CString strName = pData->m_strGroupName;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"名称", strName);
					properties[PointReinGroupPropName::GReinName].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GReinName];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[PointReinGroupPropName::GReinName].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋组前缀---------------------------------------
			{
				CString strName = pData->m_strPrefix;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"前缀", strName);
					properties[PointReinGroupPropName::GPrefix].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GPrefix];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[PointReinGroupPropName::GPrefix].setMultiValue(true);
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
					listValue.m_strs.push_back(L"箍筋");
					if (0 == nReinType)
						listValue.m_sel = 0;
					else
						listValue.m_sel = 1;
					PBBimUIPropertyItem item(L"钢筋类型", listValue);
					properties[PointReinGroupPropName::GForceType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GForceType];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinType)
							properties[PointReinGroupPropName::GForceType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋组部位---------------------------------------
			{
				CString strReinBody = pData->m_strRebarBody;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋部位", strReinBody);
					properties[PointReinGroupPropName::GReinBody].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GReinBody];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						wstring nOldReinType;
						oldItem->getValue(nOldReinType);
						if (nOldReinType.c_str() != strReinBody)
							properties[PointReinGroupPropName::GReinBody].setMultiValue(true);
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
					listValue.m_strs.push_back(L"HPB400");
					if (0 == nReinGrade)
						listValue.m_sel = 0;
					else
						listValue.m_sel = 1;
					PBBimUIPropertyItem item(L"钢筋等级", listValue);
					properties[PointReinGroupPropName::GReinGrade].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GReinGrade];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinGrade)
							properties[PointReinGroupPropName::GReinGrade].setMultiValue(true);
					}
				}
			}


			// ----------------------------------------直径---------------------------------------
			{
				double dReinRadius = pData->m_dReinRadiusRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"直径", dReinRadius);
					properties[PointReinGroupPropName::GDiameter].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GDiameter];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinRadius;
						oldItem->getValue(dOldReinRadius);
						if (fabs(dOldReinRadius - dReinRadius) > 0.0001)
							properties[PointReinGroupPropName::GDiameter].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------弯折半径---------------------------------------
			{
				double dReinBucking = pData->m_dReinBuckingRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"弯折半径", dReinBucking);
					properties[PointReinGroupPropName::GReinBucking].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GReinBucking];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinBucking;
						oldItem->getValue(dOldReinBucking);
						if (fabs(dOldReinBucking - dReinBucking) > 0.0001)
							properties[PointReinGroupPropName::GReinBucking].setMultiValue(true);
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
					properties[PointReinGroupPropName::GReinColor].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GReinColor];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nColor)
							properties[PointReinGroupPropName::GReinColor].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------钢筋编号---------------------------------------
			{
				CString strOrderG = pData->m_strOrderG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋编号", strOrderG);
					properties[PointReinGroupPropName::OrderG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::OrderG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strOrderG)
							properties[PointReinGroupPropName::OrderG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------单位重---------------------------------------
			{
				double dUnitWeightG = pData->m_dUnitWeightG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"单位重", dUnitWeightG);
					properties[PointReinGroupPropName::UnitWeightG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::UnitWeightG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldUnitWeightG;
						oldItem->getValue(dOldUnitWeightG);
						if (fabs(dOldUnitWeightG - dUnitWeightG) > 0.0001)
							properties[PointReinGroupPropName::UnitWeightG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点保护层---------------------------------------
			{
				double dStartOffset = pData->m_dStartOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点保护层", dStartOffset);
					properties[PointReinGroupPropName::GStartOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GStartOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldStartOffset;
						oldItem->getValue(dOldStartOffset);
						if (fabs(dOldStartOffset - dStartOffset) > 0.0001)
							properties[PointReinGroupPropName::GStartOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点保护层---------------------------------------
			{
				double dEndOffset = pData->m_dEndOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点保护层", dEndOffset);
					properties[PointReinGroupPropName::GEndOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GEndOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldEndOffset;
						oldItem->getValue(dOldEndOffset);
						if (fabs(dOldEndOffset - dEndOffset) > 0.0001)
							properties[PointReinGroupPropName::GEndOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面内偏移---------------------------------------
			{
				double dFaceOffset = pData->m_dFaceOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面内偏移", dFaceOffset);
					properties[PointReinGroupPropName::GFaceOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GFaceOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOffset;
						oldItem->getValue(dOldFaceOffset);
						if (fabs(dOldFaceOffset - dFaceOffset) > 0.0001)
							properties[PointReinGroupPropName::GFaceOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面外偏移---------------------------------------
			{
				double dFaceOutOffset = pData->m_dFaceOutOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面外偏移", dFaceOutOffset);
					properties[PointReinGroupPropName::GFaceOutOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[PointReinGroupPropName::GFaceOutOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOutOffset;
						oldItem->getValue(dOldFaceOutOffset);
						if (fabs(dOldFaceOutOffset - dFaceOutOffset) > 0.0001)
							properties[PointReinGroupPropName::GFaceOutOffset].setMultiValue(true);
					}
				}
			}

			lst.AppendGroup(L"点筋组属性");
			int nIndex = 0;
			for (int i = 0; i < PointReinGroupPropName::GStartOffset; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"轮廓参数");
			nIndex = PointReinPropName::StartOffset;
			for (int i = nIndex; i < PointReinGroupPropName::GPointReinGroupPropCount; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}
		}
	}
}

//设置属性框中的值
TIErrorStatus PointReinProperty::OnPropertySet(std::vector<BPEntityP> const& refps, int index, PBBimUIPropertyItem const& item)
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

	for (int indexGj = 0; indexGj < pbObjs.size(); ++indexGj)
	{
		IBPObjectPtr ptrObject = pbObjs.at(indexGj);
		TbdpPointRebar* pPtRebar = dynamic_cast<TbdpPointRebar*>(ptrObject.get());
		if (pPtRebar == NULL)
			continue;
		if (pPtRebar->m_eRebarType == RebarType::Single)
		{
			switch (index)
			{
			case PointReinPropName::ReinName:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pPtRebar->m_strRebarName = wstr;
				break;
			}
			case PointReinPropName::Prefix:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pPtRebar->m_strPrefix = wstr;
				break;
			}
			case PointReinPropName::ForceType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pPtRebar->m_eForceType = (int)value.m_sel;
				break;
			}
			case PointReinPropName::ReinBody:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pPtRebar->m_strRebarBody = wstr;
				break;
			}
			case PointReinPropName::ReinGrade:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pPtRebar->m_eRebarGrade = (int)value.m_sel;
				break;
			}
			case PointReinPropName::ID:
			{
				int nID;
				item.getValue(nID);
				pPtRebar->m_eForceType = nID;
				break;
			}
			case PointReinPropName::Order:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pPtRebar->m_strOrder = wstr;
				break;
			}
			case PointReinPropName::Diameter:
			{
				double dValue;
				item.getValue(dValue);
				pPtRebar->m_dDiameter = dValue;
				break;
			}
			case PointReinPropName::ReinBucking:
			{
				double dValue;
				item.getValue(dValue);
				pPtRebar->m_dRebarBucking = dValue;
				break;
			}
			case PointReinPropName::ReinColor:
			{
				COLORREF color;
				item.getValue(color);
				int b = (color >> 16) & 0xFF;
				int g = (color >> 8) & 0xFF;
				int r = color & 0xFF;
				pPtRebar->m_nColor = BIMBase::BPColorDef((double)r, (double)g, (double)b);
				break;
			}
			case PointReinPropName::UnitWeight:
			{
				double dValue;
				item.getValue(dValue);
				pPtRebar->m_dUnitWeight = dValue;
				break;
			}
			case PointReinPropName::StartOffset:
			{
				double dValue;
				item.getValue(dValue);
				pPtRebar->m_dStartOffset = dValue;
				break;
			}
			case PointReinPropName::EndOffset:
			{
				double dValue;
				item.getValue(dValue);
				pPtRebar->m_dEndOffset = dValue;
				break;
			}
			case PointReinPropName::FaceOffset:
			{
				double dValue;
				item.getValue(dValue);
				pPtRebar->m_dFaceOffset = dValue;
				break;
			}
			case PointReinPropName::FaceOutOffset:
			{
				double dValue;
				item.getValue(dValue);
				pPtRebar->m_dFaceOutOffset = dValue;
				break;
			}
			default:
				break;
			}
			pPtRebar->replaceInProject(*pProject);

		}
		else if (pPtRebar->m_eRebarType == RebarType::Group)
		{
			BPEntityId EntID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pPtRebar->getDataKey(), pProject->getActiveModel()->getModelId());
#if 1
			uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(EntID);
			if (nRebarGroupId <= 0)
			{
				return TIErrorStatus::failed;
			}
			ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
#else
			CString strNodeNum;
			strNodeNum.Format(_T("%d"), pPtRebar->m_nReferRebar_entityId);
			CString strNode = L"点筋";
			strNode += strNodeNum;

			HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
			if (!SelectItem)
				return TIErrorStatus();;
			int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
			if (nLevel != 4)
				return TIErrorStatus();;
			SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
			DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItem);
			ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
#endif
			
			if (!pData)
				return TIErrorStatus();

			pData->ReferReinID = BPEntityId(pProject->getActiveModel()->getModelId(), pPtRebar->m_nID);
			pData->FaceID = BPEntityId(pProject->getActiveModel()->getModelId(), pPtRebar->m_nFaceID);

			switch (index)
			{
			case PointReinGroupPropName::GReinName:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData)
					pData->m_strGroupName.Format(L"%s", wstr.c_str());
				break;
			}
			case PointReinGroupPropName::GPrefix:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData)
					pData->m_strPrefix.Format(L"%s", wstr.c_str());
				break;
			}
			case PointReinGroupPropName::GForceType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				if (pData)
					pData->m_eRebarType = (int)value.m_sel;
				break;
			}
			case PointReinGroupPropName::GReinBody:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData)
					pData->m_strRebarBody.Format(L"%s", wstr.c_str());
				break;
			}
			case PointReinGroupPropName::GReinGrade:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				if (pData)
					pData->m_eRebarGrade = (int)value.m_sel;
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
					{
						if (pProject->getEntityById(*it) == NULL)
						{
							it = pData->m_vecRebar.erase(it);
							continue;
						}
						TbdpPointRebar pbPtRebar;
						pbPtRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
						pbPtRebar.m_eRebarGrade = pData->m_eRebarGrade;
						pbPtRebar.replaceInProject(*pProject);
						it++;
					}
				}
				break;
			}
			case PointReinGroupPropName::GDiameter:
			{
				double value;
				item.getValue(value);
				if (pData)
					pData->m_dReinRadiusRG = value;
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
					{
						if (pProject->getEntityById(*it) == NULL)
						{
							it = pData->m_vecRebar.erase(it);
							continue;
						}
						TbdpPointRebar pbPtRebar;
						pbPtRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
						pbPtRebar.m_dDiameter = pData->m_dReinRadiusRG;
						pbPtRebar.replaceInProject(*pProject);
						it++;
					}
				}
				break;
			}
			case PointReinGroupPropName::GReinBucking:
			{
				double value;
				item.getValue(value);
				pData->m_dReinBuckingRG = value;
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
					{
						if (pProject->getEntityById(*it) == NULL)
						{
							it = pData->m_vecRebar.erase(it);
							continue;
						}
						TbdpPointRebar pbPtRebar;
						pbPtRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
						pbPtRebar.m_dRebarBucking = pData->m_dReinBuckingRG;
						pbPtRebar.replaceInProject(*pProject);
						it++;
					}
				}
				break;
			}
			case PointReinGroupPropName::GReinColor:
			{
				COLORREF color;
				item.getValue(color);
				int b = (color >> 16) & 0xFF;
				int g = (color >> 8) & 0xFF;
				int r = color & 0xFF;
				pData->m_ColorRG = GePoint3d::create((double)r, (double)g, (double)b);
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
					{
						if (pProject->getEntityById(*it) == NULL)
						{
							it = pData->m_vecRebar.erase(it);
							continue;
						}
						TbdpPointRebar pbPtRebar;
						pbPtRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
						pbPtRebar.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
						pbPtRebar.replaceInProject(*pProject);
						it++;
					}
				}
				break;
			}
			case PointReinGroupPropName::OrderG:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData)
				{
					pData->m_strOrderG.Format(L"%s", wstr.c_str());
				}
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto iter_ID : pData->m_vecRebar)
					{
						TbdpPointRebar pbRebar;
						pbRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, iter_ID), *pProject));
						pbRebar.m_strOrder = pData->m_strOrderG.GetString();
						pbRebar.replaceInProject(*pProject);
					}
				}
				break;
			}
			case PointReinGroupPropName::UnitWeightG:
			{
				double value;
				item.getValue(value);
				pData->m_dUnitWeightG = value;
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
					{
						if (pProject->getEntityById(*it) == NULL)
						{
							it = pData->m_vecRebar.erase(it);
							continue;
						}
						TbdpPointRebar pbPtRebar;
						pbPtRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
						pbPtRebar.m_dUnitWeight = pData->m_dUnitWeightG;
						pbPtRebar.replaceInProject(*pProject);
						it++;
					}
				}
				break;
			}
			case PointReinGroupPropName::GStartOffset:
			{
				double value;
				item.getValue(value);
				if (pData)
				{
					pData->m_dStartOffsetRG = value;
					vector<BPEntityId> vecRebar;
					if (ReinDataFun::isRecalculate(pData))
						ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
				}
				break;
			}
			case PointReinGroupPropName::GEndOffset:
			{
				double value;
				item.getValue(value);
				if (pData)
				{
					pData->m_dEndOffsetRG = value;
					vector<BPEntityId> vecRebar;
					if (ReinDataFun::isRecalculate(pData))
						ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
				}
				break;
			}
			case PointReinGroupPropName::GFaceOffset:
			{
				double value;
				item.getValue(value);
				if (pData)
				{
					pData->m_dFaceOffsetRG = value;
					vector<BPEntityId> vecRebar;
					if (ReinDataFun::isRecalculate(pData))
						ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
				}
				break;
			}
			case PointReinGroupPropName::GFaceOutOffset:
			{
				double value;
				item.getValue(value);
				if (pData)
				{
					pData->m_dFaceOutOffsetRG = value;
					vector<BPEntityId> vecRebar;
					if (ReinDataFun::isRecalculate(pData))
						ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
				}
				break;
			}

			default:
				break;

			}

			// ReinBodyTreeDlg::getInstance()->m_tree.SetItemData(SelectItem, DWORD_PTR(pData));

		}

	}
	return TIErrorStatus();
}


class PointReinPropertyFactory :public IToolInterfaceFactory
{
public:
	virtual IToolInterface* CreateInterface() override
	{
		PointReinProperty* p = new PointReinProperty();
		p->AddRef();
		return p;
	}
};
static PointReinPropertyFactory s_PointReinPropertyFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_PointRebar, IToolNameProperty, &s_PointReinPropertyFactory);
AutoDoRegisterFunctionsEnd