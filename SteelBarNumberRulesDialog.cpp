// SteelBarNumberRulesDialog.cpp: 实现文件
//

#include "pch.h"
#include "SteelBarNumberRulesDialog.h"
#include "PublicRenameDialog.h"
#include "NewNumberingFormat.h"



// SteelBarNumberRulesDialog 对话框

IMPLEMENT_DYNAMIC(SteelBarNumberRulesDialog, CDialogEx)
SteelBarNumberRulesDialog* SteelBarNumberRulesDialog::Instance = nullptr;

SteelBarNumberRulesDialog::SteelBarNumberRulesDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_REIN_NUMBER_RULES, pParent)
{

}

SteelBarNumberRulesDialog* SteelBarNumberRulesDialog::GetInstance()
{
    if (Instance == nullptr)
    {
        Instance = new SteelBarNumberRulesDialog();
        Instance->Create(IDD_DIALOG_REIN_NUMBER_RULES);
        Instance->CenterWindow();
    }
    return Instance;
}

SteelBarNumberRulesDialog::~SteelBarNumberRulesDialog()
{
    for (auto& pair : m_ctrlAssociationMap1)
    {
        if (pair.second && ::IsWindow(pair.second->m_hWnd))
        {
            pair.second->DestroyWindow();
            delete pair.second;
        }
    }
}

void SteelBarNumberRulesDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX); 
    DDX_Control(pDX, IDC_COMBO_RNR_SET_PRIORI, m_cmbPriority1);
    DDX_Control(pDX, IDC_COMBO_RNR_SET_PRIORI2, m_cmbPriority2);
    DDX_Control(pDX, IDC_STATIC_BASIC1, m_staticBasic1);
    DDX_Control(pDX, IDC_STATIC_BASIC2, m_staticBasic2);
    DDX_Control(pDX, IDC_LIST_RNR_TABLE, m_lstView); 
    DDX_Control(pDX, IDC_COMBO_RNR_NUMBER_RULE_SCHEME, m_cmbNumberingRules);
    DDX_Control(pDX, IDC_STATIC_RNR_PREVIEW, m_staPreview); 
    //DDX_Control(pDX, IDC_RADIO_RNR_BOTTOM_TO_TOP, m_staPreview);
    DDX_Control(pDX, IDC_CHECK_RNR_SORT, m_chkSort);
    DDX_Radio(pDX, IDC_RADIO_RNR_BOTTOM_TO_TOP, m_nSelectedRadioID);  // IDC_RADIO1是组内第一个按钮的ID

}
void SteelBarNumberRulesDialog::LoadNumberingFormatToList(const std::vector<NumberingFormat>& vecNumberingFormat)
{
    // 删除所有现有项（清空列表）
    m_lstView.DeleteAllItems();
    if (vecNumberingFormat.empty())
    {
        return;
    }
    // 确保列表控件窗口有效
    if (!m_lstView.GetSafeHwnd())
        return;

    // 设置列表视图为报告模式（多列显示）
    m_lstView.ModifyStyle(0, LVS_REPORT);

    for (size_t i = 0; i < vecNumberingFormat.size(); i++)
    {
        const NumberingFormat& item = vecNumberingFormat[i];

        CString strIndex;
        strIndex.Format(_T("%d"), i);
        int nItemIndex = m_lstView.InsertItem(i, strIndex);

        // 设置第二列（Substance）和第三列（Example）
        m_lstView.SetItemText(nItemIndex, 1, item.Type);
        m_lstView.SetItemText(nItemIndex, 2, item.Substance);
        m_lstView.SetItemText(nItemIndex, 3, item.EXample);
    }

    // 自动调整列宽以适应内容（可选）
    //m_lstView.SetColumnWidth(0, LVSCW_AUTOSIZE_USEHEADER);
    //m_lstView.SetColumnWidth(1, LVSCW_AUTOSIZE_USEHEADER);
    //m_lstView.SetColumnWidth(2, LVSCW_AUTOSIZE_USEHEADER);
}

void SteelBarNumberRulesDialog::NewButton(int x, int y, CString name, int itype)
{
     //创建主控件
    CButton* pMainCtrl = new CButton();
    pMainCtrl->Create(name, WS_CHILD | WS_VISIBLE, CRect(x, y, x + 75, y + 25), this, nNextCtrlID);

    CFont* pFont = new CFont(); 
    BOOL bFontCreated = pFont->CreatePointFont(100, _T("宋体"));

    if (bFontCreated) 
    {
        pMainCtrl->SetFont(pFont);
    }
    else
    {
        return;
    }

    if (itype == 0)
    {
        m_newCtrlright1 += 75;
        m_ctrlAssociationMap1[nNextCtrlID] = pMainCtrl;
    }
    else
    {
        m_newCtrlright2 += 70;
        m_ctrlAssociationMap2[nNextCtrlID] = pMainCtrl;
    }
    nNextCtrlID++;
}

BEGIN_MESSAGE_MAP(SteelBarNumberRulesDialog, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_RNR_SET_PRIORI, &SteelBarNumberRulesDialog::OnCbnSelchangeComboRnrSetPriori)
    ON_BN_CLICKED(IDC_BUTTON_RNR_DELETE, &SteelBarNumberRulesDialog::OnBnClickedButtonRnrDelete)
    ON_BN_CLICKED(IDC_BUTTON_RNR_NEW, &SteelBarNumberRulesDialog::OnBnClickedButtonRnrNew)
    ON_BN_CLICKED(IDC_BUTTON3_REIN_FOR_SET, &SteelBarNumberRulesDialog::OnBnClickedButton3ReinForSet)
    ON_BN_CLICKED(IDC_BUTTON_RNR_PREVIEW, &SteelBarNumberRulesDialog::OnBnClickedButtonRnrPreview)
    ON_BN_CLICKED(IDC_BUTTON_DELETE_EXECL, &SteelBarNumberRulesDialog::OnBnClickedButtonDeleteExecl)
    ON_BN_CLICKED(IDC_BUTTON_RNR_ADD, &SteelBarNumberRulesDialog::OnBnClickedButtonRnrAdd)
    ON_BN_CLICKED(IDC_BUTTON_RNR_RESET1, &SteelBarNumberRulesDialog::OnBnClickedButtonRnrReset1)
    ON_BN_CLICKED(IDC_BUTTON_RNR_ADD1, &SteelBarNumberRulesDialog::OnBnClickedButtonRnrAdd1)
    ON_BN_CLICKED(IDC_BUTTON_RNR_RESET2, &SteelBarNumberRulesDialog::OnBnClickedButtonRnrReset2)
    ON_BN_CLICKED(IDC_BUTTON_RNR_ADD2, &SteelBarNumberRulesDialog::OnBnClickedButtonRnrAdd2)
    ON_BN_CLICKED(IDOK, &SteelBarNumberRulesDialog::OnBnClickedOk)
    ON_BN_CLICKED(IDCANCEL, &SteelBarNumberRulesDialog::OnBnClickedCancel)
    ON_CBN_SELCHANGE(IDC_COMBO_RNR_NUMBER_RULE_SCHEME, &SteelBarNumberRulesDialog::OnCbnSelchangeComboRnrNumberRuleScheme)
    ON_BN_CLICKED(IDC_RADIO_RNR_BOTTOM_TO_TOP, &SteelBarNumberRulesDialog::OnBnClickedRadioRnrBottomToTop)
    ON_BN_CLICKED(IDC_CHECK_RNR_SORT, &SteelBarNumberRulesDialog::OnBnClickedCheckRnrSort)
    ON_BN_CLICKED(IDC_RADIO_RNR_LEFT_TO_RIGHT, &SteelBarNumberRulesDialog::OnBnClickedRadioRnrLeftToRight)
    ON_BN_CLICKED(IDC_RADIO_RNR_TOP_TO_BOTTOM, &SteelBarNumberRulesDialog::OnBnClickedRadioRnrTopToBottom)
END_MESSAGE_MAP()


BOOL SteelBarNumberRulesDialog::OnCommand(WPARAM wParam, LPARAM lParam)
{
    UINT nID = LOWORD(wParam);
    UINT nNotificationCode = HIWORD(wParam);

    // 如果消息是BN_CLICKED，并且nID在我们动态分配的关闭按钮ID范围内
    if (nNotificationCode == BN_CLICKED && nID >= IDC_DYNAMIC_CLOSE_BASE && nID <= IDC_DYNAMIC_CLOSE_MAX)
    {
        OnCloseDynamicCtrl(); // 调用处理函数
        return TRUE; // 表示已处理
    }
    return CDialogEx::OnCommand(wParam, lParam);
}

void SteelBarNumberRulesDialog::InitListHeader()
{
    // 确保List控件已关联
    if (!m_lstView.GetSafeHwnd())
        return;
    //LoadNumberingFormatToList(vecRebarRuleItems[0].vecNumberingFormat);

    m_lstView.ModifyStyle(0, LVS_REPORT);

    // 设置扩展样式：整行选择、网格线、复选框（如果需要多选删除）
    m_lstView.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    m_lstView.InsertColumn(0, _T("序号"), LVCFMT_CENTER, 100);    // 第一列，居中对齐，宽度50
    m_lstView.InsertColumn(1, _T("类型"), LVCFMT_CENTER, 150);     // 第二列，左对齐，宽度100
    m_lstView.InsertColumn(2, _T("内容"), LVCFMT_CENTER, 150);     // 第三列，左对齐，宽度200
    m_lstView.InsertColumn(3, _T("示例"), LVCFMT_CENTER, 150);     // 第四列，左对齐，宽度150

    // 设置字体（可选）
    CFont font;
    font.CreatePointFont(90, _T("宋体"));  // 9号宋体
    m_lstView.SetFont(&font);
    font.Detach();  // 分离字体对象，避免析构时被删除
}

void SteelBarNumberRulesDialog::DeleteSelectedItems()
{
    // 确保 ListCtrl 已关联
    if (!m_lstView.GetSafeHwnd())
        return;

    // 获取当前选中项的索引（单选模式）
    int nSelectedItem = m_lstView.GetNextItem(-1, LVNI_SELECTED);
    if (nSelectedItem == -1)
    {
        AfxMessageBox(_T("请先选中要删除的行！"));
        return;
    }
    CString strText;
    strText = m_lstView.GetItemText(nSelectedItem, 1); // 第二列索引为1
     // 从界面删除行
    m_lstView.DeleteItem(nSelectedItem);
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);
    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            for (auto it = item.vecNumberingFormat.begin();
                it != item.vecNumberingFormat.end(); /* 无自增 */)
            {
                if (strText == it->Type)
                {
                    it = item.vecNumberingFormat.erase(it);
                    break;
                }
                else
                {
                    ++it;
                }
            }
        }
    }
}

void SteelBarNumberRulesDialog::OnCbnSelchangeComboRnrSetPriori()
{

}
void SteelBarNumberRulesDialog::OnCloseDynamicCtrl()
{
}

BOOL SteelBarNumberRulesDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // 初始化List控件表头
    InitListHeader();
    for (auto item : vecRebarRuleItems)
    {
        m_cmbNumberingRules.AddString(item.RuleName);
    }
    m_cmbPriority1.AddString(L"钢筋直径");
    m_cmbPriority1.AddString(L"钢筋等级");
    m_cmbPriority1.AddString(L"钢筋类型");
    m_cmbPriority1.AddString(L"钢筋部位");
    //m_cmbPriority1.AddString(L"钢筋形状");
    m_cmbPriority1.SetCurSel(0);

    m_cmbPriority2.AddString(L"钢筋长度");
    m_cmbPriority2.SetCurSel(0);

    CRect rcClient;
    m_staticBasic1.GetWindowRect(&rcClient);
    ScreenToClient(&rcClient);  // 关键转换！     
    m_newCtrlright1 = rcClient.right;
    m_newCtrlbottom1 = rcClient.top - 5;

    CRect rcClient2;
    m_staticBasic2.GetWindowRect(&rcClient2);
    ScreenToClient(&rcClient2);  // 关键转换！     
    m_newCtrlright2 = rcClient2.right;
    m_newCtrlbottom2 = rcClient2.top - 5;

    InitData();
    return TRUE;
}

void SteelBarNumberRulesDialog::LoadNumberingRules(CString rulename)
{
    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == rulename)
        {
            // 设置默认选中状态
            if (item.RuleBased)
            {
                m_chkSort.SetCheck(BST_CHECKED);
            }
            else
            {
                m_chkSort.SetCheck(BST_UNCHECKED);
            }

            LoadNumberingFormatToList(item.vecNumberingFormat);
            SortingPriority(item);
            LoadNumeralOrder();
        }
    }
}

void SteelBarNumberRulesDialog::SortingPriority(RebarRuleItem ruleitem)
{
    //清空数字排序优先级
    for (auto& pair : m_ctrlAssociationMap1)
    {
        if (pair.second && ::IsWindow(pair.second->m_hWnd))
        {
            pair.second->DestroyWindow();
            delete pair.second;
        }
    }
    m_ctrlAssociationMap1.clear();
    CRect rcClient;
    m_staticBasic1.GetWindowRect(&rcClient);
    ScreenToClient(&rcClient);  // 关键转换！     
    m_newCtrlright1 = rcClient.right;
    m_newCtrlbottom1 = rcClient.top - 5;

    //清空字母排序优先级
    for (auto& pair : m_ctrlAssociationMap2)
    {
        if (pair.second && ::IsWindow(pair.second->m_hWnd))
        {
            pair.second->DestroyWindow();
            delete pair.second;
        }
    }
    m_ctrlAssociationMap2.clear();
    CRect rcClient2;
    m_staticBasic2.GetWindowRect(&rcClient2);
    ScreenToClient(&rcClient2);  // 关键转换！     
    m_newCtrlright2 = rcClient2.right;
    m_newCtrlbottom2 = rcClient2.top - 5;

    //加载数字排序优先级
    for (auto numSort : ruleitem.vecNumSort)
    {
        NewButton(m_newCtrlright1, m_newCtrlbottom1, numSort, 0);
    }
    //加载字母排序优先级
    for (auto letterSort : ruleitem.vecLetterSort)
    {
        NewButton(m_newCtrlright2, m_newCtrlbottom2, letterSort, 1);
    }
}

void SteelBarNumberRulesDialog::OnBnClickedButtonRnrDelete()
{
    if (AfxMessageBox(_T("是否确认删除当前规则？"), MB_YESNO | MB_ICONQUESTION) == IDYES)
    {
        CString strRuletext;
        m_cmbNumberingRules.GetWindowTextW(strRuletext);
        for (auto it = vecRebarRuleItems.begin(); it != vecRebarRuleItems.end(); )
        {
            if (it->RuleName == strRuletext)
            {
                it = vecRebarRuleItems.erase(it);
            }
            else
            {
                ++it;
            }
        }
        m_lstView.DeleteAllItems();  // 删除所有列表项
        for (auto& pair : m_ctrlAssociationMap1)
        {
            if (pair.second && ::IsWindow(pair.second->m_hWnd))
            {
                pair.second->DestroyWindow();
                delete pair.second;
            }
        }
        m_ctrlAssociationMap1.clear();

        //清空字母排序优先级
        for (auto& pair : m_ctrlAssociationMap2)
        {
            if (pair.second && ::IsWindow(pair.second->m_hWnd))
            {
                pair.second->DestroyWindow();
                delete pair.second;
            }
        }
        m_ctrlAssociationMap2.clear();
        //重新加载下拉框数据
        m_cmbNumberingRules.ResetContent();
        for (auto item : vecRebarRuleItems)
        {
            m_cmbNumberingRules.AddString(item.RuleName);
        }
        m_cmbNumberingRules.SetCurSel(0);

        CString str_text;
        m_cmbNumberingRules.GetWindowTextW(str_text);
        if (!vecRebarRuleItems.empty())
        {
            LoadNumberingRules(str_text);
        }
    }
}

void SteelBarNumberRulesDialog::OnBnClickedButtonRnrNew()
{
    CString strNumberingRule;
    PublicRenameDialog dlg(_T("新增编号规则方案"), _T("方案名"));
    dlg.DoModal();
    strNumberingRule = dlg.GetInputValue();

    RebarRuleItem rebarRule;
    rebarRule.RuleName = strNumberingRule;
    vecRebarRuleItems.push_back(rebarRule);

    int nNewIndex = m_cmbNumberingRules.AddString(strNumberingRule);
    m_cmbNumberingRules.SetCurSel(nNewIndex);

    LoadNumberingRules(strNumberingRule);
    //置空预览项
    m_staPreview.SetWindowTextW(L"");
}

void SteelBarNumberRulesDialog::SetNumeralOrder()
{
    UpdateData(TRUE);  // 将界面数据更新到变量
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);
    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            switch (m_nSelectedRadioID) {
            case 0:
                item.NumeralOrder = 0;
                break;
            case 1:
                item.NumeralOrder = 1;
                break;
            case 2:
                item.NumeralOrder = 2;
                break;
            }
        }
    }
}

void SteelBarNumberRulesDialog::OnBnClickedButton3ReinForSet()
{
    AfxMessageBox(L"保存成功!");
}

void SteelBarNumberRulesDialog::LoadNumeralOrder()
{
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);
    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            if (item.NumeralOrder == 0)
            {
                CheckRadioButton(IDC_RADIO_RNR_BOTTOM_TO_TOP, IDC_RADIO_RNR_TOP_TO_BOTTOM, IDC_RADIO_RNR_BOTTOM_TO_TOP);
            }
            else if (item.NumeralOrder == 1)
            {
                CheckRadioButton(IDC_RADIO_RNR_BOTTOM_TO_TOP, IDC_RADIO_RNR_TOP_TO_BOTTOM, IDC_RADIO_RNR_LEFT_TO_RIGHT);
            }
            else
            {
                CheckRadioButton(IDC_RADIO_RNR_BOTTOM_TO_TOP, IDC_RADIO_RNR_TOP_TO_BOTTOM, IDC_RADIO_RNR_TOP_TO_BOTTOM);
            }
        }
    }
}

void SteelBarNumberRulesDialog::OnBnClickedButtonRnrPreview()
{
    CFont m_fontBold;
    m_fontBold.CreatePointFont(100, _T("黑体"));
    m_staPreview.SetFont(&m_fontBold);
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);

    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            CString strPreview = CharacterVoncatenation(item.vecNumberingFormat);
            m_staPreview.SetWindowTextW(strPreview);
            item.PreviewNumberingFormat = strPreview;
        }
    }
}

void SteelBarNumberRulesDialog::AddListItem(int nIndex, LPCTSTR lpszType, LPCTSTR lpszContent, LPCTSTR lpszExample)
{
    // 确保List控件已关联
    if (!m_lstView.GetSafeHwnd())
        return;

    // 插入新行
    int nItem = m_lstView.InsertItem(m_lstView.GetItemCount(), _T(""));

    // 设置各列数据
    CString strIndex;
    strIndex.Format(_T("%d"), nIndex);
    m_lstView.SetItemText(nItem, 0, strIndex);          // 序号列
    m_lstView.SetItemText(nItem, 1, lpszType);           // 类型列
    m_lstView.SetItemText(nItem, 2, lpszContent);        // 内容列
    m_lstView.SetItemText(nItem, 3, lpszExample);        // 示例列
}

CString  SteelBarNumberRulesDialog::CharacterVoncatenation(vector< NumberingFormat>& vecNumberingFormat)
{
    CString strDigital = FindExampleByType(_T("数字"), vecNumberingFormat);
    CString strText = FindExampleByType(_T("文本"), vecNumberingFormat);
    CString strSymbol = FindExampleByType(_T("序号"), vecNumberingFormat);
    // 拼接为 "数字-文本-符号" 格式
    CString strResult;
    strResult.Format(_T("%s-%s-%s"),
        strDigital, strText, strSymbol);
    return strResult;
}

void SteelBarNumberRulesDialog::OnBnClickedButtonDeleteExecl()
{
    if (AfxMessageBox(_T("是否确认删除当前规则？"), MB_YESNO | MB_ICONQUESTION) == IDYES)
    {
        DeleteSelectedItems();
    }
}

CString SteelBarNumberRulesDialog::FindExampleByType(const CString& strType, vector<NumberingFormat> &vecNumberingFormat)
{
    for (const auto& item : vecNumberingFormat)
    {
        if (item.Type == strType)
        {
            return item.EXample;
        }
    }
    return _T(""); // 未找到
}

void SteelBarNumberRulesDialog::OnBnClickedButtonRnrAdd()
{
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);
    bool isNull = false;
    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            if (item.vecNumberingFormat.empty())
            {
                isNull = true;
            }
        }
    }

    if (strRuletext == L"")
    {

        AfxMessageBox(L"请先添加编号规则方案!");
        return;
    }

    // 获取当前行数
    int nCount = m_lstView.GetItemCount();
    NewNumberingFormat dlg;
    if (dlg.DoModal() == IDOK) // 用户点击了确认
    {
        // 获取返回的三个 CString 数据
        CString strNewType = dlg.m_strMainCategory;
        CString strNewContent = dlg.m_strSubCategory;
        CString strNewExample = dlg.m_strEdit;

        NumberingFormat numberingFormat;
        numberingFormat.Type = strNewType;
        numberingFormat.Substance = strNewContent;
        numberingFormat.EXample = strNewExample;
        CString strRuletext;
        m_cmbNumberingRules.GetWindowTextW(strRuletext);
        for (auto& item : vecRebarRuleItems)
        {
            if (item.RuleName == strRuletext)
            {
                item.vecNumberingFormat.push_back(numberingFormat);
            }
        }
        AddListItem(nCount + 1, strNewType, strNewContent, strNewExample);
    }
}

void SteelBarNumberRulesDialog::OnBnClickedButtonRnrReset1()
{
    for (auto& pair : m_ctrlAssociationMap1)
    {
        if (pair.second && ::IsWindow(pair.second->m_hWnd))
        {
            pair.second->DestroyWindow();
            delete pair.second;
        }
    }
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);

    for (auto &item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            item.vecNumSort.clear();
        }
    }
    CRect rcClient;
    m_staticBasic1.GetWindowRect(&rcClient);
    ScreenToClient(&rcClient);  // 关键转换！     
    m_newCtrlright1 = rcClient.right;
    m_newCtrlbottom1 = rcClient.top - 5;
}

void SteelBarNumberRulesDialog::OnBnClickedButtonRnrAdd1()
{
    CString strPriorityRate;
    m_cmbPriority1.GetWindowTextW(strPriorityRate);


    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);

    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            bool isExist = false;
            for (auto& NumSort : item.vecNumSort)
            {
                if (strPriorityRate == NumSort)
                {
                    isExist = true;
                    CString strMessage;
                    strMessage.Format(_T("%s 优先级已存在,请勿重复添加"), strPriorityRate);
                    AfxMessageBox(strMessage, MB_OK | MB_ICONWARNING);
                    return;
                }
            }
            if (!isExist)
            {
                item.vecNumSort.push_back(strPriorityRate);
                NewButton(m_newCtrlright1, m_newCtrlbottom1, strPriorityRate, 0);
            }
        }
    }
}

void SteelBarNumberRulesDialog::OnBnClickedButtonRnrReset2()
{
    for (auto& pair : m_ctrlAssociationMap2)
    {
        if (pair.second && ::IsWindow(pair.second->m_hWnd))
        {
            pair.second->DestroyWindow();
            delete pair.second;
        }
    }
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);

    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            item.vecLetterSort.clear();
        }
    }
    CRect rcClient;
    m_staticBasic2.GetWindowRect(&rcClient);
    ScreenToClient(&rcClient);  // 关键转换！     
    m_newCtrlright2 = rcClient.right;
    m_newCtrlbottom2 = rcClient.top - 5;
}

void SteelBarNumberRulesDialog::OnBnClickedButtonRnrAdd2()
{
    CString strPriorityRate;
    m_cmbPriority2.GetWindowTextW(strPriorityRate);
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);

    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            bool isExist = false;
            for (auto& item : item.vecLetterSort)
            {
                isExist = true;
                CString strMessage;
                strMessage.Format(_T("%s 优先级已存在,请勿重复添加"), strPriorityRate);
                AfxMessageBox(strMessage, MB_OK | MB_ICONWARNING);
                return;
            }
            if (!isExist)
            {
                item.vecLetterSort.push_back(strPriorityRate);
                NewButton(m_newCtrlright2, m_newCtrlbottom2, strPriorityRate, 1);
            }
        }
    }
}

void SteelBarNumberRulesDialog::OnBnClickedOk()
{
    OnBnClickedButtonRnrPreview();
    CDialogEx::OnOK();
}

void SteelBarNumberRulesDialog::OnBnClickedCancel()
{
    // TODO: 在此添加控件通知处理程序代码
    CDialogEx::OnCancel();
}

void SteelBarNumberRulesDialog::InitData()
{
    // 编号格式项示例数据
    NumberingFormat format1 = {
        _T("数字"),          // Type
        _T("钢筋ID"),      // Substance
        _T("122")            // EXample
    };

    NumberingFormat format2 = {
        _T("文本"),        // Type
        _T("配筋体名称"),      // Substance
        _T("双柱墩")           // EXample
    };

    NumberingFormat format3 = {
        _T("序号"),          // Type
        _T("-"),      // Substance
        _T("1a")       // EXample
    };

    // 规则项结构体示例数据
    RebarRuleItem ruleItem =
    {
        _T("梁钢筋编号规则"), // RuleName
        TRUE,                // RuleBased
        _T("122-双柱墩-1a"),  // PreviewNumberingFormat
        {format1, format2, format3}, // vecNumberingFormat
        {_T("钢筋直径"), _T("钢筋等级"), _T("钢筋类型")}, // vecNumSort
        { _T("钢筋长度")},       // vecLetterSort
        1                    // 
    };
    vecRebarRuleItems.push_back(ruleItem);
    CString strSelected = L"梁钢筋编号规则";
    m_cmbNumberingRules.AddString(strSelected);
    m_cmbNumberingRules.SetCurSel(0);
    LoadNumberingRules(strSelected);
}

void SteelBarNumberRulesDialog::OnCbnSelchangeComboRnrNumberRuleScheme()
{
    int nCurSel = m_cmbNumberingRules.GetCurSel();
    if (nCurSel != CB_ERR) // 确保有选中项
    {
        CString strSelected;
        m_cmbNumberingRules.GetLBText(nCurSel, strSelected);
        LoadNumberingRules(strSelected);
    }
}

void SteelBarNumberRulesDialog::OnBnClickedRadioRnrSort()
{
    // TODO: 在此添加控件通知处理程序代码
}
void SteelBarNumberRulesDialog::OnBnClickedRadioRnrBottomToTop()
{
    SetNumeralOrder();
}
void SteelBarNumberRulesDialog::OnBnClickedCheckRnrSort()
{
    // 判断复选框是否选中
    CString strRuletext;
    m_cmbNumberingRules.GetWindowTextW(strRuletext);
    for (auto& item : vecRebarRuleItems)
    {
        if (item.RuleName == strRuletext)
        {
            item.RuleBased = (m_chkSort.GetCheck() == BST_CHECKED);
            break;
        }
    }
}

void SteelBarNumberRulesDialog::OnBnClickedRadioRnrLeftToRight()
{
    SetNumeralOrder();
}

void SteelBarNumberRulesDialog::OnBnClickedRadioRnrTopToBottom()
{
    SetNumeralOrder();
}
void testSteelBarNumberRulesDialog()
{
    if (!ReinDataFun::getCCLicense(L"钢筋编号规则"))
        return;

    SteelBarNumberRulesDialog* pop = SteelBarNumberRulesDialog::GetInstance();
    pop->ShowWindow(SW_SHOW);
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("SteelBarNumberRules"), &testSteelBarNumberRulesDialog);
AutoDoRegisterFunctionsEnd