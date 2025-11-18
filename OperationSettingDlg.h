#pragma once

/** @class
 *  @brief   操作设置界面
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
// OperationSettingDlg 对话框

class OperationSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(OperationSettingDlg)

public:
	OperationSettingDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~OperationSettingDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_OPERATIONSETTING };
#endif

protected:
	//初始化数据
	virtual BOOL OnInitDialog();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
};
