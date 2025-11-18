#pragma once
#include "resource.h"
#include "afxdialogex.h"
#include "ReinforcementBody.h"
// CreatereinBodyDlg 创建配筋体弹出对话框
class CreatereinBodyDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CreatereinBodyDlg)

public:
	CreatereinBodyDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CreatereinBodyDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_CREATEREINBODY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

public:
	CString m_strName;
	CString m_strBodyType;
	//CString m_strBodyGrade;
	BPEntityId m_nEntityID;
	BPProjectP m_pProject;
	BPModelBaseP m_ptrModel;

	CString m_strStandardNumber;//标准编号
	CString m_strConcreteGrade;//混泥土强度等级
	CString m_strSeismicLevel;//抗震等级
	CString m_strEnvLevel;//环境等级
	CString m_strProtectiveLayer;//保护层厚度
public:
	afx_msg void OnBnClickedOk();
};
