// ReinForcementSetAll.cpp: 实现文件

#include "pch.h"
#include "ReinForcementSetAll.h"
#include "afxdialogex.h"

IMPLEMENT_DYNAMIC(ReinForcementSetAll, CDialogEx)

ReinForcementSetAll::ReinForcementSetAll(CWnd* pParent /*=nullptr*/)
	: CDialogEx(REIN_FOR_SET_ALL, pParent)
{

}

ReinForcementSetAll::~ReinForcementSetAll()
{
    //if (m_headerFont1.m_hObject) m_headerFont1.DeleteObject();
    //if (m_headerFont2.m_hObject) m_headerFont2.DeleteObject();
}

void ReinForcementSetAll::InitializationData(RebarBasic Data, vector<SteelbarData>& barData)
{


    // 第一个下拉框选项（钢筋等级）
    for (auto data : barData)
    {
        m_combox1.AddString(CA2W(data.standards.standardNum.c_str()));
    }
    m_combox1.SetCurSel(0); // 设置第一个选项为默认选择

    // 第二个下拉框选项（抗震等级）
    for (auto seismicLevel : Data.seismicLevels)
    {
        m_combox2.AddString(CA2W(seismicLevel.level.c_str()));
    }
    m_combox2.SetCurSel(0);
    // 第三个下拉框选项（混凝土强度等级）
    m_combox3.AddString(L"不取整");
    m_combox3.AddString(L"取整");
    m_combox3.SetCurSel(0);

    if (!barData.empty())
    {
        CString seismictext = CA2W(barData[0].standards.standardNum.c_str());
        LoadData(seismictext);
    }
}

void ReinForcementSetAll::LoadData(CString text)
{
    // 清除旧数据
    m_listCtrl1.DeleteAllItems();
    m_listCtrl2.DeleteAllItems();
    ReinRorcementSetDialog *pop = ReinRorcementSetDialog::getInstance();
    string strtest = CT2A(text);
    pop->SetActiveSteelbarData(strtest);
    if (text == "22G101-1")
    {
        ControlHide(false);
        InitListHeader(1);
        CString seismictext; 
        m_combox2.GetWindowTextW(seismictext);
        SteelbarData_FilterResult data = pop->ParseSteelbarToKZ_FilterResult(seismictext);


        // 填充第一个表格 (anchorLength)
        for (const auto& row : data.anchorLength) {
            int nIndex = m_listCtrl1.InsertItem(0, CA2W(row.steelbargrade.c_str()));  // 行号
            m_listCtrl1.SetItemText(nIndex, 1, CA2W(row.concreteStrengthGrade.c_str()));
            m_listCtrl1.SetItemText(nIndex, 2, CA2W(row.LaLess25.c_str()));
            m_listCtrl1.SetItemText(nIndex, 3, CA2W(row.LaOver25.c_str()));
        }

        // 填充第二个表格 (spliceLength)
        for (const auto& row : data.spliceLength) {
            int nIndex = m_listCtrl2.InsertItem(0, CA2W(row.steelbargrade.c_str()));
            m_listCtrl2.SetItemText(nIndex, 1, CA2W(row.concreteStrengthGrade.c_str()));
            m_listCtrl2.SetItemText(nIndex, 2, CA2W(row.areaPercentage.c_str()));
            m_listCtrl2.SetItemText(nIndex, 3, CA2W(row.LaLess25.c_str()));
            m_listCtrl2.SetItemText(nIndex, 4, CA2W(row.LaOver25.c_str()));
        }
        for (int i = 0; i < m_listCtrl1.GetHeaderCtrl()->GetItemCount(); i++) {
            m_listCtrl1.SetColumnWidth(i, LVSCW_AUTOSIZE);
            int nWidth = m_listCtrl1.GetColumnWidth(i);
            m_listCtrl1.SetColumnWidth(i, LVSCW_AUTOSIZE_USEHEADER);
            int nHeaderWidth = m_listCtrl1.GetColumnWidth(i);
            m_listCtrl1.SetColumnWidth(i, max(nWidth, nHeaderWidth));
        }

        for (int i = 0; i < m_listCtrl2.GetHeaderCtrl()->GetItemCount(); i++) {
            m_listCtrl2.SetColumnWidth(i, LVSCW_AUTOSIZE);
            int nWidth = m_listCtrl2.GetColumnWidth(i);
            m_listCtrl2.SetColumnWidth(i, LVSCW_AUTOSIZE_USEHEADER);
            int nHeaderWidth = m_listCtrl2.GetColumnWidth(i);
            m_listCtrl2.SetColumnWidth(i, max(nWidth, nHeaderWidth));
        }
    }
    else
    {
        ControlHide(true);
        InitListHeader(2);
        // 填充第一个表格 (anchorLength)
        for (const auto& row : pop->GetVecSteelbarData()) 
        {
            if (row.standards.standardNum == "JTG 3362-2018")
            {
                CString  strLaLess25 ;
                CString  strLaOver25 ;
                for (const auto& anchorLength : row.anchorLength)
                {
                    int nIndex = m_listCtrl1.InsertItem(0, CA2W(anchorLength.steelbargrade.c_str()));  // 行号
                    m_listCtrl1.SetItemText(nIndex, 1, CA2W(anchorLength.concreteStrengthGrade.c_str()));

                    strLaLess25 = CA2W(anchorLength.LaLess25.c_str());
                    if (strLaLess25 == L"nan")
                    {
                        strLaLess25 = L"-";
                    }
                    strLaOver25 = CA2W(anchorLength.LaOver25.c_str());
                    if (strLaOver25 == L"nan")
                    {
                        strLaOver25 = L"-";
                    }
                    m_listCtrl1.SetItemText(nIndex, 2, strLaLess25);
                    m_listCtrl1.SetItemText(nIndex, 3, strLaOver25);
                }

                // 填充第二个表格 (spliceLength)
                for (const auto& spliceLength : row.spliceLength)
                {
                    CString strLaOver25 = CA2W(spliceLength.LaLess25.c_str());
                    if (strLaOver25 == L"nan")
                    {
                        strLaOver25 = L"-";
                    }
                    int nIndex = m_listCtrl2.InsertItem(0, CA2W(spliceLength.steelbargrade.c_str()));
                    m_listCtrl2.SetItemText(nIndex, 1, CA2W(spliceLength.concreteStrengthGrade.c_str()));
                    m_listCtrl2.SetItemText(nIndex, 2, strLaOver25);
                }
            }
        }


        for (int i = 0; i < m_listCtrl1.GetHeaderCtrl()->GetItemCount(); i++) 
        {
            m_listCtrl1.SetColumnWidth(i, LVSCW_AUTOSIZE);
            int nWidth = m_listCtrl1.GetColumnWidth(i);
            m_listCtrl1.SetColumnWidth(i, LVSCW_AUTOSIZE_USEHEADER);
            int nHeaderWidth = m_listCtrl1.GetColumnWidth(i);
            m_listCtrl1.SetColumnWidth(i, max(nWidth, nHeaderWidth));
        }

        for (int i = 0; i < m_listCtrl2.GetHeaderCtrl()->GetItemCount(); i++) 
        {
            m_listCtrl2.SetColumnWidth(i, LVSCW_AUTOSIZE);
            int nWidth = m_listCtrl2.GetColumnWidth(i);
            m_listCtrl2.SetColumnWidth(i, LVSCW_AUTOSIZE_USEHEADER);
            int nHeaderWidth = m_listCtrl2.GetColumnWidth(i);
            m_listCtrl2.SetColumnWidth(i, max(nWidth, nHeaderWidth));
        }
    }
}

void ReinForcementSetAll::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX); 
	DDX_Control(pDX, IDC_LIST1REIN_FOR_SET_ALL, m_listCtrl1);
	DDX_Control(pDX, IDC_LIST2REIN_FOR_SET_ALL, m_listCtrl2);
	DDX_Control(pDX, IDC_COMBO1REIN_FOR_SET_ALL, m_combox1);
	DDX_Control(pDX, IDC_COMBO2REIN_FOR_SET_ALL, m_combox2);
	DDX_Control(pDX, IDC_COMBO3REIN_FOR_SET_ALL, m_combox3);
	DDX_Control(pDX, IDC_EDIT1REIN_FOR_SET_ALL, m_edit1);
	DDX_Control(pDX, IDC_EDIT2REIN_FOR_SET_ALL, m_edit2);
	DDX_Control(pDX, IDC_STATIC_GRADE, m_grade);
    
}

BEGIN_MESSAGE_MAP(ReinForcementSetAll, CDialogEx)
    ON_WM_GETDLGCODE()
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST1REIN_FOR_SET_ALL, &ReinForcementSetAll::OnLvnItemchangedList1reinForSetAll)
    ON_WM_MEASUREITEM() // 修正消息映射宏
    ON_CBN_SELCHANGE(IDC_COMBO1REIN_FOR_SET_ALL, &ReinForcementSetAll::OnCbnSelchangeCombo1reinForSetAll)
    ON_CBN_SELCHANGE(IDC_COMBO2REIN_FOR_SET_ALL, &ReinForcementSetAll::OnCbnSelchangeCombo2reinForSetAll)
    ON_CBN_SELCHANGE(IDC_COMBO3REIN_FOR_SET_ALL, &ReinForcementSetAll::OnCbnSelchangeCombo3reinForSetAll)
END_MESSAGE_MAP()

void ReinForcementSetAll::InitListHeader(int key)
{
    CListCtrl& ctrl1 = m_listCtrl1;
    CListCtrl& ctrl2 = m_listCtrl2;
    while (ctrl1.DeleteColumn(0));
    while (ctrl2.DeleteColumn(0));
    int colWidth1 = 80;  // 基础列宽
    int colWidth2 = 80;  // 基础列宽
        // 设置网格线和整行选择
    ctrl1.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
    // 设置网格线和整行选择
    ctrl2.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

    switch ( key)
    {

    case 1:
        // ================== 第一个表格：受拉钢筋锚固长度 ==================

        ctrl1.InsertColumn(0, _T("钢筋级别"), LVCFMT_CENTER, colWidth1);
        ctrl1.InsertColumn(1, _T("混凝土强度等级"), LVCFMT_CENTER, colWidth1);
        ctrl1.InsertColumn(2, _T("受拉钢筋锚固长度La(d<=25)"), LVCFMT_CENTER, colWidth1 * 2);
        ctrl1.InsertColumn(3, _T("受拉钢筋锚固长度La(d>25)"), LVCFMT_CENTER, colWidth1 * 2);

        // ================== 第二个表格：纵向受拉钢筋搭接长度 ==================
        // 插入列（包含更多列）
        ctrl2.InsertColumn(0, _T("钢筋级别"), LVCFMT_CENTER, colWidth2 * 1.5);
        ctrl2.InsertColumn(1, _T("混凝土强度等级"), LVCFMT_CENTER, colWidth2*1.5);
        ctrl2.InsertColumn(2, _T("面积百分率"), LVCFMT_CENTER, colWidth2);
        ctrl2.InsertColumn(3, _T("受拉钢筋搭接长度 La(d<=25)"), LVCFMT_CENTER, colWidth2 * 1.5);
        ctrl2.InsertColumn(4, _T("受拉钢筋搭接长度 La(d>25)"), LVCFMT_CENTER, colWidth2 * 1.5);
        break;

    case 2:
        // ================== 第一个表格：受拉钢筋锚固长度 ==================
        // 插入列（宽度根据图片数据优化）
        ctrl1.InsertColumn(0, _T("钢筋级别"), LVCFMT_CENTER, colWidth1);
        ctrl1.InsertColumn(1, _T("混凝土强度等级"), LVCFMT_CENTER, colWidth1*2);
        ctrl1.InsertColumn(2, _T("受拉钢筋(直端)"), LVCFMT_CENTER, colWidth1 * 2);
        ctrl1.InsertColumn(3, _T("受拉钢筋(弯钩端)"), LVCFMT_CENTER, colWidth1 * 2);

        // ================== 第二个表格：纵向受拉钢筋搭接长度 ==================
        // 插入列（包含更多列）
        ctrl2.InsertColumn(0, _T("钢筋级别"), LVCFMT_CENTER, colWidth2 * 1.5);
        ctrl2.InsertColumn(1, _T("混凝土强度等级"), LVCFMT_CENTER, colWidth2*2);
        ctrl2.InsertColumn(2, _T("搭接长度"), LVCFMT_CENTER, colWidth2*2);
        break;
    default:
        break;
    }
}

void ReinForcementSetAll::ControlHide(bool isHide)
{
    if (isHide)
    {
        // 隐藏组合框
        m_combox2.ShowWindow(SW_HIDE);
        m_grade.ShowWindow(SW_HIDE);
    }
    else
    {
        // 显示组合框
        m_combox2.ShowWindow(SW_SHOW);
        m_grade.ShowWindow(SW_SHOW);
    }
}

// ================== 处理表头高度测量 ==================
void ReinForcementSetAll::OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct) {
    // 仅处理我们的列表控件
    if (nIDCtl == IDC_LIST1REIN_FOR_SET_ALL ||
        nIDCtl == IDC_LIST2REIN_FOR_SET_ALL) {

        // 增加高度以适应多行文本
        lpMeasureItemStruct->itemHeight += 20; // 增加20像素

        // 针对不同表格进一步调整
        if (nIDCtl == IDC_LIST1REIN_FOR_SET_ALL) {
            // 第一个表格的表头更高
            lpMeasureItemStruct->itemHeight += 5;
        }
        else if (nIDCtl == IDC_LIST2REIN_FOR_SET_ALL) {
            // 第二个表格的第三列标题更长
            lpMeasureItemStruct->itemHeight += 10;
        }

        return; // 已处理，不调用基类
    }

    // 其他控件使用默认处理
    CDialog::OnMeasureItem(nIDCtl, lpMeasureItemStruct);
}

BOOL ReinForcementSetAll::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    return TRUE;
}

BOOL ReinForcementSetAll::PreTranslateMessage(MSG* pMsg)
{
    // 拦截回车键按下消息
    if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
    {
        // 可选：播放提示音
        MessageBeep(MB_ICONEXCLAMATION);
        return TRUE; // 拦截消息，阻止默认行为
    }

    return CDialog::PreTranslateMessage(pMsg);
}

void ReinForcementSetAll::OnHeaderBeginTrack(NMHDR* pNMHDR, LRESULT* pResult)
{
    *pResult = TRUE; // 阻止用户手动调整表头高度
}
void ReinForcementSetAll::OnLvnItemchangedList1reinForSetAll(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 在此添加控件通知处理程序代码
	*pResult = 0;
}


void ReinForcementSetAll::OnCbnSelchangeCombo1reinForSetAll()
{
    int nIndex = m_combox1.GetCurSel();
    if (nIndex != CB_ERR) 
    {
        CString strSelected;
        m_combox1.GetLBText(nIndex, strSelected);
        LoadData(strSelected);

    }
}

void ReinForcementSetAll::OnCbnSelchangeCombo2reinForSetAll()
{
    int nIndex = m_combox2.GetCurSel();
    if (nIndex != CB_ERR) 
    {
        CString strSelected;
        m_combox1.GetWindowTextW(strSelected);
        LoadData(strSelected);
    }
}

void ReinForcementSetAll::OnCbnSelchangeCombo3reinForSetAll()
{
    // TODO: 在此添加控件通知处理程序代码
}

