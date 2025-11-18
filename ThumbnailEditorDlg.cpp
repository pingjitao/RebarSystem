// ThumbnailEditorDlg.cpp: 实现文件
//

#include "pch.h"
#include "ThumbnailEditorDlg.h"
#include "afxdialogex.h"

#include "ThumbnailManager.h"
#include "ThumbnailView.h"
#include "PublicRenameDialog.h"

#include "ThumbnailRebarProps.h"


// ThumbnailEditorDlg 对话框

IMPLEMENT_DYNAMIC(ThumbnailEditorDlg, CDialogEx)

ThumbnailEditorDlg::ThumbnailEditorDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_THUMBNAIL_EDITOR, pParent)
{
	m_nCurrentPointIndex = -1;
	m_hRightClickItem = nullptr;
}

ThumbnailEditorDlg::~ThumbnailEditorDlg()
{
}

void ThumbnailEditorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_SEARCH, m_ctrlEditSearch);
	DDX_Control(pDX, IDC_TREE_THUMBNAIL, m_ctrlTreeThumbnail);
	DDX_Control(pDX, IDC_COMBO_POINT_H_POSITION, m_ctrlPointHorPosition);
	DDX_Control(pDX, IDC_EDIT_POINT_H_VALUE, m_ctrlPointHorValue);
	DDX_Control(pDX, IDC_COMBO_POINT_H_UNIT, m_ctrlPointHorUnit);
	DDX_Control(pDX, IDC_COMBO_POINT_V_POSITION, m_ctrlPointVecPosition);
	DDX_Control(pDX, IDC_EDIT_POINT_V_VALUE, m_ctrlPointVecValue);
	DDX_Control(pDX, IDC_COMBO_POINT_V_UNIT, m_ctrlPointVecUnit);
	DDX_Control(pDX, IDC_EDIT_THUMBNAIL_DESCRIPTION, m_ctrlThumbnailDescription);
}


BEGIN_MESSAGE_MAP(ThumbnailEditorDlg, CDialogEx)
	ON_WM_CLOSE()
	ON_NOTIFY(TVN_ITEMCHANGED, IDC_TREE_THUMBNAIL, &ThumbnailEditorDlg::OnTvnItemChangedTreeThumbnail)
	
	ON_MESSAGE(WM_THUMBNAIL_POINT_CHANGE, &ThumbnailEditorDlg::OnThumnnalilPointSelectionChange)
	ON_MESSAGE(WM_THUMBNAIL_POINT_MOVING, &ThumbnailEditorDlg::OnThumnnalilPointSelectionMoving)
	
	ON_CBN_SELCHANGE(IDC_COMBO_POINT_H_POSITION, &ThumbnailEditorDlg::OnCbnSelchangeComboPointHPosition)
	ON_CBN_SELCHANGE(IDC_COMBO_POINT_V_POSITION, &ThumbnailEditorDlg::OnCbnSelchangeComboPointVPosition)
	ON_CBN_SELCHANGE(IDC_COMBO_POINT_H_UNIT, &ThumbnailEditorDlg::OnCbnSelchangeComboPointHUnit)
	ON_CBN_SELCHANGE(IDC_COMBO_POINT_V_UNIT, &ThumbnailEditorDlg::OnCbnSelchangeComboPointVUnit)
	ON_EN_KILLFOCUS(IDC_EDIT_POINT_H_VALUE, &ThumbnailEditorDlg::OnEnKillfocusEditPointHValue)
	ON_EN_KILLFOCUS(IDC_EDIT_POINT_V_VALUE, &ThumbnailEditorDlg::OnEnKillfocusEditPointVValue)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, &ThumbnailEditorDlg::OnBnClickedButtonApply)
	ON_BN_CLICKED(IDC_BUTTON_SEARCH, &ThumbnailEditorDlg::OnBnClickedButtonSearch)
	ON_BN_CLICKED(IDC_BUTTON_REBAR_PROPS, &ThumbnailEditorDlg::OnBnClickedButtonRebarProps)
	ON_EN_KILLFOCUS(IDC_EDIT_THUMBNAIL_DESCRIPTION, &ThumbnailEditorDlg::OnEnKillfocusEditThumbnailDescription)
	ON_NOTIFY(NM_RCLICK, IDC_TREE_THUMBNAIL, &ThumbnailEditorDlg::OnNMRClickTreeThumbnail)

	ON_COMMAND_RANGE(MENU_COMMAND_RANGE_BEGIN, MENU_COMMAND_RANGE_END, &ThumbnailEditorDlg::OnPopupMenuItemClicked)
	ON_COMMAND_RANGE(MENU_MOVE_GROUP_IDX_BASE, MENU_MOVE_GROUP_IDX_END, &ThumbnailEditorDlg::OnPopupMenuMoveGroupClicked)
END_MESSAGE_MAP()


// ThumbnailEditorDlg 消息处理程序

// 获取选择的曲线加入简图库
ThumbnailEditorDlg* g_lpThumbnailEditorDlg = nullptr;

void OpenThumbnailEditor()
{
	xlog("command: OpenThumbnailEditor");
#if 1
	ThumbnailEditorDlg dlg;
	dlg.DoModal();

#else

	int nViewIndex = BPUIFrameWorkUtil::getActiveViewIndex();

	if (g_lpThumbnailEditorDlg == nullptr)
	{
		g_lpThumbnailEditorDlg = new ThumbnailEditorDlg();
		if (!g_lpThumbnailEditorDlg->Create(IDD_DIALOG_THUMBNAIL_EDITOR, BPUIFrameWorkUtil::getView(nViewIndex)))
		{
			DWORD err = GetLastError();
			xlog("Create failed with error: %d", err);

			delete g_lpThumbnailEditorDlg;
			g_lpThumbnailEditorDlg = nullptr;
			return;
		}
	}

	g_lpThumbnailEditorDlg->ShowWindow(SW_SHOW);
#endif
}


BOOL ThumbnailEditorDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	CRect rect;
	GetDlgItem(IDC_STATIC_THUMBNAIL_DRAW_AREA)->GetWindowRect(&rect);
	ScreenToClient(&rect); // 转换为对话框客户区坐标

	// 用该rect创建自绘控件
	m_ctrlThumbnailDrawArea.Create(rect, this, IDC_CUSTOM_THUMBNAIL_VIEW);

	// 隐藏原占位控件
	GetDlgItem(IDC_STATIC_THUMBNAIL_DRAW_AREA)->ShowWindow(SW_HIDE);

	// 初始化控件树
	m_ctrlTreeThumbnail.SetItemHeight(60);
	
	CreateThumbnailTree();

	//
	m_ctrlPointHorPosition.InsertString(0, _T("左边距"));
	m_ctrlPointHorPosition.InsertString(1, _T("右边距"));

	m_ctrlPointVecPosition.InsertString(0, _T("上边距"));
	m_ctrlPointVecPosition.InsertString(1, _T("下边距"));

	m_ctrlPointHorUnit.InsertString(0, _T("固定值(mm)"));
	m_ctrlPointHorUnit.InsertString(1, _T("千分数(‰)"));
	
	m_ctrlPointVecUnit.InsertString(0, _T("固定值(mm)"));
	m_ctrlPointVecUnit.InsertString(1, _T("千分数(‰)"));


	m_ctrlPointHorValue;
	m_ctrlPointVecValue;

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 异常: OCX 属性页应返回 FALSE
}

void ThumbnailEditorDlg::CreateThumbnailTree()
{
	m_ctrlTreeThumbnail.DeleteAllItems();

	const vector<XThumbnailGroup>& vecGroupList = ThumbnailManager::GetInstance()->GetThumbnailGroupList();

	for (auto& group : vecGroupList)
	{
		HTREEITEM hGroup = m_ctrlTreeThumbnail.InsertItem(group.description, TVI_ROOT, TVI_LAST);
		m_ctrlTreeThumbnail.SetItemData(hGroup, group.idx);

		for (auto& x : group.thumbnails)
		{
			HTREEITEM hThumb = m_ctrlTreeThumbnail.InsertItem(_T(""), hGroup);
			m_ctrlTreeThumbnail.SetItemData(hThumb, (DWORD_PTR)x.idx);
		}

		m_ctrlTreeThumbnail.Expand(hGroup, TVE_EXPAND);
	}
}

void ThumbnailEditorDlg::OnTvnItemChangedTreeThumbnail(NMHDR* pNMHDR, LRESULT* pResult)
{
	NMTVITEMCHANGE* pNMTVItemChange = reinterpret_cast<NMTVITEMCHANGE*>(pNMHDR);

	// TODO: 在此添加控件通知处理程序代码
	if (pNMTVItemChange->hItem == nullptr)
	{
		return;
	}

	DWORD_PTR itemData = m_ctrlTreeThumbnail.GetItemData(pNMTVItemChange->hItem);
	if (itemData == 0)
	{
		// 点击了文件夹.
		return;
	}

	const XThumbnail* lpThumbnail = ThumbnailManager::GetInstance()->GetThumbnail(itemData);

	if (lpThumbnail == nullptr)
	{
		return;
	}

	xlog("thumbnail idx: %d, find idx: %d", itemData, lpThumbnail->idx);
	
	m_ctrlThumbnailDrawArea.SetThumbnail(lpThumbnail);

	m_ctrlThumbnailDescription.SetWindowText(lpThumbnail->description);

	*pResult = 0;
}

LRESULT ThumbnailEditorDlg::OnThumnnalilPointSelectionChange(WPARAM wParam, LPARAM lParam)
{
	m_nCurrentPointIndex = lParam;

	DisplayThumbnailPointParam();

	return 0;
}

LRESULT ThumbnailEditorDlg::OnThumnnalilPointSelectionMoving(WPARAM wParam, LPARAM lParam)
{
	m_nCurrentPointIndex = lParam;

	const XTHUMBNAIL::XPoint* point = m_ctrlThumbnailDrawArea.GetPoint(m_nCurrentPointIndex);
	if (point != nullptr)
	{
		CString str;
		str.Format(_T("%d"), point->x);
		m_ctrlPointHorValue.SetWindowText(str);
		str.Format(_T("%d"), point->y);
		m_ctrlPointVecValue.SetWindowText(str);
	}

	return 0;
}

void ThumbnailEditorDlg::DisplayThumbnailPointParam()
{
	const XTHUMBNAIL::XPoint *point = m_ctrlThumbnailDrawArea.GetPoint(m_nCurrentPointIndex);

	if (point == nullptr)
	{
		m_ctrlPointHorPosition.EnableWindow(0);
		m_ctrlPointVecPosition.EnableWindow(0);

		m_ctrlPointHorValue.EnableWindow(0);
		m_ctrlPointVecValue.EnableWindow(0);

		m_ctrlPointHorUnit.EnableWindow(0);
		m_ctrlPointVecUnit.EnableWindow(0);

		return;
	}

	m_ctrlPointHorPosition.EnableWindow(1);
	m_ctrlPointVecPosition.EnableWindow(1);

	m_ctrlPointHorValue.EnableWindow(1);
	m_ctrlPointVecValue.EnableWindow(1);

	m_ctrlPointHorUnit.EnableWindow(1);
	m_ctrlPointVecUnit.EnableWindow(1);

	

	// 定位方式 0.就是正向 。1 就是反向.
	m_ctrlPointHorPosition.SetCurSel((point->position >> XTHUMBNAIL::XAXIS::horizontal) & 0x01);
	m_ctrlPointVecPosition.SetCurSel((point->position >> XTHUMBNAIL::XAXIS::vertical) & 0x01);

	m_ctrlPointHorUnit.SetCurSel((point->unit >> XTHUMBNAIL::XAXIS::horizontal) & 0x01);
	m_ctrlPointVecUnit.SetCurSel((point->unit >> XTHUMBNAIL::XAXIS::vertical) & 0x01);

	CString str;
	str.Format(_T("%d"), point->x);
	m_ctrlPointHorValue.SetWindowText(str);
	str.Format(_T("%d"), point->y);
	m_ctrlPointVecValue.SetWindowText(str);
}

void ThumbnailEditorDlg::UpdateThumbnailPointParam()
{
	uint8_t position = 0, unit = 0;
	if (m_ctrlPointHorPosition.GetCurSel() > 0)
	{
		position |= (0x01 << XTHUMBNAIL::XAXIS::horizontal);
	}
	if (m_ctrlPointVecPosition.GetCurSel() > 0)
	{
		position |= (0x01 << XTHUMBNAIL::XAXIS::vertical);
	}
	if (m_ctrlPointHorUnit.GetCurSel() > 0)
	{
		unit |= (0x01 << XTHUMBNAIL::XAXIS::horizontal);
	}
	if (m_ctrlPointVecUnit.GetCurSel() > 0)
	{
		unit |= (0x01 << XTHUMBNAIL::XAXIS::vertical);
	}

	// 更新计算方式 并重新填入当前计算方式下的数值.
	int32_t x = 0, y = 0;
	m_ctrlThumbnailDrawArea.SetPointParameter(x, y, m_nCurrentPointIndex, position, unit);

	CString str;
	str.Format(_T("%d"), x);
	m_ctrlPointHorValue.SetWindowText(str);

	str.Format(_T("%d"), y);
	m_ctrlPointVecValue.SetWindowText(str);
}

void ThumbnailEditorDlg::SaveThumbnailParameter()
{
	HTREEITEM hItem = m_ctrlTreeThumbnail.GetSelectedItem();
	if (hItem == nullptr)
	{
		return;
	}
	XThumbnailId thumbnailId = (XThumbnailId)m_ctrlTreeThumbnail.GetItemData(hItem);
	if (!IsThumbnailId(thumbnailId))
	{
		return;
	}

	vector<XTHUMBNAIL::XPoint>& points = m_ctrlThumbnailDrawArea.GetPoints();
	LPCTSTR lpDescription = m_ctrlThumbnailDrawArea.GetDescription();
	
	if (!ThumbnailManager::GetInstance()->SetThumbnail(thumbnailId, points, lpDescription))
	{
		AfxMessageBox(_T("简图保存失败!"));
		return;
	}

	// 更新树。
	m_ctrlTreeThumbnail.Invalidate();

	// 更新 简图库 显示.
	ThumbnailView::RefreshView();
}

void ThumbnailEditorDlg::OnCbnSelchangeComboPointHPosition()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateThumbnailPointParam();
}


void ThumbnailEditorDlg::OnCbnSelchangeComboPointVPosition()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateThumbnailPointParam();
}


void ThumbnailEditorDlg::OnCbnSelchangeComboPointHUnit()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateThumbnailPointParam();
}


void ThumbnailEditorDlg::OnCbnSelchangeComboPointVUnit()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateThumbnailPointParam();
}


void ThumbnailEditorDlg::OnEnKillfocusEditPointHValue()
{
	CString str;
	m_ctrlPointHorValue.GetWindowText(str);
	m_ctrlThumbnailDrawArea.SetPointNormalValue(_ttoi(str), XTHUMBNAIL::XAXIS::horizontal);
}


void ThumbnailEditorDlg::OnEnKillfocusEditPointVValue()
{
	CString str;
	m_ctrlPointVecValue.GetWindowText(str);
	m_ctrlThumbnailDrawArea.SetPointNormalValue(_ttoi(str), XTHUMBNAIL::XAXIS::vertical);
}


void ThumbnailEditorDlg::OnBnClickedButtonApply()
{
	// TODO: 在此添加控件通知处理程序代码
	SaveThumbnailParameter();
}


void ThumbnailEditorDlg::OnEnKillfocusEditThumbnailDescription()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strDescription;
	m_ctrlThumbnailDescription.GetWindowText(strDescription);

	XThumbnailId idx = m_ctrlTreeThumbnail.GetItemData(m_ctrlTreeThumbnail.GetSelectedItem());
	if (!IsThumbnailId(idx))
	{
		// 点击了文件夹.
		return;
	}

	vector<XPoint> empty;
	ThumbnailManager::GetInstance()->SetThumbnail(idx, empty, strDescription.GetString());

	m_ctrlTreeThumbnail.Invalidate();
}


void ThumbnailEditorDlg::OnBnClickedButtonSearch()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strText;
	m_ctrlEditSearch.GetWindowText(strText);

	const XThumbnailId code = _ttoi(strText);

	// 遍历所有组节点
	HTREEITEM hGroupItem = m_ctrlTreeThumbnail.GetRootItem();
	while (hGroupItem)
	{
		// 遍历当前组的所有子节点（缩略图节点）
		HTREEITEM hThumbItem = m_ctrlTreeThumbnail.GetChildItem(hGroupItem);
		while (hThumbItem)
		{
			if (code == m_ctrlTreeThumbnail.GetItemData(hThumbItem))
			{
				m_ctrlTreeThumbnail.Expand(hGroupItem, TVE_EXPAND);
				m_ctrlTreeThumbnail.SelectItem(hThumbItem);

				m_ctrlTreeThumbnail.EnsureVisible(hThumbItem);	// 确保可见..

				m_ctrlTreeThumbnail.SetFocus();

				return;
			}
			hThumbItem = m_ctrlTreeThumbnail.GetNextItem(hThumbItem, TVGN_NEXT);
		}

		hGroupItem = m_ctrlTreeThumbnail.GetNextItem(hGroupItem, TVGN_NEXT);
	}

	CString strMessage;
	strMessage.Format(_T("没有找到代码是[%u]的简图"), code);
	AfxMessageBox(strMessage);
}

void ThumbnailEditorDlg::OnNMRClickTreeThumbnail(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;

	OpenRightClickMenu(*pResult);
}


void ThumbnailEditorDlg::OpenRightClickMenu(LRESULT& result)
{
	// 获取点击位置
	CPoint point;
	GetCursorPos(&point);

	CPoint clientPoint = point;
	m_ctrlTreeThumbnail.ScreenToClient(&clientPoint);
	
	m_hRightClickItem = m_ctrlTreeThumbnail.HitTestEx(clientPoint);
	
	CMenu menu;
	menu.CreatePopupMenu();
	if (m_hRightClickItem != nullptr)
	{
		XThumbnailId idx = m_ctrlTreeThumbnail.GetItemData(m_hRightClickItem);
		if (IsThumbnailId(idx))
		{
			menu.AppendMenu(MF_STRING, MENU_COMMAND_DELETE_THUMB, _T("删除简图"));

			CMenu subMenu;
			subMenu.CreatePopupMenu();
			const vector<XThumbnailGroup>& vecGroup = ThumbnailManager::GetInstance()->GetThumbnailGroupList();
			for (int i=0; i< vecGroup.size(); i++)
			{
				const auto& x = vecGroup[i];
				subMenu.AppendMenu(MF_STRING, (MENU_MOVE_GROUP_IDX_BASE | x.idx), x.description);

			}
			menu.AppendMenu(MF_POPUP, (UINT_PTR)subMenu.m_hMenu, _T("移动至"));
		}
		else
		{
			menu.AppendMenu(MF_STRING, MENU_COMMAND_EDIT_GROUPNAME, _T("修改分组名"));
		}
		// 加入分隔符..
		menu.AppendMenu(MFT_SEPARATOR);
	}
	
	menu.AppendMenu(MF_STRING, MENU_COMMAND_CREATE_GROUP, _T("创建组"));
	
	menu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, point.x, point.y, this);

	result = 1;
}

void ThumbnailEditorDlg::OnPopupMenuItemClicked(UINT nID)
{
	if (MENU_COMMAND_CREATE_GROUP == nID)
	{
		PublicRenameDialog dlg;
		if (dlg.DoModal() != IDOK)
		{
			return;
		}
		CString strName = dlg.GetInputValue();
		XThumbGrpId idx = ThumbnailManager::GetInstance()->AddThumbnailGroup(strName);
		if (idx == 0)
		{
			AfxMessageBox(_T("创建简图组失败！"));
			return;
		}

		HTREEITEM hGroup = m_ctrlTreeThumbnail.InsertItem(strName, TVI_ROOT, TVI_LAST);
		m_ctrlTreeThumbnail.SetItemData(hGroup, 0);
	}
	else if (MENU_COMMAND_DELETE_THUMB == nID)
	{
		if (m_hRightClickItem == nullptr)
		{
			return;
		}

		if (AfxMessageBox(_T("是否确认删除该简图"), MB_YESNO | MB_ICONQUESTION) != IDYES)
		{
			return;
		}
		XTHUMBNAIL::XThumbnailId idx = (XTHUMBNAIL::XThumbnailId)m_ctrlTreeThumbnail.GetItemData(m_hRightClickItem);
		
		if (!ThumbnailManager::GetInstance()->RemoveThumbnail(idx))
		{
			AfxMessageBox(_T("删除简图失败."));
			return;
		}

		m_ctrlTreeThumbnail.DeleteItem(m_hRightClickItem);
		m_hRightClickItem = nullptr;
	}
	else if (MENU_COMMAND_EDIT_GROUPNAME == nID)
	{
		if (m_hRightClickItem == nullptr)
		{
			return;
		}
		XTHUMBNAIL::XThumbGrpId idx = (XTHUMBNAIL::XThumbGrpId)m_ctrlTreeThumbnail.GetItemData(m_hRightClickItem);
		if (!IsThumbGrpId(idx))
		{
			// 无效。或者时默认组？？
			return;
		}

		XThumbnailGroup* lpGroup = ThumbnailManager::GetInstance()->GetThumbnailGroup(idx);
		if (lpGroup == nullptr)
		{
			return;
		}
		PublicRenameDialog dlg;
		dlg.SetDefaultValue(lpGroup->description);

		if (dlg.DoModal() != IDOK)
		{
			return;
		}
		lpGroup->description = dlg.GetInputValue();

		// 跟新树节点...
		m_ctrlTreeThumbnail.SetItemText(m_hRightClickItem, lpGroup->description);
	}
	else
	{
		xlog("未知的右键菜单选项, %u", nID);
	}
}

void ThumbnailEditorDlg::OnPopupMenuMoveGroupClicked(UINT nID)
{
	// 获取呗移动的 简图。。。
	XTHUMBNAIL::XThumbnailId thumbIdx = (XTHUMBNAIL::XThumbnailId)m_ctrlTreeThumbnail.GetItemData(m_hRightClickItem);

	// 更改简图到新的组。
	if (nID < MENU_MOVE_GROUP_IDX_BASE)
	{
		return;
	}
	XThumbGrpId groupIdx = nID & 0XFF;

	if (!ThumbnailManager::GetInstance()->MoveThumbnailToGroup(thumbIdx, groupIdx))
	{
		AfxMessageBox(_T("移动简图到新的分组失败."));
	}

	CreateThumbnailTree();
}

void ThumbnailEditorDlg::OnBnClickedButtonRebarProps()
{
	HTREEITEM hItem = m_ctrlTreeThumbnail.GetSelectedItem();
	if (hItem == nullptr)
	{
		return;
	}
	XThumbnailId thumbnailId = (XThumbnailId)m_ctrlTreeThumbnail.GetItemData(hItem);
	if (!IsThumbnailId(thumbnailId))
	{
		return;
	}

	// TODO: 在此添加控件通知处理程序代码
	ThumbnailRebarProps dialog(thumbnailId);
	dialog.DoModal();
}

BOOL ThumbnailEditorDlg::DestroyWindow()
{
	ThumbnailView::RefreshView();

	return CDialogEx::DestroyWindow();
}



// BIMBase 命令注册...
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("OpenThumbnailEditor"), &OpenThumbnailEditor);
BPToolsManager::registerFun(_T("@Editor"), &OpenThumbnailEditor);	// 临时使用。方便记忆
AutoDoRegisterFunctionsEnd



