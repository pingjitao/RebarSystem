#pragma once

/** @class
 *  @brief   钢筋明细表
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/9/30
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include <comdef.h>
#include <OAIdl.h>
#include <ole2.h>

std::map<CString, CString> prefixMap =
{
	{_T("is2D"), _T("BF")},
	{_T("projectNumber"), _T("H")},
	{_T("drawingNumber"), _T("r")},
	{_T("versionNumber"), _T("i")},
	{_T("rebarPositionCode"), _T("p")},
	{_T("singleRebarLength"), _T("l")},
	{_T("rebarQuantity"), _T("n")},
	{_T("singleRebarWeight"), _T("e")},
	{_T("rebarDiameter"), _T("d")},
	{_T("rebarSpecification"), _T("g")},
	{_T("bendDiameter"), _T("s")},
	{_T("rebarLayer"), _T("v")},
	{_T("geometryInfo"), _T("G1")},
	{_T("bendAngle"), _T("w")},
	{_T("inspectionCode"), _T("C")},

};

class RebarDetailsDialog : public CDialogEx
{
	DECLARE_DYNAMIC(RebarDetailsDialog)

public:
	RebarDetailsDialog(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~RebarDetailsDialog();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_REBAR_DETAILS };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
	CListCtrl m_lstReberDetails;
	//重复数据检测
	std::unordered_map<uint64_t, ReinDataFun::ReinGroupData*> mapTbdpRebarGroup;
	//存储组数据
	vector< ReinDataFun::ReinGroupData*> vecTbdpRebarGroup;
	//存储单钢筋数据
	vector< BPEntityId> vecBPEntityId;
	//钢筋BVSB列表
	vector< SteelRebarInfo>vecRebarList;
	//加载表头
	void InitBVBSListHeader();
	//加载表格数据
	void LoadBVBSDataToList();
	// 添加钢筋数据到列表
	void AddRebarItemToList(ReinDataFun::ReinGroupData reinGroupData, BPProjectP pProject,int nIndex);
	//添加单钢筋数据到列表
	void AddUnitRebarToList(BPEntityId id,BPProjectP pProject, int nIndex);
	//获取组数据
	void ObtainGroupData();
	//提取组数据
	void ExtractGroupData();
	//保存Excel文件
	bool ExportListToExcel(CListCtrl& listCtrl, const CString& filePath);
	//保存BVBS格式数据
	bool ExportListToBVBS(vector< SteelRebarInfo>&vecRebarList, const CString& filePath);

	DECLARE_MESSAGE_MAP()
public:

	//导出Excel表格
	void OnBnClickedButtonExportExcel();
	//导出BVBS数据
	void OnBnClickedButtonExportBvbs();
	afx_msg void OnBnClickedCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnLvnItemchangedListRebarDetails(NMHDR* pNMHDR, LRESULT* pResult);
};
