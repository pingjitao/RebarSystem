// OperationSettingDlg.cpp: 实现文件
//

#include "pch.h"
#include "OperationSettingDlg.h"
#include "afxdialogex.h"


// OperationSettingDlg 对话框

IMPLEMENT_DYNAMIC(OperationSettingDlg, CDialogEx)

OperationSettingDlg::OperationSettingDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_OPERATIONSETTING, pParent)
{

}

OperationSettingDlg::~OperationSettingDlg()
{
}

//初始化数据
BOOL OperationSettingDlg::OnInitDialog()
{
	//声明初始化
	CDialogEx::OnInitDialog();


	return true;
}

void OperationSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(OperationSettingDlg, CDialogEx)
END_MESSAGE_MAP()


// OperationSettingDlg 消息处理程序
