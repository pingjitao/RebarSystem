// GenericFaceLayoutRebarDlg.cpp: 实现文件
//

#include "pch.h"
#include "GenericFaceLayoutRebarDlg.h"
#include "afxdialogex.h"


// GenericFaceLayoutRebarDlg 对话框
CString strIniPath = _T("");
void LoadAllSectionsFromIni();
BOOL RenameIniSection(LPCTSTR lpszOldSection, LPCTSTR lpszNewSection, LPCTSTR lpszFileName);
/*------------------------------- TemplateRename(通用配筋面)对话框 -------------------------------*/
// GenericFaceLayoutRebarDlg 对话框
IMPLEMENT_DYNAMIC(GenericFaceLayoutRebarDlg, CDialogEx)
GenericFaceLayoutRebarDlg* GenericFaceLayoutRebarDlg::_GenericFaceDlgPtr = NULL;
GenericFaceLayoutRebarDlg::GenericFaceLayoutRebarDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_GENERIC_REBAR_FACE, pParent)
{

}

GenericFaceLayoutRebarDlg::~GenericFaceLayoutRebarDlg()
{
}

GenericFaceLayoutRebarDlg* GenericFaceLayoutRebarDlg::getInstance()
{
	if (_GenericFaceDlgPtr == NULL)
	{
		_GenericFaceDlgPtr = new GenericFaceLayoutRebarDlg();
		PBBimModuleResourceOverride resOverride;
		_GenericFaceDlgPtr->Create(IDD_DLG_GENERIC_REBAR_FACE, NULL); // pParentWnd通常是主窗口或父窗口的指针
	}

	_GenericFaceDlgPtr->ShowWindow(SW_SHOW);
	_GenericFaceDlgPtr->CenterWindow();
	return _GenericFaceDlgPtr;
}

void GenericFaceLayoutRebarDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_LIST_TEMPLATA, m_ListCtrlTemplate);
}

BOOL GenericFaceLayoutRebarDlg::OnInitDialog()
{
	if (strIniPath.GetLength() <= 2)
	{
		TCHAR path[MAX_PATH];
		if (GetModuleFileName(NULL, path, MAX_PATH) > 0) {
			// 提取目录部分（去掉可执行文件名）
			CString strFullPath(path);
			int nLastSlash = strFullPath.ReverseFind(_T('\\'));
			if (nLastSlash != -1) {
				CString strAppDir = strFullPath.Left(nLastSlash + 1);
				strIniPath.Format(_T("%sTBDP\\Rebar\\res\\GenericFace.ini"), strAppDir);
			}
		}
	}

	CenterWindow(this);

	CDialogEx::OnInitDialog();
	CenterWindow(this);

	// 设置列表控件样式
	m_ListCtrlTemplate.ModifyStyle(0, LVS_REPORT);
	m_ListCtrlTemplate.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	// 添加列
	m_ListCtrlTemplate.InsertColumn(0, _T("钢筋模板"), LVCFMT_LEFT, 250);

	LoadAllSectionsFromIni();
	return TRUE;
}


BEGIN_MESSAGE_MAP(GenericFaceLayoutRebarDlg, CDialogEx)
	
	ON_BN_CLICKED(IDOK, &GenericFaceLayoutRebarDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_DELETE_TEMPLATE, &GenericFaceLayoutRebarDlg::OnBnClickedBtnDeleteTemplate)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST_TEMPLATA, &GenericFaceLayoutRebarDlg::OnLvnItemchangedListTemplata)
END_MESSAGE_MAP()


// GenericFaceLayoutRebarDlg 消息处理程序
void GenericFaceLayoutRebarDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnOK();
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getActiveProject();
	// 获取模板数据
	POSITION pos = m_ListCtrlTemplate.GetFirstSelectedItemPosition();
	if (pos == NULL)
		return;
	int nSelected = m_ListCtrlTemplate.GetNextSelectedItem(pos);

	ReinDataFun::RebarTemplate* pbTemp = new ReinDataFun::RebarTemplate();
	bool bGetdata = ReinDataFun::GetTemplateDataByName(m_ListCtrlTemplate.GetItemText(nSelected, 0), strIniPath, pbTemp);
	if (!bGetdata)
		return;

	int nSelectNum = BPSelectionSetManager::getInstance().getCount();
	if (nSelectNum <= 0)
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择配筋面类实体！"));
		return;
	}
	for (int i = 0; i < nSelectNum; i++)
	{
		BPEntityPtr selectEntPtr = BPSelectionSetManager::getInstance().getEntityByIndex(i);
		PString pstrClassName;
		selectEntPtr->getClassName(pstrClassName);
		if (pstrClassName != PBM_CLASS_ReinforcementFace_W)
			continue;

		ReinDataFun::GenericLineRebarToPlane(selectEntPtr, pbTemp);
	}
}

void GenericFaceLayoutRebarDlg::OnBnClickedBtnDeleteTemplate()
{
	// TODO: 在此添加控件通知处理程序代码
	CString strSelected = _T("");
	// 获取选中项的位置
	POSITION pos = m_ListCtrlTemplate.GetFirstSelectedItemPosition();
	if (pos != NULL)
	{
		// 获取选中项的索引
		int nSelected = m_ListCtrlTemplate.GetNextSelectedItem(pos);

		// 获取第一列的文本
		strSelected = m_ListCtrlTemplate.GetItemText(nSelected, 0);
	}

	if (strSelected.IsEmpty())
	{
		AfxMessageBox(_T("请先选择一个要删除的模板！"));
		return;
	}

	CString strMsg;
	strMsg.Format(_T("确定要永久删除模板 '%s' 吗？此操作不可撤销！"), strSelected);

	if (AfxMessageBox(strMsg, MB_YESNO | MB_ICONWARNING) != IDYES)
		return;

	// 检查文件是否存在
	if (GetFileAttributes(strIniPath) == INVALID_FILE_ATTRIBUTES)
	{
		AfxMessageBox(_T("配置文件不存在！"));
		return;
	}

	// 执行删除
	if (WritePrivateProfileString(strSelected, NULL, NULL, strIniPath))
	{
		// 从列表控件中移除
		POSITION pos = m_ListCtrlTemplate.GetFirstSelectedItemPosition();
		if (pos != NULL)
		{
			int nSelected = m_ListCtrlTemplate.GetNextSelectedItem(pos);
			m_ListCtrlTemplate.DeleteItem(nSelected);

			// 如果列表不为空，自动选择下一项
			if (m_ListCtrlTemplate.GetItemCount() > 0)
			{
				if (nSelected >= m_ListCtrlTemplate.GetItemCount())
					nSelected = m_ListCtrlTemplate.GetItemCount() - 1;

				m_ListCtrlTemplate.SetItemState(nSelected, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
			}
		}

		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"模板删除成功！"));
	}
	else	
		AfxMessageBox(_T("删除失败，可能是文件被占用或没有写入权限！"));
}

void GenericFaceLayoutRebarDlg::OnLvnItemchangedListTemplata(NMHDR* pNMHDR, LRESULT* pResult)
{
	LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);

	// 检查是否双击了有效项
	if (pNMItemActivate->iItem >= 0)
	{

		// 获取当前选中的模板名称
		CString strOldName = _T("");

		POSITION pos = m_ListCtrlTemplate.GetFirstSelectedItemPosition();
		if (pos != NULL)
		{
			int nSelected = m_ListCtrlTemplate.GetNextSelectedItem(pos);
			strOldName = m_ListCtrlTemplate.GetItemText(nSelected, 0);
		}

		if (strOldName.IsEmpty())
		{
			AfxMessageBox(_T("请先选择一个模板！"));
			return;
		}

		// 获取新名称
		CString strNewName;
		TemplateRenameDlg dlg;
		dlg.m_strTemplateReName = strOldName;
		if (dlg.DoModal() != IDOK)
			return;

		strNewName = dlg.GetInputText();
		strNewName.Trim();

		if (strNewName.IsEmpty() || strNewName == strOldName)
			return;

		// 检查新名称是否已存在
		TCHAR szBuffer[256];
		DWORD dwSize = GetPrivateProfileSection(strNewName, szBuffer, 256, strIniPath);
		if (dwSize > 0)
		{
			AfxMessageBox(_T("该模板名称已存在，请使用其他名称！"));
			return;
		}

		// 执行重命名
		if (RenameIniSection(strOldName, strNewName, strIniPath))
		{
			// 更新列表控件
			POSITION pos = m_ListCtrlTemplate.GetFirstSelectedItemPosition();
			if (pos != NULL)
			{
				int nSelected = m_ListCtrlTemplate.GetNextSelectedItem(pos);
				m_ListCtrlTemplate.SetItemText(nSelected, 0, strNewName);
			}

			BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"重命名成功!"));
		}
		else
		{
			AfxMessageBox(_T("重命名失败！"));
		}
	}
	

	*pResult = 0;
}

/*------------------------------- TemplateRename(通用配筋面)对话框 -------------------------------*/
// TemplateRename 对话框
IMPLEMENT_DYNAMIC(TemplateRenameDlg, CDialogEx)

TemplateRenameDlg::TemplateRenameDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_TEMPLATE_RENAME, pParent)
{

}

TemplateRenameDlg::~TemplateRenameDlg()
{
}

void TemplateRenameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_TEMPLATE_RENAME, m_strTemplateReName);
}

BOOL TemplateRenameDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	return TRUE;
}


BEGIN_MESSAGE_MAP(TemplateRenameDlg, CDialogEx)
END_MESSAGE_MAP()


// TemplateRename 消息处理程序


/*------------------------------- 非对话框函数 -------------------------------*/
void LoadAllSectionsFromIni()
{
	// 获取所有节名称
	TCHAR szSections[4096] = { 0 };
	DWORD dwSize = GetPrivateProfileSectionNames(szSections, 4096, strIniPath);

	if (dwSize > 0)
	{
		GenericFaceLayoutRebarDlg* dlg = GenericFaceLayoutRebarDlg::getInstance();
		TCHAR* pSection = szSections;
		int nIndex = 0;

		while (*pSection != 0)
		{
			CString strSection = pSection;
			// 添加到列表
				// 添加数据
			dlg->m_ListCtrlTemplate.InsertItem(nIndex, strSection);
			
			nIndex++;
			pSection += _tcslen(pSection) + 1;  // 移动到下一个节名称
		}
	}
}

// 重命名 INI 文件中的节
BOOL RenameIniSection(LPCTSTR lpszOldSection, LPCTSTR lpszNewSection, LPCTSTR lpszFileName)
{
	// 1. 读取原节的所有键值对
	TCHAR szBuffer[4096];
	DWORD dwSize = GetPrivateProfileSection(lpszOldSection, szBuffer, 4096, lpszFileName);

	if (dwSize == 0)
	{
		// 原节不存在
		return FALSE;
	}

	// 2. 将键值对写入新节
	TCHAR* pEntry = szBuffer;
	while (*pEntry != _T('\0'))
	{
		CString strEntry = pEntry;
		int nEqualPos = strEntry.Find(_T('='));

		if (nEqualPos != -1)
		{
			CString strKey = strEntry.Left(nEqualPos);
			CString strValue = strEntry.Mid(nEqualPos + 1);

			// 写入新节
			WritePrivateProfileString(lpszNewSection, strKey, strValue, lpszFileName);
		}

		pEntry += _tcslen(pEntry) + 1; // 移动到下一个条目
	}

	// 3. 删除原节
	WritePrivateProfileString(lpszOldSection, NULL, NULL, lpszFileName);

	return TRUE;
}

void CreateGenericFaceDlg()
{
	if (!ReinDataFun::getCCLicense(L"通用配筋面配筋"))
		return;

	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"通用配筋面配筋"));
	GenericFaceLayoutRebarDlg::getInstance();

}

void DrawCube()
{
	int nLength = 3000;
	int nWidth = 4000;
	int nHeight = 5000;

	BPGraphicsPtr ptrGraphic = BIMBase::Core::BPApplication::getInstance().getProjectManager()->getActiveProject()->getActiveModel()->createPhysicalGraphics();
	if (ptrGraphic.isNull())
		return;

	//绘制底部外轮廓
	GeCurveArrayPtr ptrOutLines = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
	pvector<GePoint3d> pts;
	IGeCurveBasePtr ptrLine;

	pts.push_back(GePoint3d::create(0, -nWidth / 2, 0));
	pts.push_back(GePoint3d::create(nLength, -nWidth / 2, 0));
	pts.push_back(GePoint3d::create(nLength, nWidth / 2, 0));
	pts.push_back(GePoint3d::create(0, nWidth / 2, 0));
	pts.push_back(GePoint3d::create(0, -nWidth / 2, 0));
	ptrLine = IGeCurveBase::createLineString(pts);
	ptrOutLines->push_back(ptrLine);

	//向Z方向拉伸
	GeVec3d vec = GeVec3d::create(0, 0, nHeight);
	GeExtrusionInfo extrData(ptrOutLines, vec, true);
	IGeSolidBasePtr ptrExtrusion = IGeSolidBase::createGeExtrusion(extrData);
	ptrGraphic->addGeSolidBase(*ptrExtrusion);
	ptrGraphic->save();
}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("CreateGenericFaceDlg"), &CreateGenericFaceDlg);
BPToolsManager::registerFun(_T("DrawCube"), &DrawCube);
AutoDoRegisterFunctionsEnd

