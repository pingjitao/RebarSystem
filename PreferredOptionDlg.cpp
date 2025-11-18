// PreferredOptionDlg.cpp: 实现文件
//

#include "pch.h"
#include "PreferredOptionDlg.h"
#include "afxdialogex.h"


// PreferredOptionDlg 对话框

IMPLEMENT_DYNAMIC(PreferredOptionDlg, CDialogEx)

//初始化单例
PreferredOptionDlg* PreferredOptionDlg::_PreferredOptionDlgPtr = nullptr;

PreferredOptionDlg::PreferredOptionDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_PRFEEREDOPTION, pParent)
{

}

PreferredOptionDlg::~PreferredOptionDlg()
{
}

//初始化数据
BOOL PreferredOptionDlg::OnInitDialog()
{
	//声明初始化
	CDialogEx::OnInitDialog();
	
	//页面标题设置
	m_TabControl.InsertItem(0, _T("显示设置"));
	m_TabControl.InsertItem(1, _T("操作设置"));

	// 2. 创建子对话框
	CRect rc;
	m_TabControl.GetClientRect(&rc);
	m_TabControl.AdjustRect(FALSE, &rc); // 去掉 Tab 本身占的区域

	DisplaySetting = new DisplaySettingDlg; //显示设置界面
	DisplaySetting->Create(IDD_DLG_DISPLAYSETTING, &m_TabControl); //（宏为显示设置界面的宏）
	DisplaySetting->MoveWindow(&rc);

	OperationSetting = new OperationSettingDlg; //操作设置界面
	OperationSetting->Create(IDD_DLG_OPERATIONSETTING, &m_TabControl); //（宏为操作设置界面的宏）
	OperationSetting->MoveWindow(&rc);
	

	//记录当前显示页签的下标
	ChoosePageIndex = 0;

	return TRUE;
}

void PreferredOptionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_OPTION_TABCONTROL, m_TabControl);
	DDX_Control(pDX, IDC_BTN_OPTION_RIGHT, btn_right);
	DDX_Control(pDX, IDC_BTN_OPTION_QUITE, btn_quite);
	DDX_Control(pDX, IDC_BTN_OPTION_APPLY, btn_apply);
}

//单例模式
PreferredOptionDlg* PreferredOptionDlg::getInstance()
{
	if (_PreferredOptionDlgPtr == NULL)
	{
		_PreferredOptionDlgPtr = new PreferredOptionDlg();
		PBBimModuleResourceOverride resOverride;
		_PreferredOptionDlgPtr->Create(IDD_DLG_PRFEEREDOPTION, NULL); // pParentWnd通常是主窗口或父窗口的指针
	}

	_PreferredOptionDlgPtr->CenterWindow(); //居中显示
	return _PreferredOptionDlgPtr;
}

void PreferredOptionDlg::ShowOperationSet()
{
	m_TabControl.SetCurSel(1);  // 切换到第二个页签
	DisplaySetting->ShowWindow(SW_HIDE);
	OperationSetting->ShowWindow(SW_SHOW); 
}

//页签点击事件
void PreferredOptionDlg::OnTcnSelchangeOptionTabcontrol(NMHDR* pNMHDR, LRESULT* pResult)
{
	// TODO: 在此添加控件通知处理程序代码
	//auto* pSel = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	int nNewSel = m_TabControl.GetCurSel();   // 得到被选中的页签索引
		//获取界面大小
		CRect rc;
		m_TabControl.GetClientRect(&rc);
		m_TabControl.AdjustRect(FALSE, &rc); // 去掉 Tab 本身占的区域
		//进入switch语句（编写界面切换逻辑）
		/*有多少个页签就写多少个逻辑*/
		switch (nNewSel)
		{
		case 0: //显示设置子界面
		{
			DisplaySetting->ShowWindow(SW_SHOW);
			OperationSetting->ShowWindow(SW_HIDE);
			//覆盖选中的页签
			this->ChoosePageIndex = nNewSel;
		}
		break;
		case 1: //操作设置子界面
		{
			DisplaySetting->ShowWindow(SW_HIDE);
			OperationSetting->ShowWindow(SW_SHOW);
			//覆盖选中的页签
			this->ChoosePageIndex = nNewSel;
		}
		break;
		default:
		{
			DisplaySetting->ShowWindow(SW_SHOW);
			OperationSetting->ShowWindow(SW_HIDE);
			//覆盖选中的页签
			this->ChoosePageIndex = nNewSel;
			break;
		}
		
	}
	*pResult = 0;
}

//取消按钮点集事件
void PreferredOptionDlg::OnBnClickedBtnOptionQuite()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialog::OnOK();
}


BEGIN_MESSAGE_MAP(PreferredOptionDlg, CDialogEx)
	ON_NOTIFY(TCN_SELCHANGE, IDC_OPTION_TABCONTROL, &PreferredOptionDlg::OnTcnSelchangeOptionTabcontrol)
	ON_BN_CLICKED(IDC_BTN_OPTION_QUITE, &PreferredOptionDlg::OnBnClickedBtnOptionQuite)
END_MESSAGE_MAP()




//显示优选项界面
void ShowPreferredOptionPanel()
{
	if (!ReinDataFun::getCCLicense(L"优选项"))
		return;

	//显示界面
	PreferredOptionDlg::getInstance()->ShowWindow(SW_SHOW);
}
void OperationSetting()//操作设置
{
	if (!ReinDataFun::getCCLicense(L"操作设置"))
		return;
	//显示界面
	PreferredOptionDlg::getInstance()->ShowOperationSet();
	PreferredOptionDlg::getInstance()->ShowWindow(SW_SHOW);

}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun("ShowPreferredOptionPanel", &ShowPreferredOptionPanel);
BPToolsManager::registerFun("OperationSetting", &OperationSetting);
AutoDoRegisterFunctionsEnd
