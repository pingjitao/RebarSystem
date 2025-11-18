#pragma once

/** @class
 *  @brief   配筋设置(复杂体)
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/9/30
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include "afxdialogex.h"
#include "ReinRorcementSetDialog.h"
// ReinForcementSetComBody 复杂体

class ReinForcementSetComBody : public CDialogEx
{
	DECLARE_DYNAMIC(ReinForcementSetComBody)

public:
	ReinForcementSetComBody(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~ReinForcementSetComBody();
	//初始化数据
	void InitializationData(RebarBasic Data);
	//设置保护层厚度
	void SetMaskant();
	//整数类型判断 
	//void DigitalJudgment(double num);

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = REIN_FOR_SET_COM_BODY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	CComboBox m_combox1;
	CComboBox m_combox2;
	CComboBox m_combox3;
	CEdit m_edit1;
	CEdit m_edit2;
	CEdit m_edit3;
	int key = false;
	DECLARE_MESSAGE_MAP()
public:
	//环境等级
	afx_msg void OnCbnSelchangeCombo1reinForSetComBody();
	//混泥土强度等级
	afx_msg void OnCbnSelchangeCombo2reinForSetComBody();
	//设计年限
	afx_msg void OnCbnSelchangeCombo3reinForSetComBody();
	//拦截回车键
	afx_msg BOOL PreTranslateMessage(MSG* pMsg);
	void OnEnChangeEdit1reinForSetComBody();
};
