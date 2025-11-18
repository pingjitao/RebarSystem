#pragma once
#include "resource.h"
#include "afxdialogex.h"

/*------------------------------- GenericFaceLayoutRebarDlg(通用配筋面)对话框 -------------------------------*/

class GenericFaceLayoutRebarDlg : public CDialogEx
{
	DECLARE_DYNAMIC(GenericFaceLayoutRebarDlg)

public:
	GenericFaceLayoutRebarDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~GenericFaceLayoutRebarDlg();

	static GenericFaceLayoutRebarDlg* _GenericFaceDlgPtr;//单例
	static GenericFaceLayoutRebarDlg* getInstance();
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_GENERIC_REBAR_FACE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
public:
	CListCtrl m_ListCtrlTemplate;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnDeleteTemplate();
	afx_msg void OnLvnItemchangedListTemplata(NMHDR* pNMHDR, LRESULT* pResult);
};

/*------------------------------- TemplateRename(通用配筋面)对话框 -------------------------------*/
class TemplateRenameDlg : public CDialogEx
{
	DECLARE_DYNAMIC(TemplateRenameDlg)

public:
	TemplateRenameDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~TemplateRenameDlg();

	
	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_TEMPLATE_RENAME };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

public:
	CString m_strTemplateReName;
	CString GetInputText() { return m_strTemplateReName; }
};