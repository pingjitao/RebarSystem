#pragma once
// CreatereinBodyDlg.cpp: 实现文件
//

#include "pch.h"
#include "afxdialogex.h"
#include "CreatereinBodyDlg.h"
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"
#include "ReinRorcementSetDialog.h"
#include "RebarGroupManager.h"

using namespace ReinDataFun;
// CreatereinBodyDlg 对话框

IMPLEMENT_DYNAMIC(CreatereinBodyDlg, CDialogEx)

CreatereinBodyDlg::CreatereinBodyDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_CREATEREINBODY, pParent)
{
}

CreatereinBodyDlg::~CreatereinBodyDlg()
{
}

void CreatereinBodyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL CreatereinBodyDlg::OnInitDialog()
{
	CenterWindow(this);
	CComboBox* rgstype = (CComboBox*)GetDlgItem(IDC_COMBO_RGS_TYPE);
	rgstype->AddString(_T("复杂配筋体"));
	rgstype->SetCurSel(0);
	GetDlgItem(IDC_EDIT_NAME)->SetWindowText(_T("配筋体1#"));
	//混泥土等级
	CComboBox* RGSGrade = (CComboBox*)GetDlgItem(IDC_COMBO_RGS_GRADE);
	ReinRorcementSetDialog* pop = ReinRorcementSetDialog::getInstance();
	for (auto rgslevel : pop->m_SteelbarData.concreteGrades)
	{
		RGSGrade->AddString(CA2W(rgslevel.grade.c_str()));
	}
	CString str_ConcreteGrade = pop->GetConcreteGrades();
	int indexConcreteGrade = RGSGrade->FindStringExact(-1, str_ConcreteGrade);

	if (indexConcreteGrade != CB_ERR)
	{
		RGSGrade->SetCurSel(indexConcreteGrade);
	}
	else
	{
		RGSGrade->SetCurSel(0);
	}
	//环境等级
	CComboBox* HjGrade = (CComboBox*)GetDlgItem(IDC_REINBODY_HJGRADE);
	for (auto seismiclevel : pop->m_SteelbarData.envLevels)
	{
		HjGrade->AddString(CA2W(seismiclevel.level.c_str()));
	}
	CString str_EnvLevel = pop->GetEnvLevels();
	int indexEnvLevel = HjGrade->FindStringExact(-1, str_EnvLevel);

	if (indexEnvLevel != CB_ERR)
	{
		HjGrade->SetCurSel(indexEnvLevel);
	}
	else
	{
		HjGrade->SetCurSel(0);
	}
	//抗震等级
	CComboBox* KzGrade = (CComboBox*)GetDlgItem(IDC_REINBODY_KZGRADE);
	for (auto Kzlevel : pop->m_SteelbarData.seismicLevels)
	{
		KzGrade->AddString(CA2W(Kzlevel.level.c_str()));
	}
	CString str_SeismicLevel = pop->GetSeismicLevels();
	int indexSeismicLevel = KzGrade->FindStringExact(-1, str_SeismicLevel);

	if (indexSeismicLevel != CB_ERR)
	{
		KzGrade->SetCurSel(indexSeismicLevel);
	}
	else
	{
		KzGrade->SetCurSel(0);
	}
	GetDlgItem(IDC_REINBODY_PROTECTIVELAYER)->SetWindowText(pop->GetProtectiveLayer());
	return true;
}

BEGIN_MESSAGE_MAP(CreatereinBodyDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CreatereinBodyDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CreatereinBodyDlg 消息处理程序


void CreatereinBodyDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	m_strStandardNumber = ReinRorcementSetDialog::getInstance()->GetStandardNumber();
	CComboBox* bodyType = (CComboBox*)GetDlgItem(IDC_COMBO_RGS_TYPE);
	bodyType->GetWindowText(m_strBodyType);
	CComboBox* envlevel = (CComboBox*)GetDlgItem(IDC_REINBODY_HJGRADE);
	envlevel->GetWindowText(m_strEnvLevel);
	CComboBox* seismiclevel = (CComboBox*)GetDlgItem(IDC_REINBODY_KZGRADE);
	seismiclevel->GetWindowText(m_strSeismicLevel);

	GetDlgItem(IDC_REINBODY_PROTECTIVELAYER)->GetWindowText(m_strProtectiveLayer);
	GetDlgItem(IDC_EDIT_NAME)->GetWindowText(m_strName);

	if (m_strBodyType.GetLength() <= 0 || m_strName.GetLength() <= 0)
		return;

	GetDlgItem(IDC_COMBO_RGS_GRADE)->GetWindowText(m_strConcreteGrade);

	//把配筋体节点添加到树上
	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	if (TempDlg == NULL)
		return;
	HTREEITEM hRootItem = TempDlg->m_tree.GetRootItem();
	if (hRootItem == NULL)
		return ; // 如果树为空，直接返回
	
    // 获取根节点的第一个子节点
	HTREEITEM hChildItem = TempDlg->m_tree.GetChildItem(hRootItem);

	// 遍历所有同级子节点
	while (hChildItem != NULL)
	{
		CString strText = TempDlg->m_tree.GetItemText(hChildItem);
		if (strText == m_strName)
		{
			AfxMessageBox(L"配筋体名重复！");
			return;
		}
		//移动到下一个同级子节点
		hChildItem = TempDlg->m_tree.GetNextSiblingItem(hChildItem);
	}

	if (RebarGroupManager::GetInstance()->CreateBodyNodeRoot(m_nEntityID) == 0)
	{
		AfxMessageBox(L"创建配筋体根节点失败！");
		return;
	}

	ReinforcementBodyData* TempData = new ReinforcementBodyData;
	TempData->m_bindEntityId = m_nEntityID;
	TempData->m_strName = m_strName;
	TempData->m_strBodyType = m_strBodyType;
	TempData->m_strConcreteGrade = m_strConcreteGrade;
	TempData->m_strStandardNumber = m_strStandardNumber;
	TempData->m_strEnvLevel = m_strEnvLevel;
	TempData->m_strSeismicLevel = m_strSeismicLevel;
	TempData->m_strProtectiveLayer = m_strProtectiveLayer;

	HTREEITEM	BodyItem = TempDlg->AddTreeNode(TempData->m_strBodyType, TempData->m_strName, DWORD_PTR(TempData));
	if (BodyItem != NULL)
	{
		HTREEITEM hChildItem_Face = TempDlg->m_tree.InsertItem(L"配筋面", BodyItem, TVI_FIRST);
		ReinforcementBodyFaceGroupData* TempFaceData = new ReinforcementBodyFaceGroupData();
		TempDlg->m_tree.SetItemData(hChildItem_Face, DWORD_PTR(TempFaceData));

		HTREEITEM hChildItem_Group = TempDlg->m_tree.InsertItem(L"配筋组", BodyItem, TVI_FIRST);
		ReinforcementBodyFaceGroupData* TempGroupData = new ReinforcementBodyFaceGroupData();
		TempDlg->m_tree.SetItemData(hChildItem_Group, DWORD_PTR(TempGroupData));

		if (hChildItem_Face == NULL || hChildItem_Group == NULL)
			return ;
		TempDlg->m_tree.SortChildren(BodyItem);
		TempDlg->m_tree.EnsureVisible(BodyItem);
		TempDlg->m_tree.Expand(BodyItem, TVE_EXPAND);
		TempDlg->m_tree.Invalidate();
	}

	CDialogEx::OnOK();

	//TempDlg->UpdateData();
	//显示右侧悬浮窗口
	BPNewDockContainer* componentDockSplit = ReinBodyTreeDlg::componentDockSplit;//初始化全局dock指针
	componentDockSplit->ShowDockContainer(true);
	componentDockSplit->SetWindowTextW(L"钢筋模型管理器");
}

void createReinBody()
{
	if (!ReinDataFun::getCCLicense(L"创建配筋体"))
		return;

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
		AfxMessageBox(L"请先选中需要创建配筋体的三维实体！");
		return;
	}

	if (RebarGroupManager::GetInstance()->IsReinBodyRootId(ptrEntity->getEntityId()))
	{
		AfxMessageBox(L"配筋体节点已存在!");
		return;
	}

	CreatereinBodyDlg* tempDlg = new CreatereinBodyDlg();
	tempDlg->Create(IDD_DLG_CREATEREINBODY, NULL);
	tempDlg->ShowWindow(SW_SHOW);
	tempDlg->m_pProject = pProject;
	tempDlg->m_ptrModel = ptrModel;
	tempDlg->m_nEntityID = ptrEntity->getEntityId();
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("createReinforcementBody"), &createReinBody);
AutoDoRegisterFunctionsEnd

