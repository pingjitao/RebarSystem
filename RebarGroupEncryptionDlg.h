#pragma once
/** @class
 *  @brief   钢筋组加密界面
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/8/1
 *  ------------------------------------------------------------
 *  @note:  -
 */

// RebarGroupEncryption 对话框（钢筋组加密）
#include "resource.h"
#include "afxdialogex.h"

//钢筋组加密
class RebarGroupEncryption : public CDialogEx
{
	DECLARE_DYNAMIC(RebarGroupEncryption)

public:
	RebarGroupEncryption(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~RebarGroupEncryption();

protected:
	//初始化数据
	virtual BOOL OnInitDialog();

	//创建单元格下拉列表框函数
	virtual void createCcombobox(int Item, int SubItem);
	//设置下拉列表框内容
	virtual void setCcombobox(CComboBox& combobox);
	//创建输入框
	void createCEdit(CListCtrl* m_list, int Item, int SubItem);

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_REBARGROUPENCRYPTION };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()

private:
	//重写指定控件颜色
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
private:
	/*   内部   */
	// 列表控件	// 列表控件
	CListCtrl m_list;
	//删除
	CStatic m_del;
	//添加
	CStatic m_add;
	//确定按钮
	CButton m_btn_right;

	/*   外部   */
	//下拉框
	CComboBox m_comboBox;
	//文本框
	CEdit m_edit;

	/*记录选中的行和列*/
	int m_item = -1; //行
	int m_subitem = -1; //列

	/*当前序号*/
	int ListIndex;
	//选中的行
	int chooseLine;
	//基表
	map<wstring,vector<wstring>> VecRaberTable;

public:
	//显示状态（TRUE - 可编辑（选择加密），FALSE - 仅查看（可取消加密））
	//static 
	BOOL Flag;

public:
	//根据头部名称获取到对应的下拉框内容
	vector<wstring> GetContentToheadName();


public:
	/*控件事件*/
	//m_list鼠标左键点集事件
	afx_msg void OnNMClickRebarjmList1(NMHDR* pNMHDR, LRESULT* pResult);
	//编辑框失去焦点
	afx_msg void OnEnKillfocusEdit();
	//下拉框关闭
	afx_msg void OnCbnCloseupCombo();
	//单击删除
	afx_msg void OnStnClickedRebarjmStaticDel();
	//单击新增
	afx_msg void OnStnClickedRebarjmStaticAdd();
	//点击确认按钮
	afx_msg void OnBnClickedRebarjmRight();
};
