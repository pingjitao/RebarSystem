#pragma once
#include <afxcmn.h>
#include <afxcview.h>
#include <vector>

class CTreeCtrlEx : public CTreeCtrl {
public:
    CTreeCtrlEx();
    virtual ~CTreeCtrlEx();

    // 多选操作接口
    void SelectItemEx(HTREEITEM hItem, BOOL bSelect = TRUE);
    void SelectRange(HTREEITEM hStart, HTREEITEM hEnd);
    void ClearSelection();
    std::vector<HTREEITEM> GetSelectedItems() const;

    // 树节点合并
    void TreeNodeMerging();

    // 树节点拆分
    void TreeNodeSplitting();
    // 比较两个节点
    bool NodeTypeComparison(HTREEITEM Node1, HTREEITEM Node2);

    GeVec3d GetFAVecTest(GePoint3d point1, GePoint3d point2, GePoint3d pointCenter);

    GePoint3d GetCricleCenterTest(GePoint3d point1, GePoint3d point2);



protected:
    std::vector<HTREEITEM> m_vecSelectedItems; // 存储选中节点
    HTREEITEM m_hLastSelected;                 // 记录上一次选中的节点
    int sign;//标记点击项集合的第一项

    // 消息处理
    DECLARE_MESSAGE_MAP()
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg void OnNMCustomdraw(NMHDR* pNMHDR, LRESULT* pResult);


    // 辅助函数
    BOOL IsItemSelected(HTREEITEM hItem) const;
    void ToggleSelection(HTREEITEM hItem);
    void FlattenSubtree(HTREEITEM hRoot, std::vector<HTREEITEM>& arrItems);
};

