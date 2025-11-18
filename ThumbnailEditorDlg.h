#pragma once
#include "Resource.h"
#include "ThumbnailCurveEditor.h"
#include "ThumbnailTreeCtrl.h"

// ThumbnailEditorDlg 对话框

class ThumbnailEditorDlg : public CDialogEx
{
	DECLARE_DYNAMIC(ThumbnailEditorDlg)

public:
	ThumbnailEditorDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~ThumbnailEditorDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_THUMBNAIL_EDITOR };
#endif

protected:
	virtual BOOL OnInitDialog();

	virtual BOOL DestroyWindow();

	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
private:
	CEdit m_ctrlEditSearch;

	CComboBox m_ctrlPointHorPosition;
	CEdit m_ctrlPointHorValue;
	CComboBox m_ctrlPointHorUnit;
	CComboBox m_ctrlPointVecPosition;
	CEdit m_ctrlPointVecValue;
	CComboBox m_ctrlPointVecUnit;
	CEdit m_ctrlThumbnailDescription;
	
	ThumbnailTreeCtrl m_ctrlTreeThumbnail;
	ThumbnailCurveEditor m_ctrlThumbnailDrawArea;

private:
	// 树右键时选中的 item；
	HTREEITEM m_hRightClickItem;

	// 当前编辑的点的索引.
	size_t m_nCurrentPointIndex;

	void DisplayThumbnailPointParam();

	// 修改数值后立即更新 曲线编辑器里面的数据
	void UpdateThumbnailPointParam();

	// 编辑后保存简图. 将数据写入 ThumbnailManager;
	void SaveThumbnailParameter();

	//
	void OpenRightClickMenu(LRESULT &result);

	void CreateThumbnailTree();
private:
	enum MENU_COMMAND {
		MENU_COMMAND_RANGE_BEGIN = 3000,

		MENU_COMMAND_CREATE_GROUP,
		MENU_COMMAND_DELETE_THUMB,
		MENU_COMMAND_EDIT_GROUPNAME,
		MENU_COMMAND_RANGE_END
	};

	enum MENU_GROUP_IDX:uint32_t {
		// 简图组 菜单编号 起始ID（预留450个。。应该够用。）
		MENU_MOVE_GROUP_IDX_BASE = 0x01<<12,	// 4096
		MENU_MOVE_GROUP_IDX_END = MENU_MOVE_GROUP_IDX_BASE + 0xFF
	};
private:
	afx_msg void OnTvnItemChangedTreeThumbnail(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg LRESULT OnThumnnalilPointSelectionChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnThumnnalilPointSelectionMoving(WPARAM wParam, LPARAM lParam);

	afx_msg void OnCbnSelchangeComboPointHPosition();
	afx_msg void OnCbnSelchangeComboPointVPosition();
	afx_msg void OnCbnSelchangeComboPointHUnit();
	afx_msg void OnCbnSelchangeComboPointVUnit();
	afx_msg void OnEnKillfocusEditPointHValue();
	afx_msg void OnEnKillfocusEditPointVValue();
	afx_msg void OnBnClickedButtonApply();
	afx_msg void OnBnClickedButtonSearch();
	
	afx_msg void OnEnKillfocusEditThumbnailDescription();
	afx_msg void OnNMRClickTreeThumbnail(NMHDR* pNMHDR, LRESULT* pResult);

	afx_msg void OnPopupMenuItemClicked(UINT nID);
	afx_msg void OnPopupMenuMoveGroupClicked(UINT nID);

	afx_msg void OnBnClickedButtonRebarProps();
};
