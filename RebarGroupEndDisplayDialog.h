#pragma once


// RebarGroupEndDisplayDialog 对话框

class RebarGroupEndDisplayDialog : public CDialogEx
{
	DECLARE_DYNAMIC(RebarGroupEndDisplayDialog)

public:
	RebarGroupEndDisplayDialog(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~RebarGroupEndDisplayDialog();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_REBAR_GROUP_END_DISPLAY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
		//存储组数据
	vector< ReinDataFun::ReinGroupData*> m_vecTbdpLineRebarGroup;
	//重复数据检测
	std::unordered_map<uint64_t, ReinDataFun::ReinGroupData*> m_mapTbdpLineRebarGroup;
	//加载钢筋数据
	void LoadRebarData();
	//钢筋组首尾显示
	void RebarTerminationSymbolManager(int start,int end);
	DECLARE_MESSAGE_MAP()
private:

	//处理单个钢筋实体
	void processRebarEntity(BIMBase::BPEntityId entityId, BPProjectP pProject, ::p3d::pset<::BIMBase::BPEntityId>& entities, bool addToSelection);
	//取消选中首尾显示
	void OnBnClickedButtonUnselect();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
};
