#pragma once

/** @class
 *  @brief   钢筋分色显示
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/9/30
 *  ------------------------------------------------------------
 *  @note:  -
 */

class RebarColorTableDialog : public CDialogEx
{
	DECLARE_DYNAMIC(RebarColorTableDialog)

private:
	static std::unique_ptr<RebarColorTableDialog> instance;
	RebarColorTableDialog(CWnd* pParent = nullptr);   // 标准构造函数

public:
	virtual ~RebarColorTableDialog();
	static RebarColorTableDialog& getInstance()
	{
		if (!instance)
		{
			instance.reset(new RebarColorTableDialog());
			instance->Create(IDD_DIALOG_REBAR_COLOR_TABLE);
			instance->CenterWindow();
		}
		return *instance;
	}
	// 程序退出前调用
	static void destroy()
	{
		instance.reset();
	}

	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_REBAR_COLOR_TABLE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	//点击表格
	afx_msg void OnLvnItemchangedListRebarColorTable(NMHDR* pNMHDR, LRESULT* pResult);
	//点击函数
	afx_msg void OnNMClickListRebarColorTable(NMHDR* pNMHDR, LRESULT* pResult);
	//应用到工程
	afx_msg void OnBnClickedButtonApplytoProject();
	//根据直径和强度查找颜色
	COLORREF FindColorByDiameterAndStrength(const CString& diameter, const CString& strength);
	virtual BOOL OnInitDialog();

private:
	// 钢筋直径数据
	static const int ROW_COUNT = 17;
	CString m_diameterData[ROW_COUNT] =
	{
		_T("6"), _T("8"), _T("10"), _T("12"), _T("14"),
		_T("16"), _T("18"), _T("20"), _T("22"), _T("24"),
		_T("26"), _T("28"), _T("30"), _T("32"), _T("34"),
		_T("36"), _T("38")
	};

	// 钢筋强度等级
	static const int COLUMN_COUNT = 10;
	CString m_columnTitles[COLUMN_COUNT] = {
		_T("强度/直径"), _T("HPB300"), _T("HRB400"), _T("HRB500"),
		_T("HRB600"), _T("HRBF400"), _T("HRBF500"),
		_T("RRB400"), _T("CRB600H"), _T("CRB550")
	};

	// 定义单元格数据结构
	struct CellData
	{
		COLORREF color;      // 单元格背景颜色
		CString diameter;    // 直径数据
		CString strength;    // 强度数据
	};

	CListCtrl m_listCtrl;
	std::map<std::pair<int, int>, CellData> m_cellData;
	COLORREF m_defaultBkColor = RGB(255, 255, 255);
	COLORREF m_defaultTextColor = RGB(0, 0, 0);
	//重复数据检测
	std::unordered_map<uint64_t, GePoint3d> mapRebarColorGroup;
	int m_nRowHeight; // 存储行高值

	void SetRowColor(int row, COLORREF color);
	void SetColumnColor(int col, COLORREF color);
	void SetCellColor(int row, int col, COLORREF color);
	void ResetColors();

	//afx_msg void OnBnClickedSetRowColor();
	//afx_msg void OnBnClickedSetColumnColor();
	//afx_msg void OnBnClickedSetCellColor();
	//afx_msg void OnBnClickedResetColors();
};
std::unique_ptr<RebarColorTableDialog> RebarColorTableDialog::instance = nullptr;
