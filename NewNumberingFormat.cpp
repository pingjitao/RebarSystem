// NewNumberingFormat.cpp: 实现文件
//

#include "pch.h"
#include "NewNumberingFormat.h"
#include "afxdialogex.h"


// NewNumberingFormat 对话框

IMPLEMENT_DYNAMIC(NewNumberingFormat, CDialogEx)

NewNumberingFormat::NewNumberingFormat(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_NEW_NUMBER_FORMAT, pParent)
{
}

NewNumberingFormat::~NewNumberingFormat()
{
}

void NewNumberingFormat::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_NUM_TEXT, m_cmbMainCategory);
	DDX_Control(pDX, IDC_COMBO_NUM_REBAR_NAME, m_cmbSubCategory);
	DDX_Control(pDX, IDC_EDIT_NUM_EXAMPLE, m_editInput);
}

BEGIN_MESSAGE_MAP(NewNumberingFormat, CDialogEx)
	ON_BN_CLICKED(IDOK, &NewNumberingFormat::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_COMBO_NUM_TEXT, &NewNumberingFormat::OnCbnSelchangeComboNumText)
END_MESSAGE_MAP()

BOOL NewNumberingFormat::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 初始化数据
	InitializeDropdownData();

	// 填充主下拉框（第一列内容）
	for (int i = 0; i < m_arrMainCategories.GetSize(); i++)
	{
		m_cmbMainCategory.AddString(m_arrMainCategories.GetAt(i));
	}
	m_cmbMainCategory.SetCurSel(0); // 默认选中第一项

	// 根据默认选择更新子下拉框
	UpdateSubCategoryDropdown();
	return TRUE;  
}

void NewNumberingFormat::OnBnClickedOk()
{
	// 获取主分类选择
	m_cmbMainCategory.GetWindowText(m_strMainCategory);
	// 获取子项选择
	m_cmbSubCategory.GetWindowText(m_strSubCategory);
	// 获取编辑框内容
	m_editInput.GetWindowText(m_strEdit);
	CDialogEx::OnOK(); 
}

void NewNumberingFormat::UpdateSubCategoryDropdown()
{
	CString strMainCategory;
	m_cmbMainCategory.GetWindowText(strMainCategory);
	m_cmbSubCategory.ResetContent();
	auto it = m_mapSubItems.find(strMainCategory);
	if (it != m_mapSubItems.end())
	{
		for (const auto& subItem : it->second)
		{
			m_cmbSubCategory.AddString(subItem);
		}
	}

	if (m_cmbSubCategory.GetCount() > 0)
	{
		m_cmbSubCategory.SetCurSel(0);
	}
}
void NewNumberingFormat::InitializeDropdownData()
{
	// 主分类选项
	m_arrMainCategories.Add(_T("数字"));
	m_arrMainCategories.Add(_T("文本"));
	m_arrMainCategories.Add(_T("符号"));
	m_arrMainCategories.Add(_T("序号"));
	// 数字 -> 钢筋ID
	vector<CString > vecNum;
	vecNum.push_back(_T("钢筋ID"));
	m_mapSubItems[L"数字"] = vecNum;

	// 文本 -> 多个子项
	m_mapSubItems[_T("文本")] = 
	{
		_T("钢筋名称"),
		_T("配筋体名称"),
		_T("钢筋类型"),
		_T("钢筋部位"),
		_T("钢筋等级"),
		_T("钢筋直径"),
		_T("钢筋形状")
	};

	// 符号 -> 默认符号
	m_mapSubItems[_T("符号")] = { _T("-") };
}

void NewNumberingFormat::OnCbnSelchangeComboNumText()
{
	UpdateSubCategoryDropdown();
}