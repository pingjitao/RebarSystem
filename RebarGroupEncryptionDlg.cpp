// RebarGroupEncryption.cpp: 实现文件
//

#include "pch.h"
#include "RebarGroupEncryptionDlg.h"
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"
#include "adsarxfunc/ADSARXFUN.h"
#include "RebarAdditionalTool.h"
#include "RebarSystemExport.h"
#include "RebarGroupManager.h"

using namespace ReinDataFun;
using namespace RebarSystemExport;

// RebarGroupEncryption 对话框

IMPLEMENT_DYNAMIC(RebarGroupEncryption, CDialogEx)

//构造函数
RebarGroupEncryption::RebarGroupEncryption(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_REBARGROUPENCRYPTION, pParent)
{

}

//析构函数
RebarGroupEncryption::~RebarGroupEncryption()
{

}

//初始化数据
BOOL RebarGroupEncryption::OnInitDialog()
{
	//声明初始化
	CDialogEx::OnInitDialog();

	////添加头部图标
	//HICON m_hPngIcon = CreateIconFromPngFile(_T("res//Iconlibrary//icno.png"), 32, 32); // 32x32尺寸
	//SetIcon(m_hPngIcon, TRUE);
	//新增和删除移除样式
	/*GetDlgItem(IDC_REBARJM_STATIC_DEL)->ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);
	GetDlgItem(IDC_REBARJM_STATIC_ADD)->ModifyStyle(WS_BORDER, 0, SWP_FRAMECHANGED);*/
	m_del.ModifyStyle(0, SS_NOTIFY);
	m_add.ModifyStyle(0, SS_NOTIFY);

	//表格初始化
	//设置属性 整行的选中状态  显示网格
	m_list.SetExtendedStyle(m_list.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES); //添加网格线

	CRect rectlist1;
	m_list.GetWindowRect(rectlist1);
	//分为五份
	double length = rectlist1.Width() / 4;
	// 插入列
	m_list.InsertColumn(0, _T("序号"), LVCFMT_CENTER, length / 2);
	m_list.InsertColumn(1, _T("钢筋强度"), LVCFMT_CENTER, length * 1.5);
	m_list.InsertColumn(2, _T("钢筋直径"), LVCFMT_CENTER, length);
	m_list.InsertColumn(3, _T("加密间距"), LVCFMT_CENTER, length);

	//根据标志判断界面显示状态
	if (this->Flag) //编辑状态
	{
		//改变确定按钮文本
		m_btn_right.SetWindowTextW(L"选择");
	}
	else //不可编辑状态
	{
		//隐藏删除和新增按钮
		m_del.ShowWindow(SW_HIDE); //删除
		m_add.ShowWindow(SW_HIDE); //新增

		//改变确定按钮文本
		m_btn_right.SetWindowTextW(L"取消加密");

	}

	//// 插入行
	//m_list.InsertItem(0, _T("Item 1"));
	//m_list.SetItemText(0, 1, _T("Editable"));
	//m_list.InsertItem(1, _T("Item 2"));
	//m_comboBox.SetCurSel(0);

	//塞入下拉框对应数据表
	//通用临时表
	vector<wstring> tempVec;
	//HPB300
	for (int i = 6; i <= 22; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"HPB300"] = tempVec;
	//tempVec.clear(); //清空数据

	//HRB400
	for (int i = 6; i <= 50; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"HRB400"] = tempVec;
	tempVec.clear(); //清空数据

	//HRB500
	for (int i = 6; i <= 50; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"HRB500"] = tempVec;
	tempVec.clear(); //清空数据

	//HRB600
	for (int i = 6; i <= 32; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"HRB500"] = tempVec;
	tempVec.clear(); //清空数据

	//HRBF400
	for (int i = 6; i <= 50; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"HRBF400"] = tempVec;
	tempVec.clear(); //清空数据

	//HRBF500
	for (int i = 6; i <= 50; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"HRBF500"] = tempVec;
	tempVec.clear(); //清空数据

	//RRB400
	for (int i = 6; i <= 50; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"RRB400"] = tempVec;
	tempVec.clear(); //清空数据

	//CRB600H
	for (int i = 4; i <= 16; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"CRB600H"] = tempVec;
	tempVec.clear(); //清空数据

	//CRB550
	for (int i = 4; i <= 12; i += 2)
	{
		tempVec.push_back(to_wstring(i));
	}
	VecRaberTable[L"CRB550"] = tempVec;
	tempVec.clear(); //清空数据


	/*   初始化表格数据数据   */
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return FALSE;
	BPEntityPtr pSelEnt = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (pSelEnt.isNull())
		return FALSE;
	uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pSelEnt->getEntityId());
	ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
	if (!pData)
		return FALSE;

	//获取表格数据
	vector<pair<wstring, vector<int>>> ReinGroupJMDatasTemp = pData->ReinGroupJMDatas;
	//判空操作
	if (ReinGroupJMDatasTemp.empty())
		return TRUE;
	//遍历表数据创建行和列的数据
	for (auto it : ReinGroupJMDatasTemp)
	{
		m_list.InsertItem(ListIndex, to_wstring(ListIndex + 1).c_str()); //序号
		m_list.SetItemText(ListIndex, 1, it.first.c_str()); //钢筋强度
		m_list.SetItemText(ListIndex, 2, to_wstring(it.second[0]).c_str()); //钢筋直径
		m_list.SetItemText(ListIndex, 3, to_wstring(it.second[1]).c_str()); //加密间距

		//自增
		this->ListIndex++;
	}

	/*   初始化表格数据数据   */

	return TRUE;
}
//创建单元格下拉列表框函数
void RebarGroupEncryption::createCcombobox(int Item, int SubItem)
{
	//获取下拉框对应的位置和大小
	CRect EditRect, EditRect1, EditRect2;
	m_list.GetSubItemRect(Item, SubItem, LVIR_LABEL, EditRect1);//获取单元格的空间位置信息
	m_list.GetWindowRect(EditRect2);
	ScreenToClient(EditRect2); //转换
	EditRect.SetRect(EditRect1.left + EditRect2.left - 1, EditRect1.top + EditRect2.top, EditRect1.right + EditRect2.left - 1, EditRect1.bottom + EditRect2.top);//+1和-1可以让编辑框不至于挡住列表框中的网格线

	if (m_subitem == 2)
	{
		//先获取前一下拉框的选项
		CString strItem = m_list.GetItemText(m_item, m_subitem - 1);//获得相应单元格字符
		if (strItem == L"")
			return; //未又选项则不选择
	}																																					 //创建下拉框
	BOOL isCreate = m_comboBox.Create(WS_CHILD | WS_VISIBLE | CBS_DROPDOWN | CBS_OEMCONVERT, EditRect, this, IDC_PUBLIC_COMBO);
	/*if (isCreate)
	{
		AfxMessageBox(L"创建成功！！");
	}
	else
	{
		AfxMessageBox(L"创建失败！！");
	}*/

	m_comboBox.SetFont(this->GetFont(), FALSE);//设置字体
	CString strItem = m_list.GetItemText(Item, SubItem);//获得相应单元格字符
	m_comboBox.SetWindowText(strItem);//将单元格字符显示在编辑框上
	//添加属性
	setCcombobox(m_comboBox);
	m_comboBox.ShowWindow(SW_SHOW);//显示编辑框在单元格上面
	m_comboBox.ShowDropDown();//自动下拉
}
//设置下拉列表框内容
void RebarGroupEncryption::setCcombobox(CComboBox& combobox)
{
	//判断选中了第几列
	//第一列
	if (m_subitem == 1) //钢筋强度
	{
		//遍历获取头文件key值
		vector<wstring> VecHeadTemp;
		for (auto it : this->VecRaberTable)
		{
			VecHeadTemp.push_back(it.first);
		}

		//遍历塞值到下拉框中
		for (auto it2 : VecHeadTemp)
		{
			//添加下拉框信息
			combobox.AddString(it2.c_str());
		}
	}
	else if (m_subitem == 2) //钢筋直径
	{
		//先获取前一下拉框的选项
		CString strItem = m_list.GetItemText(m_item, m_subitem - 1);//获得相应单元格字符
		wstring targetName = strItem;
		//遍历对应下拉框内容
		for (auto it : this->VecRaberTable[targetName])
		{
			//添加下拉框信息
			combobox.AddString(it.c_str());
		}
	}
}

//创建输入框
void RebarGroupEncryption::createCEdit(CListCtrl* m_list, int Item, int SubItem)
{
	//获取编辑框对应的位置和大小
	CRect EditRect, EditRect1, EditRect2;
	m_list->GetSubItemRect(Item, SubItem, LVIR_LABEL, EditRect1);//获取单元格的空间位置信息
	m_list->GetWindowRect(EditRect2);
	ScreenToClient(EditRect2); //转换
	EditRect.SetRect(EditRect1.left + EditRect2.left + 3, EditRect1.top + EditRect2.top, EditRect1.right + EditRect2.left - 1, EditRect1.bottom + EditRect2.top);//+1和-1可以让编辑框不至于挡住列表框中的网格线
	//创建编辑框
	m_edit.Create(WS_CHILD, EditRect, this, IDC_PUBLIC_EDIT);
	m_edit.SetFont(this->GetFont(), FALSE);//设置字体
	CString strItem = m_list->GetItemText(Item, SubItem);//获得相应单元格字符
	m_edit.SetWindowTextW(strItem);//将单元格字符显示在编辑框上
	m_edit.ShowWindow(SW_SHOW);//显示编辑框在单元格上面
	m_edit.SetFocus(); //设置焦点
}

void RebarGroupEncryption::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_REBARJM_LIST1, m_list);
	DDX_Control(pDX, IDOK_REBARJM_RIGHT, m_btn_right);
	DDX_Control(pDX, IDC_REBARJM_STATIC_DEL, m_del);
	DDX_Control(pDX, IDC_REBARJM_STATIC_ADD, m_add);
}


BEGIN_MESSAGE_MAP(RebarGroupEncryption, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_NOTIFY(NM_CLICK, IDC_REBARJM_LIST1, &RebarGroupEncryption::OnNMClickRebarjmList1)
	ON_EN_KILLFOCUS(IDC_PUBLIC_EDIT, &RebarGroupEncryption::OnEnKillfocusEdit)
	ON_CBN_CLOSEUP(IDC_PUBLIC_COMBO, &RebarGroupEncryption::OnCbnCloseupCombo)
	ON_STN_CLICKED(IDC_REBARJM_STATIC_DEL, &RebarGroupEncryption::OnStnClickedRebarjmStaticDel)
	//ON_BN_CLICKED(IDC_REBARJM_STATIC_ADD, &RebarGroupEncryption::OnBnClickedRebarjmStaticAdd)
	ON_STN_CLICKED(IDC_REBARJM_STATIC_ADD, &RebarGroupEncryption::OnStnClickedRebarjmStaticAdd)
	ON_BN_CLICKED(IDOK_REBARJM_RIGHT, &RebarGroupEncryption::OnBnClickedRebarjmRight)
END_MESSAGE_MAP()


// RebarGroupEncryption 消息处理程序

//重写指定控件颜色
HBRUSH RebarGroupEncryption::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);
	if (pWnd->GetDlgCtrlID() == IDC_REBARJM_STATIC_DEL || pWnd->GetDlgCtrlID() == IDC_REBARJM_STATIC_ADD)   // 只改目标控件
	{
		pDC->SetTextColor(RGB(0, 0, 255));   // 文字紫
	}
	return hbr;
}

//根据头部名称获取到对应的下拉框内容
vector<wstring> RebarGroupEncryption::GetContentToheadName()
{
	//结果集
	vector<wstring> results;

	return results;
}

//m_list鼠标左键点集事件
void RebarGroupEncryption::OnNMClickRebarjmList1(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;

	//赋值(获取所选的行和列)
	m_item = pNMItemActivate->iItem; //行
	m_subitem = pNMItemActivate->iSubItem; //列

	//判断是否有数据
	if (!Flag)
		return; //不创建

	//下拉框
	if (pNMItemActivate->iSubItem == 1 || pNMItemActivate->iSubItem == 2) //第二列、第三列
	{
		CString str1;
		str1.Format(L"行：%d，列：%d", pNMItemActivate->iItem, pNMItemActivate->iSubItem);
		//AfxMessageBox(str1);
		//创建下拉框
		createCcombobox(pNMItemActivate->iItem, pNMItemActivate->iSubItem);
	}
	//编辑框
	if (pNMItemActivate->iSubItem == 3) //第四列
	{
		//创建下拉框
		createCEdit(&m_list, pNMItemActivate->iItem, pNMItemActivate->iSubItem);
	}
	//选中的行下标
	chooseLine = pNMItemActivate->iItem;
}

//编辑框失去焦点
void RebarGroupEncryption::OnEnKillfocusEdit()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	m_edit.GetWindowTextW(str);
	//设置单元格显示内容
	m_list.SetItemText(m_item, m_subitem, str);
	//销毁编辑框
	m_edit.DestroyWindow();
	//还原数据
	//m_item = -1;
	m_subitem = -1;
}

//下拉框关闭
void RebarGroupEncryption::OnCbnCloseupCombo()
{
	// TODO: 在此添加控件通知处理程序代码
	CString str;
	int index = m_comboBox.GetCurSel();
	if (index != -1)
	{
		m_comboBox.GetLBText(index, str);

		//设置单元格显示内容
		m_list.SetItemText(m_item, m_subitem, str);
		//下拉为钢筋强度
		if (m_subitem == 1)
		{
			wstring wstr = str;
			//改变的钢筋直径的值
			m_list.SetItemText(m_item, m_subitem + 1, (*VecRaberTable[wstr].begin()).c_str());
		}
	}

	//销毁下拉框
	m_comboBox.DestroyWindow();
	//还原数据
	//m_item = -1;
	m_subitem = -1;
}

//单击删除按钮
void RebarGroupEncryption::OnStnClickedRebarjmStaticDel()
{
	// TODO: 在此添加控件通知处理程序代码
	//行减少
	this->ListIndex--;

	m_list.DeleteItem(chooseLine);
}

//单击新增按钮
void RebarGroupEncryption::OnStnClickedRebarjmStaticAdd()
{
	// TODO: 在此添加控件通知处理程序代码
	// 插入行
	m_list.InsertItem(ListIndex, to_wstring(ListIndex + 1).c_str()); //序号
	m_list.SetItemText(ListIndex, 1, VecRaberTable.begin()->first.c_str()); //钢筋强度
	m_list.SetItemText(ListIndex, 2, (*VecRaberTable[VecRaberTable.begin()->first].begin()).c_str()); //钢筋直径
	m_list.SetItemText(ListIndex, 3, _T("100")); //加密间距
	//行增加
	this->ListIndex++;
}

//点击确认按钮
void RebarGroupEncryption::OnBnClickedRebarjmRight()
{
	/*  获取树上节点的数据   */
	//获取项目
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPEntityPtr pSelEnt = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (pSelEnt.isNull())
		return;
	uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pSelEnt->getEntityId());
	ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
	if (pData == nullptr)
	{
		return;
	}


	////获取类名
	//Utf8String className = BPDataUtil::getDataOnEntity(*pSelEnt)->getClassName();
	//CString strNodeNum;
	////实例化直筋
	//TbdpLineRebar pbRebar;
	//pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));
	//strNodeNum.Format(_T("%d"), pbRebar.m_nReferRebar_entityId);
	//CString strNode = pbRebar.m_strPrefix.c_str();
	//CString strNode2 = L"直筋";
	//strNode2 += strNodeNum;
	//strNode += strNode2;
	////获取树上的节点（item）
	//HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
	//if (!SelectItem)
	//{
	//	SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode2, 4);
	//}
	//if (!SelectItem)
	//	return;
	////获取层级（再次验证是否为树的第四层）
	//int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
	//if (nLevel != 4)
	//	return;
	//HTREEITEM SelectItemParent = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
	////获取树上挂载的实体数据
	//DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItemParent);
	////转换实体数据集
	//ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
	//if (!pData)
	//	return;
	/*  获取树上节点的数据   */

	/*修改数据中的对应变量*/
	//创建数据容器
	pair<wstring, vector<int>> Vec_pair;
	vector<int> VecData;
	//判断是否选择行
	if (m_item == -1)
	{
		AfxMessageBox(L"请选择数据");
		return;
	}

	/*修改数据中的对应变量*/


	// TODO: 在此添加控件通知处理程序代码
	//判断显示状态
	if (Flag) //选择
	{
		//获取钢筋强度
		wstring ReinforcementStrengthW = m_list.GetItemText(m_item, 1);
		//获取钢筋直径
		wstring ReinforcementDiameterW = m_list.GetItemText(m_item, 2);
		int ReinforcementDiameter = std::stoi(ReinforcementDiameterW);
		//获取加密间距
		wstring JMSpacingW = m_list.GetItemText(m_item, 3);
		int JMSpacing = std::stoi(JMSpacingW);
		//塞入VecData容器
		VecData.push_back(ReinforcementDiameter); //直径
		VecData.push_back(JMSpacing); //间距
		//赋值对组
		Vec_pair.first = ReinforcementStrengthW;
		Vec_pair.second = VecData;
		//塞入ReinGroupData树节点中存储
		pData->ReinGroupJMDatas.push_back(Vec_pair);
		//更新数据
		//ReinBodyTreeDlg::getInstance()->m_tree.SetItemData(SelectItemParent, DWORD_PTR(pData));

		//输出提示
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择加密的区间！"));
		//调用加密选取工具
		BPUserInputManager::exeCommand("CreateRebarEncryptionGetPointsTool");
	}
	else //取消加密
	{

		if (!RevokeReinGroupState(pData, BPDataUtil::getDataOnEntity(*pSelEnt)))
		{
			AfxMessageBox(L"取消加密失败！！");
		}
		else
		{
			//移除表中选中的行进行删除
			m_list.DeleteItem(chooseLine);
			AfxMessageBox(L"取消加密成功！！");
		}
	}

	//销毁窗口
	DestroyWindow();           // 非模态必须 DestroyWindow
	//关闭
	CDialogEx::OnClose();
}


//显示钢筋组加密界面
void ShowRebarGroupEncryptionPanel()
{
	if (!ReinDataFun::getCCLicense(L"钢筋加密"))
		return;

	/*RebarGroupEncryption pop;

	pop.DoModal();*/
	//pop->CenterWindow();
	//显示界面
	//RebarGroupEncryption::getInstance()->Create(IDD_REBARGROUPENCRYPTION, NULL);
	BPEntityPtr pSelEnt = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (pSelEnt.isNull())
		return;
	//获取类名
	Utf8String className = BPDataUtil::getDataOnEntity(*pSelEnt)->getClassName();
	//判断受否是直筋
	if (className != PBM_CLASS_LineRebar)
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择直筋模型！"));
		return;
	}
	//实例化直筋
	TbdpLineRebar pbRebar;
	pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));
	//判断直筋类型是否为钢筋组
	if (pbRebar.m_eRebarType == 0)
		return; //为单直筋，并未构成钢筋组
	if (pbRebar.m_eRebarType == 1) //钢筋组
	{
		//创建界面
		RebarGroupEncryption* pop = new RebarGroupEncryption();
		if (pbRebar.m_strPrefix == L"加密") //已是加密钢筋组
		{
			//改变状态
			pop->Flag = FALSE;

		}
		else //非加密钢筋组
		{
			//改变状态
			pop->Flag = TRUE;
		}
		//创建
		pop->Create(IDD_REBARGROUPENCRYPTION, NULL);
		//居中显示
		pop->CenterWindow();
		//右上角显示
		CRect rcScreen, rcWnd;
		SystemParametersInfo(SPI_GETWORKAREA, 0, &rcScreen, 0); // 除任务栏外可用区域
		pop->GetWindowRect(&rcWnd);                                   // 当前窗口大小

		int x = rcScreen.right - rcWnd.Width();   // 右上角
		int y = rcScreen.Height() / 6;

		pop->SetWindowPos(nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);   // 只移动不调整大小/层级

		//显示界面
		pop->ShowWindow(SW_SHOW);
	}

}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun("ShowRebarGroupEncryptionPanel", &ShowRebarGroupEncryptionPanel);
AutoDoRegisterFunctionsEnd