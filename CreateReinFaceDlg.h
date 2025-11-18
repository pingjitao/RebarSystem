#pragma once
#include "resource.h"
#include "afxdialogex.h"
#include "ReinDataFun.h"
// CreateReinFaceDlg 对话框

class CreateReinFaceDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CreateReinFaceDlg)

public:
	CreateReinFaceDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CreateReinFaceDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_CREATEREINFACE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

public:
	static CreateReinFaceDlg* _CommonComponentPtr;//单例
	static CreateReinFaceDlg* getInstance();

public:
	 CString m_strFaceName;
	 CString m_strGroupName;
	 int m_eCreateType;
	 double m_dOffset;
public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnSelchangeComboCreateFun();
};
