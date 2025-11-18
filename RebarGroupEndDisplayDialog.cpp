// RebarGroupEndDisplayDialog.cpp: 实现文件
//

#include "pch.h"
#include "RebarGroupEndDisplayDialog.h"
#include "afxdialogex.h"
#include "RebarGroupManager.h"


// RebarGroupEndDisplayDialog 对话框

IMPLEMENT_DYNAMIC(RebarGroupEndDisplayDialog, CDialogEx)

RebarGroupEndDisplayDialog::RebarGroupEndDisplayDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_REBAR_GROUP_END_DISPLAY, pParent)
{

}

RebarGroupEndDisplayDialog::~RebarGroupEndDisplayDialog()
{
}

void RebarGroupEndDisplayDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(RebarGroupEndDisplayDialog, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_UNSELECT, &RebarGroupEndDisplayDialog::OnBnClickedButtonUnselect)
	ON_BN_CLICKED(IDOK, &RebarGroupEndDisplayDialog::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &RebarGroupEndDisplayDialog::OnBnClickedCancel)
END_MESSAGE_MAP()

void RebarGroupEndDisplayDialog::LoadRebarData()
{
    m_vecTbdpLineRebarGroup.clear();
    m_mapTbdpLineRebarGroup.clear();
	vector< TbdpLineRebar> vectempRebar;
	if (BPSelectionSetManager::getInstance().getCount() == 0)
	{
		AfxMessageBox(_T("请选择钢筋!"), MB_ICONWARNING);
		return;
	}
	for (int i = 0; i < BPSelectionSetManager::getInstance().getCount(); i++)
	{
		BPEntityPtr EntPtr = BPSelectionSetManager::getInstance().getEntityByIndex(i);

		if (!EntPtr)
			return;
		BPEntityId EntityId = EntPtr->getEntityId();
		RebarGroupManager* pop = RebarGroupManager::GetInstance();
		uint64_t ReberGroupID = pop->FindRebarGroupId(EntityId);

		// 如果不存在，则插入
		if (m_mapTbdpLineRebarGroup.find(ReberGroupID) == m_mapTbdpLineRebarGroup.end())
		{
			ReinDataFun::ReinGroupData* ReinGroupdata = pop->GetRebarGroupData(ReberGroupID);
			if (ReinGroupdata)
			{
				m_mapTbdpLineRebarGroup[ReberGroupID] = ReinGroupdata;
				m_vecTbdpLineRebarGroup.push_back(ReinGroupdata);
			}
		}
	}
}

void RebarGroupEndDisplayDialog::RebarTerminationSymbolManager(int start, int end)
{
    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)
        return;

    BPProjectP pProject = pProjectManager->getMainProject();
    if (pProject == nullptr)
        return;

    ::p3d::pset<::BIMBase::BPEntityId> entitiesToHighlight; // 要高亮的实体（头尾）
    ::p3d::pset<::BIMBase::BPEntityId> entitiesToHide;      // 要隐藏的实体（中间部分）

    for (auto& rebarGroup : m_vecTbdpLineRebarGroup)
    {
        int rebarCount = static_cast<int>(rebarGroup->m_vecRebar.size());
        if (rebarCount == 0)
            continue;

        // 计算实际要处理的头尾数量
        int headCount = std::min(start, rebarCount);
        int tailCount = std::min(end, rebarCount);

        // 处理头部钢筋（高亮）
        for (int i = 0; i < headCount; i++)
        {
            processRebarEntity(rebarGroup->m_vecRebar[i], pProject, entitiesToHighlight, true);
        }

        // 处理尾部钢筋（高亮）
        for (int i = rebarCount - tailCount; i < rebarCount; i++)
        {
            processRebarEntity(rebarGroup->m_vecRebar[i], pProject, entitiesToHighlight, true);
        }

        // 处理中间部分钢筋（隐藏）
        int middleStart = headCount;
        int middleEnd = rebarCount - tailCount - 1;

        // 确保中间部分有效（头尾没有重叠）
        if (middleStart <= middleEnd)
        {
            for (int i = middleStart; i <= middleEnd; i++)
            {
                processRebarEntity(rebarGroup->m_vecRebar[i], pProject, entitiesToHide, false);
            }
        }
    }

    // 执行显示/隐藏操作
    BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
    if (pViewPort != nullptr)
    {
        int viewNumber = pViewPort->getViewNumber();

        // 高亮显示头尾部分
        if (!entitiesToHighlight.empty())
        {
            BIMBase::Core::BPViewShowUtil::showEntities(entitiesToHighlight, viewNumber, true);
            for (auto& item : entitiesToHighlight)
            {
                //高亮筛选钢筋
                BPEntityPtr ptrEntity = pProject->getEntityById(item);
                if (ptrEntity.isNull())
                    return;
                BPSelectionSetManager::getInstance().addEntity(ptrEntity.get());
            }
        }

        // 隐藏中间部分
        if (!entitiesToHide.empty())
        {
            BIMBase::Core::BPViewShowUtil::hideEntities(entitiesToHide, viewNumber, true);
        }
    }
}

// 辅助函数：处理单个钢筋实体
void RebarGroupEndDisplayDialog::processRebarEntity(BIMBase::BPEntityId entityId, BPProjectP pProject,
    ::p3d::pset<::BIMBase::BPEntityId>& entities, bool addToSelection)
{
    BPEntityPtr ptrEntity = pProject->getEntityById(entityId);
    if (ptrEntity.isNull())
        return;

    // 将实体ID加入集合
    entities.insert(entityId);

    // 如果需要加入选择集（用于高亮）
    if (addToSelection)
    {
        BPSelectionSetManager::getInstance().addEntity(ptrEntity.get());
    }
}

void RebarGroupEndDisplayDialog::OnBnClickedButtonUnselect()
{
    LoadRebarData();
    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)
        return;

    BPProjectP pProject = pProjectManager->getMainProject();
    if (pProject == nullptr)
        return;
    BPViewportP viewport = BPViewManager::getInstance().getActivedViewport();
    int iViewNumber = viewport->getViewNumber();
    for (auto& rebarGroup : m_vecTbdpLineRebarGroup)
    {
        ::p3d::pset<::BIMBase::BPEntityId> entitiesToShow;      // 要隐藏的实体（中间部分）
        int rebarCount = static_cast<int>(rebarGroup->m_vecRebar.size());
        if (rebarCount == 0)
            continue;

        for (auto& rebar : rebarGroup->m_vecRebar)
        {
            processRebarEntity(rebar, pProject, entitiesToShow, true);
        }
        BIMBase::Core::BPViewShowUtil::showEntities(entitiesToShow, iViewNumber, true,false);
        BPUserInputManager::exeCommand("BIMBase.Cutting.enableRibbons");
    }
}


void RebarGroupEndDisplayDialog::OnBnClickedOk()
{
    LoadRebarData();
    // 获取起始编号
    int nStartNum = GetDlgItemInt(IDC_EDIT_START_NUM);

    // 获取结束编号
    int nEndNum = GetDlgItemInt(IDC_EDIT_END_NUM);

    // 检查转换是否成功（可选）
    BOOL bSuccess1, bSuccess2;
    int nStartNumWithCheck = GetDlgItemInt(IDC_EDIT_START_NUM, &bSuccess1);
    int nEndNumWithCheck = GetDlgItemInt(IDC_EDIT_END_NUM, &bSuccess2);

    if (!bSuccess1 || !bSuccess2)
    {
        AfxMessageBox(_T("请输入有效的数字！"));
        return;
    }
    RebarTerminationSymbolManager(nStartNum, nEndNum);
}

void RebarGroupEndDisplayDialog::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnCancel();
}

void RebarGroupEndDisplay()
{
    RebarGroupEndDisplayDialog *pop = new RebarGroupEndDisplayDialog();
    pop->Create(IDD_DIALOG_REBAR_GROUP_END_DISPLAY);
    pop->CenterWindow();
    pop->ShowWindow(SW_SHOW);

}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("RebarGroupEndDisplay"), &RebarGroupEndDisplay);
AutoDoRegisterFunctionsEnd