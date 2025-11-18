#pragma once
#include <afxwin.h>

#include "XThumbnailDefine.h"

using namespace XTHUMBNAIL;

class ThumbnailListCtrl : public CListBox
{
	DECLARE_DYNAMIC(ThumbnailListCtrl)
	
public:
	ThumbnailListCtrl();
	virtual	~ThumbnailListCtrl() override;

protected:

	DECLARE_MESSAGE_MAP()

	virtual void PreSubclassWindow();
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct) override;
	virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct) override;

public:	
	// 接口函数..
	// 添加自定义数据设置方法
	void SetDataProvider(std::vector<XThumbnail> &thumbnails);

	void ResetContent();

protected:
	ULONG_PTR m_GdiPlusToken;
};