#pragma once


// SeekRebarDialog 对话框

class SeekRebarDialog : public CDialogEx
{
	DECLARE_DYNAMIC(SeekRebarDialog)

public:
	SeekRebarDialog(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~SeekRebarDialog();
	//提取数据
	afx_msg void GetRebarGroupDetailsData();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_SEEK_REBAR };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:

private:
	CListCtrl m_lstView;
	CButton m_rdbSeek;
	CButton m_rdbSelect;
	CButton m_chkSeek;
	CEdit m_txtReber;

	vector<SeekRebarData> m_vecSeekRebarData;
	vector<BPEntityId> vecPEntityId;

	//加载表格数据
	void LoadListData(const CString& strOrderList);
	void OnBnClickedButtonSeekRebar();//查询
	afx_msg void OnBnClickedButtonhighlightSeekRebar();//高亮所有
	afx_msg void OnBnClickedButtonSelectSeekRebar();//选中所有
	afx_msg void OnBnClickedCheckSeekRebar();
	virtual BOOL OnInitDialog();
};
