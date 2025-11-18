// CreateReinFaceDlg.cpp: 实现文件
//

#include "pch.h"
#include "CreateReinFaceDlg.h"
#include "afxdialogex.h"
#include "ReinBodyTreeDlg.h"
// CreateReinFaceDlg 对话框

IMPLEMENT_DYNAMIC(CreateReinFaceDlg, CDialogEx)
CreateReinFaceDlg* CreateReinFaceDlg::_CommonComponentPtr = nullptr;
using namespace ReinDataFun;
CreateReinFaceDlg::CreateReinFaceDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_CREATEREINFACE, pParent)
{

}

CreateReinFaceDlg::~CreateReinFaceDlg()
{
	if (_CommonComponentPtr != NULL)
	{ 
		delete _CommonComponentPtr;
		_CommonComponentPtr = NULL;
	}
}

void CreateReinFaceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_FACENAME, m_strFaceName);
	DDX_Text(pDX, IDC_COMBO_BELONG_GROUP, m_strGroupName);
	DDX_CBIndex(pDX, IDC_COMBO_CREATE_FUN, m_eCreateType);
	DDX_Text(pDX, IDC_EDIT_OFFSET_DISTANCE, m_dOffset);
	
}

BOOL CreateReinFaceDlg::OnInitDialog()
{
	CenterWindow(this);
	GetDlgItem(IDC_EDIT_FACENAME)->SetWindowText(_T("剖切面1"));

	CComboBox* CreateFun = (CComboBox*)GetDlgItem(IDC_COMBO_CREATE_FUN);
	CreateFun->AddString(_T("面偏移剖切"));
	//CreateFun->AddString(_T("两点剖切"));
	CreateFun->AddString(_T("三点剖切"));
	CreateFun->SetCurSel(0);

	GetDlgItem(IDC_EDIT_OFFSET_DISTANCE)->SetWindowText(_T("0"));

	return true;
}

CreateReinFaceDlg* CreateReinFaceDlg::getInstance()
{
	if (_CommonComponentPtr == NULL)
	{
		_CommonComponentPtr = new CreateReinFaceDlg();

		_CommonComponentPtr->Create(IDD_DLG_CREATEREINFACE, NULL); // pParentWnd通常是主窗口或父窗口的指针
	}
	_CommonComponentPtr->ShowWindow(SW_SHOW);
	_CommonComponentPtr->CenterWindow();
	return _CommonComponentPtr;
}


BEGIN_MESSAGE_MAP(CreateReinFaceDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CreateReinFaceDlg::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_COMBO_CREATE_FUN, &CreateReinFaceDlg::OnSelchangeComboCreateFun)
END_MESSAGE_MAP()


// CreateReinFaceDlg 消息处理程序
void CreateReinFaceDlg::OnBnClickedOk()
{
	PBBimModuleResourceOverride resOverride;
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(TRUE);
	g_eStart_Up = 1;
	BPEntityId bodyID = BPSelectionSetManager::getInstance().getEntityByIndex(0)->getEntityId();
	ReinBodyTreeDlg* dlgPtr = ReinBodyTreeDlg::getInstance();
	HTREEITEM bodyItem = dlgPtr->FindReinBodyTreeNode(bodyID);
	HTREEITEM hChild = dlgPtr->m_tree.GetChildItem(bodyItem);
	HTREEITEM hSelectItem = dlgPtr->m_tree.GetSelectedItem();
	while (hChild != NULL)
	{
		// 处理当前子节点
		CString strText = dlgPtr->m_tree.GetItemText(hChild);
		if (strText == L"配筋面")
		{
			hSelectItem = hChild;
			break;
		}
		hChild = dlgPtr->m_tree.GetNextSiblingItem(hChild);// 获取下一个兄弟节点
	}

	hChild = dlgPtr->m_tree.GetChildItem(hSelectItem);
	while (hChild != NULL)
	{
		// 处理当前子节点
		CString strText = dlgPtr->m_tree.GetItemText(hChild);
		if (strText == m_strGroupName)
		{
			hSelectItem = hChild;
			break;
		}
		hChild = dlgPtr->m_tree.GetNextSiblingItem(hChild);// 获取下一个兄弟节点
	}

	HTREEITEM hGrandItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(hSelectItem));
	
	ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(hGrandItem));

	if (BPSelectionSetManager::getInstance().getCount() != 1 && BPSelectionSetManager::getInstance().getEntityByIndex(0)->getEntityId() != pData->m_bindEntityId)
	{
		AfxMessageBox(L"请选择已选实体对应的配筋面组节点");
		return;
	}
	// 获取所选节点的第一个子节点
	HTREEITEM ChildItem = ReinBodyTreeDlg::getInstance()->m_tree.GetChildItem(hSelectItem);

	CString strFaceName;
	GetDlgItemText(IDC_EDIT_FACENAME, strFaceName);
	// 遍历所有同级子节点
	while (ChildItem != NULL)
	{
		CString strText = ReinBodyTreeDlg::getInstance()->m_tree.GetItemText(ChildItem);
		if (strText == strFaceName)
		{
			AfxMessageBox(L"配筋面名重复！");
			return ;
		}
		//移动到下一个同级子节点
		ChildItem = ReinBodyTreeDlg::getInstance()->m_tree.GetNextSiblingItem(ChildItem);
	}
	if (m_eCreateType == 0)
		BPUserInputManager::exeCommand("layoutReinFace");
	else if (m_eCreateType == 1)
	{
		BPUserInputManager::exeCommand("layoutReinFaceBy3pt");
	}
	CDialogEx::OnOK();
}

void CreateReinFaceDlg::OnSelchangeComboCreateFun()
{
	CComboBox* pCreateFun = (CComboBox*)GetDlgItem(IDC_COMBO_CREATE_FUN);
	if (pCreateFun != NULL)
	{
		int nSel = pCreateFun->GetCurSel(); // 获取当前选择的索引

		// 假设 IDC_EDIT_OFFSET_DISTANCE 是你想要禁用的编辑框控件的资源ID
		CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_OFFSET_DISTANCE);
		if (pEdit != NULL)
		{
			if (nSel == 1) // 如果选择为1，则禁用编辑框
			{
				pEdit->EnableWindow(FALSE);
			}
			else // 否则启用编辑框
			{
				pEdit->EnableWindow(TRUE);
			}
		}
	}
}



void CreateReinFace()
{
	if (!ReinDataFun::getCCLicense(L"创建配筋面"))
		return;

	PBBimModuleResourceOverride resOverride;
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPModelBaseP ptrModel = pProject->getActiveModel();

	BPEntityPtr ptrEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (ptrEntity.isNull() || BPSelectionSetManager::getInstance().getCount() != 1)
	{
		AfxMessageBox(L"请选择单一需要剖切的三维实体！");
		return;
	}

	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	if (TempDlg == NULL)
		return;
	HTREEITEM itemSelect = TempDlg->m_tree.GetSelectedItem();
	int  nLevel = GetTreeNodeLevel(&TempDlg->m_tree, itemSelect);
	CreateReinFaceDlg* tempDlg = CreateReinFaceDlg::getInstance();
	CComboBox* BelongGroup = (CComboBox*)tempDlg->GetDlgItem(IDC_COMBO_BELONG_GROUP);
	BelongGroup->ResetContent();
	vector<CString>vecStr;

	BPEntityId RebarID = BPSelectionSetManager::getInstance().getEntityByIndex(0)->getEntityId();
	ReinBodyTreeDlg* dlgPtr = ReinBodyTreeDlg::getInstance();
	HTREEITEM RebarGroupItem = dlgPtr->FindReinBodyTreeNode(RebarID);
	if (RebarGroupItem == NULL)
	{
		AfxMessageBox(L"当前所选实体还不是配筋体！");
		return;
	}
	HTREEITEM hChild = dlgPtr->m_tree.GetChildItem(RebarGroupItem);
	HTREEITEM hSelectItem = dlgPtr->m_tree.GetChildItem(RebarGroupItem);
	while (hChild != NULL)
	{
		// 处理当前子节点
		CString strText = dlgPtr->m_tree.GetItemText(hChild);
		if (strText == L"配筋面")
		{
			hSelectItem = hChild;
			break;
		}
		hChild = dlgPtr->m_tree.GetNextSiblingItem(hChild);// 获取下一个兄弟节点
	}

	hChild = dlgPtr->m_tree.GetChildItem(hSelectItem);
	while (hChild != NULL)
	{
		// 处理当前子节点
		CString strText = dlgPtr->m_tree.GetItemText(hChild);
		vecStr.push_back(strText);
		hChild = dlgPtr->m_tree.GetNextSiblingItem(hChild);// 获取下一个兄弟节点
	}
	if (vecStr.size() <= 0)
	{
		BPUserInputManager::exeCommand("请先创建配筋面组!");
		return;
	}
	for (auto iter_str : vecStr)
	{
		BelongGroup->AddString(iter_str);
	}
	BelongGroup->SetCurSel(0);
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("CreateReinFace"), &CreateReinFace);
AutoDoRegisterFunctionsEnd


