// AutomaticDumberDialog.cpp: 实现文件
//

#include "pch.h"
#include "AutomaticDumberDialog.h"
#include "SteelBarNumberRulesDialog.h"
#include "RebarGroupManager.h"



// AutomaticDumberDialog 对话框

IMPLEMENT_DYNAMIC(AutomaticDumberDialog, CDialogEx)
AutomaticDumberDialog* AutomaticDumberDialog::instance = nullptr;
AutomaticDumberDialog::AutomaticDumberDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_AUTOMATIC_NUMBER, pParent)
{
}

AutomaticDumberDialog::~AutomaticDumberDialog()
{
}

AutomaticDumberDialog* AutomaticDumberDialog::GetInstance()
{
	if (instance == nullptr)
	{
		instance = new AutomaticDumberDialog();
		instance->Create(IDD_DIALOG_AUTOMATIC_NUMBER);
		instance->CenterWindow();
	}
	return instance;
}

void AutomaticDumberDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX); 
	DDX_Control(pDX, IDC_COMBO_AUTO_NUM, m_cmbSolutionConfiguration);
	DDX_Control(pDX, IDC_EDIT_AUTO_NUM_START, m_txtStartNumber); 
	DDX_Control(pDX, IDC_EDIT_AUTO_NUM_NUMBER_STEP, m_txtNumberingStep); 
	DDX_Control(pDX, IDC_CHECK_AUTO_NUM, m_chkNumber);
	DDX_Control(pDX, IDC_STATIC_AUTO_NUM_PREVIEW, m_lblPreview);
}

BEGIN_MESSAGE_MAP(AutomaticDumberDialog, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_AUTO_NUM, &AutomaticDumberDialog::OnBnClickedButtonAutoNum)
	ON_CBN_SELCHANGE(IDC_COMBO_AUTO_NUM, &AutomaticDumberDialog::OnCbnSelchangeComboAutoNum)
	ON_BN_CLICKED(IDC_CHECK_AUTO_NUM, &AutomaticDumberDialog::OnBnClickedCheckAutoNum)
END_MESSAGE_MAP()

// 定义钢筋类型的优先级（数值越小，优先级越高）
static int GetRebarTypePriority(const CString& strClassName) {
	if (strClassName == PBM_CLASS_LineRebar_W)
	{
		return 1;  // 直线钢筋优先级最高
	}
	else if (strClassName == PBM_CLASS_HoopRein_W)
	{
		return 2;  // 箍筋次之
	}
	else if (strClassName == PBM_CLASS_PointRebar_W)
	{
		return 3;  // 点钢筋最低
	}
	return 4;  // 其他类型（如果有）默认最低
}

static double CalculateTotalDistance(const std::vector<GePoint3d>& points)
{
	if (points.size() < 2)
	{
		return 0.0;  // 至少需要两个点才能计算距离
	}

	double totalDistance = 0.0;
	for (size_t i = 0; i < points.size() - 1; ++i)
	{
		totalDistance += points[i].distance(points[i + 1]);  // 累加相邻两点距离
	}
	return totalDistance;
}

bool AutomaticDumberDialog::SortRebar(const ReinDataFun::ReinGroupData* a, const ReinDataFun::ReinGroupData* b)
{
	if (a == nullptr || b == nullptr)
	{
		return false;
	}
	if (m_sortStrategy.bEnableType)
	{
		// 1. 首先按钢筋类型排序（LineRebar > HoopRein > PointRebar）
		if (a->m_strClassName != b->m_strClassName)
		{
			return GetRebarTypePriority(a->m_strClassName) < GetRebarTypePriority(b->m_strClassName);
		}
	}

	if (m_sortStrategy.bEnableDiameter)
	{
		// 2. 类型相同，按直径排序（从大到小）
		if (a->m_dReinRadiusRG != b->m_dReinRadiusRG)
		{
			return a->m_dReinRadiusRG > b->m_dReinRadiusRG;
		}
	}

	if (m_sortStrategy.bEnableGrade)
	{
		// 3. 直径相同，按等级排序（从高到低）
		if (a->m_eRebarGrade != b->m_eRebarGrade)
		{
			return a->m_eRebarGrade > b->m_eRebarGrade;
		}
	}

	if (m_sortStrategy.bEnableLength)
	{
		// 4. 等级相同，按长度排序（从大到小）
		BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
		if (!pProjectManager) {
			return false;
		}
		BPProjectP pProject = pProjectManager->getMainProject();
		if (!pProject || a->m_vecRebar.empty() || b->m_vecRebar.empty()) {
			return false;
		}

		BPEntityPtr entA = pProject->getEntityById(a->m_vecRebar[0]);
		BPEntityPtr entB = pProject->getEntityById(b->m_vecRebar[0]);
		if (!entA || !entB) {
			return false;
		}
		if (a->m_strClassName == PBM_CLASS_LineRebar_W || b->m_strClassName == PBM_CLASS_LineRebar_W)
		{
			TbdpLineRebar rebarA, rebarB;
			rebarA.initFromData(*BPDataUtil::getDataOnEntity(*entA));
			rebarB.initFromData(*BPDataUtil::getDataOnEntity(*entB));
			return rebarA.m_ptStart.distance(rebarA.m_ptEnd) > rebarB.m_ptStart.distance(rebarB.m_ptEnd);
		}
		else if (a->m_strClassName == PBM_CLASS_HoopRein_W && b->m_strClassName == PBM_CLASS_HoopRein_W)
		{
			TbdpHoopRebar HoopA, HoopB;
			HoopA.initFromData(*BPDataUtil::getDataOnEntity(*entA));
			HoopB.initFromData(*BPDataUtil::getDataOnEntity(*entB));
			double DistanceA = CalculateTotalDistance(HoopA.m_vecPoints);
			double DistanceB = CalculateTotalDistance(HoopB.m_vecPoints);
			return DistanceA > DistanceB;
		}
		else if (a->m_strClassName == PBM_CLASS_PointRebar_W && b->m_strClassName == PBM_CLASS_PointRebar_W)
		{
			TbdpPointRebar PointA, PointB;
			PointA.initFromData(*BPDataUtil::getDataOnEntity(*entA));
			PointB.initFromData(*BPDataUtil::getDataOnEntity(*entB));
			double DistanceA = CalculateTotalDistance(PointA.m_vecPoints);
			double DistanceB = CalculateTotalDistance(PointB.m_vecPoints);
			return DistanceA > DistanceB;
		}
	}
}

void AutomaticDumberDialog::SetRebarOrder()
{
	vector< TbdpLineRebar> vectempRebar;
	if (BPSelectionSetManager::getInstance().getCount() == 0)
	{
		AfxMessageBox(_T("请选择要编号的钢筋!"), MB_ICONWARNING);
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
		if (mapTbdpLineRebarGroup.find(ReberGroupID) == mapTbdpLineRebarGroup.end())
		{
			ReinDataFun::ReinGroupData* ReinGroupdata = pop->GetRebarGroupData(ReberGroupID);
			if (ReinGroupdata)
			{
				mapTbdpLineRebarGroup[ReberGroupID] = ReinGroupdata;
				vecTbdpLineRebarGroup.push_back(ReinGroupdata);
			}
		}
	}
	//排序
	std::sort(vecTbdpLineRebarGroup.begin(), vecTbdpLineRebarGroup.end(), &AutomaticDumberDialog::SortRebar);
	//编号
	SerialNumber(vecTbdpLineRebarGroup);
	isLoad = true;
	AfxMessageBox(_T("编号完成!"), MB_ICONINFORMATION | MB_OK);
	CDialogEx::OnOK();
}
// 分配子编号
char AutomaticDumberDialog::AssignSubNumber() 
{
	if (totalRebars == 0) 
	{
		totalRebars++;
		return '\0'; // 返回空字符
	}
	char subNumber = 'a' + (totalRebars - 1);
	totalRebars++;
	return subNumber;
}

void AutomaticDumberDialog::SerialNumber(vector< ReinDataFun::ReinGroupData*> &vecTbdpLineRebarGroup)
{
	m_diameterGradeCounter.clear();
	m_lengthSubNumberMap.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	CString strStartNumber;
	m_txtStartNumber.GetWindowTextW(strStartNumber);
	int iStartNum = _ttoi(strStartNumber);
	CString strNumberingStep;
	m_txtNumberingStep.GetWindowTextW(strNumberingStep);
	int iNumStep = _ttoi(strNumberingStep);
	for (auto& rebar : vecTbdpLineRebarGroup)
	{
		assignNumber(*rebar, pProject, iStartNum, iNumStep);
	}
}

void AutomaticDumberDialog::assignNumber(ReinDataFun::ReinGroupData& rebarGroup, BPProjectP pProject, int startNum, int interval)
{
	const double epsilon = 1e-6;
	string strFullNumber;
	int iMainNumber;
	char cSubNumber;
	string strGroupName;
	string strGroupNum;
	// 1. 计算钢筋长度
	BPEntityPtr iterEnt = pProject->getEntityById(rebarGroup.m_vecRebar[0]);
	strGroupName = CT2A(rebarGroup.m_strGroupName);
	strGroupNum = std::to_string(rebarGroup.nRebarGroupId);
	double dReberLength;
	if (rebarGroup.m_strClassName == PBM_CLASS_LineRebar_W)
	{
		TbdpLineRebar iterRebar;
		iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
		dReberLength = iterRebar.m_ptStart.distance(iterRebar.m_ptEnd);

	}
	else if (rebarGroup.m_strClassName == PBM_CLASS_HoopRein_W)
	{
		TbdpHoopRebar iterRebar;
		iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
		dReberLength = CalculateTotalDistance(iterRebar.m_vecPoints);
	}
	else if (rebarGroup.m_strClassName == PBM_CLASS_PointRebar_W)
	{
		TbdpPointRebar iterRebar;
		iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
		dReberLength = CalculateTotalDistance(iterRebar.m_vecPoints);
	}

	// 2. 定义新分组键（类型+直径+等级）
	using GroupKey = std::tuple<CString, double, int>;
	GroupKey currentKey = std::make_tuple
	(
		rebarGroup.m_strClassName,
		rebarGroup.m_dReinRadiusRG,
		rebarGroup.m_eRebarGrade
	);

	// 3. 查找现有分组
	auto it = m_diameterGradeCounter.find(currentKey); // 直接使用 find 更高效
	if (it == m_diameterGradeCounter.end())
	{
		// 新增分组
		if (interval == 0) interval = 1;
		int newNumber = startNum + m_diameterGradeCounter.size() * interval;
		m_diameterGradeCounter[currentKey] = newNumber;
		iMainNumber = newNumber;
		totalRebars = 0;
	}
	else
	{
		// 已有分组
		iMainNumber = it->second;
	}

	// 4. 处理子编号
	cSubNumber = AssignSubNumber();

	// 5. 生成完整编号
	strFullNumber = (cSubNumber == '\0') ? std::to_string(iMainNumber) : std::to_string(iMainNumber) + cSubNumber;
	//添加编号格式
	strFullNumber = strGroupNum + "-" + strGroupName + "-" + strFullNumber;
	rebarGroup.m_strOrderG = CA2W(strFullNumber.c_str());

	// 6. 更新所有钢筋实体
	for (auto item : rebarGroup.m_vecRebar)
	{
		BPEntityPtr iterEnt = pProject->getEntityById(item);
		if (rebarGroup.m_strClassName == PBM_CLASS_LineRebar_W)
		{
			TbdpLineRebar iterRebar;
			iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			iterRebar.m_strOrder = CA2W(strFullNumber.c_str());
			iterRebar.replaceInProject(*pProject);
		}
		else if (rebarGroup.m_strClassName == PBM_CLASS_HoopRein_W)
		{
			TbdpHoopRebar iterRebar;
			iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			iterRebar.m_strOrder = CA2W(strFullNumber.c_str());
			iterRebar.replaceInProject(*pProject);
		}
		else if (rebarGroup.m_strClassName == PBM_CLASS_PointRebar_W)
		{
			TbdpPointRebar iterRebar;
			iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			iterRebar.m_strOrder = CA2W(strFullNumber.c_str());
			iterRebar.replaceInProject(*pProject);
		}
	}
}

void AutomaticDumberDialog::OnBnClickedButtonAutoNum()
{
	CString strStartNumber;
	m_txtStartNumber.GetWindowTextW(strStartNumber);
	CString strNumberingStep;
	m_txtNumberingStep.GetWindowTextW(strNumberingStep);
	CString strSolutionConfiguration;
	m_cmbSolutionConfiguration.GetWindowTextW(strSolutionConfiguration);

	// 检查输入是否完整
	if (strStartNumber.IsEmpty() || strNumberingStep.IsEmpty()) {
		AfxMessageBox(_T("请设置起始编号和步长!"), MB_ICONWARNING);
		return;
	}
	for (auto item : m_vecRebarRuleItems)
	{
		if (strSolutionConfiguration == item.RuleName)
		{
			m_sortStrategy.bEnableGrade = false;
			m_sortStrategy.bEnableDiameter = false;
			m_sortStrategy.bEnableLength = false;

			// 遍历 vecNumSort 和 vecLetterSort，设置对应的排序条件
			for (const auto& str : item.vecNumSort) 
			{
				if (str == L"钢筋等级") 
				{
					m_sortStrategy.bEnableGrade = true;
				}
				else if (str == L"钢筋直径") 
				{
					m_sortStrategy.bEnableDiameter = true;
				}
			}

			// 检查 vecLetterSort 是否包含 "钢筋长度"
			for (const auto& str : item.vecLetterSort) 
			{
				if (str == L"钢筋长度") 
				{
					m_sortStrategy.bEnableLength = true;
					break;
				}
			}
		}
	}

	//编号
	SetRebarOrder();
}

void AutomaticDumberDialog::OnCbnSelchangeComboAutoNum()
{
	//m_vecRebarRuleItems = SteelBarNumberRulesDialog::GetInstance()->vecRebarRuleItems;//更新数据
	int nCurSel = m_cmbSolutionConfiguration.GetCurSel();
	if (nCurSel != CB_ERR) // 确保有选中项
	{
		CString strSelected;
		m_cmbSolutionConfiguration.GetLBText(nCurSel, strSelected);
		for (auto item : m_vecRebarRuleItems)
		{
			if (item.RuleName == strSelected)
			{
				m_lblPreview.SetWindowTextW(item.PreviewNumberingFormat);
			}
		}
	}
}

void AutomaticDumberDialog::LoadAllData()
{
	m_vecRebarRuleItems.clear();
	m_cmbSolutionConfiguration.ResetContent();

	auto pRulesDialog = SteelBarNumberRulesDialog::GetInstance();
	if (pRulesDialog && !pRulesDialog->vecRebarRuleItems.empty())
	{
		m_vecRebarRuleItems.insert(
			m_vecRebarRuleItems.end(),
			pRulesDialog->vecRebarRuleItems.begin(),
			pRulesDialog->vecRebarRuleItems.end()
		);
		if (!m_vecRebarRuleItems.empty())
		{
			m_lblPreview.SetWindowTextW(m_vecRebarRuleItems[0].PreviewNumberingFormat);
			for (auto &item : m_vecRebarRuleItems)
			{
				m_cmbSolutionConfiguration.AddString(item.RuleName);
			}
			m_cmbSolutionConfiguration.SetCurSel(0);
		}
	}
}

BOOL AutomaticDumberDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	//LoadAllData();
	return TRUE;  
}

void AutomaticDumber()
{
	AutomaticDumberDialog* pop = AutomaticDumberDialog::GetInstance();
	pop->LoadAllData();
	pop->ShowWindow(SW_SHOW);

}

void AutomaticDumberDialog::OnBnClickedCheckAutoNum()
{
	// 获取复选框当前状态
	int nState = m_chkNumber.GetCheck();

	if (nState == BST_CHECKED)
	{
		ischecked = true;
	}
	else if (nState == BST_UNCHECKED)
	{
		ischecked = false;
	}
}


AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("AutomaticDumber"), &AutomaticDumber);
AutoDoRegisterFunctionsEnd



