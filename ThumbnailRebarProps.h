#pragma once
#include <afxpropertygridctrl.h> // CMFCPropertyGridCtrl
#include "XThumbnailDefine.h"

// ThumbnailRebarProps 对话框

class ThumbnailRebarProps : public CDialogEx
{
	DECLARE_DYNAMIC(ThumbnailRebarProps)

public:
	ThumbnailRebarProps(XTHUMBNAIL::XThumbnailId thumbnailIdx, CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~ThumbnailRebarProps();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_THUMBNAIL_PROPS };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

private:
	XTHUMBNAIL::XThumbnailId m_nThumbnailIdx;
	
	CString m_strRebarClassType;
	
	CMFCPropertyGridCtrl m_ctrlPropertyGrid;
protected:
	virtual BOOL OnInitDialog();

	// EndPoints 端点(起点 和 终点)
	void InitEndPointsProperties();

	// 设置简图参数..
	void LoadThumbnailEndPointsParameter();

	// 保存简图参数...
	void SaveThumbnailEndPointsParameter();

	// 确定...
	virtual void OnOK();
};
