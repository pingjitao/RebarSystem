#pragma once
#include "pch.h"
#include "Resource.h"
#include "afxdialogex.h"
#include <afxcolorbutton.h>
// ReinGroupPropertyDlg 对话框

class ReinGroupPropertyDlg : public CDialogEx
{
	DECLARE_DYNAMIC(ReinGroupPropertyDlg)

public:
	ReinGroupPropertyDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~ReinGroupPropertyDlg();

	virtual BOOL OnInitDialog();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_REIN_GROUP_PROPERTY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

public:
	CString m_strNameRG;
	CString m_strPrefixRG;
	int m_eReinTypeRG;
	CString m_strReinBodyRG;
	int m_eReinGradeRG;
	double m_dReinRadiusRG;
	double m_dReinBuckingRG;
	GePoint3d m_ColorRG;
	double  m_dStartOffsetRG;
	double m_dEndOffsetRG;
	double m_dFaceOffsetRG;
	int  m_eCreateTypeRG;
	int m_nReinNumRG;
	double  m_dGEOffsetRG;
	CString m_strGroupOffsetRG;
	CMFCColorButton m_btnColor;
public:
	static ReinGroupPropertyDlg* RGPDlgPtr;
	static ReinGroupPropertyDlg* getInstance();

	DECLARE_MESSAGE_MAP()
};
