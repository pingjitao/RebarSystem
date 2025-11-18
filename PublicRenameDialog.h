#pragma once

#include "afxdialogex.h"
// PublicRenameDialog 对话框

class PublicRenameDialog : public CDialogEx
{
	DECLARE_DYNAMIC(PublicRenameDialog)

public:
	PublicRenameDialog(CWnd* pParent = nullptr);   // 标准构造函数
	//设置编辑框和标签名
	PublicRenameDialog(CString dlgname, CString attributename, CWnd* pParent = nullptr);
	virtual ~PublicRenameDialog();
	void SetDefaultValue(LPCTSTR val) { m_InputName = val; }
	CString GetInputValue() { return m_InputName; }
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_PUBILIC_RENAME };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	 CStatic m_lblAttribute;
	 CEdit m_txtEdit;
	 CString m_InputName;//输入值
	 CString m_strDlgName;//窗口名称
	 CString m_strAttributeName;//属性名称
	
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	virtual BOOL OnInitDialog();
};
