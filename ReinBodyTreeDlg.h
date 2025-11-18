#pragma once
#include "pch.h"
#include "resource.h"
#include "afxdialogex.h"
#include "BPUIFrameWork/BPNewDockManager.h"
#include "BPUIFrameWork/BPNewDockContainer.h"
#include "TreeCtrlEx.h"

using namespace BIMBase::FrameWork;


// ReinBodyTreeDlg 对话框
// 主框架右侧 模型管理树窗口
class ReinBodyTreeDlg : public CDialogEx
{
public:
	ReinBodyTreeDlg();   // 标准构造函数
	virtual ~ReinBodyTreeDlg();
	DECLARE_DYNAMIC(ReinBodyTreeDlg)
	// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_REINBODYTREE };
#endif

public:
	//初始化停靠窗口
	static void initDockComponent();
	static ReinBodyTreeDlg* _CommonComponentPtr;//单例
	static BPNewDockContainer* componentDockSplit;
	static BPNewDockManager* componentManagerDockSplit;
	static int DockNu;
	static ReinBodyTreeDlg* getInstance();

	HTREEITEM AddTreeNode(CString strParentName, CString strChildName, DWORD_PTR pData);
	BOOL DeleteNodeByNameRecursive(HTREEITEM hItem, const CString strNodeName);
	BOOL DeleteTreeNode(const CString& strNodeName);

public:
	// 
	// 获取 Tree 的 根节点 句柄
	HTREEITEM GetTreeRootNode()
	{
		return m_tree.GetRootItem();
	}

	// 获取 tree 节点 所属的 配筋体节点;
	HTREEITEM GetTreeOwnerBodyNode(HTREEITEM handle);

	vector<HTREEITEM> GetTreeSelectNode()
	{
		return m_tree.GetSelectedItems();
	}

	// 获取指定节点 的 所有子节点
	void GetTreeChildList(HTREEITEM handle, std::vector<HTREEITEM> &childs)
	{
		HTREEITEM hChildNode = m_tree.GetChildItem(handle);
		// 遍历所有子节点
		while (hChildNode != NULL)
		{
			// 处理当前子节点（例如获取文本）
			childs.push_back(hChildNode);

			// 获取下一个兄弟节点
			hChildNode = m_tree.GetNextItem(hChildNode, TVGN_NEXT);
		}
	}

	// 获取节点关联的 钢筋组id(如果不是钢筋组节点/或者失败 返回 0)。
	uint64_t GetTreeNodeRebarGroupId(HTREEITEM hItem);

	// 检查钢筋组是否在 指定的 tree 节点句柄中. 不存在返回 nullptr
	HTREEITEM FindTreeNodeByRebarGroupId(uint64_t nRebarGroupId, const std::vector<HTREEITEM>& vecTreeNodeHandles);

	// 更新树分支....(根据数据生成 MFC 树, 这里有点麻烦的是 根节点... 原意是 直接根据 parent 生成树结构。而不需要 第二个参数,根节点目前没有类型定义。无法确认。)
	HTREEITEM UpdateTreeNodeBranch(HTREEITEM parent, uint64_t groupIdx, int32_t max_depth = 20);

	// 根据 配筋体id 查找 对应节点..
	HTREEITEM FindReinBodyTreeNode(BPEntityId& entityId);

	// 根据钢筋组 id 查找对应配筋体 的 树节点.
	HTREEITEM FindReinBodyTreeNode(uint64_t nRebarGroupId);

	// 根据 配筋体id 查找 下面所有的剖面...
	bool FindReinBodyFaceInTreeNode(BPEntityId& entityId, vector<BPEntityId> &entityIds);

	// 根据 配筋体 实体 id 获取 配筋体数据.
	ReinDataFun::ReinforcementBodyData* GetReinBodyNodeData(BPEntityId& entityId);

	// 根据 具体配筋面 实体id 查找对应的 tree 节点...
	HTREEITEM FindBodyFaceTreeNode(BPEntityId& faceEntityId);

	// 递归释放 节点数据 并 删除节点..(所有的移除操作应该使用此函数)
	void DeleteTreeNodeRecursion(HTREEITEM treeItem);

	// 拆分钢筋组(菜单右键调用)...
	void SplitTreeGroupNode(HTREEITEM handle);

	// 合并选中组.(菜单右键调用)...
	void MergeTreeGroupNode();

	// 按照之前的逻辑 执行更新界面操作
	void UpdateTreeControlView(HTREEITEM handle)
	{
		m_tree.SortChildren(handle);
		m_tree.EnsureVisible(handle);
		m_tree.Expand(handle, TVE_EXPAND);
		m_tree.Invalidate();
	}

public:
	CTreeCtrlEx m_tree;
protected:
	HTREEITEM m_hTreeRClickItem;
	void OnRClickOnRerbarGroupNode();

protected:
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg) override;
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSelchangedTree(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnNMCustomdrawTreeReinbody(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnNMRClickTreeReinbody(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnTvnEndlabeleditTreeReinbody(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnTvnDeleteitemTreeReinbody(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnCreateFaceGroup();
	afx_msg void OnDeleteFaceGroup();
	afx_msg void OnReNameFaceGroup();
	
	afx_msg void OnPopupMenuItemClicked(UINT nID);
};
// 获取当前节点的等级
int GetTreeNodeLevel(CTreeCtrlEx* pTree, HTREEITEM hItem);

// 获取树的所有节点
void ProcessAllChildItems(CTreeCtrlEx* pTree, HTREEITEM hItemParent,vector<CString>& vecStr);

// 使用广度优先搜索(BFS)获取特定深度的节点
std::vector<HTREEITEM> GetNodesAtDepthBFS(CTreeCtrlEx& treeCtrl, int targetDepth);

// 递归遍历特定深度的节点
void TraverseNodesAtDepth(CTreeCtrlEx& treeCtrl, HTREEITEM hItem, int targetDepth, int currentDepth, std::vector<HTREEITEM>& results);

// 封装函数：获取特定深度的所有节点
std::vector<HTREEITEM> GetNodesAtDepth(CTreeCtrlEx& treeCtrl, int depth);

// 查找特定深度且特定名称的节点
HTREEITEM FindNodeAtDepth(CTreeCtrlEx& treeCtrl, const CString& name, int depth);

// 钢筋模型管理器，无法修改配筋组下的面组名称
void GetAllDescendantsRecursive(CTreeCtrlEx& tree, HTREEITEM hParent, std::vector<HTREEITEM>& results);

// 获取当前节点根节点
HTREEITEM  OnGetRootNode(CTreeCtrlEx& treeCtrl, HTREEITEM hItem);
