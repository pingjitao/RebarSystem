#pragma once

/** @class
 *  @brief   自动编号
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
#include "ReinDataFun.h"

// AutomaticDumberDialog 对话框
static SortStrategy m_sortStrategy;  // 当前排序策略
class AutomaticDumberDialog : public CDialogEx
{
	DECLARE_DYNAMIC(AutomaticDumberDialog)

public:
	static AutomaticDumberDialog* instance;
	static AutomaticDumberDialog* GetInstance();
	// 标准构造函数
	AutomaticDumberDialog(CWnd* pParent = nullptr);
	virtual ~AutomaticDumberDialog();
	//方案集
	vector <RebarRuleItem> m_vecRebarRuleItems;
	//存储组数据
	vector< ReinDataFun::ReinGroupData*> vecTbdpLineRebarGroup;
	bool isLoad = false;
	//加载下拉框数据
	void LoadAllData();

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_AUTOMATIC_NUMBER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	CComboBox m_cmbSolutionConfiguration;
	CEdit m_txtStartNumber;
	CEdit m_txtNumberingStep;
	CButton m_chkNumber;
	CStatic m_lblPreview;
	using GroupKey = std::tuple<CString, double, int>;
	// （类型+直径+等级）组合计数器
	std::map<GroupKey, int> m_diameterGradeCounter;
	// 主编号对应的长度→字母映射
	std::map<int, std::map<double, char>> m_lengthSubNumberMap;

	//重复数据检测
	std::unordered_map<uint64_t, ReinDataFun::ReinGroupData*> mapTbdpLineRebarGroup;
	bool m_isFirstCall = true; // 记录是否是第一次调用
	int totalRebars = 0; // 全局计数器

	DECLARE_MESSAGE_MAP()
	bool ischecked;//编号不覆盖是否被选中  
	//给所选钢筋编号
	void SetRebarOrder();
	//钢筋排序
	static bool SortRebar(const ReinDataFun::ReinGroupData* a, const ReinDataFun::ReinGroupData* b);
	//分配子编号
	char AssignSubNumber();
	//钢筋编号
	void SerialNumber(vector< ReinDataFun::ReinGroupData*>& vecTbdpLineRebar);
	// 为单根钢筋分配编号
	void assignNumber(ReinDataFun::ReinGroupData& rebar, BPProjectP pProject, int startNum, int interval);

protected:
	//自动编号
	afx_msg void OnBnClickedButtonAutoNum();
	//方案配置
	afx_msg void OnCbnSelchangeComboAutoNum();
	//初始化
	virtual BOOL OnInitDialog();
	//编号不覆盖
	afx_msg void OnBnClickedCheckAutoNum();
	double CalculateGraphicsLength(uint64_t ReberGroupID);
};
