#pragma once
#include "pch.h"
#include "EntityChangeEvent.h"
#include "ReinBodyTreeDlg.h"
#include "CreateReinFaceDlg.h"

#include "RebarGroupManager.h"

using namespace ReinDataFun;
EntityChangeEvent::EntityChangeEvent()
{
}

EntityChangeEvent::~EntityChangeEvent()
{
}

bool EntityChangeEvent::_onPostNew(BPEntityChangeEventArgCR arg)
{
	BPEntityPtr ptrEntity = arg.getProject().getActiveProject()->getEntityById(arg.getEntityId());
	PString pstrClassName;
	ptrEntity->getClassName(pstrClassName);

	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	if (TempDlg == NULL)
		return false;

	if (pstrClassName == PBM_CLASS_LineRebar_W || pstrClassName == PBM_CLASS_HoopRein_W || pstrClassName == PBM_CLASS_PointRebar_W)
	{
		//HTREEITEM selectItem = TempDlg->m_tree.GetSelectedItem();
		//if (GetTreeNodeLevel(&TempDlg->m_tree, selectItem) != 1)
		//{
		//	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请在树上选择钢筋所归属的配筋体节点"));
		//	return false;
		//}
		//DWORD_PTR dwData = TempDlg->m_tree.GetItemData(selectItem);
		/*
		ReinforcementBodyData* pBodyData = reinterpret_cast<ReinforcementBodyData*>(dwData);
		pBodyData->vecRebars.push_back(ptrEntity->getEntityId());
		TempDlg->m_tree.SetItemData(selectItem, DWORD_PTR(pBodyData));
		*/
	}

	if (g_eStart_Up == 1)
	{
		
		if (ptrEntity != NULL && pstrClassName == PBM_CLASS_ReinforcementFace_W && ptrEntity->getEntityId().getValue() != 0)
		{
			if (BPSelectionSetManager::getInstance().getCount() != 1)
				return false;

			BPEntityPtr ptrBodyEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
			CreateReinFaceDlg* tempDlg = CreateReinFaceDlg::getInstance();
			ReinforcementBodyFaceData* faceData = new ReinforcementBodyFaceData;
			faceData->m_entityId = ptrEntity->getEntityId();
			faceData->m_strFaceName = tempDlg->m_strFaceName;
			faceData->m_dOffset = tempDlg->m_dOffset;
			faceData->m_strGroupName = tempDlg->m_strGroupName;

			HTREEITEM bodyItem = TempDlg->FindReinBodyTreeNode(ptrBodyEntity->getEntityId());//10.22
			HTREEITEM hFaceGroupNode = TempDlg->m_tree.GetChildItem(bodyItem);
			// 遍历所有子节点
			while (hFaceGroupNode != NULL)
			{
				CString strItem = TempDlg->m_tree.GetItemText(hFaceGroupNode);
				if (strItem == L"配筋面")
					break;

				// 获取下一个兄弟节点
				hFaceGroupNode = TempDlg->m_tree.GetNextItem(hFaceGroupNode, TVGN_NEXT);
			}

			HTREEITEM hGroupNode = TempDlg->m_tree.GetChildItem(hFaceGroupNode);
			while (hGroupNode != NULL)
			{
				CString strItem = TempDlg->m_tree.GetItemText(hGroupNode);
				if (strItem == tempDlg->m_strGroupName)
					break;

				// 获取下一个兄弟节点
				hGroupNode = TempDlg->m_tree.GetNextItem(hGroupNode, TVGN_NEXT);
			}
		
			HTREEITEM hChildItem = TempDlg->m_tree.InsertItem(faceData->m_strFaceName, hGroupNode, TVI_FIRST);
			TempDlg->m_tree.SetItemData(hChildItem, DWORD_PTR(faceData));
			if (hChildItem == NULL)
				return false;
			TempDlg->m_tree.SortChildren(hGroupNode);
			TempDlg->m_tree.EnsureVisible(hGroupNode);
			TempDlg->m_tree.Expand(hGroupNode, TVE_EXPAND);
			TempDlg->m_tree.Invalidate();
			tempDlg->ShowWindow(SW_HIDE);
		}
		g_eStart_Up = 0;
		return false;
	}
	return false;
}

bool EntityChangeEvent::_onPreNew(BPEntityChangeEventArgCR arg)
{
	return false;
}

bool EntityChangeEvent::_onPostEdit(BPEntityChangeEventArgCR arg)
{
	return false;
}

bool EntityChangeEvent::_onPreDelete(BPEntityChangeEventArgCR arg)
{
	BPEntityId entityId = arg.getEntityId();
	BPProjectP project = arg.getProject().getActiveProject();
	BPEntityPtr ptrEntity = arg.getProject().getActiveProject()->getEntityById(entityId);
	p3d::PString pstrName;
	ptrEntity->getClassName(pstrName);

	xlog("delete entity %s: %d,%llu", pstrName.getWCharCP(), entityId.m_modelId.m_id, entityId.m_entityId);

	// 删除逻辑.. 2025年9月25日
	vector<BPEntityId> vecRebarEntities;
	if (pstrName == _T(PBM_CLASS_ReinforcementFace))
	{
		// 准备删除配筋面。
		RebarGroupManager::GetInstance()->GetRebarSetsByBodyFaceId(entityId, vecRebarEntities);

		ReinBodyTreeDlg* TreeDlgPtr = ReinBodyTreeDlg::getInstance();
		
		TreeDlgPtr->DeleteTreeNodeRecursion(TreeDlgPtr->FindBodyFaceTreeNode(entityId));
	}
	else
	{
		// 判断是否配筋体。
		if (RebarGroupManager::GetInstance()->IsReinBodyRootId(entityId))
		{
			// 准备删除配筋体(以及所有 属于他 的钢筋)
			RebarGroupManager::GetInstance()->GetRebarSetsByBodyId(entityId, vecRebarEntities);

			// 开始清理tree 节点
			ReinBodyTreeDlg* TreeDlgPtr = ReinBodyTreeDlg::getInstance();
			if (TreeDlgPtr != NULL)
			{
				// 移除 面 实体..
				vector<BPEntityId> faceEntityIds;
				TreeDlgPtr->FindReinBodyFaceInTreeNode(entityId, faceEntityIds);
				for (auto& id : faceEntityIds)
				{
					BPEntityPtr lpFaceEntity = project->getEntityById(id);
					if (!lpFaceEntity.isValid())
					{
						continue;
					}
					lpFaceEntity->deleteFromModel();
				}
				// 移除 tree 关联数据. 和对应 节点
				TreeDlgPtr->DeleteTreeNodeRecursion(TreeDlgPtr->FindReinBodyTreeNode(entityId));
			}
		}
		// 剩余全部按照钢筋处理...(无需处理)
	}
	// 执行删除...
	for (auto& x : vecRebarEntities)
	{
		BPEntityPtr lpTemp = project->getEntityById(x);
		if (!lpTemp->isValid())
		{
			continue;
		}
		// 解除组关系...
		RebarGroupManager::GetInstance()->RemoveEntityFromGroup(x);
		lpTemp->deleteFromModel();
	}
	// 解除 组关系...
	RebarGroupManager::GetInstance()->RemoveEntityFromGroup(arg.getEntityId());


#if 0
	ReinBodyTreeDlg* TreeDlgPtr = ReinBodyTreeDlg::getInstance();
	if (TreeDlgPtr == NULL)
		return false;

	if (pstrName == PBM_CLASS_ReinforcementFace_W || pstrName == PBM_CLASS_LineRebar_W || pstrName == PBM_CLASS_HoopRein_W || pstrName == PBM_CLASS_PointRebar_W)
	{
		std::stack<HTREEITEM> nodeStack;
		HTREEITEM hRoot = TreeDlgPtr->m_tree.GetRootItem();

		// 所有根节点入栈
		while (hRoot != NULL)
		{
			nodeStack.push(hRoot);
			hRoot = TreeDlgPtr->m_tree.GetNextSiblingItem(hRoot);
		}

		while (!nodeStack.empty())
		{
			HTREEITEM hCurrent = nodeStack.top();
			nodeStack.pop();

			// 处理当前节点
			int nLevel = GetTreeNodeLevel(&TreeDlgPtr->m_tree, hCurrent);
			if (nLevel == 4)
			{
				if (pstrName == PBM_CLASS_LineRebar_W || pstrName == PBM_CLASS_HoopRein_W || pstrName == PBM_CLASS_PointRebar_W)
				{
					ReinDataFun::DeleteRebarIDFromReinforcement(ptrEntity->getEntityId(), hCurrent);
					DWORD_PTR dwData = TreeDlgPtr->m_tree.GetItemData(TreeDlgPtr->m_tree.GetParentItem(hCurrent));
					if (dwData != NULL)
					{
						ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);

						if (arg.getEntityId() == pData->ReferReinID)
						{
							for (auto iter : pData->m_vecRebar)
							{
								project->getEntityById(iter)->deleteFromModel();
							}

							HTREEITEM hItemPara = TreeDlgPtr->m_tree.GetParentItem(hCurrent);
							TreeDlgPtr->m_tree.DeleteItem(hCurrent);
							TreeDlgPtr->m_tree.DeleteItem(hItemPara);
							break;
						}
					}
				}
				else if (pstrName == PBM_CLASS_ReinforcementFace_W)
				{
					DWORD_PTR dwData = TreeDlgPtr->m_tree.GetItemData(hCurrent);
					if (dwData != NULL)
					{
						ReinforcementBodyFaceData* pData = reinterpret_cast<ReinforcementBodyFaceData*>(dwData);
						if (arg.getEntityId() == pData->m_entityId)
						{
							TreeDlgPtr->m_tree.DeleteItem(hCurrent);
							break;
						}
					}
				}
			}
			// 子节点逆序入栈（保证遍历顺序）
			HTREEITEM hChild = TreeDlgPtr->m_tree.GetChildItem(hCurrent);
			while (hChild != NULL)
			{
				nodeStack.push(hChild);
				hChild = TreeDlgPtr->m_tree.GetNextSiblingItem(hChild);
			}
		}
	}
	else //配筋体
	{
		HTREEITEM rootItem = TreeDlgPtr->m_tree.GetRootItem();

		if (rootItem == NULL || !TreeDlgPtr->m_tree.ItemHasChildren(rootItem))
		{
			return false;
		}

		HTREEITEM hChild = TreeDlgPtr->m_tree.GetChildItem(rootItem);
		vector<HTREEITEM> vecBodyItems;
		while (hChild != NULL)
		{
			vecBodyItems.push_back(hChild); // 添加到结果集

			// 获取下一个兄弟节点
			hChild = TreeDlgPtr->m_tree.GetNextSiblingItem(hChild);
		}

		vector<HTREEITEM> vecBodyChildItems;
		for (auto& iterBody : vecBodyItems)
		{
			DWORD_PTR dwData = TreeDlgPtr->m_tree.GetItemData(iterBody);
			ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
			if (arg.getEntityId() == pData->m_bindEntityId)
			{
				HTREEITEM hBodyChild = TreeDlgPtr->m_tree.GetChildItem(iterBody);
				while (hBodyChild != NULL)
				{
					vecBodyChildItems.push_back(hBodyChild);; // 添加到结果集

					// 获取下一个兄弟节点
					hBodyChild = TreeDlgPtr->m_tree.GetNextSiblingItem(hBodyChild);
				}
				if (vecBodyChildItems.size() != 2)
					return false;
				for (auto& iterBodyChild : vecBodyChildItems)
				{
					CString strNode = TreeDlgPtr->m_tree.GetItemText(iterBodyChild);
					if (strNode == L"配筋面")
					{
						vector<HTREEITEM> vecFaceGroupItems;
						HTREEITEM hFaceGroup = TreeDlgPtr->m_tree.GetChildItem(iterBodyChild);
						while (hFaceGroup != NULL)
						{
							vecFaceGroupItems.push_back(hFaceGroup);; // 添加到结果集

							// 获取下一个兄弟节点
							hFaceGroup = TreeDlgPtr->m_tree.GetNextSiblingItem(hFaceGroup);
						}
						for (auto& iterFaceGroup : vecFaceGroupItems)
						{
							vector<HTREEITEM> vecFaceItems;
							HTREEITEM hFaceItem = TreeDlgPtr->m_tree.GetChildItem(iterFaceGroup);
							while (hFaceItem != NULL)
							{
								vecFaceItems.push_back(hFaceItem);; // 添加到结果集

								// 获取下一个兄弟节点
								hFaceItem = TreeDlgPtr->m_tree.GetNextSiblingItem(hFaceItem);
							}
							for (auto& iterFace : vecFaceItems)
							{
								DWORD_PTR dwData = TreeDlgPtr->m_tree.GetItemData(iterFace);
								ReinforcementBodyFaceData* faceData = reinterpret_cast<ReinforcementBodyFaceData*>(dwData);
								project->getEntityById(faceData->m_entityId)->deleteFromModel();
								TreeDlgPtr->m_tree.DeleteItem(iterFace);
							}
							TreeDlgPtr->m_tree.DeleteItem(iterFaceGroup);
						}
						TreeDlgPtr->m_tree.DeleteItem(iterBodyChild);
					}
					else if (strNode == L"配筋组")
					{
						vector<HTREEITEM> vecRebarGroupItems;
						HTREEITEM hRebarGroup = TreeDlgPtr->m_tree.GetChildItem(iterBodyChild);
						while (hRebarGroup != NULL)
						{
							vecRebarGroupItems.push_back(hRebarGroup);; // 添加到结果集

							// 获取下一个兄弟节点
							hRebarGroup = TreeDlgPtr->m_tree.GetNextSiblingItem(hRebarGroup);
						}
						for (auto& iterRebarGroup : vecRebarGroupItems)
						{
							DWORD_PTR dwData = TreeDlgPtr->m_tree.GetItemData(iterRebarGroup);
							ReinGroupData* RebarGroupData = reinterpret_cast<ReinGroupData*>(dwData);
							if (!RebarGroupData)
								return false;
							if (RebarGroupData->m_nLayerNum > 1)
								for (auto iter_LayerRebar : RebarGroupData->m_vecLayerRebar)
									project->getEntityById(iter_LayerRebar)->deleteFromModel();
							for (auto iter_Rebar : RebarGroupData->m_vecRebar)
								project->getEntityById(iter_Rebar)->deleteFromModel();
							project->getEntityById(RebarGroupData->ReferReinID)->deleteFromModel();
							TreeDlgPtr->m_tree.DeleteItem(iterRebarGroup);
						}
						TreeDlgPtr->m_tree.DeleteItem(iterBodyChild);
					}
					else
						BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"当前节点错误，请检查"));
				}
				TreeDlgPtr->m_tree.DeleteItem(iterBody);
				return false;
			}
		}
	}
#endif
	return false;
}

void TraverseTreeWithDepth(CTreeCtrlEx& treeCtrl, HTREEITEM hItem, int depth)
{
	if (hItem == NULL)
		return;

	// 处理当前节点（示例：打印节点文本和深度）
	CString strText = treeCtrl.GetItemText(hItem);
	TRACE(_T("Node: %s, Depth: %d\n"), strText, depth);

	// 递归遍历子节点（深度 +1）
	HTREEITEM hChild = treeCtrl.GetChildItem(hItem);
	while (hChild != NULL)
	{
		TraverseTreeWithDepth(treeCtrl, hChild, depth + 1);  // 深度递增
		hChild = treeCtrl.GetNextSiblingItem(hChild);
	}
}