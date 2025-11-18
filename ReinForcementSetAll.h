#pragma once

/** @class
 *  @brief   配筋设置(全局)
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/9/30
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include "afxdialogex.h"
#include"Data.h"
#include "ReinRorcementSetDialog.h"


// ReinForcementSetAll 对话框

class ReinForcementSetAll : public CDialogEx
{
	DECLARE_DYNAMIC(ReinForcementSetAll)

public:
	ReinForcementSetAll(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~ReinForcementSetAll();
	void InitializationData(RebarBasic Data, vector<SteelbarData> &barData);//初始化界面
	void LoadData(CString text);//加载数据;


// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = REIN_FOR_SET_ALL };
#endif

protected:
	CListCtrl m_listCtrl1;//表格1
	CListCtrl m_listCtrl2;//表格2
	CComboBox m_combox1;
	CComboBox m_combox2;
	CComboBox m_combox3;
	CEdit m_edit1;
	CEdit m_edit2;
	CStatic m_grade;

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	//初始化表头
	void InitListHeader(int key);
	//是否隐藏控件
	void ControlHide(bool isHide);

	afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);

	DECLARE_MESSAGE_MAP()
private:
	virtual BOOL OnInitDialog();
	BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnHeaderBeginTrack(NMHDR* pNMHDR, LRESULT* pResult);
	void OnLvnItemchangedList1reinForSetAll(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnCbnSelchangeCombo1reinForSetAll();//设计标准
	afx_msg void OnCbnSelchangeCombo2reinForSetAll();//抗震等级
	afx_msg void OnCbnSelchangeCombo3reinForSetAll();//取整长度
};
