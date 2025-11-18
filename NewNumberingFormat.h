#pragma once

/** @class
 *  @brief   新增属性
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/9/30
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include "afxdialogex.h"

class NewNumberingFormat : public CDialogEx
{
	DECLARE_DYNAMIC(NewNumberingFormat)

public:
	NewNumberingFormat(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~NewNumberingFormat();
	// 成员变量用于返回数据
	CString m_strMainCategory;  // 主分类（数字/文本/符号）
	CString m_strSubCategory;  // 子项选择
	CString m_strEdit;         // 编辑框内容

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_NEW_NUMBER_FORMAT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
		// 控件变量
	CComboBox m_cmbMainCategory;
	CComboBox m_cmbSubCategory;
	CEdit m_editInput;

	CStringArray m_arrMainCategories;
	std::map<CString, vector<CString>> m_mapSubItems;

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedOk();
	void UpdateSubCategoryDropdown();
	void InitializeDropdownData();
	afx_msg void OnCbnSelchangeComboNumText();
};
