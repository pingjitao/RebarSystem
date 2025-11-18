// PublicRenameDialog.cpp: 实现文件
//

#include "pch.h"
#include "PublicRenameDialog.h"
#include "afxdialogex.h"


// PublicRenameDialog 对话框

IMPLEMENT_DYNAMIC(PublicRenameDialog, CDialogEx)

PublicRenameDialog::PublicRenameDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_PUBILIC_RENAME, pParent)
{

}

PublicRenameDialog::PublicRenameDialog(CString dlgname, CString attributename, CWnd* pParent)
    : CDialogEx(IDD_DIALOG_PUBILIC_RENAME, pParent)
    , m_strDlgName(dlgname)
    , m_strAttributeName(attributename)
{
}

PublicRenameDialog::~PublicRenameDialog()
{
}

void PublicRenameDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_STATIC_IDD_DIALOG_PUBILIC_RENAME, m_lblAttribute);
    DDX_Control(pDX, IDC_EDIT_PUBILIC_RENAME, m_txtEdit);
}

BEGIN_MESSAGE_MAP(PublicRenameDialog, CDialogEx)
	ON_BN_CLICKED(IDOK, &PublicRenameDialog::OnBnClickedOk)
END_MESSAGE_MAP()

void PublicRenameDialog::OnBnClickedOk()
{
    UpdateData(TRUE);
    m_txtEdit.GetWindowTextW(m_InputName);
    if (m_InputName == L"")
    {
        AfxMessageBox(L"名称不能为空!");
        return;
    }
	CDialogEx::OnOK();
}

BOOL PublicRenameDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();


    // 确保窗口有效
    if (!GetSafeHwnd()) return FALSE;

    // 设置对话框标题
    if (!m_strDlgName.IsEmpty())
    {
        SetWindowText(m_strDlgName);
    }

    // 确保控件已关联
    if (m_lblAttribute.GetSafeHwnd())
    {
        if (!m_strAttributeName.IsEmpty())
        {
            m_lblAttribute.SetWindowText(m_strAttributeName);
        }
    }
    else
    {
        TRACE(_T("警告: 标签控件未正确关联\n"));
    }

    if (!m_InputName.IsEmpty())
    {
        m_txtEdit.SetWindowText(m_InputName);
    }

	return TRUE; 
}

void testPublicRenameDialog()
{
    PublicRenameDialog dlg(_T("输入"), _T("属性"));
    dlg.DoModal();
}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("testPublicRenameDialog"), &testPublicRenameDialog);
AutoDoRegisterFunctionsEnd