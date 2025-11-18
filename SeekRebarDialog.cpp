// SeekRebarDialog.cpp: 实现文件
//

#include "pch.h"
#include "SeekRebarDialog.h"
#include "afxdialogex.h"
#include "AutomaticDumberDialog.h"


// SeekRebarDialog 对话框

IMPLEMENT_DYNAMIC(SeekRebarDialog, CDialogEx)

SeekRebarDialog::SeekRebarDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_SEEK_REBAR, pParent)
{

}

SeekRebarDialog::~SeekRebarDialog()
{
}

void SeekRebarDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_SEEK_REBAR, m_lstView);
	DDX_Control(pDX, IDC_BUTTON_SEEK_REBAR, m_rdbSeek);
	DDX_Control(pDX, IDC_BUTTON_SELECT_SEEK_REBAR, m_rdbSelect);
	DDX_Control(pDX, IDC_CHECK_SEEK_REBAR, m_chkSeek);
	DDX_Control(pDX, IDC_EDIT_SEEK_REBAR, m_txtReber);
}

BEGIN_MESSAGE_MAP(SeekRebarDialog, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_SEEK_REBAR, &SeekRebarDialog::OnBnClickedButtonSeekRebar)
	ON_BN_CLICKED(IDC_BUTTONHIGHLIGHT_SEEK_REBAR, &SeekRebarDialog::OnBnClickedButtonhighlightSeekRebar)
	ON_BN_CLICKED(IDC_BUTTON_SELECT_SEEK_REBAR, &SeekRebarDialog::OnBnClickedButtonSelectSeekRebar)
	ON_BN_CLICKED(IDC_CHECK_SEEK_REBAR, &SeekRebarDialog::OnBnClickedCheckSeekRebar)
END_MESSAGE_MAP()

void SeekRebarDialog::GetRebarGroupDetailsData()
{
	if (!AutomaticDumberDialog::GetInstance()->isLoad)
	{
		AfxMessageBox(_T("未对钢筋进行编号!"), MB_ICONWARNING | MB_OK);
		return;
	}

	for (auto& rebarGroup : AutomaticDumberDialog::GetInstance()->vecTbdpLineRebarGroup)
	{
		SeekRebarData seekRebar;
		int iRebarGrade = rebarGroup->m_eRebarGrade;
		seekRebar.position = rebarGroup->m_strRebarBody + L"/" + rebarGroup->m_strGroupName;
		if (iRebarGrade == 0)
		{
			seekRebar.grade = L"HPB300";
		}
		else if (iRebarGrade == 1)
		{
			seekRebar.grade = L"HRB400";
		}
		else
		{
			seekRebar.grade = L"HRB500";
		}
		CString strRadius;
		strRadius.Format(_T("%g"), rebarGroup->m_dReinRadiusRG);
		seekRebar.diameter = strRadius;
		seekRebar.order = rebarGroup->m_strOrderG;
		for (auto& item : rebarGroup->m_vecRebar)
		{

			seekRebar.entityId = item;
			m_vecSeekRebarData.push_back(seekRebar);
		}
	}
	int i = 0;
	for (auto& item : m_vecSeekRebarData)
	{
		CString strValue;
		strValue.Format(_T("%d"), i);
		// 插入主项（序号）
		int nItem = m_lstView.InsertItem(i, strValue);
		// 设置子项数据
		CString strEntityId;
		strEntityId.Format(_T("%llu"), item.entityId.m_entityId);
		m_lstView.SetItemText(nItem, 1, strEntityId);
		m_lstView.SetItemText(nItem, 2, item.position);
		m_lstView.SetItemText(nItem, 3, item.grade);
		m_lstView.SetItemText(nItem, 4, item.diameter);
		i++;
	}
}
// 分割字符串
std::vector<CString> SplitCString(const CString& str, TCHAR delimiter)
{
	std::vector<CString> tokens;
	int pos = 0;
	CString token;

	while (AfxExtractSubString(token, str, pos, delimiter))
	{
		tokens.push_back(token.Trim());
		pos++;
	}

	return tokens;
}

void SeekRebarDialog::LoadListData(const CString& strOrderList)
{
	m_lstView.DeleteAllItems();
	vecPEntityId.clear();
	std::vector<CString> orderTokens = SplitCString(strOrderList, _T(';'));
	int i = 0;
	for (auto& item : m_vecSeekRebarData)
	{
		for (const auto& order : orderTokens)
		{
			if (ReinDataFun::GetTextAfterLastDash(item.order) == order)
			{
				CString strValue;
				strValue.Format(_T("%d"), i);
				// 插入主项（序号）
				int nItem = m_lstView.InsertItem(i, strValue);

				// 设置子项数据
				CString strEntityId;
				strEntityId.Format(_T("%llu"), item.entityId.m_entityId);
				m_lstView.SetItemText(nItem, 1, strEntityId);
				m_lstView.SetItemText(nItem, 2, item.position);
				m_lstView.SetItemText(nItem, 3, item.grade);
				m_lstView.SetItemText(nItem, 4, item.diameter);
				vecPEntityId.push_back(item.entityId);
				i++;
			}
		}
	}
}

void SeekRebarDialog::OnBnClickedButtonSeekRebar()
{
	CString strOrderList;
	m_txtReber.GetWindowTextW(strOrderList);
	LoadListData(strOrderList);
}

void SeekRebarDialog::OnBnClickedButtonhighlightSeekRebar()
{
	// TODO: 在此添加控件通知处理程序代码
}

void SeekRebarDialog::OnBnClickedButtonSelectSeekRebar()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPModelBaseP ptrModel = pProject->getActiveModel();

	BPSelectionSetManager::getInstance().emptyAll();
	for (auto& item : vecPEntityId)
	{
		//高亮筛选钢筋
		BPEntityPtr ptrEntity = pProject->getEntityById(item);
		if (ptrEntity.isNull())
			return;
		BPSelectionSetManager::getInstance().addEntity(ptrEntity.get());
	}
}

void SeekRebarDialog::OnBnClickedCheckSeekRebar()
{
	// TODO: 在此添加控件通知处理程序代码
}

BOOL SeekRebarDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();

    // 确保List控件已关联
    if (!m_lstView.GetSafeHwnd())
        return false;
    //LoadNumberingFormatToList(vecRebarRuleItems[0].vecNumberingFormat);

    m_lstView.ModifyStyle(0, LVS_REPORT);

    // 设置扩展样式：整行选择、网格线、复选框（如果需要多选删除）
    m_lstView.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    m_lstView.InsertColumn(0, _T("序号"), LVCFMT_CENTER, 100);    // 第一列，居中对齐，宽度50
    m_lstView.InsertColumn(1, _T("钢筋ID"), LVCFMT_CENTER, 150);     // 第二列，左对齐，宽度100
    m_lstView.InsertColumn(2, _T("钢筋位置"), LVCFMT_CENTER, 150);     // 第三列，左对齐，宽度200
    m_lstView.InsertColumn(3, _T("钢筋等级"), LVCFMT_CENTER, 150);     // 第四列，左对齐，宽度150
    m_lstView.InsertColumn(4, _T("钢筋直径"), LVCFMT_CENTER, 150);     // 第四列，左对齐，宽度150

    // 设置字体（可选）
    CFont font;
    font.CreatePointFont(90, _T("宋体"));  // 9号宋体
    m_lstView.SetFont(&font);
    font.Detach();  // 分离字体对象，避免析构时被删除
	GetRebarGroupDetailsData();
	return TRUE;  
}

void SeekRebar()
{
    SeekRebarDialog* pop = new SeekRebarDialog();
	pop->Create(IDD_DIALOG_SEEK_REBAR,NULL);
	pop->ShowWindow(SW_SHOW);
	pop->CenterWindow();
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("SeekRebar"), &SeekRebar);
AutoDoRegisterFunctionsEnd