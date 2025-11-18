#pragma once
#include "Resource.h"
#include "ThumbnailListCtrl.h"

#include "XThumbnailDefine.h"
using namespace XTHUMBNAIL;

// ThumbnailView 对话框
// 简图显示对话框...

class ThumbnailView : public CDialogEx
{
	DECLARE_DYNAMIC(ThumbnailView)

public:
	ThumbnailView(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~ThumbnailView();

	static ThumbnailView* GetInstance();
	static void RefreshView();
	static void DestoryView();


// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_THUMBNAIL_VIEW };
#endif

public:
	void AddThumbnailPoints(LPCTSTR lpClassType, vector<XPoint> &points);

	// 参数是 默认选中项。
	void RefreshThumbnailLibrary(XThumbGrpId idx);

	const XThumbnail* GetCurrentSelectThumbnail();

	const XThumbGrpId GetCurrentSelectThumbGrpId();

protected:
	vector<XThumbnail> m_vecThumbnailProvider;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持
		
	virtual BOOL OnInitDialog() override;

protected:
	DECLARE_MESSAGE_MAP()

	afx_msg void OnLbnDblclkListThumbnailView();

private:
	CComboBox m_ctrlDropDown;
	ThumbnailListCtrl m_ctrlThumbnailList;

	typedef XThumbnail* LPTHUMBNAILDATA;

	static ThumbnailView* m_spInstance;
public:
	afx_msg void OnCbnSelchangeComboThumbnailGroup();
};
