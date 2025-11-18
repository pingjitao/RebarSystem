// ReinForcementSetComBody.cpp: 实现文件
//

#include "pch.h"
#include "ReinForcementSetComBody.h"
#include "afxdialogex.h"


// ReinForcementSetComBody 对话框

IMPLEMENT_DYNAMIC(ReinForcementSetComBody, CDialogEx)

ReinForcementSetComBody::ReinForcementSetComBody(CWnd* pParent /*=nullptr*/)
	: CDialogEx(REIN_FOR_SET_COM_BODY, pParent)
{

}

ReinForcementSetComBody::~ReinForcementSetComBody()
{
}

void ReinForcementSetComBody::InitializationData(RebarBasic Data)
{
	// 第一个下拉框选项（环境等级）
	for (auto envLevel : Data.envLevels)
	{
		m_combox1.AddString(CA2W(envLevel.level.c_str()));
	}
	m_combox1.SetCurSel(0); // 设置第一个选项为默认选择

	// 第二个下拉框选项（混泥土强度等级等级）
	for (auto concreteGrade : Data.concreteGrades)
	{
		m_combox2.AddString(CA2W(concreteGrade.grade.c_str()));
	}
	m_combox2.SetCurSel(0);

	// 第三个下拉框选项（设计年限）
	m_combox3.Clear();
	m_combox3.AddString(L"50年");
	m_combox3.AddString(L"100年");
	m_combox3.SetCurSel(0);
	SetMaskant();
}

void ReinForcementSetComBody::SetMaskant()
{
	CString strText1, strText2, strText3;
	m_combox1.GetWindowText(strText1);  
	m_combox2.GetWindowText(strText2);
	m_combox3.GetWindowText(strText3);
	int str_num = ReinRorcementSetDialog::getInstance()->getMinProtectiveLayerToOtherData(strText1, strText2, strText3);
	CString strValue;
	strValue.Format(_T("%d"), str_num);
	m_edit1.SetWindowTextW(strValue);
}

void ReinForcementSetComBody::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO1REIN_FOR_SET_COM_BODY, m_combox1);
	DDX_Control(pDX, IDC_COMBO2REIN_FOR_SET_COM_BODY, m_combox2); 
	DDX_Control(pDX, IDC_COMBO3REIN_FOR_SET_COM_BODY, m_combox3);
	DDX_Control(pDX, IDC_EDIT1REIN_FOR_SET_COM_BODY, m_edit1);
	DDX_Control(pDX, IDC_EDIT2REIN_FOR_SET_COM_BODY, m_edit2);
	DDX_Control(pDX, IDC_EDIT3REIN_FOR_SET_COM_BODY, m_edit3);
}

BEGIN_MESSAGE_MAP(ReinForcementSetComBody, CDialogEx)
	ON_WM_GETDLGCODE()
	ON_CBN_SELCHANGE(IDC_COMBO1REIN_FOR_SET_COM_BODY, &ReinForcementSetComBody::OnCbnSelchangeCombo1reinForSetComBody)
	ON_CBN_SELCHANGE(IDC_COMBO2REIN_FOR_SET_COM_BODY, &ReinForcementSetComBody::OnCbnSelchangeCombo2reinForSetComBody)
	ON_CBN_SELCHANGE(IDC_COMBO3REIN_FOR_SET_COM_BODY, &ReinForcementSetComBody::OnCbnSelchangeCombo3reinForSetComBody)
	ON_EN_KILLFOCUS(IDC_EDIT1REIN_FOR_SET_COM_BODY, &ReinForcementSetComBody::OnEnChangeEdit1reinForSetComBody)
END_MESSAGE_MAP()


// ReinForcementSetComBody 消息处理程序


void ReinForcementSetComBody::OnCbnSelchangeCombo1reinForSetComBody()
{
	CString strText;
	m_combox1.GetWindowText(strText);
	m_combox3.ResetContent();  // 清空所有选项
	m_combox3.AddString(L"50年");
	if (strText == L"一类环境")
	{
		m_combox3.AddString(L"100年");
	}
	m_combox3.SetCurSel(0);  // 自动选中第一个选项
	SetMaskant();
}

void ReinForcementSetComBody::OnCbnSelchangeCombo2reinForSetComBody()
{
	SetMaskant();
}

void ReinForcementSetComBody::OnCbnSelchangeCombo3reinForSetComBody()
{
	SetMaskant();
}

BOOL ReinForcementSetComBody::PreTranslateMessage(MSG* pMsg)
{
	// 拦截回车键按下消息
	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
	{
		MessageBeep(MB_ICONEXCLAMATION);
		return TRUE; // 拦截消息，阻止默认行为
	}
	return CDialog::PreTranslateMessage(pMsg);
}

void ReinForcementSetComBody::OnEnChangeEdit1reinForSetComBody()
{
	CString str_text;
	m_edit1.GetWindowTextW(str_text);
	int number = _ttoi(str_text);
	CString strText1, strText2, strText3;
	m_combox1.GetWindowText(strText1);
	m_combox2.GetWindowText(strText2);
	m_combox3.GetWindowText(strText3);
	int min_num = ReinRorcementSetDialog::getInstance()->getMinProtectiveLayerToOtherData(strText1, strText2, strText3);
	if (number < min_num)
	{
		CString strMessage;
		strMessage.Format(_T("最小保护层厚度不能小于%d"), min_num);
		AfxMessageBox(strMessage);
		SetMaskant();
	}
}
