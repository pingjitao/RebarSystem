// ReinGroupPropertyDlg.cpp: 实现文件
//

#include "pch.h"
#include "ReinGroupPropertyDlg.h"
#include "afxdialogex.h"


// ReinGroupPropertyDlg 对话框

IMPLEMENT_DYNAMIC(ReinGroupPropertyDlg, CDialogEx)
ReinGroupPropertyDlg* ReinGroupPropertyDlg::RGPDlgPtr = NULL;
ReinGroupPropertyDlg::ReinGroupPropertyDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_REIN_GROUP_PROPERTY, pParent)
{
	m_strNameRG = _T("");
	m_strPrefixRG = _T("");
	m_eReinTypeRG = 0;
	m_strReinBodyRG = _T("");
	m_eReinGradeRG = 0;
	m_dReinRadiusRG = 0.0;
	m_dReinBuckingRG = 0.0;
	GePoint3d m_ColorRG = GePoint3d::create(0, 0, 0);
	m_dStartOffsetRG = 0.0;
	m_dEndOffsetRG = 0.0;
	m_dFaceOffsetRG = 0.0;
	m_eCreateTypeRG = 0;
	m_nReinNumRG = 0;
	m_dGEOffsetRG = 0.0;
	m_strGroupOffsetRG = _T("");
}

ReinGroupPropertyDlg::~ReinGroupPropertyDlg()
{
}

BOOL ReinGroupPropertyDlg::OnInitDialog()
{
	CComboBox* pComboReinTypeRG = (CComboBox*)GetDlgItem(IDC_COMBO_RG_REINTYPE);
	pComboReinTypeRG->AddString(_T("直筋"));
	pComboReinTypeRG->AddString(_T("箍筋"));
	pComboReinTypeRG->SetCurSel(1);

	CComboBox* pComboReinGradeRG = (CComboBox*)GetDlgItem(IDC_COMBO_RG_REINGRADE);
	pComboReinGradeRG->AddString(_T("HPB300"));
	pComboReinGradeRG->AddString(_T("HPB400"));
	pComboReinGradeRG->AddString(_T("HPB500"));
	pComboReinGradeRG->SetCurSel(0);

	CComboBox* pComboCreateTypeRG = (CComboBox*)GetDlgItem(IDC_COMBO_RG_CREATETYPE);
	pComboCreateTypeRG->AddString(_T("按固定间距平均分布"));
	pComboCreateTypeRG->AddString(_T("按钢筋数量平均分布"));
	pComboCreateTypeRG->AddString(_T("按精确间距布置"));
	pComboCreateTypeRG->SetCurSel(0);

	return true;
}

void ReinGroupPropertyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_RG_NAME, m_strNameRG);
	DDX_Text(pDX, IDC_EDIT_RG_PREFIX, m_strPrefixRG);
	DDX_CBIndex(pDX, IDC_COMBO_RG_REINTYPE, m_eReinTypeRG);
	DDX_Text(pDX, IDC_EDIT_RG_REINBODY, m_strReinBodyRG);
	DDX_CBIndex(pDX, IDC_COMBO_RG_REINGRADE, m_eReinGradeRG);
	DDX_Text(pDX, IDC_EDIT_RG_RADIUS, m_dReinRadiusRG);
	DDX_Text(pDX, IDC_EDIT_RG_BUCKLINGRADIUS, m_dReinBuckingRG);
	DDX_Text(pDX, IDC_EDIT_RG_STARTOFFSET, m_dStartOffsetRG);
	DDX_Text(pDX, IDC_EDIT_RG_ENDOFFSET, m_dEndOffsetRG);
	DDX_Text(pDX, IDC_EDIT_RG_FACEOFFSET, m_dFaceOffsetRG);
	DDX_CBIndex(pDX, IDC_COMBO_RG_CREATETYPE, m_eCreateTypeRG);
	DDX_Text(pDX, IDC_EDIT_RG_REINNUM, m_nReinNumRG);
	DDX_Text(pDX, IDC_EDIT_RG_GDOFFSET, m_dGEOffsetRG);
	DDX_Text(pDX, IDC_EDIT_RG_GROUPOFFSET, m_strGroupOffsetRG);
	DDX_Control(pDX, IDC_BTN_RG_COLOR, m_btnColor);
}

ReinGroupPropertyDlg* ReinGroupPropertyDlg::getInstance()
{
	if (RGPDlgPtr == NULL)
	{
		RGPDlgPtr = new ReinGroupPropertyDlg();
		RGPDlgPtr->Create(IDD_DLG_REIN_GROUP_PROPERTY);
		RGPDlgPtr->m_btnColor.EnableOtherButton(_T("更多颜色..."));
	}
	return RGPDlgPtr;
}




BEGIN_MESSAGE_MAP(ReinGroupPropertyDlg, CDialogEx)
END_MESSAGE_MAP()


// ReinGroupPropertyDlg 消息处理程序
