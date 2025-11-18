#pragma once
#include "resource.h"
#include "afxdialogex.h"
#include "ReinDataFun.h"

/*-------------------------------------------------- CuttingOutDlg 对话框 --------------------------------------------------*/
class CuttingOutDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CuttingOutDlg)

public:
	CuttingOutDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CuttingOutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_CUTTINGOUT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

public:
	static CuttingOutDlg* _CuttingOutDlgPtr;//单例
	static CuttingOutDlg* getInstance();

public:
	int m_eCuttingType = 0;//裁剪模式
	double m_dCuttingLength = 0;//裁剪长度
	BOOL m_bIsSaveBend = 0;//保留锚固段
	BOOL m_bIsSeparateRebar = 0;//分割钢筋
	int m_nSaveOption = 0;  // 0=保留起点段, 1=保留终点段
	BOOL m_bIsIntervalsCutting = 0;//间隔裁剪
	BOOL m_bIsFromSecond = 0;//从第二根开始

public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnCbnSelchangeComboCuttingOutType();
	afx_msg void OnBnClickedCheckIntervalsRebar();
	afx_msg void OnBnClickedCheckIntervalsCuttingout();
};

/*-------------------------------------------------- LinkSettingDlg 对话框 --------------------------------------------------*/
class LinkSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(LinkSettingDlg)

public:
	LinkSettingDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~LinkSettingDlg();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_LINK_SETTING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

public:
	static LinkSettingDlg* _LinkSettingDlgPtr;//单例
	static LinkSettingDlg* getInstance();
	double m_dLapRatio;//搭接比例

public:
	afx_msg void OnBnClickedOk();
};


void CuttingOutByPoint();
void CuttingOutByLine();
void CuttingOutByDistance();
void LinkRebar();