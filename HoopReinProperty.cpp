#pragma once
#include "pch.h"
#include "TbdpHoopRebar.h"
#include "HoopReinProperty.h"
#include "ReinGroupPropertyDlg.h"
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"
#include "ReinRorcementSetDialog.h"
#include "PublicFunction.h"

#include "RebarGroupManager.h"

using namespace ReinDataFun;

HoopReinProperty::HoopReinProperty()
{
}

HoopReinProperty::~HoopReinProperty()
{
}

void HoopReinProperty::OnPropertyGet(std::vector<BPEntityP> const& refps, PBBimUIProperyList& lst)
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
		groupIdSet.insert(RebarGroupManager::GetInstance()->FindRebarGroupId(elementRef->getEntityId()));
		IBPObjectPtr ptrPbObj = BPObjectExtensionManager::getInstance().getBPObject(*elementRef);
		if (!ptrPbObj.isValid())
			continue;
		pbObjs.push_back(ptrPbObj);
	}
	
	const bool isMultiGroup = groupIdSet.size() > 1;

	if (pbObjs.size() < 1)
		return;
	PBBimUIPropertyItem properties[HoopReinGroupPropName::GHoopReinGroupPropCount];
	for (int i = 0; i < pbObjs.size(); ++i)
	{
		IBPObjectPtr ptrObject = pbObjs.at(i);
		TbdpHoopRebar* pHoop = dynamic_cast<TbdpHoopRebar*>(ptrObject.get());
		if (NULL == pHoop)
			continue;

		if (pHoop->m_eRebarType == RebarType::Single)
		{
			// ----------------------------------------名称----------------------------------------
			{
				CString strName = pHoop->m_strRebarName.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"名称", strName);
					properties[HoopReinPropName::ReinName].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::ReinName];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[HoopReinPropName::ReinName].setMultiValue(true);
					}
				}
			}
			
			// ----------------------------------------前缀----------------------------------------
			{
				CString strPrefix = pHoop->m_strPrefix.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"前缀", strPrefix);
					properties[HoopReinPropName::Prefix].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::Prefix];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strPrefix)
							properties[HoopReinPropName::Prefix].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋类型---------------------------------------
			{
				int nReinType = pHoop->m_eForceType;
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
					properties[HoopReinPropName::ForceType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::ForceType];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinType)
							properties[HoopReinPropName::ForceType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋部位---------------------------------------
			{
				CString strReinBody = pHoop->m_strRebarBody.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋部位", strReinBody);
					properties[HoopReinPropName::ReinBody].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::ReinBody];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						wstring nOldReinType;
						oldItem->getValue(nOldReinType);
						if (nOldReinType.c_str() != strReinBody)
							properties[HoopReinPropName::ReinBody].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋等级---------------------------------------
			{
				int nReinGrade = pHoop->m_eRebarGrade;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"HPB300");
					listValue.m_strs.push_back(L"HPB400");
					listValue.m_strs.push_back(L"HPB500");
					if (0 == nReinGrade)
						listValue.m_sel = 0;
					else if(1 == nReinGrade)
						listValue.m_sel = 1;
					else if (2 == nReinGrade)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"钢筋等级", listValue);
					properties[HoopReinPropName::ReinGrade].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::ReinGrade];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinGrade)
							properties[HoopReinPropName::ReinGrade].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋ID---------------------------------------
			{
				int nID = pHoop->m_nID;//BPEntityUtil::getPrimaryEntityWithData(*pProject, pHoop->getDataKey(), pProject->getActiveModel()->getModelId()).getValue();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋ID", nID);
					properties[HoopReinPropName::ID].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::ID];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						int nOldID;
						oldItem->getValue(nOldID);
						if (nOldID != nID)
							properties[HoopReinPropName::ID].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------钢筋编号---------------------------------------
			{
				CString strOrder = pHoop->m_strOrder.c_str();
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋编号", strOrder);
					properties[HoopReinPropName::Order].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::Order];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strOrder)
							properties[HoopReinPropName::Order].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------直径---------------------------------------
			{
				double dReinRadius = pHoop->m_dDiameter;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"直径", dReinRadius);
					properties[HoopReinPropName::Diameter].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::Diameter];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinRadius;
						oldItem->getValue(dOldReinRadius);
						if (fabs(dOldReinRadius - dReinRadius) > 0.0001)
							properties[HoopReinPropName::Diameter].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------弯折半径---------------------------------------
			{
				double dReinBucking = pHoop->m_dRebarBucking;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"弯折半径", dReinBucking);
					properties[HoopReinPropName::ReinBucking].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::ReinBucking];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinBucking;
						oldItem->getValue(dOldReinBucking);
						if (fabs(dOldReinBucking - dReinBucking) > 0.0001)
							properties[HoopReinPropName::ReinBucking].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋颜色---------------------------------------
			{
				COLORREF nColor = RGB(pHoop->m_nColor.m_rgb.red, pHoop->m_nColor.m_rgb.green, pHoop->m_nColor.m_rgb.blue);
				if (0 == i)
				{
					COLORREF SColor = nColor;
					PBBimUIPropertyItem item(L"颜色", SColor);
					properties[HoopReinPropName::ReinColor].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::ReinColor];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nColor)
							properties[HoopReinPropName::ReinColor].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------单位重---------------------------------------
			{
				double dUnitWeight = pHoop->m_dUnitWeight;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"单位重", dUnitWeight);
					properties[HoopReinPropName::UnitWeight].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::UnitWeight];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double nOldUnitWeight;
						oldItem->getValue(nOldUnitWeight);
						if (fabs(nOldUnitWeight - dUnitWeight) > 1e-15)
							properties[HoopReinPropName::UnitWeight].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面内偏移---------------------------------------
			{
				double dFaceOffset = pHoop->m_dFaceOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面内偏移", dFaceOffset);
					properties[HoopReinPropName::FaceOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::FaceOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOffset;
						oldItem->getValue(dOldFaceOffset);
						if (fabs(dOldFaceOffset - dFaceOffset) > 0.0001)
							properties[HoopReinPropName::FaceOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面外偏移---------------------------------------
			{
				double dFaceOutOffset = pHoop->m_dFaceOutOffset;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面外偏移", dFaceOutOffset);
					properties[HoopReinPropName::FaceOutOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::FaceOutOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOutOffset;
						oldItem->getValue(dOldFaceOutOffset);
						if (fabs(dOldFaceOutOffset - dFaceOutOffset) > 0.0001)
							properties[HoopReinPropName::FaceOutOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点端头形式---------------------------------------
			{
				int nSAngleType = pHoop->m_nSAngleType;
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
					properties[HoopReinPropName::SAngleType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::SAngleType];
					if (!oldItem->multiValue())
					{
						int nOldSAngleType;
						oldItem->getValue(nOldSAngleType);
						if (nOldSAngleType != nSAngleType)
							properties[HoopReinPropName::SAngleType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折角度---------------------------------------
			{
				double dSAngle = pHoop->m_dSAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折角度", dSAngle);
					properties[HoopReinPropName::SAngle].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::SAngle];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSAngle;
						oldItem->getValue(dOldSAngle);
						if (fabs(dOldSAngle - dSAngle) > 1e-15)
							properties[HoopReinPropName::SAngle].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折半径---------------------------------------
			{
				double dSBuckRadius = pHoop->m_dSBuckRadius;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折半径", dSBuckRadius);
					properties[HoopReinPropName::SBuckRadius].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::SBuckRadius];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckRadius;
						oldItem->getValue(dOldSBuckRadius);
						if (fabs(dOldSBuckRadius - dSBuckRadius) > 1e-15)
							properties[HoopReinPropName::SBuckRadius].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折后直段长度---------------------------------------
			{
				double dSBuckLength = pHoop->m_dSBuckLength;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折后直段长度", dSBuckLength);
					properties[HoopReinPropName::SBuckLength].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::SBuckLength];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckLength;
						oldItem->getValue(dOldSBuckLength);
						if (fabs(dOldSBuckLength - dSBuckLength) > 1e-15)
							properties[HoopReinPropName::SBuckLength].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点端头形式---------------------------------------
			{
				int nEAngleType = pHoop->m_nEAngleType;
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
					properties[HoopReinPropName::EAngleType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::EAngleType];
					if (!oldItem->multiValue())
					{
						int nOldSAngleType;
						oldItem->getValue(nOldSAngleType);
						if (nOldSAngleType != nEAngleType)
							properties[HoopReinPropName::EAngleType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折角度---------------------------------------
			{
				double dEAngle = pHoop->m_dEAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折角度", dEAngle);
					properties[HoopReinPropName::EAngle].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::EAngle];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEAngle;
						oldItem->getValue(dOldEAngle);
						if (fabs(dOldEAngle - dEAngle) > 1e-15)
							properties[HoopReinPropName::EAngle].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折半径---------------------------------------
			{
				double dEBuckRadius = pHoop->m_dEBuckRadius;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折半径", dEBuckRadius);
					properties[HoopReinPropName::EBuckRadius].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::EBuckRadius];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEBuckRadius;
						oldItem->getValue(dOldEBuckRadius);
						if (fabs(dOldEBuckRadius - dEBuckRadius) > 1e-15)
							properties[HoopReinPropName::EBuckRadius].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折后直段长度---------------------------------------
			{
				double dEBuckLength = pHoop->m_dEBuckLength;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折后直段长度", dEBuckLength);
					properties[HoopReinPropName::EBuckLength].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::EBuckLength];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEBuckLength;
						oldItem->getValue(dOldEBuckLength);
						if (fabs(dOldEBuckLength - dEBuckLength) > 1e-15)
							properties[HoopReinPropName::EBuckLength].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------端头错位---------------------------------------
			{
				int nBendMissType = pHoop->m_eBendMissType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"否");
					listValue.m_strs.push_back(L"起始点前置");
					listValue.m_strs.push_back(L"终止点前置");

					if (0 == nBendMissType)
						listValue.m_sel = 0;
					else if (1 == nBendMissType)
						listValue.m_sel = 1;
					else if (2 == nBendMissType)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"端头错位", listValue);
					properties[HoopReinPropName::BendMissType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinPropName::BendMissType];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nBendMissType)
							properties[HoopReinPropName::BendMissType].setMultiValue(true);
					}
				}
			}

			lst.AppendGroup(L"箍筋属性");
			int nIndex = 0;
			for (int i = 0; i < HoopReinPropName::SAngleType; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"端头参数");
			nIndex = HoopReinPropName::SAngleType;;
			for (int i = nIndex; i < HoopReinPropName::HoopReinPropCount; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}
		}
		else if (pHoop->m_eRebarType == RebarType::Group)
		{
			BPEntityId EntID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pHoop->getDataKey(), pProject->getActiveModel()->getModelId());
			uint64_t nRebarGroupID = RebarGroupManager::GetInstance()->FindRebarGroupId(EntID);
			if (!nRebarGroupID)
			{
				return;
			}
			ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupID);
			if (!pData)
				return;

			//新增
			const int32_t modelId = pData->BodyID.m_modelId.m_id;
			//pData->ReferReinID = BPEntityId(PModelId(pHoop->m_nReferRebar_modelId), pHoop->m_nReferRebar_entityId);
			//pData->FaceID = BPEntityId(PModelId(pHoop->m_nReferRebar_modelId), pHoop->m_nFaceID);
		
			// ----------------------------------------钢筋组名字---------------------------------------
			{
				CString strName = pData->m_strGroupName;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"名称", strName);
					item.setReadOnly(true);
					properties[HoopReinGroupPropName::GReinName].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GReinName];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[HoopReinGroupPropName::GReinName].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋组前缀---------------------------------------
			{
				CString strName = pData->m_strPrefix;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"前缀", strName);
					properties[HoopReinGroupPropName::GPrefix].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GPrefix];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strName)
							properties[HoopReinGroupPropName::GPrefix].setMultiValue(true);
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
					properties[HoopReinGroupPropName::GForceType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GForceType];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinType)
							properties[HoopReinGroupPropName::GForceType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋组部位---------------------------------------
			{
				CString strReinBody = pData->m_strRebarBody;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋部位", strReinBody);
					properties[HoopReinGroupPropName::GReinBody].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GReinBody];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						wstring nOldReinType;
						oldItem->getValue(nOldReinType);
						if (nOldReinType.c_str() != strReinBody)
							properties[HoopReinGroupPropName::GReinBody].setMultiValue(true);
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
					else if (1 == nReinGrade)
						listValue.m_sel = 1;
					else if (2 == nReinGrade)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"钢筋等级", listValue);
					properties[HoopReinGroupPropName::GReinGrade].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GReinGrade];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nReinGrade)
							properties[HoopReinGroupPropName::GReinGrade].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------直径---------------------------------------
			{
				double dReinRadius = pData->m_dReinRadiusRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"直径", dReinRadius);
					properties[HoopReinGroupPropName::GDiameter].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GDiameter];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinRadius;
						oldItem->getValue(dOldReinRadius);
						if (fabs(dOldReinRadius - dReinRadius) > 0.0001)
							properties[HoopReinGroupPropName::GDiameter].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------弯折半径---------------------------------------
			{
				double dReinBucking = pData->m_dReinBuckingRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"弯折半径", dReinBucking);
					properties[HoopReinGroupPropName::GReinBucking].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GReinBucking];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldReinBucking;
						oldItem->getValue(dOldReinBucking);
						if (fabs(dOldReinBucking - dReinBucking) > 0.0001)
							properties[HoopReinGroupPropName::GReinBucking].setMultiValue(true);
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
					properties[HoopReinGroupPropName::GReinColor].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GReinColor];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nColor)
							properties[HoopReinGroupPropName::GReinColor].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------钢筋组编号---------------------------------------
			{
				CString strOrderG = pData->m_strOrderG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋编号", strOrderG);
					properties[HoopReinGroupPropName::OrderG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::OrderG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						CString strOldName;
						std::wstring wstrOld;
						oldItem->getValue(wstrOld);
						if (wstrOld.c_str() != strOrderG)
							properties[HoopReinGroupPropName::OrderG].setMultiValue(true);
					}
				}
			}
			// ----------------------------------------单位重---------------------------------------
			{
				double dUnitWeightG = pData->m_dUnitWeightG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"单位重", dUnitWeightG);
					properties[HoopReinGroupPropName::UnitWeightG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::UnitWeightG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldUnitWeightG;
						oldItem->getValue(dOldUnitWeightG);
						if (fabs(dOldUnitWeightG - dUnitWeightG) > 0.0001)
							properties[HoopReinGroupPropName::UnitWeightG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面内偏移---------------------------------------
			{
				double dFaceOffset = pData->m_dFaceOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面内偏移", dFaceOffset);
					properties[HoopReinGroupPropName::GFaceOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GFaceOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOffset;
						oldItem->getValue(dOldFaceOffset);
						if (fabs(dOldFaceOffset - dFaceOffset) > 0.0001)
							properties[HoopReinGroupPropName::GFaceOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------平面外偏移---------------------------------------
			{
				double dFaceOutOffset = pData->m_dFaceOutOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"平面外偏移", dFaceOutOffset);
					properties[HoopReinGroupPropName::GFaceOutOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GFaceOutOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldFaceOutOffset;
						oldItem->getValue(dOldFaceOutOffset);
						if (fabs(dOldFaceOutOffset - dFaceOutOffset) > 0.0001)
							properties[HoopReinGroupPropName::GFaceOutOffset].setMultiValue(true);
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
					properties[HoopReinGroupPropName::GCreateType].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GCreateType];
					if (!oldItem->multiValue())
					{
						int eOldCreateType;
						oldItem->getValue(eOldCreateType);
						if (eOldCreateType != eCreateType)
							properties[HoopReinGroupPropName::GCreateType].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------钢筋数量---------------------------------------
			{

				int nReinNum = pData->m_nReinNumRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"钢筋数量", nReinNum);
					properties[HoopReinGroupPropName::GReinNum].swap(item);
					if (pData->m_eCreateTypeRG == 0)
						item.readOnly();
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GReinNum];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						int nOldReinNum;
						oldItem->getValue(nOldReinNum);
						if (nOldReinNum != nReinNum)
							properties[HoopReinGroupPropName::GReinNum].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------固定间距数值---------------------------------------
			{
				double dGEOffset = pData->m_dGEOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"固定间距数值", dGEOffset);
					properties[HoopReinGroupPropName::GGEOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GGEOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						double dOldGEOffset;
						oldItem->getValue(dOldGEOffset);
						if (fabs(dOldGEOffset - dGEOffset) > 0.0001)
							properties[HoopReinGroupPropName::GGEOffset].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------组间排列---------------------------------------
			{
				CString strGroupOffset = pData->m_strGroupOffsetRG;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"组间排列", strGroupOffset);
					properties[HoopReinGroupPropName::GGroupOffset].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::GGroupOffset];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						wstring nOldReinType;
						oldItem->getValue(nOldReinType);
						if (nOldReinType.c_str() != strGroupOffset)
							properties[HoopReinGroupPropName::GGroupOffset].setMultiValue(true);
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
					properties[HoopReinGroupPropName::SAngleTypeG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::SAngleTypeG];
					if (!oldItem->multiValue())
					{
						int nOldSAngleType;
						oldItem->getValue(nOldSAngleType);
						if (nOldSAngleType != nSAngleType)
							properties[HoopReinGroupPropName::SAngleTypeG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折角度---------------------------------------
			{
				double dSAngle = pData->m_dSAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折角度", dSAngle);
					properties[HoopReinGroupPropName::SAngleG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::SAngleG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSAngle;
						oldItem->getValue(dOldSAngle);
						if (fabs(dOldSAngle - dSAngle) > 1e-15)
							properties[HoopReinGroupPropName::SAngleG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折半径---------------------------------------
			{
				double dSBuckRadius = pData->m_dSBuckRadius;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折半径", dSBuckRadius);
					properties[HoopReinGroupPropName::SBuckRadiusG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::SBuckRadiusG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckRadius;
						oldItem->getValue(dOldSBuckRadius);
						if (fabs(dOldSBuckRadius - dSBuckRadius) > 1e-15)
							properties[HoopReinGroupPropName::SBuckRadiusG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------起点弯折后直段长度---------------------------------------
			{
				double dSBuckLength = pData->m_dSBuckLength;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"起点弯折后直段长度", dSBuckLength);
					properties[HoopReinGroupPropName::SBuckLengthG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::SBuckLengthG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckLength;
						oldItem->getValue(dOldSBuckLength);
						if (fabs(dOldSBuckLength - dSBuckLength) > 1e-15)
							properties[HoopReinGroupPropName::SBuckLengthG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点端头形式---------------------------------------
			{
				int nEAngleType = pData->m_nEAngleType;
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
					properties[HoopReinGroupPropName::EAngleTypeG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::EAngleTypeG];
					if (!oldItem->multiValue())
					{
						int nOldSAngleType;
						oldItem->getValue(nOldSAngleType);
						if (nOldSAngleType != nEAngleType)
							properties[HoopReinGroupPropName::EAngleTypeG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折角度---------------------------------------
			{
				double dEAngle = pData->m_dEAngle;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折角度", dEAngle);
					properties[HoopReinGroupPropName::EAngleG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::EAngleG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEAngle;
						oldItem->getValue(dOldEAngle);
						if (fabs(dOldEAngle - dEAngle) > 1e-15)
							properties[HoopReinGroupPropName::EAngleG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折半径---------------------------------------
			{
				double dEBuckRadius = pData->m_dEBuckRadius;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折半径", dEBuckRadius);
					properties[HoopReinGroupPropName::EBuckRadiusG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::EBuckRadiusG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldEBuckRadius;
						oldItem->getValue(dOldEBuckRadius);
						if (fabs(dOldEBuckRadius - dEBuckRadius) > 1e-15)
							properties[HoopReinGroupPropName::EBuckRadiusG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------终点弯折后直段长度---------------------------------------
			{
				double dEBuckLength = pData->m_dEBuckLength;
				if (0 == i)
				{
					PBBimUIPropertyItem item(L"终点弯折后直段长度", dEBuckLength);
					properties[HoopReinGroupPropName::EBuckLengthG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::EBuckLengthG];
					if (!oldItem->multiValue())     // 比较判断是否为多值
					{
						PBBimUIPropertyItem::ListValue oldType;
						double dOldSBuckLength;
						oldItem->getValue(dOldSBuckLength);
						if (fabs(dOldSBuckLength - dEBuckLength) > 1e-15)
							properties[HoopReinGroupPropName::EBuckLengthG].setMultiValue(true);
					}
				}
			}

			// ----------------------------------------端头错位---------------------------------------
			{
				int nBendMissType = pData->m_eBendMissType;
				if (0 == i)
				{
					PBBimUIPropertyItem::ListValue listValue;
					listValue.m_strs.push_back(L"否");
					listValue.m_strs.push_back(L"起始点前置");
					listValue.m_strs.push_back(L"终止点前置");

					if (0 == nBendMissType)
						listValue.m_sel = 0;
					else if (1 == nBendMissType)
						listValue.m_sel = 1;
					else if (2 == nBendMissType)
						listValue.m_sel = 2;
					PBBimUIPropertyItem item(L"端头错位", listValue);
					properties[HoopReinGroupPropName::BendMissTypeG].swap(item);
				}
				else
				{
					PBBimUIPropertyItem* oldItem = &properties[HoopReinGroupPropName::BendMissTypeG];
					if (!oldItem->multiValue())
					{
						int nValueOld;
						oldItem->getValue(nValueOld);
						if (nValueOld != nBendMissType)
							properties[HoopReinGroupPropName::BendMissTypeG].setMultiValue(true);
					}
				}
			}

			properties[HoopReinGroupPropName::GCreateType].setReadOnly(isMultiGroup);
			properties[HoopReinGroupPropName::GReinNum].setReadOnly(isMultiGroup);
			properties[HoopReinGroupPropName::GGEOffset].setReadOnly(isMultiGroup);
			properties[HoopReinGroupPropName::GGroupOffset].setReadOnly(isMultiGroup);

			lst.AppendGroup(L"箍筋组属性");
			int nIndex = 0;
			for (int i = 0; i < HoopReinGroupPropName::GCreateType; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"排列参数");
			nIndex = HoopReinGroupPropName::GCreateType;
			for (int i = nIndex; i < HoopReinGroupPropName::SAngleTypeG; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}

			lst.AppendGroup(L"端头参数");
			nIndex = HoopReinGroupPropName::SAngleTypeG;
			for (int i = nIndex; i < HoopReinGroupPropName::GHoopReinGroupPropCount; ++i)
			{
				lst.Append(nIndex++, properties[i]);
			}
		}
	}
}

TIErrorStatus HoopReinProperty::OnPropertySet(std::vector<BPEntityP> const& refps, int index, PBBimUIPropertyItem const& item)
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

	std::set<uint64_t> groupIdSet;

	for (int indexGj = 0; indexGj < pbObjs.size(); ++indexGj)
	{
		IBPObjectPtr ptrObject = pbObjs.at(indexGj);
		TbdpHoopRebar* pHoop = dynamic_cast<TbdpHoopRebar*>(ptrObject.get());
		if (pHoop == NULL)
			continue;

		if (pHoop->m_eRebarType == RebarType::Single)
		{
			switch (index)
			{
			case HoopReinPropName::ReinName:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pHoop->m_strRebarName = wstr;
				break;
			}
			case HoopReinPropName::Prefix:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pHoop->m_strPrefix = wstr;
				break;
			}
			case HoopReinPropName::ForceType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pHoop->m_eForceType = (int)value.m_sel;
				break;
			}
			case HoopReinPropName::ReinBody:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pHoop->m_strRebarBody = wstr;
				break;
			}
			case HoopReinPropName::ReinGrade:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pHoop->m_eRebarGrade = (int)value.m_sel;
				int nReinGrade = pHoop->m_eRebarGrade;
				double dRadius = pHoop->m_dDiameter;
				string sReinGrade = OnGradeConversion(pHoop->m_eRebarGrade);
				double newSBendRoatAngle = ReinRorcementSetDialog::getInstance()->GetRadius(sReinGrade, dRadius);
				pHoop->m_dSBuckRadius = newSBendRoatAngle * dRadius * 2;
				pHoop->m_dEBuckRadius = newSBendRoatAngle * dRadius * 2;
				break;
			}
			case HoopReinPropName::ID:
			{
				int nID;
				item.getValue(nID);
				pHoop->m_eForceType = nID;
				break;
			}
			case HoopReinPropName::Order:
			{
				std::wstring wstr;
				item.getValue(wstr);
				pHoop->m_strOrder = wstr;
				break;
			}
			case HoopReinPropName::Diameter:
			{
				double dValue;
				item.getValue(dValue);
				pHoop->m_dDiameter = dValue;
				int nReinGrade = pHoop->m_eRebarGrade;
				string sReinGrade = OnGradeConversion(pHoop->m_eRebarGrade);
				double newSBendRoatAngle = ReinRorcementSetDialog::getInstance()->GetRadius(sReinGrade, dValue);
				pHoop->m_dSBuckRadius = newSBendRoatAngle * dValue * 2;
				pHoop->m_dEBuckRadius = newSBendRoatAngle * dValue * 2;
				break;
			}
			case HoopReinPropName::ReinBucking:
			{
				double dValue;
				item.getValue(dValue);
				pHoop->m_dRebarBucking = dValue;
				break;
			}
			case HoopReinPropName::ReinColor:
			{
				COLORREF color;
				item.getValue(color);
				int b = (color >> 16) & 0xFF;
				int g = (color >> 8) & 0xFF;
				int r = color & 0xFF;
				pHoop->m_nColor = BIMBase::BPColorDef((double)r, (double)g, (double)b);
				break;
			}
			case HoopReinPropName::UnitWeight:
			{
				double dValue;
				item.getValue(dValue);
				pHoop->m_dUnitWeight = dValue;
				break;
			}
			case HoopReinPropName::FaceOffset:
			{
				double dValue;
				item.getValue(dValue);
				pHoop->m_dFaceOffset = dValue;
				break;
			}
			case HoopReinPropName::FaceOutOffset:
			{
				double dValue;
				item.getValue(dValue);
				pHoop->m_dFaceOutOffset = dValue;
				break;
			}
			case HoopReinPropName::SAngleType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pHoop->m_nSAngleType = (int)value.m_sel;
				break;
			}
			case HoopReinPropName::SAngle:
			{
				double dSAngle = 0.0;
				item.getValue(dSAngle);
				if (dSAngle >= -180 && dSAngle <= 180 && pHoop->m_nSAngleType == 0)
					pHoop->m_dSAngle = dSAngle;
				break;
			}
			case HoopReinPropName::SBuckRadius:
			{
				double dSBuckRadius = 0.0;
				item.getValue(dSBuckRadius);
				if (dSBuckRadius > 0)
					pHoop->m_dSBuckRadius = dSBuckRadius;
				break;
			}
			case HoopReinPropName::SBuckLength:
			{
				double dSBuckLength = 0.0;
				item.getValue(dSBuckLength);
				if (dSBuckLength > 0)
					pHoop->m_dSBuckLength = dSBuckLength;
				break;
			}
			case HoopReinPropName::EAngleType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pHoop->m_nEAngleType = (int)value.m_sel;
				break;
			}
			case HoopReinPropName::EAngle:
			{
				double dEAngle = 0.0;
				item.getValue(dEAngle);
				if (dEAngle >= -180 && dEAngle < 180 && pHoop->m_nEAngleType == 0)
					pHoop->m_dEAngle = dEAngle;
				break;
			}
			case HoopReinPropName::EBuckRadius:
			{
				double dEBuckRadius = 0.0;
				item.getValue(dEBuckRadius);
				if (dEBuckRadius > 0)
					pHoop->m_dEBuckRadius = dEBuckRadius;
				break;
			}
			case HoopReinPropName::EBuckLength:
			{
				double dEBuckLength = 0.0;
				item.getValue(dEBuckLength);
				if (dEBuckLength > 0)
					pHoop->m_dEBuckLength = dEBuckLength;
				break;
			}
			case HoopReinPropName::BendMissType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				pHoop->m_eBendMissType = (int)value.m_sel;
				break;
			}
			default:
				break;
			}
			pHoop->replaceInProject(*pProject);
		}
		else if (pHoop->m_eRebarType == RebarType::Group)
		{
			BPEntityId EntID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pHoop->getDataKey(), pProject->getActiveModel()->getModelId());
#if 1
			uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(EntID);
			if (nRebarGroupId <= 0)
			{
				continue;
			}
			if (groupIdSet.find(nRebarGroupId) != groupIdSet.end())
			{
				continue;
			}
			groupIdSet.insert(nRebarGroupId);

			ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
#else
			CString strNodeNum;
			strNodeNum.Format(_T("%d"), pHoop->m_nReferRebar_entityId);
			CString strNode = L"箍筋";
			strNode += strNodeNum;
			strNode = pHoop->m_strPrefix + strNode;
			HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
			if (!SelectItem)
				return TIErrorStatus();
			int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
			if (nLevel != 4)
				return TIErrorStatus();
			SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
			DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItem);

			ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);		
#endif
			bool bIsGradual = pData->bIsGradual;
			if (pData /*&& !bIsGradual*/)
			{
				const int32_t modelId = pData->BodyID.m_modelId.m_id;
			//	pData->ReferReinID = BPEntityId(modelId, pHoop->m_nReferRebar_entityId);
			//	pData->FaceID = BPEntityId(modelId, pHoop->m_nFaceID);
			}

			switch (index)
			{
			case HoopReinGroupPropName::GReinName:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData)
					pData->m_strGroupName.Format(L"%s", wstr.c_str());
				break;
			}
			case HoopReinGroupPropName::GPrefix:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData)
					pData->m_strPrefix.Format(L"%s", wstr.c_str());
				break;
			}
			case HoopReinGroupPropName::GForceType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				if (pData)
					pData->m_eRebarType = (int)value.m_sel;
				break;
			}
			case HoopReinGroupPropName::GReinBody:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData)
					pData->m_strRebarBody.Format(L"%s", wstr.c_str());
				break;
			}
			case HoopReinGroupPropName::GReinGrade:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				if (pData)
				{
					pData->m_eRebarGrade = (int)value.m_sel;
					int nReinGrade = pData->m_eRebarGrade;
					double dRadius = pData->m_dReinRadiusRG;
					string sReinGrade = OnGradeConversion(pData->m_eRebarGrade);
					double newSBendRoatAngle = ReinRorcementSetDialog::getInstance()->GetRadius(sReinGrade, dRadius);
					pData->m_dSBuckRadius = newSBendRoatAngle * dRadius * 2;
					pData->m_dEBuckRadius = newSBendRoatAngle * dRadius * 2;

					if (pData->m_vecRebar.size() > 0)
					{
						for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
						{
							if (pProject->getEntityById(*it) == NULL)
							{
								it = pData->m_vecRebar.erase(it);
								continue;
							}
							TbdpHoopRebar pbHoop;
							pbHoop.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
							pbHoop.m_eRebarGrade = pData->m_eRebarGrade;
							pbHoop.replaceInProject(*pProject);
							it++;
						}
					}
				}

				break;
			}
			case HoopReinGroupPropName::GDiameter:
			{
				double value;
				item.getValue(value);
				if (pData)
				{
					pData->m_dReinRadiusRG = value;
					int nReinGrade = pData->m_eRebarGrade;
					double dRadius = pData->m_dReinRadiusRG;
					string sReinGrade = OnGradeConversion(pData->m_eRebarGrade);
					double newSBendRoatAngle = ReinRorcementSetDialog::getInstance()->GetRadius(sReinGrade, dRadius);
					pData->m_dSBuckRadius = newSBendRoatAngle * dRadius * 2;
					pData->m_dEBuckRadius = newSBendRoatAngle * dRadius * 2;

					if (pData->m_vecRebar.size() > 0)
					{
						for (auto it = pData->m_vecRebar.begin(); it != pData->m_vecRebar.end(); )
						{
							if (pProject->getEntityById(*it) == NULL)
							{
								it = pData->m_vecRebar.erase(it);
								continue;
							}
							TbdpHoopRebar pbHoop;
							pbHoop.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, *it), *pProject));
							pbHoop.m_dDiameter = pData->m_dReinRadiusRG;
							pbHoop.m_dSAngle = pData->m_dSAngle;
							pbHoop.m_dEAngle = pData->m_dEAngle;
							pbHoop.replaceInProject(*pProject);
							it++;
						}
					}
				}


				break;
			}
			case HoopReinGroupPropName::GReinBucking:
			{
				double value;
				item.getValue(value);
				pData->m_dReinBuckingRG = value;
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto iter_ID : pData->m_vecRebar)
					{
						TbdpHoopRebar pbHoop;
						pbHoop.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, iter_ID), *pProject));
						pbHoop.m_dRebarBucking = pData->m_dReinBuckingRG;
						pbHoop.replaceInProject(*pProject);
					}
				}
				break;
			}
			case HoopReinGroupPropName::GReinColor:
			{
				COLORREF color;
				item.getValue(color);
				int b = (color >> 16) & 0xFF;
				int g = (color >> 8) & 0xFF;
				int r = color & 0xFF;
				pData->m_ColorRG = GePoint3d::create((double)r, (double)g, (double)b);
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto iter_ID : pData->m_vecRebar)
					{
						TbdpHoopRebar pbHoop;
						pbHoop.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, iter_ID), *pProject));
						pbHoop.m_nColor = Tbdp::Color_PointToColor(pData->m_ColorRG);
						pbHoop.replaceInProject(*pProject);
					}
				}
				break;
			}
			case HoopReinGroupPropName::OrderG:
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
						TbdpHoopRebar pbRebar;
						pbRebar.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, iter_ID), *pProject));
						pbRebar.m_strOrder = pData->m_strOrderG.GetString();
						pbRebar.replaceInProject(*pProject);
					}
				}
				break;
			}
			case HoopReinGroupPropName::UnitWeightG:
			{
				double value;
				item.getValue(value);
				pData->m_dUnitWeightG = value;
				if (pData->m_vecRebar.size() > 0)
				{
					for (auto iter_ID : pData->m_vecRebar)
					{
						TbdpHoopRebar pbHoop;
						pbHoop.initFromData(*BPDataUtil::getDataByKey(BPDataUtil::getDataKeyByEntityId(*pProject, iter_ID), *pProject));
						pbHoop.m_dUnitWeight = pData->m_dUnitWeightG;
						pbHoop.replaceInProject(*pProject);
					}
				}
				break;
			}
			case HoopReinGroupPropName::GFaceOffset:
			{
				double value;
				item.getValue(value);
				if (pData)
				{
					pData->m_dFaceOffsetRG = value;
					vector<BPEntityId> vecRebar;
					if (ReinDataFun::isRecalculate(pData) && !bIsGradual)
						ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
					else if (bIsGradual)
						ReinDataFun::GradualHoopReinGroupPermute(vecRebar, pData);
				}
				break;
			}
			case HoopReinGroupPropName::GFaceOutOffset:
			{
				double value;
				item.getValue(value);
				if (pData)
				{
					pData->m_dFaceOutOffsetRG = value;
					vector<BPEntityId> vecRebar;
					if (ReinDataFun::isRecalculate(pData) && !bIsGradual)
						ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
					else if (bIsGradual)
						ReinDataFun::GradualHoopReinGroupPermute(vecRebar, pData);
				}
				break;
			}
			case HoopReinGroupPropName::GCreateType:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				if (pData)
					pData->m_eCreateTypeRG = (int)value.m_sel;
				break;
			}
			case HoopReinGroupPropName::GReinNum:
			{
				int value;
				item.getValue(value);
				int nOldReinNum = pData->m_nReinNumRG;

				if (pData && pData->m_eCreateTypeRG == 1)
				{
					pData->m_nReinNumRG = value;
					vector<BPEntityId> vecRebar;
					ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
				}
				break;
			}
			case HoopReinGroupPropName::GGEOffset:
			{
				double value;
				item.getValue(value);
				vector<BPEntityId> vecRebar;
				pData->m_dGEOffsetRG = value;
				if (pData && pData->m_eCreateTypeRG == 0 && !bIsGradual)
					ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
				else if (bIsGradual)
					ReinDataFun::GradualHoopReinGroupPermute(vecRebar, pData);
				break;
			}
			case HoopReinGroupPropName::GGroupOffset:
			{
				std::wstring wstr;
				item.getValue(wstr);
				if (pData && pData->m_eCreateTypeRG == 2)
				{
					pData->m_strGroupOffsetRG.Format(L"%s", wstr.c_str());
					vector<BPEntityId> vecRebar;
					ReinDataFun::HoopReinGroupPermute(vecRebar, pData);
				}
				break;
			}
			case HoopReinGroupPropName::SAngleTypeG:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				if (pData)
				{
					pData->m_nSAngleType = (int)value.m_sel;
				}
				break;
			}
			case HoopReinGroupPropName::SAngleG:
			{
				double dSAngle = 0.0;
				item.getValue(dSAngle);
				if (pData)
				{
					if (dSAngle >= -180 && dSAngle <= 180 && pData->m_nSAngleType == 0)
						pData->m_dSAngle = dSAngle;
				}

				break;
			}
			case HoopReinGroupPropName::SBuckRadiusG:
			{
				double dSBuckRadius = 0.0;
				item.getValue(dSBuckRadius);
				if (pData)
				{
					if (dSBuckRadius > 0)
						pData->m_dSBuckRadius = dSBuckRadius;
				}

				break;
			}
			case HoopReinGroupPropName::SBuckLengthG:
			{
				double dSBuckLength = 0.0;
				item.getValue(dSBuckLength);
				if (pData)
				{
					if (dSBuckLength > 0)
						pData->m_dSBuckLength = dSBuckLength;
				}

				break;
			}
			case HoopReinGroupPropName::EAngleTypeG:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				if (pData)
				{
					pData->m_nEAngleType = (int)value.m_sel;
				}
				break;
			}
			case HoopReinGroupPropName::EAngleG:
			{
				double dEAngle = 0.0;
				item.getValue(dEAngle);
				if (pData)
				{
					if (dEAngle >= -180 && dEAngle <= 180 && pData->m_nEAngleType == 0)
						pData->m_dEAngle = dEAngle;
				}

				break;
			}
			case HoopReinGroupPropName::EBuckRadiusG:
			{
				double dEBuckRadius = 0.0;
				item.getValue(dEBuckRadius);
				if (pData)
				{
					if (dEBuckRadius > 0)
						pData->m_dEBuckRadius = dEBuckRadius;
				}

				break;
			}
			case HoopReinGroupPropName::EBuckLengthG:
			{
				double dEBuckLength = 0.0;
				item.getValue(dEBuckLength);
				if (pData)
				{
					if (dEBuckLength > 0)
						pData->m_dEBuckLength = dEBuckLength;
				}

				break;
			}
			case HoopReinGroupPropName::BendMissTypeG:
			{
				PBBimUIPropertyItem::ListValue value;
				item.getValue(value);
				if (pData)
				{
					pData->m_eBendMissType = (int)value.m_sel;
				}
				break;
			}
			default:
				break;

			}
			// ReinBodyTreeDlg::getInstance()->m_tree.SetItemData(SelectItem, DWORD_PTR(pData));
		}
	}
	return TIErrorStatus::succeed;
}

class HoopReinPropertyFactory :public IToolInterfaceFactory
{
public:
	virtual IToolInterface* CreateInterface() override
	{
		HoopReinProperty* p = new HoopReinProperty();
		p->AddRef();
		return p;
	}
};
static HoopReinPropertyFactory s_HoopReinPropertyFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_HoopRein, IToolNameProperty, &s_HoopReinPropertyFactory);
AutoDoRegisterFunctionsEnd