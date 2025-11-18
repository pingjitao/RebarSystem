// DisplaySettingDlg.cpp: 实现文件
//

#include "pch.h"
#include "DisplaySettingDlg.h"
#include "afxdialogex.h"


// DisplaySettingDlg 对话框

IMPLEMENT_DYNAMIC(DisplaySettingDlg, CDialogEx)

DisplaySettingDlg::DisplaySettingDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_DISPLAYSETTING, pParent)
{

}

DisplaySettingDlg::~DisplaySettingDlg()
{
}

//初始化数据
BOOL DisplaySettingDlg::OnInitDialog()
{
	//声明初始化
	CDialogEx::OnInitDialog();

	//下拉框数据填充
	m_combox_rebarMZshow.InsertString(0,L"实体显示");
	m_combox_rebarMZshow.InsertString(1, L"线框显示");
	//默认“实体显示”
	m_combox_rebarMZshow.SetCurSel(0);

	//默认颜色选择
	m_color_choosePanel.SetColor(RGB(0, 0, 255));  //选中面默认显示蓝色
	m_color_HchoosePanel.SetColor(RGB(255, 0, 0));  //候选面默认显示红色
	m_color_chooseSide.SetColor(RGB(255, 128, 0));  //选中边默认显示橙色
	m_color_HchooseSide.SetColor(RGB(128, 0, 128));  //候选边默认显示紫色

	//m_color_choosePanel.DlgDirSelectComboBox(L"紫色", 13);


	return true;
}

void DisplaySettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DPS_COLORBTN_CHOOSEPANEL, m_color_choosePanel);
	DDX_Control(pDX, IDC_DPS_COLORBTN_HCHOOSEPANEL, m_color_HchoosePanel);
	DDX_Control(pDX, IDC_DPS_COLORBTN_CHOOSESIDE, m_color_chooseSide);
	DDX_Control(pDX, IDC_DPS_COLORBTN_HCHOOSESIDE, m_color_HchooseSide);
	DDX_Control(pDX, IDC_DPS_COMBO_REBARSHOW, m_combox_rebarMZshow);
}


BEGIN_MESSAGE_MAP(DisplaySettingDlg, CDialogEx)
END_MESSAGE_MAP()


// DisplaySettingDlg 消息处理程序
