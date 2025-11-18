#pragma once
#include "resource.h"
#include "afxdialogex.h"
#include "ReinDataFun.h"

/*-------------------------------------------------- LineArrayDlg 对话框 --------------------------------------------------*/
class LineArrayDlg : public CDialogEx
{
	DECLARE_DYNAMIC(LineArrayDlg)

public:
	LineArrayDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~LineArrayDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_LINE_ARRAY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

public:
	int m_nArrayType = 0;
	double m_dOffset = 0.0;
	int m_nPtNum = 0;

public:
	static LineArrayDlg* _LineArrayDlgPtr;//单例
	static LineArrayDlg* getInstance();	
	afx_msg void OnCbnSelchangeArrayTypeCombo();
	afx_msg void OnBnClickedUsingBtn();
};



/*-------------------------------------------------- LoopArrayDlg 对话框 --------------------------------------------------*/
class LoopArrayDlg : public CDialogEx
{
	DECLARE_DYNAMIC(LoopArrayDlg)

public:
	LoopArrayDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~LoopArrayDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_LOOP_ARRAY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:
	int m_nPtNum = 0;

public:
	static LoopArrayDlg* _LoopArrayDlgPtr;//单例
	static LoopArrayDlg* getInstance();
	afx_msg void OnBnClickedOk();
};
