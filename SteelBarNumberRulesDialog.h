#pragma once

/** @class
 *  @brief   钢筋编号规则
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/9/30
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include "afxdialogex.h"
#include "Data.h"
// SteelBarNumberRulesDialog 对话框
#define IDC_DYNAMIC_CLOSE_BASE 10000
#define IDC_DYNAMIC_CLOSE_MAX 11000
#define IDC_DYNAMIC_CTRL_BASE 10000  // 起始ID
#define IDC_DYNAMIC_CTRLA_BASE 10500  // 起始ID

static UINT nNextCloseID = IDC_DYNAMIC_CTRL_BASE;
static UINT nNextCtrlID = IDC_DYNAMIC_CTRLA_BASE;

class SteelBarNumberRulesDialog : public CDialogEx
{
DECLARE_DYNAMIC(SteelBarNumberRulesDialog)

public:
	static SteelBarNumberRulesDialog* Instance;
	static SteelBarNumberRulesDialog* GetInstance();

	SteelBarNumberRulesDialog(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~SteelBarNumberRulesDialog();
	vector <RebarRuleItem> vecRebarRuleItems;

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_REIN_NUMBER_RULES };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	CList<CWnd*> m_ctrlList;// 存储控件指针
	std::map<UINT, CWnd*> m_ctrlAssociationMap1; // 关联映射表1
	std::map<UINT, CWnd*> m_ctrlAssociationMap2; // 关联映射表2
	CComboBox m_cmbPriority1;
	CComboBox m_cmbPriority2;
	CComboBox m_cmbNumberingRules;
	CStatic m_staPreview;
	CButton m_rdbBottomTop;
	CButton m_chkSort;
	CStatic m_staticBasic1;
	CStatic m_staticBasic2;
	CListCtrl m_lstView;
	int m_newCtrlright1;
	int m_newCtrlbottom1;
	int m_newCtrlright2;
	int m_newCtrlbottom2;
	int m_nSelectedRadioID;//标识编号顺序按钮

	DECLARE_MESSAGE_MAP()

protected:
	afx_msg BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	//加载表格数据
	void LoadNumberingFormatToList(const std::vector<NumberingFormat>& vecNumberingFormat);
	//新建按钮
	void NewButton(int x, int y, CString name, int itype);
	//初始化表头
	void InitListHeader();
	//删除
	void DeleteSelectedItems();
	void OnCbnSelchangeComboRnrSetPriori();
	void OnCloseDynamicCtrl();
	virtual BOOL OnInitDialog();
	//加载编号规则方案
	void LoadNumberingRules(CString rulename);
	//加载排序优先级设置
	void SortingPriority(RebarRuleItem ruleitem);
	//设置编号顺序
	void SetNumeralOrder();
	//加载编号顺序
	void LoadNumeralOrder();
	//字符拼接
	CString  CharacterVoncatenation(vector< NumberingFormat>& vecNumberingFormat);
	//查找EXample值
	CString FindExampleByType(const CString& strType, vector< NumberingFormat>& vecNumberingFormat);
	//初始化模版
	void InitData();

	//删除方案
	afx_msg void OnBnClickedButtonRnrDelete();
	//新建方案
	afx_msg void OnBnClickedButtonRnrNew();
	//保存方案
	afx_msg void OnBnClickedButton3ReinForSet();
	//预览
	afx_msg void OnBnClickedButtonRnrPreview();
	void AddListItem(int nIndex, LPCTSTR lpszType, LPCTSTR lpszContent, LPCTSTR lpszExample);
	//删除
	afx_msg void OnBnClickedButtonDeleteExecl();
	//新增
	afx_msg void OnBnClickedButtonRnrAdd();
	//重置序号1
	afx_msg void OnBnClickedButtonRnrReset1();
	//新增序号1
	afx_msg void OnBnClickedButtonRnrAdd1();
	//重置序号2
	afx_msg void OnBnClickedButtonRnrReset2();
	//重置序号2
	afx_msg void OnBnClickedButtonRnrAdd2();
	//确认
	afx_msg void OnBnClickedOk();
	//取消
	afx_msg void OnBnClickedCancel();
	//编号规则方案
	afx_msg void OnCbnSelchangeComboRnrNumberRuleScheme();
	//配筋体内排序
	afx_msg void OnBnClickedRadioRnrSort();
public:
	afx_msg void OnBnClickedRadioRnrBottomToTop();
	afx_msg void OnBnClickedCheckRnrSort();
	afx_msg void OnBnClickedRadioRnrLeftToRight();
	afx_msg void OnBnClickedRadioRnrTopToBottom();
};
