// ReinBodyTreeDlg.cpp: 实现文件
//

#include "pch.h"
#include <afxcmn.h>
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"
#include "ReinforcementFace.h"
#include "ReinGroupPropertyDlg.h"
#include "TbdpLineRebar.h"
#include "TbdpHoopRebar.h"
#include "TbdpPointRebar.h"
#include "RebarGroupManager.h"
#include "PublicRenameDialog.h"


using namespace ReinDataFun;
// ReinBodyTreeDlg 对话框


enum MENU_COMMAND {
	
	MENU_COMMAND_RANGE_BEGIN = 2000,

	MENU_COMMAND_SELECT_GROUP,	// 选中当前组所有实体.

	MENU_COMMAND_CREATE_GROUP,	// 创建新的钢筋组.
	MENU_COMMAND_ADD_TO_GROUP,	// 选中实体，加入钢筋组
	MENU_COMMAND_DELETE_GROUP,	// 删除钢筋组
	MENU_COMMAND_CHANGE_NAME,	// 修改节点名称.()
	MENU_COMMAND_MERGE_GROUP,	// 合并钢筋组
	MENU_COMMAND_SPLITE_GROUP,	// 拆开组...
	MENU_COMMAND_EXPORE_TEMPLATE,// 导出模板
	MENU_COMMAND_RANGE_END
};

IMPLEMENT_DYNAMIC(ReinBodyTreeDlg, CDialogEx)
ReinBodyTreeDlg* ReinBodyTreeDlg::_CommonComponentPtr = nullptr;
ReinBodyTreeDlg::ReinBodyTreeDlg()
{

}

ReinBodyTreeDlg::~ReinBodyTreeDlg()
{
}


BOOL ReinBodyTreeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// 添加根节点
	m_tree.ModifyStyle(0, TVS_HASBUTTONS | TVS_FULLROWSELECT | TVS_FULLROWSELECT);
	m_tree.SubclassDlgItem(IDC_TREE_REINBODY, this);
	//m_tree.SubclassDlgItem(IDC_TREE_REINBODY, this);
	
	// 系统自带多选..
	// m_tree.SetExtendedStyle(TVS_EX_MULTISELECT, TVS_EX_MULTISELECT);


	//HTREEITEM hRoot_1 = m_tree.InsertItem(_T("简单配筋体"), TVI_ROOT, TVI_LAST);
	HTREEITEM hRoot_2 = m_tree.InsertItem(_T("复杂配筋体"), TVI_ROOT, TVI_LAST);

	m_tree.Expand(hRoot_2, TVE_EXPAND); // 展开根节点

	return TRUE;
}

BOOL ReinBodyTreeDlg::PreTranslateMessage(MSG* pMsg)
{
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN) {
		return TRUE; // 直接拦截回车键
	}
	return CDialogEx::PreTranslateMessage(pMsg);

}

BPNewDockContainer* ReinBodyTreeDlg::componentDockSplit = nullptr;//初始化全局dock指针
BPNewDockManager* ReinBodyTreeDlg::componentManagerDockSplit = nullptr;//初始化全局dock指针
int ReinBodyTreeDlg::DockNu = 0;
void ReinBodyTreeDlg::initDockComponent()
{
	if (!ReinDataFun::getCCLicense(L"初始化停靠窗口"))
		return;

	if (_CommonComponentPtr != nullptr)
	{//重写dock
		PBBimModuleResourceOverride resOverride;
		componentDockSplit->ShowDockContainer(true);
		return;
	}

	componentManagerDockSplit = &BPNewDockManager::getInstance();

	PBBimModuleResourceOverride resOverride;
	_CommonComponentPtr = new ReinBodyTreeDlg();
	_CommonComponentPtr->Create(IDD_DLG_REINBODYTREE, componentManagerDockSplit->getDock(DockNu));
	componentDockSplit = componentManagerDockSplit->getDock(DockNu);
	if (componentDockSplit != NULL)
	{
		componentDockSplit->SetDlg(_CommonComponentPtr);
		componentDockSplit->SetDockPosition(L"right");
		componentDockSplit->ShowDockContainer(true);
		componentDockSplit->SetWindowTextW(L"钢筋模型管理器");
	}
}

ReinBodyTreeDlg* ReinBodyTreeDlg::getInstance()
{
	if (!_CommonComponentPtr)
	{//重写dock
		initDockComponent();
	}
	return _CommonComponentPtr;
}

HTREEITEM ReinBodyTreeDlg::AddTreeNode(const CString strParentName, const CString strChildName, DWORD_PTR pData)
{
	HTREEITEM hParentItem = m_tree.GetRootItem();
	CString strRootItemText = m_tree.GetItemText(hParentItem);
	m_tree.Expand(hParentItem, TVE_EXPAND); // 展开根节点
	while (hParentItem != NULL)
	{
		if (strRootItemText.GetLength() > 0 && strRootItemText == strParentName)
		{
			HTREEITEM hChildItem = m_tree.InsertItem(strChildName, hParentItem, TVI_FIRST);
			m_tree.SetItemData(hChildItem, pData);
			if (hChildItem == NULL)
				return NULL;
			m_tree.SortChildren(hParentItem);
			return hChildItem; // 成功添加子节点
		}
		hParentItem = m_tree.GetNextSiblingItem(hParentItem);
	}
	return NULL;
}

BOOL ReinBodyTreeDlg::DeleteNodeByNameRecursive(HTREEITEM hItem, const CString strNodeName)
{
	if (hItem == NULL)
		return FALSE;

	if (m_tree.GetItemText(hItem) == strNodeName)
	{
		// 找到匹配的节点，删除它
		m_tree.DeleteItem(hItem);
		return TRUE;
	}

	// 递归检查子节点
	HTREEITEM hChildItem = m_tree.GetChildItem(hItem);
	while (hChildItem != NULL)
	{
		if (DeleteNodeByNameRecursive(hChildItem, strNodeName))
		{
			return TRUE;
		}
		hChildItem = m_tree.GetNextSiblingItem(hChildItem);
	}

	return FALSE;
}

BOOL ReinBodyTreeDlg::DeleteTreeNode(const CString& strNodeName)
{
	return 0;
}


BEGIN_MESSAGE_MAP(ReinBodyTreeDlg, CDialogEx)
	ON_NOTIFY(TVN_SELCHANGED, IDC_TREE_REINBODY, &ReinBodyTreeDlg::OnSelchangedTree)
	ON_NOTIFY(TVN_ENDLABELEDIT, IDC_TREE_REINBODY, &ReinBodyTreeDlg::OnTvnEndlabeleditTreeReinbody)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_TREE_REINBODY, &ReinBodyTreeDlg::OnNMCustomdrawTreeReinbody)
	ON_NOTIFY(NM_RCLICK, IDC_TREE_REINBODY, &ReinBodyTreeDlg::OnNMRClickTreeReinbody)
	ON_COMMAND(ID_CREATE_FACE_GROUP, &ReinBodyTreeDlg::OnCreateFaceGroup)
	ON_COMMAND(ID_DELETE_FACE_GROUP, &ReinBodyTreeDlg::OnDeleteFaceGroup)
	ON_COMMAND(ID_MODIY_FACE_GROUP, &ReinBodyTreeDlg::OnReNameFaceGroup)

	ON_NOTIFY(TVN_DELETEITEM, IDC_TREE_REINBODY, &ReinBodyTreeDlg::OnTvnDeleteitemTreeReinbody)
	ON_COMMAND_RANGE(MENU_COMMAND_RANGE_BEGIN, MENU_COMMAND_RANGE_END, &ReinBodyTreeDlg::OnPopupMenuItemClicked)
END_MESSAGE_MAP()


void ReinBodyTreeDlg::OnSelchangedTree(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	HTREEITEM hSelectedItem = pNMTreeView->itemNew.hItem;
	int nLevel = GetTreeNodeLevel(&m_tree, hSelectedItem);
	if (hSelectedItem != NULL)
	{
		switch (nLevel)
		{
		case 0://复杂配筋体
			break;
		case 1://某配筋体
		{
			DWORD_PTR dwData = m_tree.GetItemData(hSelectedItem);
			if (dwData != NULL)
			{
				BPSelectionSetManager::getInstance().emptyAll();
				ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
				if (pData == NULL)
					return;
				BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
				if (pProjectManager == nullptr)
					return;
				BPProjectP pProject = pProjectManager->getMainProject();
				if (pProject == nullptr)
					return;
				BPModelBaseP ptrModel = pProject->getActiveModel();

				BPEntityPtr ptrEntity = pProject->getEntityById(pData->m_bindEntityId);
				if (ptrEntity.isNull())
					return;
				BPSelectionSetManager::getInstance().emptyAll();
				BPSelectionSetManager::getInstance().addEntity(ptrEntity.get());

				BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
				if (pViewPort == nullptr)
					return;
				BPEntityArray entityArray;
				entityArray.insert(*ptrEntity);
				pViewPort->zoomToEntity(entityArray);
				pViewPort->forceHealImmediate();
				hideModelAllEntity(ptrEntity, pViewPort->getViewNumber());
			}
			break;
		}
		case 2://配筋面 或 配筋组
		{

			DWORD_PTR dwData = m_tree.GetItemData(m_tree.GetParentItem(hSelectedItem));
			if (dwData != NULL)
			{
				BPSelectionSetManager::getInstance().emptyAll();
				ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
				if (pData == NULL)
					return;
				BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
				if (pProjectManager == nullptr)
					return;
				BPProjectP pProject = pProjectManager->getMainProject();
				if (pProject == nullptr)
					return;
				BPModelBaseP ptrModel = pProject->getActiveModel();

				BPEntityPtr ptrEntity = pProject->getEntityById(pData->m_bindEntityId);

				if (ptrEntity.isNull())
					return;
				BPSelectionSetManager::getInstance().addEntity(ptrEntity.get());

				BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
				if (pViewPort == nullptr)
					return;
				BPEntityArray entityArray;
				entityArray.insert(*ptrEntity);
				pViewPort->zoomToEntity(entityArray);
				pViewPort->forceHealImmediate();
				hideModelAllEntity(ptrEntity, pViewPort->getViewNumber());
				//m_tree.SelectItem(NULL);
			}
			break;
		}
		case 3://某配筋面组 或 某配筋组
		{

		}
		case 4://某配筋面 或 某配筋
		{
			PBBimModuleResourceOverride resOverride;

			ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(hSelectedItem));
			if (lpNodeData == nullptr)
			{
				return;
			}

			if (lpNodeData->NodeType == ATD_MODEL_NODE_TYPE::ATD_MODEL_FACE_NODE)
			//if (m_tree.GetItemText(m_tree.GetParentItem(m_tree.GetParentItem(hSelectedItem))) == L"配筋面")
			{
				DWORD_PTR dwData = m_tree.GetItemData(hSelectedItem);
				if (dwData != NULL)
				{
					BPSelectionSetManager::getInstance().emptyAll();
					ReinforcementBodyFaceData* pData = reinterpret_cast<ReinforcementBodyFaceData*>(dwData);
					if (pData == NULL)
						return;
					BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
					if (pProjectManager == nullptr)
						return;
					BPProjectP pProject = pProjectManager->getMainProject();
					if (pProject == nullptr)
						return;
					BPModelBaseP ptrModel = pProject->getActiveModel();

					BPEntityPtr ptrEntity = pProject->getEntityById(pData->m_entityId);
					if (!ptrEntity.isValid())
						return;

					BPSelectionSetManager::getInstance().emptyAll();
					if (BPSelectionSetManager::getInstance().addEntity(ptrEntity.get()) != SUCCESS)
						return;

					TbdpRebarFace face;
					face.initFromData(*BPDataUtil::getDataOnEntity(*ptrEntity));
					GeVec3d vec_face = GeVec3d::create(face.m_VecNormal.x, face.m_VecNormal.y, face.m_VecNormal.z);
					GeVec3d referenceVector = GeVec3d::create(0, 0, -1);
					double dAngle = vec_face.getAngleTo(referenceVector);
					GeVec3d axis = vec_face ^ referenceVector;
					axis.normalize();
					p3d::GeRotMatrix rotationMatrix = p3d::GeRotMatrix::createByVectorAndRotationAngle(axis, dAngle);


					BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
					if (pViewPort != NULL)
						TransViewByRotMatrixAndEntity(rotationMatrix, *ptrEntity, face.m_ptOrigin);
					hideModelAllEntity(ptrEntity, pViewPort->getViewNumber(), 1);

					::p3d::pset<::BIMBase::BPEntityId> entities;
					entities.clear();
					for (auto iter : pData->m_vecRebar)
					{
						entities.insert(iter);
					}
					BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
				}
			}
			else if (lpNodeData->NodeType == ATD_MODEL_NODE_TYPE::ATD_MODEL_GROUP_IDX_NODE)
			{
				// 选中组。高亮.
				uint64_t nGroupId = GetTreeNodeRebarGroupId(hSelectedItem);
				vector<BPEntityId> entities;
				RebarGroupManager::GetInstance()->GetRebarGroupEntitiesRecursion(nGroupId, entities);

				BPEntityArray entityList;
				for (BPEntityId &entity : entities)
				{
					BPEntityPtr lpEntity = BIMBase::Core::BPApplication::getInstance().getProjectManager()->getActiveProject()->getEntityById(entity);
					entityList.insert(*lpEntity);
				}
				BPSelectionSetManager::getInstance().replaceWithEntitySet(entityList);
			}
#if 0
			else if (m_tree.GetItemText(m_tree.GetParentItem(m_tree.GetParentItem(hSelectedItem))) == L"配筋组")
			{
				DWORD_PTR dwData = m_tree.GetItemData(hSelectedItem);
				if (dwData != NULL)
				{
					BPSelectionSetManager::getInstance().emptyAll();
					ReinData* pData = reinterpret_cast<ReinData*>(dwData);
					if (pData == NULL)
						return;
					BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
					if (pProjectManager == nullptr)
						return;
					BPProjectP pProject = pProjectManager->getMainProject();
					if (pProject == nullptr)
						return;
					BPModelBaseP ptrModel = pProject->getActiveModel();

					BPEntityPtr ptrRebar = pProject->getEntityById(pData->m_bindReinId);
					if (ptrRebar.isNull())
						return;

					p3d::PString pstrName;
					ptrRebar->getClassName(pstrName);
					int nFaceID = 0;

					if (pstrName == PBM_CLASS_LineRebar_W)
					{
						TbdpLineRebar pbRebar;
						pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*ptrRebar));
						TbdpRebarFace face;
						if (pbRebar.m_nFaceID <= 0)
							return;
						nFaceID = pbRebar.m_nFaceID;
					}
					else if (pstrName == PBM_CLASS_HoopRein_W)
					{
						TbdpHoopRebar pbHoop;
						pbHoop.initFromData(*BPDataUtil::getDataOnEntity(*ptrRebar));

						if (pbHoop.m_nFaceID <= 0)
							return;
						nFaceID = pbHoop.m_nFaceID;
					}
					else if (pstrName == PBM_CLASS_PointRebar_W)
					{
						TbdpPointRebar pbPtRebar;
						pbPtRebar.initFromData(*BPDataUtil::getDataOnEntity(*ptrRebar));

						::p3d::pset<::BIMBase::BPEntityId> entities;
						entities.clear();

						BPSelectionSetManager::getInstance().emptyAll();
						if (BPSelectionSetManager::getInstance().addEntity(ptrRebar.get()) != SUCCESS)
							return;
						BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
						if (pViewPort)
							BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
						return;
					}
					if (nFaceID == 0)
						return;
					TbdpRebarFace face;
					BPEntityPtr ptrface = pProject->getEntityById(BPEntityId(ptrModel->getModelId(), nFaceID));
					if (!ptrface || !ptrface->isValid())
						return;
					face.initFromData(*BPDataUtil::getDataOnEntity(*ptrface));

					GeVec3d vec_face = GeVec3d::create(face.m_VecNormal.x, face.m_VecNormal.y, face.m_VecNormal.z);
					GeVec3d referenceVector = GeVec3d::create(0, 0, -1);
					double dAngle = vec_face.getAngleTo(referenceVector);
					GeVec3d axis = vec_face ^ referenceVector;
					axis.normalize();
					p3d::GeRotMatrix rotationMatrix = p3d::GeRotMatrix::createByVectorAndRotationAngle(axis, dAngle);

					BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
					if (pViewPort != NULL)
						TransViewByRotMatrixAndEntity(rotationMatrix, *ptrface, face.m_ptOrigin);

					::p3d::pset<::BIMBase::BPEntityId> entities;
					BPEntityUtil::getAllVisibleEntities(entities, *pViewPort);
					BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);

					entities.clear();
					for (auto iter : face.m_vecRebarID)
					{
						entities.insert(BPEntityId(ptrModel->getModelId(), iter));
					}
					BPSelectionSetManager::getInstance().emptyAll();
					if (BPSelectionSetManager::getInstance().addEntity(ptrRebar.get()) != SUCCESS)
						return;
					BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
				}
			}
#endif
			break;
		}
		default:
			break;
		}
	}
	*pResult = 0; // 通常设置为 0
}

void ReinBodyTreeDlg::OnTvnEndlabeleditTreeReinbody(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMTVDISPINFO pTVDispInfo = reinterpret_cast<LPNMTVDISPINFO>(pNMHDR);
	if (pTVDispInfo->item.pszText != NULL)
	{
		// 获取编辑后的文本
		CString strNewText = pTVDispInfo->item.pszText;
		// 获取编辑的节点
		HTREEITEM hItem = pTVDispInfo->item.hItem;
		// 获取所选节点的第一个子节点
		HTREEITEM ParentItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(hItem);
		HTREEITEM ChildItem = ReinBodyTreeDlg::getInstance()->m_tree.GetChildItem(ParentItem);
		// 遍历所有同级子节点
		while (ChildItem != NULL)
		{
			CString strText = ReinBodyTreeDlg::getInstance()->m_tree.GetItemText(ChildItem);
			if (strText == strNewText)
			{
				AfxMessageBox(L"已有相同命名存在！");
				HTREEITEM itemSelect = m_tree.GetSelectedItem();
				if (itemSelect != NULL)
				{
					m_tree.EditLabel(itemSelect); // 启动节点编辑
				}
				return;
			}
			//移动到下一个同级子节点
			ChildItem = ReinBodyTreeDlg::getInstance()->m_tree.GetNextSiblingItem(ChildItem);
		}

		// 设置新的节点文本
		m_tree.SetItemText(hItem, strNewText);

		ATDTreeDataBase *lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(hItem));
		if (lpNodeData != nullptr && lpNodeData->NodeType == ATD_MODEL_GROUP_IDX_NODE)
		{
			auto* lpGroupNodeData = dynamic_cast<ReinGroupIdx*>(lpNodeData);

			RebarGroupManager::GetInstance()->SetGroupName(lpGroupNodeData->nRebarGroupId, strNewText);			
		}
	}
	*pResult = 0;
}

void ReinBodyTreeDlg::OnNMCustomdrawTreeReinbody(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMCUSTOMDRAW pNMCD = reinterpret_cast<LPNMCUSTOMDRAW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	if (this->m_hWnd != pNMHDR->hwndFrom)
		return;

	LPNMTVCUSTOMDRAW pCustomDraw = (LPNMTVCUSTOMDRAW)pNMHDR;
	switch (pCustomDraw->nmcd.dwDrawStage)
	{
	case CDDS_PREPAINT:
		pCustomDraw->clrTextBk = RGB(255, 255, 255);  //失去焦点后被选项背景颜色
		*pResult = CDRF_NOTIFYITEMDRAW;
		return;
	case CDDS_ITEMPREPAINT:  //失去焦点后被选项各种颜色
		if (this->IsWindowEnabled() == 1)
		{
			if ((pCustomDraw->nmcd.uItemState & (CDIS_FOCUS)) == 0
				&& (pCustomDraw->nmcd.uItemState & (CDIS_SELECTED)) == CDIS_SELECTED) // selected
			{
				pCustomDraw->clrTextBk = RGB(255, 255, 255);  //失去焦点后被选项背景颜色
				pCustomDraw->clrText = RGB(0, 128, 220);  //失去焦点后被选项文本颜色
			}
			*pResult = CDRF_NOTIFYPOSTPAINT;
			return;
		}
		else {
			*pResult = CDRF_DODEFAULT;
			return;
		}
	}
}

void ReinBodyTreeDlg::OnRClickOnRerbarGroupNode()
{
	CPoint point;
	GetCursorPos(&point);
	CMenu menu;

	vector<HTREEITEM> vecItems = m_tree.GetSelectedItems();
	if (vecItems.size() <= 0)
	{
		return;
	}

	menu.CreatePopupMenu();
	if (vecItems.size() > 1)
	{
		menu.AppendMenu(MF_STRING, MENU_COMMAND_MERGE_GROUP, _T("合并配筋组"));
	}
	else
	{
		// 这里肯定数量为1；
		DWORD_PTR dwDataPtr = m_tree.GetItemData(m_hTreeRClickItem);
		xlog("%s", m_tree.GetItemText(m_hTreeRClickItem));
		ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(dwDataPtr);
		ReinGroupIdx *lpReinGroupData = dynamic_cast<ReinGroupIdx*>(lpNodeData);
		if (lpReinGroupData == nullptr)
		{
			return;
		}
		// 选中的 钢筋组id
		uint64_t nSelectGroupIdx = lpReinGroupData->nRebarGroupId;

		//单个 钢筋组
		menu.AppendMenu(MF_STRING, MENU_COMMAND_ADD_TO_GROUP, _T("加入该组"));//这里可检查 3D模型 中的 选中元素修正.
		menu.AppendMenu(MF_STRING, MENU_COMMAND_DELETE_GROUP, _T("删除该组"));
		menu.AppendMenu(MF_STRING, MENU_COMMAND_CHANGE_NAME, _T("修改组名"));
		menu.AppendMenu(MFT_SEPARATOR);
		menu.AppendMenu(MF_STRING, MENU_COMMAND_CREATE_GROUP, _T("创建子组"));
		menu.AppendMenu(MFT_SEPARATOR);
		menu.AppendMenu(MF_STRING, MENU_COMMAND_EXPORE_TEMPLATE, _T("导出模板"));
		// 下面还有子组 。可以拆分..
		if (RebarGroupManager::GetInstance()->HasGroupChildren(nSelectGroupIdx))
		{
			menu.AppendMenu(MF_STRING, MENU_COMMAND_SPLITE_GROUP, _T("拆分此组"));
		}
	}

	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);
}

// 鼠标右键在钢筋模型树上的事件....
void ReinBodyTreeDlg::OnNMRClickTreeReinbody(NMHDR* pNMHDR, LRESULT* pResult)
{
	// 获取点击位置
	CPoint point;
	GetCursorPos(&point);
	ScreenToClient(&point); // 将屏幕坐标转换为客户端坐标

	// 确定点击的树节点
	TVHITTESTINFO hitTestInfo;
	hitTestInfo.pt = point;
	HTREEITEM hItem = m_tree.HitTest(&hitTestInfo);
	
#if 1
	// 代码较多。。这里先改一部分....只处理 点击了钢筋组的情况。
	if (hItem == nullptr)
	{
		// 未选中任何节点..
		*pResult = 1;
		return;
	}

	// 保存右键选中项...
	m_hTreeRClickItem = hItem;
	
	ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(hItem));
	// 目前只处理这里 ATD_MODEL_GROUP_IDX_NODE 节点。其他的先照旧。
	if (lpNodeData != nullptr && lpNodeData->NodeType == ATD_MODEL_NODE_TYPE::ATD_MODEL_GROUP_IDX_NODE)
	{
		OnRClickOnRerbarGroupNode();
		*pResult = 1;

		return;
	}
	
#endif
	// 选中点击的节点
	m_tree.SelectItem(hItem);
	HTREEITEM itemSelect = m_tree.GetSelectedItem();
	int nLevel = GetTreeNodeLevel(&m_tree, itemSelect);
	if (hItem != NULL && (hitTestInfo.flags & TVHT_ONITEM) && (nLevel == 1))
	{
		// 加载并显示右键菜单
		GetCursorPos(&point);
		CMenu menu;
		menu.LoadMenu(IDR_MENU_RIGHT_TREE); // 加载菜单资源
		CMenu* pSubMenu = menu.GetSubMenu(0); // 获取子菜单

		pSubMenu->EnableMenuItem(ID_CREATE_FACE_GROUP, MF_GRAYED);

		// 跟踪弹出菜单
		pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);
	}
	else if (hItem != NULL && (hitTestInfo.flags & TVHT_ONITEM) && (m_tree.GetItemText(hItem) == L"配筋面" || m_tree.GetItemText(hItem) == L"配筋组"))
	{
		// 加载并显示右键菜单
		GetCursorPos(&point);
		CMenu menu;
		menu.LoadMenu(IDR_MENU_RIGHT_TREE);	// 加载菜单资源
		CMenu* pSubMenu = menu.GetSubMenu(0); // 获取子菜单

		if (m_tree.GetItemText(m_tree.GetParentItem(hItem)) == L"配筋面")// || strParentItem == L"配筋组")
			pSubMenu->ModifyMenu(0, MF_BYPOSITION, ID_CREATE_FACE_GROUP, _T("创建配筋面"));
		else if (m_tree.GetItemText(m_tree.GetParentItem(hItem)) == L"配筋组")// || strParentItem == L"配筋组")
			pSubMenu->ModifyMenu(0, MF_BYPOSITION, ID_CREATE_FACE_GROUP, _T("添加到该组"));

		pSubMenu->EnableMenuItem(ID_MODIY_FACE_GROUP, MF_GRAYED);

		// 跟踪弹出菜单
		pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);
	}
	// 父节点是配筋面 或者 配筋组的
	else if ((m_tree.GetItemText(m_tree.GetParentItem(hItem)) == L"配筋面" || m_tree.GetItemText(m_tree.GetParentItem(hItem)) == L"配筋组"))
	{
		// 加载并显示右键菜单
		GetCursorPos(&point);
		CMenu menu;
		menu.LoadMenu(IDR_MENU_RIGHT_TREE);	// 加载菜单资源
		CMenu* pSubMenu = menu.GetSubMenu(0); // 获取子菜单

		if (m_tree.GetItemText(m_tree.GetParentItem(hItem)) == L"配筋面")// || strParentItem == L"配筋组")
			pSubMenu->ModifyMenu(0, MF_BYPOSITION, ID_CREATE_FACE_GROUP, _T("创建配筋面"));
		else if (m_tree.GetItemText(m_tree.GetParentItem(hItem)) == L"配筋组")// || strParentItem == L"配筋组")
			pSubMenu->ModifyMenu(0, MF_BYPOSITION, ID_CREATE_FACE_GROUP, _T("添加到该组"));

		//pSubMenu->EnableMenuItem(ID_MODIY_FACE_GROUP, MF_GRAYED);

		// 跟踪弹出菜单
		pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);
	}
	else  if (hItem != NULL && (hitTestInfo.flags & TVHT_ONITEM) && (nLevel == 4))
	{
		// 加载并显示右键菜单
		GetCursorPos(&point);
		CMenu menu;
		menu.LoadMenu(IDR_MENU_RIGHT_TREE); // 加载菜单资源
		CMenu* pSubMenu = menu.GetSubMenu(0); // 获取子菜单

		pSubMenu->ModifyMenu(0, MF_BYPOSITION, ID_CREATE_FACE_GROUP, _T("创建"));
		pSubMenu->EnableMenuItem(ID_CREATE_FACE_GROUP, MF_GRAYED);

		// 跟踪弹出菜单
		pSubMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);
	}
	*pResult = 1;
}

void ReinBodyTreeDlg::OnTvnDeleteitemTreeReinbody(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	ATDTreeDataBase* pData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(pNMTreeView->itemOld.hItem));
	if (pData != nullptr)
	{
		delete pData;  // 释放内存
		pData = nullptr;
	}

	*pResult = 0;
}

void ReinBodyTreeDlg::OnCreateFaceGroup()
{
	// TODO: 在此添加命令处理程序代码
	CString strSelected = m_tree.GetItemText(m_tree.GetSelectedItem());
	if (strSelected == "配筋面")
	{ 
		int nChildNode = 1;
		HTREEITEM hChildItem = m_tree.GetChildItem(m_tree.GetSelectedItem());
		while (hChildItem)
		{
			nChildNode++;
			hChildItem = m_tree.GetNextSiblingItem(hChildItem);
		}
		CString strChildNode;
		strChildNode.Format(_T("%d"), nChildNode);
		CString strInsertItem = L"剖切面组" + strChildNode;
		HTREEITEM hChildItem_Face = m_tree.InsertItem(strInsertItem, m_tree.GetSelectedItem(), TVI_FIRST);
		ReinforcementBodyFaceGroupData* TempFaceData = new ReinforcementBodyFaceGroupData();
		m_tree.SetItemData(hChildItem_Face, DWORD_PTR(TempFaceData));
		m_tree.SortChildren(m_tree.GetSelectedItem());
		m_tree.Expand(m_tree.GetSelectedItem(), TVE_EXPAND);
	}
	else if (strSelected == "配筋组")
	{
		int nChildNode = 1;
		HTREEITEM hChildItem = m_tree.GetChildItem(m_tree.GetSelectedItem());
		while (hChildItem)
		{
			nChildNode++;
			hChildItem = m_tree.GetNextSiblingItem(hChildItem);
		}

#if 1
		CString strDefaultName;
		strDefaultName.Format(L"钢筋组#%d", nChildNode);
		PublicRenameDialog dialog(L"钢筋组名称", L"组名称");
		dialog.SetDefaultValue(strDefaultName);
		if (dialog.DoModal() != IDOK)
		{
			return;
		}

		CString strRebarGroupName = dialog.GetInputValue();
		HTREEITEM hBodyNode = GetTreeOwnerBodyNode(m_tree.GetSelectedItem());
		if (hBodyNode == nullptr)
		{
			AfxMessageBox(_T("无法确认配筋体节点, 请检查.."));
			return;
		}
		// 查找已经检查过类型。这里直接强转.
		ReinforcementBodyData* lpBodyData = reinterpret_cast<ReinforcementBodyData*>(m_tree.GetItemData(hBodyNode));
		// 生成钢筋组数据..
		ReinGroupData reinGroupData;
		reinGroupData.BodyID = lpBodyData->m_bindEntityId;
		reinGroupData.FaceID.invalidate();
		reinGroupData.ReferReinID.invalidate();
		reinGroupData.m_strGroupName = strRebarGroupName;

		uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->AddGroup(lpBodyData->m_bindEntityId, reinGroupData);

		HTREEITEM hChildItem_Group = m_tree.InsertItem(strRebarGroupName, m_tree.GetSelectedItem(), TVI_FIRST);

		auto* lpRebarGroupIdxNode = new ReinGroupIdx();
		lpRebarGroupIdxNode->nRebarGroupId = nRebarGroupId;

		m_tree.SetItemData(hChildItem_Group, DWORD_PTR(lpRebarGroupIdxNode));
		m_tree.SortChildren(m_tree.GetSelectedItem());
		m_tree.EnsureVisible(m_tree.GetSelectedItem());
		m_tree.Expand(m_tree.GetSelectedItem(), TVE_EXPAND);
		m_tree.Invalidate();
#else
		CString strChildNode;
		strChildNode.Format(_T("%d"), nChildNode);
		CString strInsertItem = L"配筋组" + strChildNode;

		HTREEITEM hChildItem_Face = m_tree.InsertItem(strInsertItem, m_tree.GetSelectedItem(), TVI_FIRST);
		ReinGroupData* TempGroupData = new ReinGroupData();
		TempGroupData->m_strGroupName = strInsertItem;
		TempGroupData->FaceID = BPEntityId(-1, -1);
		TempGroupData->ReferReinID = BPEntityId(-1, -1);

		m_tree.SetItemData(hChildItem_Face, DWORD_PTR(TempGroupData));
		m_tree.SortChildren(m_tree.GetSelectedItem());
		m_tree.EnsureVisible(m_tree.GetSelectedItem());
		m_tree.Expand(m_tree.GetSelectedItem(), TVE_EXPAND);
		m_tree.Invalidate();
#endif
	}
	else
	{
		strSelected = m_tree.GetItemText(m_tree.GetParentItem(m_tree.GetSelectedItem()));
		if (strSelected == "配筋面")
		{
			DWORD_PTR dwData = m_tree.GetItemData(m_tree.GetParentItem(m_tree.GetParentItem(m_tree.GetSelectedItem())));
			if (dwData != NULL)
			{
				BPSelectionSetManager::getInstance().emptyAll();
				ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
				BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
				if (pProjectManager == nullptr)
					return;
				BPProjectP pProject = pProjectManager->getMainProject();
				if (pProject == nullptr)
					return;
				BPEntityPtr ptrEntity = pProject->getEntityById(pData->m_bindEntityId);
				if (ptrEntity.isNull())
					return;
				BPSelectionSetManager::getInstance().emptyAll();
				BPSelectionSetManager::getInstance().addEntity(ptrEntity.get());
				BPUserInputManager::exeCommand("CreateReinFace");
			}
		}
		else if (strSelected == "配筋组")
		{
			HTREEITEM hItemSelect = m_tree.GetSelectedItem();
			DWORD_PTR dwData = m_tree.GetItemData(hItemSelect);
			if (dwData == NULL)
				return;

			if (m_tree.GetChildItem(hItemSelect) != NULL)//钢筋加入分组
			{
				int nEntityNum = BPSelectionSetManager::getInstance().getCount();
				if (nEntityNum <= 0)
					return;
				BPProjectP pProject = BPSelectionSetManager::getInstance().getEntityByIndex(0)->getBPProject();
				ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
				for (int i = 0; i < nEntityNum; i++)
				{
					BPEntityPtr tpEntityPtr = BPSelectionSetManager::getInstance().getEntityByIndex(i);
					BPDataPtr dataPtr = BPDataUtil::getDataOnEntity(*tpEntityPtr);
					PString pstrClassNmae;
					tpEntityPtr->getClassName(pstrClassNmae);

					CString strGroupName = pstrClassNmae.c_str();
					CString strOut;
					strOut.Format(_T("第%d个实体和钢筋组不是同一类钢筋"), i);
					if (strGroupName != pData->m_strClassName)
					{
						BPUserInputManager::outPutPromptToCommandBar(Utf8String(strOut));
						continue;
					}

					auto it = std::find(pData->m_vecRebar.begin(), pData->m_vecRebar.end(), tpEntityPtr->getEntityId());
					if (it != pData->m_vecRebar.end())
					{
						strOut.Format(_T("第%d个实体已经在钢筋组了"), i);
						BPUserInputManager::outPutPromptToCommandBar(Utf8String(strOut));
						continue;
					}
					else
					{
						// 选中钢筋参变
						if (pstrClassNmae == PBM_CLASS_LineRebar_W)
						{
							TbdpLineRebar pbRebar;
							pbRebar.initFromData(*dataPtr);
							pbRebar.m_eRebarType = RebarType::Group;
							pbRebar.m_nReferRebar_entityId = pData->ReferReinID.m_entityId;
							pbRebar.replaceInProject(*pProject);
						}
						else if (pstrClassNmae == PBM_CLASS_HoopRein_W)
						{
							// 选中钢筋参变
							if (pstrClassNmae == PBM_CLASS_LineRebar_W)
							{
								TbdpLineRebar pbRebar;
								pbRebar.initFromData(*dataPtr);
								pbRebar.m_eRebarType = RebarType::Group;
								pbRebar.m_nReferRebar_entityId = pData->ReferReinID.m_entityId;
								pbRebar.replaceInProject(*pProject);
							}
							else if (pstrClassNmae == PBM_CLASS_HoopRein_W)
							{
								TbdpLineRebar pbHoop;
								pbHoop.initFromData(*dataPtr);
								pbHoop.m_eRebarType = RebarType::Group;
								pbHoop.m_nReferRebar_entityId = pData->ReferReinID.m_entityId;
								pbHoop.replaceInProject(*pProject);
							}
							else if (pstrClassNmae == PBM_CLASS_PointRebar_W)
							{
								TbdpLineRebar pbPointRebar;
								pbPointRebar.initFromData(*dataPtr);
								pbPointRebar.m_eRebarType = RebarType::Group;
								pbPointRebar.m_nReferRebar_entityId = pData->ReferReinID.m_entityId;
								pbPointRebar.replaceInProject(*pProject);
							}

							// 树节点数据管理
							pData->m_vecRebar.push_back(tpEntityPtr->getEntityId());
							m_tree.SetItemData(hItemSelect, DWORD_PTR(pData));
						}
						else if (pstrClassNmae == PBM_CLASS_PointRebar_W)
						{
							TbdpLineRebar pbPointRebar;
							pbPointRebar.initFromData(*dataPtr);
							pbPointRebar.m_eRebarType = RebarType::Group;
							pbPointRebar.m_nReferRebar_entityId = pData->ReferReinID.m_entityId;
							pbPointRebar.replaceInProject(*pProject);
						}

						// 树节点数据管理
						pData->m_vecRebar.push_back(tpEntityPtr->getEntityId());
						m_tree.SetItemData(hItemSelect, DWORD_PTR(pData));
					}
				}
			}
			else //添加参考母本
			{
				BPEntityPtr ptrEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
				int nSize = BPSelectionSetManager::getInstance().getCount();
				p3d::PString pstrName;
				CString strRebarName;

				if (BPSelectionSetManager::getInstance().getCount() != 1)
				{
					AfxMessageBox(L"请选择单一实体");
					return;
				}
				else if (BPSelectionSetManager::getInstance().getCount() == 1)
				{
					ptrEntity->getClassName(pstrName);
					if (pstrName != PBM_CLASS_LineRebar_W && pstrName != PBM_CLASS_HoopRein_W && pstrName != PBM_CLASS_PointRebar_W)
					{
						AfxMessageBox(L"请选择钢筋类实体");
						return;
					}
				}

				ReinGroupData* pData = new ReinGroupData();
				ReinDataFun::initReinGroupData(ptrEntity, pData);
				for (int i = 0; i < nSize; i++)
				{
					BPEntityPtr ptrEntity = BPSelectionSetManager::getInstance().getEntityByIndex(i);
					if (ptrEntity->isValid())
					{
						ptrEntity->getClassName(pstrName);
						int nID = 0;
						CString strPreName;
						if (pstrName == PBM_CLASS_LineRebar_W)
						{
							strPreName = L"直筋";
							pData->ReferReinID = ptrEntity->getEntityId();
							TbdpLineRebar rein;
							rein.initFromData(*BPDataUtil::getDataOnEntity(*ptrEntity));
							rein.m_eRebarType = 1;
							nID = rein.m_nID;
							rein.replaceInProject(*ptrEntity->getBPProject());
						}
						else if (pstrName == PBM_CLASS_HoopRein_W)
						{
							strPreName = L"箍筋";
							pData->ReferReinID = ptrEntity->getEntityId();
							TbdpHoopRebar pbHoopRein;
							pbHoopRein.initFromData(*BPDataUtil::getDataOnEntity(*ptrEntity));
							pbHoopRein.m_eRebarType = Tbdp::RebarType::Group;
							nID = pbHoopRein.m_nID;
							pbHoopRein.replaceInProject(*ptrEntity->getBPProject());
						}
						else if (pstrName == PBM_CLASS_PointRebar_W)
						{
							strPreName = L"点筋";
							pData->ReferReinID = ptrEntity->getEntityId();
							TbdpPointRebar pbPointRein;
							pbPointRein.initFromData(*BPDataUtil::getDataOnEntity(*ptrEntity));
							pbPointRein.m_eRebarType = Tbdp::RebarType::Group;
							nID = pbPointRein.m_nID;
							pbPointRein.replaceInProject(*ptrEntity->getBPProject());
						}
						//添加钢筋节点及其节点数据
						ReinforcementBodyFaceData* faceData = new ReinforcementBodyFaceData;
						faceData->m_entityId = ptrEntity->getEntityId();
						strRebarName.Format(_T("%d"), nID);
						strRebarName = strPreName + strRebarName;
#if 1
						DWORD_PTR ItemData = m_tree.GetItemData(m_tree.GetSelectedItem());
						ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(ItemData);
						if (lpNodeData == nullptr)
						{
							return;
						}
						
						if (lpNodeData->NodeType == ATD_MODEL_NODE_TYPE::ATD_MODEL_GROUP_IDX_NODE)
						{
							auto lpReinGroupIdxData = dynamic_cast<ReinGroupIdx*>(lpNodeData);
							uint64_t nRebarGroupID = lpReinGroupIdxData->nRebarGroupId;
							if (nRebarGroupID == 0)
							{
								// 无效的钢筋组..
								AfxMessageBox(L"请选择需要加入的钢筋组");
								return;
							}
							// 初始化为一根.
							pData->m_vecRebar.push_back(ptrEntity->getEntityId());

							RebarGroupManager::GetInstance()->SetRebarGroupData(nRebarGroupID, *pData);
						}
						
#else
						HTREEITEM hChildItem = m_tree.InsertItem(strRebarName, m_tree.GetSelectedItem(), TVI_FIRST);
						ReinData* TempReinData = new ReinData();
						TempReinData->m_strName = strRebarName;
						TempReinData->m_bindReinId = ptrEntity->getEntityId();
						m_tree.SetItemData(hChildItem, DWORD_PTR(TempReinData));
						if (hChildItem == NULL)
							return;
						m_tree.Expand(m_tree.GetSelectedItem(), TVE_EXPAND);

						// 设置钢筋组数据
						CString strSelect = m_tree.GetItemText(hItemSelect);
						m_tree.SetItemData(hItemSelect, DWORD_PTR(pData));

						// 设置配筋体数据(由单钢筋变为钢筋组，从钢筋组剔除该ID)
						ReinDataFun::DeleteRebarIDFromReinforcement(ptrEntity->getEntityId(), OnGetRootNode(m_tree, hItemSelect));
#endif
					}
				}
			}
		}
	}
}

void ReinBodyTreeDlg::OnDeleteFaceGroup()
{
	// TODO: 在此添加命令处理程序代码
	HTREEITEM itemSelect = m_tree.GetSelectedItem();
	int nLevel = GetTreeNodeLevel(&m_tree, itemSelect);//剖切面组i= 3；具体面为3

	if (nLevel <= 2)
		return;

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return;
	else
	{
		switch (nLevel)
		{
		case 3:
		{
			if (m_tree.GetChildItem(itemSelect) != NULL)
			{
				AfxMessageBox(L"请先删除该节点下的子节点！");
				return;
			}
			m_tree.DeleteItem(itemSelect);
			break;
		}
		case 4:
		{
			if (m_tree.GetChildItem(itemSelect) != NULL)
			{
				AfxMessageBox(L"Bug");
			}
			else
			{
				if (m_tree.GetItemText(m_tree.GetParentItem(m_tree.GetParentItem(itemSelect))) == L"配筋面")
				{
					DWORD_PTR dwData = m_tree.GetItemData(itemSelect);
					ReinforcementBodyFaceData* pData = reinterpret_cast<ReinforcementBodyFaceData*>(dwData);
					if (pData == NULL)
					{
						AfxMessageBox(L"钢筋管理树节点数据错误！");
						return;
					}
					::p3d::PString className;
					pProject->getEntityById(pData->m_entityId)->getClassName(className);

					if (className != PBM_CLASS_ReinforcementFace_W)
					{
						AfxMessageBox(L"钢筋管理树节点数据错误！");
						return;
					}
					if (pData->m_vecRebar.size() == 0)
					{
						pProject->getEntityById(pData->m_entityId)->deleteFromModel();
						m_tree.DeleteItem(itemSelect);
					}
					else
						AfxMessageBox(L"请先删除属于该剖面的上的钢筋！");
				}
				else if (m_tree.GetItemText(m_tree.GetParentItem(m_tree.GetParentItem(itemSelect))) == L"配筋组")
				{
					AfxMessageBox(L"钢筋");
				}
			}
			break;
		}
		default:
			break;
		}
	}
}

void ReinBodyTreeDlg::OnReNameFaceGroup()
{
	HTREEITEM itemSelect = m_tree.GetSelectedItem();
	if (itemSelect != NULL)
	{
		m_tree.EditLabel(itemSelect); // 启动节点编辑
	}
}

HTREEITEM ReinBodyTreeDlg::GetTreeOwnerBodyNode(HTREEITEM handle)
{
	if (handle == nullptr)
	{
		return nullptr;
	}

	HTREEITEM parent = nullptr;
	ATDTreeDataBase* lpNodeData = nullptr;

	//先检查 自己是否就是 配筋体节点.
	lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(handle));
	if (lpNodeData != nullptr && lpNodeData->NodeType == ATD_MODEL_NODE_TYPE::ATD_MODEL_REIN_BODY)
	{
		return handle;
	}
	// 递归父节点..
	while (parent = m_tree.GetParentItem(handle))
	{
		handle = parent;	// 指向父节点..

		lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(handle));
		if (lpNodeData == nullptr)
		{
			continue;
		}
		if (lpNodeData->NodeType != ATD_MODEL_NODE_TYPE::ATD_MODEL_REIN_BODY)
		{
			continue;
		}

		return handle;
	}

	return nullptr;
}

uint64_t ReinBodyTreeDlg::GetTreeNodeRebarGroupId(HTREEITEM hItem)
{
	ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(hItem));
	if (lpNodeData == nullptr || lpNodeData->NodeType != ATD_MODEL_NODE_TYPE::ATD_MODEL_GROUP_IDX_NODE)
	{
		return 0;
	}
	auto* lpReinGroupNode = dynamic_cast<ReinGroupIdx*>(lpNodeData);
	if (lpReinGroupNode == nullptr)
	{
		return 0;
	}
	return lpReinGroupNode->nRebarGroupId;
}

HTREEITEM ReinBodyTreeDlg::FindReinBodyTreeNode(BPEntityId& entityId)
{
	HTREEITEM hChildItem = m_tree.GetChildItem(m_tree.GetRootItem());
	if (hChildItem == nullptr)
	{
		return nullptr;
	}

	do {
		ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(hChildItem));
		if (lpNodeData == nullptr)
		{
			continue;
		}

		if (lpNodeData->NodeType != ATD_MODEL_REIN_BODY)
		{
			continue;
		}

		ReinforcementBodyData* lpBodyData = dynamic_cast<ReinforcementBodyData*>(lpNodeData);
		if (lpBodyData == nullptr)
		{
			continue;
		}
		if (lpBodyData->m_bindEntityId != entityId)
		{
			continue;
		}

		return hChildItem;

	} while (hChildItem = m_tree.GetNextSiblingItem(hChildItem));
	
	return nullptr;
}

bool ReinBodyTreeDlg::FindReinBodyFaceInTreeNode(BPEntityId& entityId, vector<BPEntityId>& entityIds)
{
	// 配筋体 固定结构。。。
	HTREEITEM bodyHandle = FindReinBodyTreeNode(entityId);
	if (bodyHandle == nullptr)
	{
		return false;
	}

	HTREEITEM faceRootHandle = nullptr;

	vector<HTREEITEM> childrens;
	GetTreeChildList(bodyHandle, childrens);

	for (auto& h : childrens)
	{
		if (m_tree.GetItemText(h) == _T("配筋面"))
		{
			faceRootHandle = h;
			break;
		}
	}

	if (faceRootHandle == nullptr)
	{
		return false;
	}

	// 开始循环面组...
	vector<HTREEITEM> vecFaceGroup;
	GetTreeChildList(faceRootHandle, vecFaceGroup);
	for (auto& group : vecFaceGroup)
	{
		// 循环具体剖面...
		vector<HTREEITEM> vecFaceNode;
		GetTreeChildList(group, vecFaceNode);
		
		for (auto& face : vecFaceNode)
		{
			ATDTreeDataBase *lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(face));
			if (lpNodeData == nullptr)
			{
				continue;
			}
			if (lpNodeData->NodeType != ATD_MODEL_FACE_NODE)
			{
				continue;
			}
			ReinforcementBodyFaceData* lpFaceData = dynamic_cast<ReinforcementBodyFaceData*>(lpNodeData);
			if (lpFaceData == nullptr)
			{
				continue;
			}
			entityIds.push_back(lpFaceData->m_entityId);
		}
	}

	return true;
}

ReinforcementBodyData* ReinBodyTreeDlg::GetReinBodyNodeData(BPEntityId& entityId)
{
	HTREEITEM handle = FindReinBodyTreeNode(entityId);
	if (handle == nullptr)
	{
		return false;
	}
	// 直接强制转换。。结果由 FindReinBodyTreeNode 保证数据正确性...
	return reinterpret_cast<ReinforcementBodyData*>(m_tree.GetItemData(handle));
}

// 配筋面查找，目前的数据结构只能遍历. 等完善后再修改（2025年9月26日）
HTREEITEM ReinBodyTreeDlg::FindBodyFaceTreeNode(BPEntityId& faceEntityId)
{
	BPEntityId &bodyId = RebarGroupManager::GetInstance()->GetReinBodyIdByFaceId(faceEntityId);
	// 配筋体 固定结构。。。
	HTREEITEM bodyHandle = FindReinBodyTreeNode(bodyId);
	if (bodyHandle == nullptr)
	{
		return false;
	}

	HTREEITEM faceRootHandle = nullptr;

	vector<HTREEITEM> childrens;
	GetTreeChildList(bodyHandle, childrens);

	for (auto& h : childrens)
	{
		if (m_tree.GetItemText(h) == _T("配筋面"))
		{
			faceRootHandle = h;
			break;
		}
	}

	if (faceRootHandle == nullptr)
	{
		return false;
	}

	// 开始循环面组...
	vector<HTREEITEM> vecFaceGroup;
	GetTreeChildList(faceRootHandle, vecFaceGroup);
	for (auto& group : vecFaceGroup)
	{
		// 循环具体剖面...
		vector<HTREEITEM> vecFaceNode;
		GetTreeChildList(group, vecFaceNode);

		for (auto& face : vecFaceNode)
		{
			ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(face));
			if (lpNodeData == nullptr)
			{
				continue;
			}
			if (lpNodeData->NodeType != ATD_MODEL_FACE_NODE)
			{
				continue;
			}
			ReinforcementBodyFaceData* lpFaceData = dynamic_cast<ReinforcementBodyFaceData*>(lpNodeData);
			if (lpFaceData == nullptr)
			{
				continue;
			}
			if (lpFaceData->m_entityId == faceEntityId)
			{
				return face;
			}
		}
	}

	return nullptr;
}

void ReinBodyTreeDlg::DeleteTreeNodeRecursion(HTREEITEM treeItem)
{
	if (treeItem == nullptr)
	{
		return;
	}
	m_tree.GetItemData(treeItem);

	// 首先释放节点数据 并 设置指针为 nullptr / 0;
	ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(treeItem));
	if (lpNodeData != nullptr)
	{
		delete lpNodeData;
		lpNodeData = nullptr;
		m_tree.SetItemData(treeItem, 0);
	}

	// 递归子节点.
	HTREEITEM hChildItem = m_tree.GetChildItem(treeItem);
	while (hChildItem)
	{
		DeleteTreeNodeRecursion(hChildItem);
		
		hChildItem = m_tree.GetNextSiblingItem(hChildItem);
	}

	m_tree.DeleteItem(treeItem);

	// 注意 这里一定要执行清理 选中 状态，否则在此右键 selectItem 会出现已经删除的 HTREEITEM 句柄.
	m_tree.ClearSelection();
}

HTREEITEM ReinBodyTreeDlg::FindReinBodyTreeNode(uint64_t nRebarGroupId)
{
	uint64_t bodyGroupId = RebarGroupManager::GetInstance()->GetRebarGroupBodyId(nRebarGroupId);

	// 获取复杂配筋体的 子节点..(即 每一个配筋体的节点)
	vector<HTREEITEM> m_vecBodyItems;
	GetTreeChildList(m_tree.GetRootItem(), m_vecBodyItems);
	for (auto& h : m_vecBodyItems)
	{
		ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(h));
		if (lpNodeData == nullptr)
		{
			continue;
		}

		if(lpNodeData->NodeType != ATD_MODEL_REIN_BODY)
		{
			xlog("配筋体树节点错误....");
			continue;
		}
		auto lpBodyData = dynamic_cast<ReinforcementBodyData*>(lpNodeData);
		if (lpBodyData == nullptr)
		{
			continue;
		}

		// 这里必须是 根节点。
		if (!RebarGroupManager::GetInstance()->IsReinBodyRootId(lpBodyData->m_bindEntityId))
		{
			xlog("配筋体树节点数据对应错误....");
			continue;
		}
		
		if (RebarGroupManager::GetInstance()->FindRebarGroupId(lpBodyData->m_bindEntityId) != bodyGroupId)
		{
			continue;
		}
		return h;
	}

	return nullptr;
}

HTREEITEM ReinBodyTreeDlg::FindTreeNodeByRebarGroupId(uint64_t nRebarGroupId, const std::vector<HTREEITEM>& vecTreeNodeHandles)
{
	uint64_t nLoopGroupIdx = 0;
	for (const HTREEITEM& handle : vecTreeNodeHandles)
	{
		nLoopGroupIdx = GetTreeNodeRebarGroupId(handle);
		if (nLoopGroupIdx == 0)
		{
			continue;
		}
		if (nLoopGroupIdx == nRebarGroupId)
		{
			// 找到了
			return handle;
		}
	}

	return nullptr;
}

HTREEITEM ReinBodyTreeDlg::UpdateTreeNodeBranch(HTREEITEM parent, uint64_t groupIdx, int32_t max_depth)
{
	if (parent == nullptr)
	{
		return nullptr;
	}

	if (max_depth <= 0)
	{
		AfxMessageBox(L"更新钢筋模型树递归深度异常.");
		return nullptr;
	}

	std::vector<HTREEITEM> childItems;
	GetTreeChildList(parent, childItems);

	LPCTSTR lpName = RebarGroupManager::GetInstance()->GetGroupName(groupIdx);

	HTREEITEM handle = FindTreeNodeByRebarGroupId(groupIdx, childItems);
	if (handle == nullptr)
	{
		// 节点不存在 。。加入..
		handle = m_tree.InsertItem(lpName, parent);
		auto pNodeData = new ReinGroupIdx();
		pNodeData->nRebarGroupId = groupIdx;
		m_tree.SetItemData(handle, DWORD_PTR(pNodeData));
	}
	else
	{
		// 已经存在。。更新并进行递归.
		m_tree.SetItemText(handle, lpName);
	}

	// 递归创建..(注意 移除也要递归移除)
	vector<uint64_t> childrens;
	if (!RebarGroupManager::GetInstance()->GetGroupChildrens(groupIdx, childrens))
	{
		return nullptr;
	}
	for (uint64_t &idx : childrens)
	{
		UpdateTreeNodeBranch(handle, idx, max_depth - 1);
	}

	return handle;
}

void ReinBodyTreeDlg::OnPopupMenuItemClicked(UINT nID)
{
	if (nID == MENU_COMMAND_MERGE_GROUP)
	{
		MergeTreeGroupNode();
	}
	else if (MENU_COMMAND_CREATE_GROUP == nID)
	{
		int nChildNode = 1;
		HTREEITEM hChildItem = m_tree.GetChildItem(m_hTreeRClickItem);
		while (hChildItem)
		{
			nChildNode++;
			hChildItem = m_tree.GetNextSiblingItem(hChildItem);
		}

		CString strDefaultName;
		strDefaultName.Format(L"钢筋组#%d", nChildNode);
		PublicRenameDialog dialog(L"钢筋组名称", L"组名称");
		dialog.SetDefaultValue(strDefaultName);
		if (dialog.DoModal() != IDOK)
		{
			return;
		}
		CString strRebarGroupName = dialog.GetInputValue();

		// 获取配筋体节点。
		HTREEITEM hBodyNode = GetTreeOwnerBodyNode(m_hTreeRClickItem);
		if (hBodyNode == nullptr)
		{
			AfxMessageBox(_T("无法确认配筋体节点, 请检查.."));
			return;
		}
		// 查找已经检查过类型。这里直接强转.
		ReinforcementBodyData* lpBodyData = reinterpret_cast<ReinforcementBodyData*>(m_tree.GetItemData(hBodyNode));
		// 生成钢筋组数据..
		ReinGroupData reinGroupData;
		reinGroupData.BodyID = lpBodyData->m_bindEntityId;
		reinGroupData.FaceID.invalidate();
		reinGroupData.ReferReinID.invalidate();
		reinGroupData.m_strGroupName = strRebarGroupName;

		// 选中节点携带数据...
		uint64_t nRebarGroupId = 0;
		ATDTreeDataBase* lpItemData = reinterpret_cast<ATDTreeDataBase*>(m_tree.GetItemData(m_hTreeRClickItem));
		if (lpItemData != nullptr && lpItemData->NodeType == ATD_MODEL_NODE_TYPE::ATD_MODEL_GROUP_IDX_NODE)
		{
			// 选中钢筋组节点。。在当前组下创建子组。
			ReinGroupIdx* lpGroupNodeData = dynamic_cast<ReinGroupIdx*>(lpItemData);
			nRebarGroupId = RebarGroupManager::GetInstance()->AddGroup(lpGroupNodeData->nRebarGroupId, reinGroupData);
		}
		else
		{
			// 暂时不会走到此分支...(加入根节点下面)
			nRebarGroupId = RebarGroupManager::GetInstance()->AddGroup(0, reinGroupData);
		}
		// 处理 UI。。。
		HTREEITEM hChildItem_Face = m_tree.InsertItem(strRebarGroupName, m_hTreeRClickItem, TVI_FIRST);

		auto* lpRebarGroupIdxNode = new ReinGroupIdx();
		lpRebarGroupIdxNode->nRebarGroupId = nRebarGroupId;

		m_tree.SetItemData(hChildItem_Face, DWORD_PTR(lpRebarGroupIdxNode));
		m_tree.SortChildren(m_hTreeRClickItem);
		m_tree.EnsureVisible(m_hTreeRClickItem);
		m_tree.Expand(m_hTreeRClickItem, TVE_EXPAND);
		m_tree.Invalidate();
	}
	else if (MENU_COMMAND_ADD_TO_GROUP == nID)
	{
		// 选中实体加入改组。。
		p3d::PString pstrName;
		CString strRebarName;
		int nSize = BPSelectionSetManager::getInstance().getCount();
		if (nSize <= 0)
		{
			AfxMessageBox(_T("请在视图中选择需要加入改组的 实体!"));
			return;
		}
		
		uint64_t nGroupId = GetTreeNodeRebarGroupId(m_hTreeRClickItem);
		ReinDataFun::ReinGroupData* lpGroupData = RebarGroupManager::GetInstance()->GetRebarGroupData(nGroupId);
		if (lpGroupData == nullptr)
		{
			AfxMessageBox(_T("获取钢筋组数据错误"));
			return;
		}

		// 决定参考钢筋....
		BPEntityPtr lpReferEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
		lpReferEntity->getClassName(pstrName);
		if (pstrName != PBM_CLASS_LineRebar_W && pstrName != PBM_CLASS_HoopRein_W && pstrName != PBM_CLASS_PointRebar_W)
		{
			AfxMessageBox(_T("请选择钢筋类实体"));
			return;
		}

		// 检查选中的 实体类型...
		p3d::PString strTempClassName;
		if (!lpGroupData->m_vecRebar.empty())
		{
			BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
			if (pProjectManager == nullptr)
				return;
			BPProjectP pProject = pProjectManager->getMainProject();
			if (pProject == nullptr)
				return;

			BPEntityPtr lpEntityInGroup = nullptr;
			for (auto& x : lpGroupData->m_vecRebar)
			{
				lpEntityInGroup = pProject->getEntityById(x);
				if (lpEntityInGroup == nullptr)
				{
					continue;
				}
				// 更新参考钢筋。。。以钢筋组里面现有的为准.
				lpReferEntity = lpEntityInGroup;
				break;
			}
		}
		// 记录当前参考钢筋..
		lpGroupData->ReferReinID = lpReferEntity->getEntityId();

		// 获取参考钢筋 的 类型。。循环检查。。 必须全部一致。。
		if (lpGroupData->m_strClassName.GetAllocLength() > 0)
		{
			pstrName = lpGroupData->m_strClassName.GetString();
			lpReferEntity->getClassName(strTempClassName);
			for (int i = 0; i < nSize; i++)
			{
				BPEntityPtr lpTempEntity = BPSelectionSetManager::getInstance().getEntityByIndex(i);
				lpTempEntity->getClassName(strTempClassName);
				if (strTempClassName != pstrName)
				{
					AfxMessageBox(_T("加入钢筋组的钢筋类型必须一致!"));
					return;
				}
			}
		}
		// 更新新 钢筋 为 钢筋组 数据..
		vector<BPEntityId> vecRebars;
		// 赋值参考钢筋的属性 到 组数据(主要是考虑但钢筋第一次加入.)
		ReinDataFun::initReinGroupData(lpReferEntity, lpGroupData);
		// 更新加入钢筋的数据...
		for (int i = 0; i < nSize; i++)
		{
			BPEntityPtr ptrEntity = BPSelectionSetManager::getInstance().getEntityByIndex(i);
			if (!ptrEntity->isValid())
			{
				continue;
			}
			// 从组复制数据到 钢筋实体..
			initRebarDataFromGroup(ptrEntity, lpGroupData);
			
			vecRebars.push_back(ptrEntity->getEntityId());
		}
		// 向 钢筋组 加入 当前实体.
		RebarGroupManager::GetInstance()->AppendRebarGroupEntityList(nGroupId, vecRebars);
	}
	else if (MENU_COMMAND_DELETE_GROUP == nID)
	{
		// 删除组。。
		uint64_t nGroupId = GetTreeNodeRebarGroupId(m_hTreeRClickItem);
		if (nGroupId == 0)
		{
			return;
		}
		if (RebarGroupManager::GetInstance()->HasGroupChildren(nGroupId))
		{
			AfxMessageBox(_T("当前组还有子组。请先移除子组."));
			return;
		}
		if (AfxMessageBox(_T("是否确定删除当前组以及组里所包含的钢筋？"), MB_OKCANCEL | MB_ICONQUESTION) != IDOK)
		{
			return;
		}
		if (!RebarGroupManager::GetInstance()->RemoveGroup(nGroupId))
		{
			return;
		}

		//移除界面tree节点
		DeleteTreeNodeRecursion(m_hTreeRClickItem);
	}
	else if (MENU_COMMAND_SPLITE_GROUP == nID)
	{
		SplitTreeGroupNode(m_hTreeRClickItem);
	}
	else if (MENU_COMMAND_CHANGE_NAME == nID)
	{
		HTREEITEM itemSelect = m_hTreeRClickItem;
		if (itemSelect != NULL)
		{
			m_tree.EditLabel(itemSelect); // 启动节点编辑
		}
	}
	else if (MENU_COMMAND_EXPORE_TEMPLATE == nID)
	{//导出模板
		DWORD_PTR itemData = m_tree.GetItemData(m_tree.GetSelectedItem());
		ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(itemData);
		const ReinGroupIdx* lpReinGroupIdxData = dynamic_cast<ReinGroupIdx*>(lpNodeData);
		const uint64_t currentGroupId = lpReinGroupIdxData->nRebarGroupId;
		const ReinDataFun::ReinGroupData* lpReinGroupData = RebarGroupManager::GetInstance()->GetRebarGroupData(currentGroupId);
		if (lpReinGroupData == nullptr)
			return;
		ReinDataFun::ExportTemplataToinifile(lpReinGroupData);

	}
	else
	{
		CString strMessage;
		strMessage.Format(L"右键菜单 %d 被点击了, 但未设置响应逻辑.", nID);
		AfxMessageBox(strMessage);
	}	
}

void ReinBodyTreeDlg::SplitTreeGroupNode(HTREEITEM handle)
{
	// 拆分组.(选中就已经检测果。。这里直接操作。免去检测 过程。做成接口后不可如此..这里临时使用.)
	HTREEITEM hItem = handle;
	vector<HTREEITEM> vecChilds;
	GetTreeChildList(hItem, vecChilds);

	// 等下更新需要使用 父节点.
	HTREEITEM hParentItem = m_tree.GetParentItem(hItem);
	uint64_t nRebarGroupId = GetTreeNodeRebarGroupId(hItem);

	// 获取子组id。。拆分后更新树.
	vector<uint64_t> vecChildIds;
	RebarGroupManager::GetInstance()->GetGroupChildrens(nRebarGroupId, vecChildIds);

	if (!RebarGroupManager::GetInstance()->SplitRebarGroup(nRebarGroupId))
	{
		AfxMessageBox(L"拆分组失败！");
		return;
	}
	m_tree.DeleteItem(hItem);

	for (uint64_t& idx : vecChildIds)
	{
		UpdateTreeNodeBranch(hParentItem, idx);
	}
}

void ReinBodyTreeDlg::MergeTreeGroupNode()
{
	CString strDefaultName;
	strDefaultName.Format(L"钢筋组合组#%d", 1);
	PublicRenameDialog dialog(L"钢筋组名称", L"组名称");
	dialog.SetDefaultValue(strDefaultName);
	if (dialog.DoModal() != IDOK)
	{
		return;
	}

	CString strInputName = dialog.GetInputValue();

	vector<uint64_t> groupIds;
	vector<HTREEITEM> vecItems = m_tree.GetSelectedItems();

	for (auto& h : vecItems)
	{
		uint64_t nLoopGroupId = GetTreeNodeRebarGroupId(h);
		if (nLoopGroupId == 0)
		{
			AfxMessageBox(L"请 多选 钢筋组节点.");
			return;
		}

		//如果钢筋组 没有 具体钢筋是否要处理???
		groupIds.push_back(nLoopGroupId);
	}

	uint64_t nMergeGroupId = RebarGroupManager::GetInstance()->MergeRebarGroup(0, strInputName, groupIds);
	if (nMergeGroupId == 0)
	{
		AfxMessageBox(L"组合 钢筋组 失败.");
		return;
	}

	// 下面 是界面操作。
	HTREEITEM hInsertItem = UpdateTreeNodeBranch(m_tree.GetParentItem(vecItems.front()), nMergeGroupId);

	// 移除 tree 上面已经合并的节点。
	for (auto& handle : vecItems)
	{
		m_tree.DeleteItem(handle);
	}

	m_tree.Expand(hInsertItem, TVE_EXPAND);
}

int GetTreeNodeLevel(CTreeCtrlEx* pTree, HTREEITEM hItem)
{
	if (hItem == NULL)
		return -1; // 无效的节点句柄

	HTREEITEM hParent = pTree->GetParentItem(hItem);
	if (hParent == NULL)
		return 0; // 根节点

	return 1 + GetTreeNodeLevel(pTree, hParent);
}

void ProcessAllChildItems(CTreeCtrlEx* pTree, HTREEITEM hItemParent, vector<CString>& vecStr)
{
	HTREEITEM hItem = pTree->GetChildItem(hItemParent);
	while (hItem != NULL)  // 如果有子节点，继续循环
	{
		if (GetTreeNodeLevel(pTree, hItem) == 3)
			// 在这里处理当前子节点，例如获取其文本
			vecStr.push_back(pTree->GetItemText(hItem));
		// 递归调用以处理子节点的子节点
		ProcessAllChildItems(pTree, hItem, vecStr);

		// 移动到下一个兄弟节点
		hItem = pTree->GetNextSiblingItem(hItem);
	}
}

std::vector<HTREEITEM> GetNodesAtDepthBFS(CTreeCtrlEx& treeCtrl, int targetDepth)
{
	std::vector<HTREEITEM> results;

	if (targetDepth < 0)
		return results;

	std::queue<std::pair<HTREEITEM, int>> nodeQueue;

	// 将所有根节点入队（深度为0）
	HTREEITEM hRoot = treeCtrl.GetRootItem();
	while (hRoot != NULL)
	{
		nodeQueue.push(std::make_pair(hRoot, 0));
		hRoot = treeCtrl.GetNextSiblingItem(hRoot);
	}

	while (!nodeQueue.empty())
	{
		auto current = nodeQueue.front();
		nodeQueue.pop();

		HTREEITEM hCurrent = current.first;
		int currentDepth = current.second;

		// 如果达到目标深度，添加到结果集
		if (currentDepth == targetDepth)
		{
			results.push_back(hCurrent);
			continue; // 不再处理子节点
		}

		// 如果未达到目标深度，继续处理子节点
		if (currentDepth < targetDepth)
		{
			HTREEITEM hChild = treeCtrl.GetChildItem(hCurrent);
			while (hChild != NULL)
			{
				nodeQueue.push(std::make_pair(hChild, currentDepth + 1));
				hChild = treeCtrl.GetNextSiblingItem(hChild);
			}
		}
	}

	return results;
}

// 递归遍历特定深度的节点
void TraverseNodesAtDepth(CTreeCtrlEx& treeCtrl, HTREEITEM hItem,
	int targetDepth, int currentDepth,
	std::vector<HTREEITEM>& results)
{
	if (hItem == NULL || currentDepth > targetDepth)
		return;

	// 如果当前深度等于目标深度，处理节点
	if (currentDepth == targetDepth)
	{
		results.push_back(hItem);
		return; // 不再深入，因为已达到目标深度
	}

	// 递归遍历子节点（深度+1）
	HTREEITEM hChild = treeCtrl.GetChildItem(hItem);
	while (hChild != NULL)
	{
		TraverseNodesAtDepth(treeCtrl, hChild, targetDepth, currentDepth + 1, results);
		hChild = treeCtrl.GetNextSiblingItem(hChild);
	}
}
std::vector<HTREEITEM> GetNodesAtDepth(CTreeCtrlEx& treeCtrl, int depth)
{
	std::vector<HTREEITEM> results;

	// 从根节点开始遍历
	HTREEITEM hRoot = treeCtrl.GetRootItem();
	while (hRoot != NULL)
	{
		TraverseNodesAtDepth(treeCtrl, hRoot, depth, 0, results);
		hRoot = treeCtrl.GetNextSiblingItem(hRoot);
	}

	return results;
}

HTREEITEM FindNodeAtDepth(CTreeCtrlEx& treeCtrl, const CString& name, int depth)
{
	std::vector<HTREEITEM> nodes = GetNodesAtDepth(treeCtrl, depth);

	for (HTREEITEM item : nodes)
	{
		if (treeCtrl.GetItemText(item) == name)
		{
			return item;
		}
	}

	return NULL;
}

void GetAllDescendantsRecursive(CTreeCtrlEx& tree, HTREEITEM hParent, std::vector<HTREEITEM>& results)
{
	HTREEITEM hChild = tree.GetChildItem(hParent);
	while (hChild != nullptr)
	{
		results.push_back(hChild); // 添加当前子节点

		// 递归获取子节点的后代
		GetAllDescendantsRecursive(tree, hChild, results);

		hChild = tree.GetNextSiblingItem(hChild);
	}
}

HTREEITEM OnGetRootNode(CTreeCtrlEx& treeCtrl, HTREEITEM hItem)
{
	if (hItem == nullptr)
		return nullptr;

	// 用于存储父节点路径的容器
	std::vector<HTREEITEM> parentPath;

	// 向上遍历所有父节点，直到根节点
	HTREEITEM hParent = treeCtrl.GetParentItem(hItem);
	while (hParent != nullptr)
	{
		parentPath.push_back(hItem); // 记录当前节点
		hItem = hParent;          // 向上移动
		hParent = treeCtrl.GetParentItem(hItem);  // 继续找父节点
	}
	parentPath.push_back(hItem); // 记录根节点

	// 如果路径中节点数少于2，说明没有倒数第二个父节点（比如只有根节点或根节点的直接子节点）
	if (parentPath.size() < 2)
		return nullptr;

	// 返回倒数第二个节点
	return parentPath[parentPath.size() - 2];
}

// 钢筋组合并... 实际作用是 钢筋 加入 组
void MoveTreeNode()
{
	if (!ReinDataFun::getCCLicense(L"钢筋 加入组"))
		return;

	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	TempDlg->MergeTreeGroupNode();
}

void AddRebarToGroup()//测试树节点移动
{
	if (!ReinDataFun::getCCLicense(L"添加钢筋到组"))
		return;

	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	//TempDlg->m_tree.TreeNodeMerging();
	vector<HTREEITEM> nodes = TempDlg->GetTreeSelectNode();
	if (nodes.size() != 1)
	{
		AfxMessageBox(_T("请在模型树中选择一个需要加入的钢筋组."));
		return;
	}
	uint64_t groupIdx = TempDlg->GetTreeNodeRebarGroupId(nodes.front());
	if (groupIdx == 0)
	{
		AfxMessageBox(_T("选中的钢筋组id无效，请检查."));
		return;
	}

	vector<BPEntityId> vecEntityIds;
	size_t count = BPSelectionSetManager::getInstance().getCount();
	for (size_t i = 0; i < count; i++)
	{
		BPEntityPtr lpEntity = BPSelectionSetManager::getInstance().getEntityByIndex(i);
		if (!lpEntity || !lpEntity->isValid())
		{
			continue;
		}
		vecEntityIds.push_back(lpEntity->getEntityId());
	}

	RebarGroupManager::GetInstance()->AppendRebarGroupEntityList(groupIdx, vecEntityIds);
}

void SplitTreeNode()
{
	if (!ReinDataFun::getCCLicense(L"钢筋组拆分"))
		return;

	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	//TempDlg->m_tree.TreeNodeSplitting();
	vector<HTREEITEM> nodes = TempDlg->GetTreeSelectNode();
	if (nodes.size() != 1)
	{
		AfxMessageBox(_T("请在模型树中选择一个钢筋组."));
		return;
	}
	uint64_t groupIdx = TempDlg->GetTreeNodeRebarGroupId(nodes.front());
	if (groupIdx == 0)
	{
		AfxMessageBox(_T("选中的钢筋组id无效，请检查."));
		return;
	}
	if (!RebarGroupManager::GetInstance()->HasGroupChildren(groupIdx))
	{
		AfxMessageBox(_T("无法拆分不包含子节点的钢筋组."));
		return;
	}

	TempDlg->SplitTreeGroupNode(nodes.front());
}

void ShowReinBodyTree()
{
	if (!ReinDataFun::getCCLicense(L"显示钢筋管理树"))
		return;

	ReinBodyTreeDlg::initDockComponent();
}

// ReinBodyTreeDlg 消息处理程序
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(L"initDockComponent", &ReinBodyTreeDlg::initDockComponent);
BPToolsManager::registerFun(_T("MoveTreeNode"), &MoveTreeNode);
BPToolsManager::registerFun(_T("SplitTreeNode"), &SplitTreeNode);
BPToolsManager::registerFun(_T("AddRebarToGroup"), &AddRebarToGroup);
BPToolsManager::registerFun(_T("ShowReinBodyTree"), &ShowReinBodyTree);
AutoDoRegisterFunctionsEnd






