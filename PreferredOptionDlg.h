#pragma once
/** @class
 *  @brief   优选项界面
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/8/26
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include "resource.h"
#include "afxdialogex.h"
#include "DisplaySettingDlg.h" //显示设置界面
#include "OperationSettingDlg.h" //操作设置界面

class PreferredOptionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(PreferredOptionDlg)

public:
	PreferredOptionDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~PreferredOptionDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_PRFEEREDOPTION };
#endif

protected:
	//初始化数据
	virtual BOOL OnInitDialog();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:
	static PreferredOptionDlg* _PreferredOptionDlgPtr;//单例
	static PreferredOptionDlg* getInstance();

private:
	CTabCtrl m_TabControl; //tab控件
	CButton btn_right; //确认按钮
	CButton btn_quite; //取消按钮
	CButton btn_apply; //应用按钮
	//子页面控件
	//显示设置
	DisplaySettingDlg* DisplaySetting;
	//操作设置
	OperationSettingDlg* OperationSetting;
	CDialogEx* m_pPage;
	//记录当前选中的页签下标
	int ChoosePageIndex;

public:
	//显示操作设置页面
	void  ShowOperationSet();
	//页签点击事件
	afx_msg void OnTcnSelchangeOptionTabcontrol(NMHDR* pNMHDR, LRESULT* pResult);
	//取消按钮点集事件
	afx_msg void OnBnClickedBtnOptionQuite();
};
