#pragma once
/** @class
 *  @brief   显示设置界面(优选项界面的子页面）
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/8/26
 *  ------------------------------------------------------------
 *  @note:  -
 */

// DisplaySettingDlg 对话框
#include "resource.h"
#include "afxdialogex.h"
#include <afxcolorbutton.h>

class DisplaySettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(DisplaySettingDlg)

public:
	DisplaySettingDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~DisplaySettingDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_DISPLAYSETTING };
#endif

protected:
	//初始化数据
	virtual BOOL OnInitDialog();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

public:
	CMFCColorButton m_color_choosePanel; //选中边颜色控件
	CMFCColorButton m_color_HchoosePanel; //候选边颜色控件
	CMFCColorButton m_color_chooseSide; //选中边颜色控件
	CMFCColorButton m_color_HchooseSide; //候选边颜色控件
	CComboBox m_combox_rebarMZshow; //钢筋默认显示下拉框控件
};
