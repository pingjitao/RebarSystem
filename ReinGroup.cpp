#pragma once
#include "pch.h"
#include "ReinGroup.h"
#include "ReinDataFun.h"
#include "ReinBodyTreeDlg.h"

#include "RebarGroupManager.h"

using namespace ReinDataFun;
void addRebarToGroup()
{
}

void deleteRebarToGroup()
{
	if (!ReinDataFun::getCCLicense(L"ÌÞ³ý¸Ö½î"))
		return;

	int nRebarNum = BPSelectionSetManager::getInstance().getCount();
	if (nRebarNum <= 0)
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"ÇëÑ¡Ôñ¸Ö½îÀàÊµÌå£¡"));
		return;
	}
	BPProjectP pProject = BPSelectionSetManager::getInstance().getEntityByIndex(0)->getBPProject();
	for (int i = 0; i < nRebarNum; i++)
	{
		BPEntityPtr tpSelectEnt = BPSelectionSetManager::getInstance().getEntityByIndex(i);
		if (tpSelectEnt == nullptr)
		{
			continue;
		}
		RebarGroupManager::GetInstance()->RemoveEntityFromGroup(tpSelectEnt->getEntityId());
	}

	
	/*
	BPProjectP pProject = BPSelectionSetManager::getInstance().getEntityByIndex(0)->getBPProject();
	for (int i = 0; i < nRebarNum; i++)
	{
		BPEntityPtr tpSelectEnt = BPSelectionSetManager::getInstance().getEntityByIndex(i);
		PString pstrClassName, pstrGroupClassName;
		tpSelectEnt->getClassName(pstrClassName);

		CString strNodeNum;
		CString strNode;
		int nReferRebar_entityId = 0;
		BPDataPtr dataPtr = BPDataUtil::getDataOnEntity(*tpSelectEnt);
		if (pstrClassName == PBM_CLASS_LineRebar_W)
		{
			TbdpLineRebar pbRebar;
			pbRebar.initFromData(*dataPtr);
			strNode = L"Ö±½î";
			strNodeNum.Format(_T("%d"), pbRebar.m_nReferRebar_entityId);
			strNode = pbRebar.m_strPrefix.c_str() + strNode + strNodeNum;
			pbRebar.m_eRebarType = RebarType::Single;
			pbRebar.replaceInProject(*pProject);
		}
		else if (pstrClassName == PBM_CLASS_HoopRein_W)
		{
			TbdpLineRebar pbHoop;
			pbHoop.initFromData(*dataPtr);
			strNode = L"¹¿½î";
			strNodeNum.Format(_T("%d"), pbHoop.m_nReferRebar_entityId);
			strNode = pbHoop.m_strPrefix.c_str() + strNode + strNodeNum;
			pbHoop.m_eRebarType = RebarType::Single;
			pbHoop.replaceInProject(*pProject);
		}
		else if (pstrClassName == PBM_CLASS_PointRebar_W)
		{
			TbdpLineRebar pbPointRebar;
			pbPointRebar.initFromData(*dataPtr);
			strNode = L"µã½î";
			strNodeNum.Format(_T("%d"), pbPointRebar.m_nReferRebar_entityId);
			strNode = pbPointRebar.m_strPrefix.c_str() + strNode + strNodeNum;
			pbPointRebar.m_eRebarType = RebarType::Single;
			pbPointRebar.replaceInProject(*pProject);
		}

		HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
		if (!SelectItem)
			return;
		int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
		if (nLevel != 4)
			return;
		HTREEITEM selectParantItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
		DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(selectParantItem);
		ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
		if (!pData)
			return;

		pData->m_vecRebar.erase(std::remove(pData->m_vecRebar.begin(), pData->m_vecRebar.end(), tpSelectEnt->getEntityId()), pData->m_vecRebar.end());
		ReinBodyTreeDlg* TreeDlg = ReinBodyTreeDlg::getInstance();
		TreeDlg->m_tree.SetItemData(selectParantItem, DWORD_PTR(pData));
	}
	*/
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("deleteRebarToGroup"), &deleteRebarToGroup);
AutoDoRegisterFunctionsEnd