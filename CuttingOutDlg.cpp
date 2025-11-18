// CuttingOutDlg.cpp: 实现文件

#include "pch.h"
#include "afxdialogex.h"
#include "CuttingOutDlg.h"
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"
#include "adsarxfunc/ADSARXFUN.h"

#include "RebarGroupManager.h"

#define KEY_DOWN(VK_NONAME) ((GetAsyncKeyState(VK_NONAME) & 0x8000) ? 1:0) //监测鼠标左右键
using namespace ReinDataFun;

/*-------------------------------------------------- LinkSettingDlg 对话框 --------------------------------------------------*/
IMPLEMENT_DYNAMIC(CuttingOutDlg, CDialogEx)
CuttingOutDlg* CuttingOutDlg::_CuttingOutDlgPtr = NULL;
CuttingOutDlg::CuttingOutDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_CUTTINGOUT, pParent)
{

}

CuttingOutDlg::~CuttingOutDlg()
{
}

void CuttingOutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_CBIndex(pDX, IDC_COMBO_CUTTING_OUT_TYPE, m_eCuttingType);
	//DDX_Text(pDX, IDC_EDIT_CUTTING_OUT_LENGTH, m_dCuttingLength);
	DDX_Check(pDX, IDC_CHECK_SAVE_BEND, m_bIsSaveBend);
	DDX_Check(pDX, IDC_CHECK_INTERVALS_REBAR, m_bIsSeparateRebar);
	DDX_Radio(pDX, IDC_RADIO_SAVE_START, m_nSaveOption);
	DDX_Check(pDX, IDC_CHECK_INTERVALS_CUTTINGOUT, m_bIsIntervalsCutting); 
	DDX_Radio(pDX, IDC_RADIO_FROM_SECOND, m_bIsFromSecond);
}

BOOL CuttingOutDlg::OnInitDialog()
{
	CComboBox* CuttingType = (CComboBox*)GetDlgItem(IDC_COMBO_CUTTING_OUT_TYPE);
	CuttingType->AddString(_T("裁剪到点"));	
	CuttingType->AddString(_T("由线段裁剪"));
	CuttingType->AddString(_T("按长度裁剪"));
	CuttingType->SetCurSel(0);

	CButton* pSaveBendBtn = ((CButton*)GetDlgItem(IDC_CHECK_SAVE_BEND));//保留锚固段
	pSaveBendBtn->SetCheck(BST_CHECKED);

	GetDlgItem(IDC_EDIT_CUTTING_OUT_LENGTH)->EnableWindow(FALSE);//裁剪长度

	CButton* pButton = (CButton*)GetDlgItem(IDC_CHECK_INTERVALS_REBAR);//分割钢筋
	pButton->SetCheck(BST_UNCHECKED);
	pButton->EnableWindow(FALSE);

	CButton* pSaveStartBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_START));
	pSaveStartBtn->SetCheck(BST_UNCHECKED);
	pSaveStartBtn->EnableWindow(FALSE);
	CButton* pSaveEndBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_END));
	pSaveEndBtn->SetCheck(BST_UNCHECKED);
	pSaveEndBtn->EnableWindow(FALSE);

	CButton* pIntervalsCuttingBtn = (CButton*)GetDlgItem(IDC_CHECK_INTERVALS_CUTTINGOUT);//间隔剪裁
	pIntervalsCuttingBtn->SetCheck(BST_UNCHECKED);
	pIntervalsCuttingBtn->EnableWindow(FALSE);
	CButton* pFromScondBtn = (CButton*)GetDlgItem(IDC_RADIO_FROM_SECOND);
	pFromScondBtn->SetCheck(BST_UNCHECKED);
	pFromScondBtn->EnableWindow(FALSE);

	return true;
}

CuttingOutDlg* CuttingOutDlg::getInstance()
{
	if (_CuttingOutDlgPtr == NULL)
	{
		_CuttingOutDlgPtr = new CuttingOutDlg();
		PBBimModuleResourceOverride resOverride;
		_CuttingOutDlgPtr->Create(IDD_DLG_CUTTINGOUT, NULL); // pParentWnd通常是主窗口或父窗口的指针
	}

	_CuttingOutDlgPtr->CenterWindow();
	return _CuttingOutDlgPtr;
}


BEGIN_MESSAGE_MAP(CuttingOutDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CuttingOutDlg::OnBnClickedOk)
	ON_CBN_SELCHANGE(IDC_COMBO_CUTTING_OUT_TYPE, &CuttingOutDlg::OnCbnSelchangeComboCuttingOutType)
	ON_BN_CLICKED(IDC_CHECK_INTERVALS_REBAR, &CuttingOutDlg::OnBnClickedCheckIntervalsRebar)
	ON_BN_CLICKED(IDC_CHECK_INTERVALS_CUTTINGOUT, &CuttingOutDlg::OnBnClickedCheckIntervalsCuttingout)
END_MESSAGE_MAP()


// CuttingOutDlg 消息处理程序


void CuttingOutDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnOK();
	UpdateData(TRUE);
	switch (m_eCuttingType)
	{
	case 0:
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"裁剪模式：裁剪到点；右键结束拾取"));
		CuttingOutByPoint();
		break;
	}
	case 1:
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"裁剪模式：由线段裁剪"));
		CuttingOutByLine();
		break;
	}
	case 2:
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"裁剪模式：按长度裁剪"));
		CuttingOutByDistance();
		break;
	}
	default:
		break;
	}
}

void CuttingOutDlg::OnCbnSelchangeComboCuttingOutType()
{
	CComboBox* pCutType = (CComboBox*)GetDlgItem(IDC_COMBO_CUTTING_OUT_TYPE);
	if (pCutType == NULL)
		return;

	int nSel = pCutType->GetCurSel(); // 获取当前选择的索引
	switch (nSel)
	{
	case 0:
	{
		GetDlgItem(IDC_EDIT_CUTTING_OUT_LENGTH)->EnableWindow(FALSE);//裁剪长度

		CButton* pButton = (CButton*)GetDlgItem(IDC_CHECK_INTERVALS_REBAR);//分割钢筋
		pButton->SetCheck(BST_UNCHECKED);
		pButton->EnableWindow(FALSE);

		CButton* pSaveStartBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_START));
		pSaveStartBtn->SetCheck(BST_UNCHECKED);
		pSaveStartBtn->EnableWindow(FALSE);
		CButton* pSaveEndBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_END));
		pSaveEndBtn->SetCheck(BST_UNCHECKED);
		pSaveEndBtn->EnableWindow(FALSE);

		CButton* pIntervalsCuttingBtn = (CButton*)GetDlgItem(IDC_CHECK_INTERVALS_CUTTINGOUT);//间隔剪裁
		pIntervalsCuttingBtn->SetCheck(BST_UNCHECKED);
		pIntervalsCuttingBtn->EnableWindow(FALSE);
		CButton* pFromScondBtn = (CButton*)GetDlgItem(IDC_RADIO_FROM_SECOND);
		pFromScondBtn->SetCheck(BST_UNCHECKED);
		pFromScondBtn->EnableWindow(FALSE);

		break;
	}
	case 1:
	{
		GetDlgItem(IDC_EDIT_CUTTING_OUT_LENGTH)->EnableWindow(FALSE);//裁剪长度

		CButton* pButton = (CButton*)GetDlgItem(IDC_CHECK_INTERVALS_REBAR);//分割钢筋
		pButton->SetCheck(BST_UNCHECKED);
		pButton->EnableWindow(TRUE);

		CButton* pSaveStartBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_START));
		pSaveStartBtn->SetCheck(BST_UNCHECKED);
		pSaveStartBtn->EnableWindow(TRUE);
		CButton* pSaveEndBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_END));
		pSaveEndBtn->SetCheck(BST_UNCHECKED);
		pSaveEndBtn->EnableWindow(TRUE);

		CButton* pIntervalsCuttingBtn = (CButton*)GetDlgItem(IDC_CHECK_INTERVALS_CUTTINGOUT);//间隔剪裁
		pIntervalsCuttingBtn->SetCheck(BST_UNCHECKED);
		pIntervalsCuttingBtn->EnableWindow(TRUE);
		CButton* pFromScondBtn = (CButton*)GetDlgItem(IDC_RADIO_FROM_SECOND);
		pFromScondBtn->SetCheck(BST_UNCHECKED);
		pFromScondBtn->EnableWindow(TRUE);
		break;
	}
	case 2:
	{
		GetDlgItem(IDC_EDIT_CUTTING_OUT_LENGTH)->EnableWindow(TRUE);//裁剪长度

		CButton* pButton = (CButton*)GetDlgItem(IDC_CHECK_INTERVALS_REBAR);//分割钢筋
		pButton->SetCheck(BST_UNCHECKED);
		pButton->EnableWindow(FALSE);

		CButton* pSaveStartBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_START));
		pSaveStartBtn->SetCheck(BST_UNCHECKED);
		pSaveStartBtn->EnableWindow(FALSE);
		CButton* pSaveEndBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_END));
		pSaveEndBtn->SetCheck(BST_UNCHECKED);
		pSaveEndBtn->EnableWindow(FALSE);

		CButton* pIntervalsCuttingBtn = (CButton*)GetDlgItem(IDC_CHECK_INTERVALS_CUTTINGOUT);//间隔剪裁
		pIntervalsCuttingBtn->SetCheck(BST_UNCHECKED);
		pIntervalsCuttingBtn->EnableWindow(FALSE);
		CButton* pFromScondBtn = (CButton*)GetDlgItem(IDC_RADIO_FROM_SECOND);
		pFromScondBtn->SetCheck(BST_UNCHECKED);
		pFromScondBtn->EnableWindow(FALSE);
		break;
	}
	default:
		break;
	}
}

void CuttingOutDlg::OnBnClickedCheckIntervalsRebar()
{
	// TODO: 在此添加控件通知处理程序代码
	CButton* pSaveStartBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_START));
	pSaveStartBtn->SetCheck(BST_CHECKED);
	pSaveStartBtn->EnableWindow(TRUE);
	CButton* pSaveEndBtn = ((CButton*)GetDlgItem(IDC_RADIO_SAVE_END));
	pSaveEndBtn->SetCheck(BST_UNCHECKED);
	pSaveEndBtn->EnableWindow(TRUE);
}


void CuttingOutDlg::OnBnClickedCheckIntervalsCuttingout()
{
	// TODO: 在此添加控件通知处理程序代码
	CButton* pFromScondBtn = (CButton*)GetDlgItem(IDC_RADIO_FROM_SECOND);
	pFromScondBtn->SetCheck(BST_UNCHECKED);
	pFromScondBtn->EnableWindow(TRUE);
}


/*-------------------------------------------------- LinkSettingDlg 对话框 --------------------------------------------------*/
IMPLEMENT_DYNAMIC(LinkSettingDlg, CDialogEx)
LinkSettingDlg* LinkSettingDlg::_LinkSettingDlgPtr = NULL;
LinkSettingDlg::LinkSettingDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_LINK_SETTING, pParent)
{

}

LinkSettingDlg::~LinkSettingDlg()
{
}

void LinkSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BOOL LinkSettingDlg::OnInitDialog()
{
	CComboBox* LinkType1 = (CComboBox*)GetDlgItem(IDC_COMBO_LINK_TYPE1);
	LinkType1->AddString(_T("起点"));
	LinkType1->AddString(_T("终点"));
	LinkType1->AddString(_T("两侧搭接"));
	LinkType1->SetCurSel(2);

	CComboBox* LinkType2 = (CComboBox*)GetDlgItem(IDC_COMBO_LINK_TYPE2);
	LinkType2->AddString(_T("平面错开"));
	LinkType2->AddString(_T("上下错开"));
	LinkType2->SetCurSel(1);
	return TRUE;
}

LinkSettingDlg* LinkSettingDlg::getInstance()
{
	if (_LinkSettingDlgPtr == NULL)
	{
		_LinkSettingDlgPtr = new LinkSettingDlg();
		PBBimModuleResourceOverride resOverride;
		_LinkSettingDlgPtr->Create(IDD_DLG_LINK_SETTING, NULL); // pParentWnd通常是主窗口或父窗口的指针
	}

	_LinkSettingDlgPtr->CenterWindow();
	return _LinkSettingDlgPtr;
}



BEGIN_MESSAGE_MAP(LinkSettingDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &LinkSettingDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// LinkSettingDlg 消息处理程序
void LinkSettingDlg::OnBnClickedOk()
{
	CDialogEx::OnOK();
	LinkRebar();
}



/*---------------------------------------------------------------------------------------------------------------------------*/
void CuttingOutByPoint()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPModelBaseP modelP = pProject->getActiveModel();
	vector<double> vecPt;
	std::map<int, std::array<double, 3>> mapSel;
	vector<BPEntityId> vecEntitys;
	while (!KEY_DOWN(VK_ESCAPE))
	{
		double point1[3];
		getPoint(nullptr, "", point1);
		GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

		int nStatus;
		PString psInfo;
		BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
		if (NULL == vp)
			break;

		BPPickDataPtr PickDataPtr = BPEntityLocateManager::getInstance().
			doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
		if (!PickDataPtr)
			break;
		BIMBase::Core::BPEntityP  pSelEnt = PickDataPtr->GetHeadElem();
		if (NULL == pSelEnt)
			break;

		PString pstrClassName;
		pSelEnt->getClassName(pstrClassName);
		if (pstrClassName != PBM_CLASS_LineRebar_W)
			break;
		int nEntityID =pSelEnt->getEntityId().m_entityId;
		GePoint3d ptSelect;
		PickDataPtr->getClosestPoint(ptSelect);
		mapSel.insert({ nEntityID, {{ptSelect.x,ptSelect.y,ptSelect.z}} });

		GeSphereInfo sphereInfo(ptPick, 20);
		IGeSolidBasePtr ptrExtrusion = IGeSolidBase::createGeSphere(sphereInfo);

		BPGraphicsPtr ptrPhysicalGeometry = modelP->createPhysicalGraphics();
		if (ptrPhysicalGeometry.isNull())
			break;
		ptrPhysicalGeometry->addGeSolidBase(*ptrExtrusion);
		vecEntitys.push_back(ptrPhysicalGeometry->save());
	}
	for(auto iter_sphere: vecEntitys)//删除拾取点
		pProject->getEntityById(iter_sphere)->deleteFromModel();

	::p3d::pset<::BIMBase::BPEntityId> entities;
	BPEntityId ReferReinID;
	ReinGroupData* pNewData = new ReinGroupData();
	
	int nReferRebar_entityId = 0;
	wstring strPrefix;
	bool bIsGroup = false;
	for (const auto& kv : mapSel)
	{
		BPEntityPtr tempEntPtr = pProject->getEntityById(BPEntityId(modelP->getModelId(), kv.first));
		if (!tempEntPtr)
			continue;

		PString pstrClassName;
		tempEntPtr->getClassName(pstrClassName);
		if (pstrClassName != PBM_CLASS_LineRebar_W)
			return;

		BPDataPtr tempDataPtr = BPDataUtil::getDataOnEntity(*tempEntPtr);

		TbdpLineRebar* pbStartRebar = new TbdpLineRebar();
		pbStartRebar->initFromData(*tempDataPtr);

		if (nReferRebar_entityId == 0)//判断是否为同一钢筋组
		{
			nReferRebar_entityId = pbStartRebar->m_nReferRebar_entityId;
			bIsGroup = pbStartRebar->m_eRebarType;
		}
		else
		{
			if (nReferRebar_entityId != pbStartRebar->m_nReferRebar_entityId && bIsGroup)
				return;
		}
		if (strPrefix.length() <= 0)
			strPrefix = pbStartRebar->m_strPrefix;

		pbStartRebar->m_strPrefix = L"裁剪";
		
		double dStartClosestParam = 0;
		GePoint3d tempStartOutPt;
		GePoint3d tempStartPt = GePoint3d::create(kv.second[0], kv.second[1], kv.second[2]);
		GeSegment3d tempSeg = GeSegment3d::create(pbStartRebar->m_ptStart, pbStartRebar->m_ptEnd);
		tempSeg.projectPointToSegment(tempStartOutPt, dStartClosestParam, tempStartPt);
		pbStartRebar->m_ptEnd = tempStartOutPt;
		pbStartRebar->addToProject(*pProject, modelP->getModelId());		
		pNewData->m_vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbStartRebar->getDataKey()));

		pbStartRebar->m_nReferRebar_entityId = pNewData->m_vecRebar[0].m_entityId;
		pbStartRebar->replaceInProject(*pProject);

		TbdpLineRebar* pbEndRebar = new TbdpLineRebar();
		pbEndRebar->initFromData(*tempDataPtr);
		pbEndRebar->m_strPrefix = L"裁剪";
		pbEndRebar->m_nReferRebar_entityId = pNewData->m_vecRebar[0].m_entityId;
		double dEndClosestParam = 0;
		GePoint3d tempEndOutPt;
		GePoint3d tempEndPt = GePoint3d::create(kv.second[0], kv.second[1], kv.second[2]);
		tempSeg.projectPointToSegment(tempEndOutPt, dEndClosestParam, tempEndPt);
		pbEndRebar->m_ptStart = tempEndOutPt;
		pbEndRebar->addToProject(*pProject, modelP->getModelId());		
		pNewData->m_vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbEndRebar->getDataKey()));
		
		entities.insert(tempEntPtr->getEntityId());
		ReferReinID = BPEntityId();
	}
	if (mapSel.size() > 1 && bIsGroup)
	{
		BPEntityPtr tempEntPtr = pProject->getEntityById(BPEntityId(modelP->getModelId(), mapSel.begin()->first));
		uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(tempEntPtr->getEntityId());
		if (nRebarGroupId <= 0)
		{
			AfxMessageBox(L"在树上未找到拾取的钢筋所在的钢筋组！请检查");
			return;
		}
		ReinGroupData* pOldData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
		if (pOldData == NULL)
		{
			AfxMessageBox(L"获取配筋组节点数据为空");
			return;
		}

		bool bUpdata = ReinDataFun::UpdataReinGroupState(pOldData, 1);
		if (!bUpdata)
			return;

		RebarGroupManager::GetInstance()->SetRebarGroupEntityList(nRebarGroupId, pNewData->m_vecRebar);		
	}
	else
	{
		for (const auto& kv : mapSel)		
			pProject->getEntityById(BPEntityId(modelP->getModelId(), kv.first))->deleteFromModel();
	}
}

void CuttingOutByLine()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPModelBaseP modelP = pProject->getActiveModel();

	//拾取裁剪线的两个端点
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请依次拾取裁剪线的起止点"));
	vector<GePoint3d> vecPick;
	for (int i = 0; i < 2; i++)
	{
		double point1[3];
		getPoint(nullptr, "", point1);
		GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);
		vecPick.push_back(ptPick);
	}

	GeSegment3d tempSeg = GeSegment3d::create(vecPick[0], vecPick[1]);
	BPGraphicsPtr ptrPhysicalGeometry = modelP->createPhysicalGraphics();
	if (ptrPhysicalGeometry.isNull())
		return;

	BIMBase::BPColorDef nColorDef(255, 0, 0);
	UInt32 nColor = BPColorUtil::getEntityColor(nColorDef, *pProject, true);
	BPSymbology symbColor;
	symbColor.style = 5;
	symbColor.weight = 5;
	symbColor.color = nColor; //颜色
	IGeCurveBasePtr igTempLine = IGeCurveBase::createSegment(tempSeg);
	ptrPhysicalGeometry->addGeCurve(*igTempLine, symbColor);
	BPEntityId lineID = ptrPhysicalGeometry->save();

	//拾取被裁剪的钢筋组
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请拾取被裁剪的钢筋组"));
	double point1[3];
	getPoint(nullptr, "请拾取被裁剪的钢筋组", point1);
	GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

	int nStatus;
	PString psInfo;
	BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (NULL == vp)
		return;
	BPPickDataPtr PickDataPtr = BPEntityLocateManager::getInstance().
		doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
	if (!PickDataPtr)
		return;
	BIMBase::Core::BPEntityP  pSelEnt = PickDataPtr->GetHeadElem();
	if (NULL == pSelEnt)
		return;
	PString pstrClassName;
	pSelEnt->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_LineRebar_W)
		return;
	TbdpLineRebar pbRebar;
	pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));

	pProject->getEntityById(lineID)->deleteFromModel();

	int save = 0;
	CButton* pButton = (CButton*)CuttingOutDlg::getInstance()->GetDlgItem(IDC_CHECK_INTERVALS_REBAR);//分割钢筋
	int nIntervals = pButton->GetCheck();
	if (nIntervals == BST_CHECKED)
	{
		CButton* pSaveStartBtn = (CButton*)CuttingOutDlg::getInstance()->GetDlgItem(IDC_RADIO_SAVE_START);
		if (pSaveStartBtn->GetCheck() == BST_CHECKED)
			save = 1;

		CButton* pSaveEndBtn = (CButton*)CuttingOutDlg::getInstance()->GetDlgItem(IDC_RADIO_SAVE_END);
		if (pSaveEndBtn->GetCheck() == BST_CHECKED)
			save = 2;
	}
	
	if (pbRebar.m_eRebarType == RebarType::Single)
	{		
		double fractionA;
		double fractionB;
		GePoint3d       pointA;
		GePoint3d       pointB;
		GeSegment3d    RebarSeg = GeSegment3d::create(pbRebar.m_ptStart, pbRebar.m_ptEnd);
		bool bGetIntersection = GeSegment3d::getIntersectPointOfTwoSegments(fractionA, fractionB, pointA, pointB, tempSeg, RebarSeg);
		if (!bGetIntersection)
			return;

		auto pbStartRebar = std::make_unique<TbdpLineRebar>();
		pbStartRebar->initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));
		pbStartRebar->m_strPrefix = L"裁剪";
		pbStartRebar->m_ptEnd = pointB;
		if (save == 0 || save == 1)
			pbStartRebar->addToProject(*pProject, modelP->getModelId());

		auto pbEndRebar = std::make_unique<TbdpLineRebar>();
		pbEndRebar->initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));
		pbEndRebar->m_strPrefix = L"裁剪";
		pbEndRebar->m_ptStart = pointB;
		if (save == 0 || save == 2)
			pbEndRebar->addToProject(*pProject, modelP->getModelId());

		pSelEnt->deleteFromModel();
	}
	else if (pbRebar.m_eRebarType == RebarType::Group)
	{
		CString strNodeNum;
		strNodeNum.Format(_T("%d"), pbRebar.m_nReferRebar_entityId);
		CString strNode = L"直筋";
		strNode += strNodeNum;

		uint64_t nGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pSelEnt->getEntityId());
		ReinGroupData* pOldData = RebarGroupManager::GetInstance()->GetRebarGroupData(nGroupId);
		/*
		HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
		if (!SelectItem)
			return;
		int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
		if (nLevel != 4)
			return;
		SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
		DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItem);
		ReinGroupData* pOldData = reinterpret_cast<ReinGroupData*>(dwData);
		*/
		if (!pOldData)
			return;

		bool bFromSecond = false;
		CButton* pSpaceBtn = (CButton*)CuttingOutDlg::getInstance()->GetDlgItem(IDC_CHECK_INTERVALS_CUTTINGOUT);//间隔剪裁
		int nSpace = pSpaceBtn->GetCheck();
		if (nSpace == BST_CHECKED)
		{
			CButton* pFromSecondBtn = (CButton*)CuttingOutDlg::getInstance()->GetDlgItem(IDC_RADIO_FROM_SECOND);
			if (pFromSecondBtn->GetCheck() == BST_CHECKED)
				bFromSecond = true;
		}
		ReinGroupData* pNewData = new ReinGroupData();
		double dRebarLength = 0;
		int nReferRebar_entityId = 0;
		wstring strPrefix;
		int i = 0;
		for (auto iter_id : pOldData->m_vecRebar)
		{
			if (nSpace == BST_CHECKED)
			{
				if (bFromSecond)
				{
					if (i % 2 == 0)
					{
						i++;
						continue;
					}
				}
				else
				{
					if (i % 2 == 1)
					{
						i++;
						continue;
					}
				}
			}
			i++;
			BPEntityPtr iterEnt = pProject->getEntityById(iter_id);
			TbdpLineRebar iterRebar;
			iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));

			double fractionA;
			double fractionB;
			GePoint3d       pointA;
			GePoint3d       pointB;
			GeSegment3d iterRebarSeg = GeSegment3d::create(iterRebar.m_ptStart, iterRebar.m_ptEnd);
			bool bGetIntersection = GeSegment3d::getIntersectPointOfTwoSegments(fractionA, fractionB, pointA, pointB, tempSeg, iterRebarSeg);
			if (!bGetIntersection)
				return;

			auto pbStartRebar = std::make_unique<TbdpLineRebar>();
			pbStartRebar->initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			pbStartRebar->m_strPrefix = L"裁剪";
			pbStartRebar->m_ptEnd = pointB;
			if (save == 0 || save == 1)
			{
				pbStartRebar->addToProject(*pProject, iter_id.m_modelId);
				pNewData->m_vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbStartRebar->getDataKey()));

				pbStartRebar->m_nReferRebar_entityId = pNewData->m_vecRebar[0].m_entityId;
				pbStartRebar->replaceInProject(*pProject);
			}
			auto pbEndRebar = std::make_unique<TbdpLineRebar>();
			pbEndRebar->initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			pbEndRebar->m_strPrefix = L"裁剪";
			pbEndRebar->m_nReferRebar_entityId = pNewData->m_vecRebar[0].m_entityId;
			pbEndRebar->m_ptStart = pointB;
			if (save == 0 || save == 2)
			{
				pbEndRebar->addToProject(*pProject, iter_id.m_modelId);
				pNewData->m_vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbEndRebar->getDataKey()));
			}
			if (strPrefix.length() <= 0)
				strPrefix = iterRebar.m_strPrefix;
			if(nReferRebar_entityId == 0)
				nReferRebar_entityId = iterRebar.m_nReferRebar_entityId;
			//iterEnt->deleteFromModel();
		}

		bool bUpdata = ReinDataFun::UpdataReinGroupState(pOldData, 1);
		if (!bUpdata)
			return;
		RebarGroupManager::GetInstance()->SetRebarGroupEntityList(nGroupId, pNewData->m_vecRebar);


		ReinBodyTreeDlg* TreeDlg = ReinBodyTreeDlg::getInstance();
		HTREEITEM GroupItem = TreeDlg->FindReinBodyTreeNode(nGroupId);

		/*
		ReinBodyTreeDlg* TreeDlg = ReinBodyTreeDlg::getInstance();
		CString strNodeName;
		strNodeName.Format(_T("%s直筋%d"), strPrefix,nReferRebar_entityId);
		HTREEITEM selectItem = FindNodeAtDepth(TreeDlg->m_tree, strNodeName, 4);
		HTREEITEM selectParantItem = TreeDlg->m_tree.GetParentItem(selectItem);

		ReinDataFun::initReinGroupData(pProject->getEntityById(pNewData->m_vecRebar[0]), pNewData);
		strNodeNum.Format(_T("%d"), pNewData->m_vecRebar[0].m_entityId);
		CString strSelect = L"裁剪直筋";
		strSelect += strNodeNum;
		bool bUpdata = ReinDataFun::UpdataReinGroupState(selectParantItem, pOldData, pNewData, 1);
		if (!bUpdata)
			return ;
		TreeDlg->m_tree.SetItemData(selectParantItem, DWORD_PTR(pNewData));
		TreeDlg->m_tree.SetItemText(selectItem, strSelect);
		*/
	}
}

void CuttingOutByDistance()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPModelBaseP modelP = pProject->getActiveModel();

	double point1[3];
	getPoint(nullptr, "拾取直筋实体", point1);
	GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

	int nStatus;
	PString psInfo;
	BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (NULL == vp)
		return;
	BPPickDataPtr PickDataPtr = BPEntityLocateManager::getInstance().
		doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
	if (!PickDataPtr)
		return;
	BIMBase::Core::BPEntityP  pSelEnt = PickDataPtr->GetHeadElem();
	if (NULL == pSelEnt)
		return;
	PString pstrClassName;
	pSelEnt->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_LineRebar_W)
		return;
	TbdpLineRebar pbRebar;
	pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));

	double dLength = 0;
	CString strLength;
	CEdit* pEdit = (CEdit*)CuttingOutDlg::getInstance()->GetDlgItem(IDC_EDIT_CUTTING_OUT_LENGTH);
	pEdit->GetWindowText(strLength);
	if (!strLength.IsEmpty())
		dLength = _ttof(strLength);
		
	GeVec3d vecRebarSE = GeVec3d::createByStartEndNormalize(pbRebar.m_ptStart, pbRebar.m_ptEnd);
	double dRebarLength = pbRebar.m_ptStart.distance(pbRebar.m_ptEnd);
	if (pbRebar.m_eRebarType == RebarType::Single)
	{
		int nCutNums = dRebarLength / dLength;
		GePoint3d ptEnd = pbRebar.m_ptStart;
		for (int i = 1; i <= nCutNums; i++)
		{
			auto pbRebarPtr = std::make_unique<TbdpLineRebar>();
			pbRebarPtr->initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));
			pbRebarPtr->m_strPrefix = L"裁剪";
			pbRebarPtr->m_ptStart = ptEnd;
			ptEnd = ptEnd + vecRebarSE * dLength;
			pbRebarPtr->m_ptEnd = ptEnd;
			pbRebarPtr->addToProject(*pProject, modelP->getModelId());
		}
		TbdpLineRebar* pbRebarPtr = new TbdpLineRebar();
		pbRebarPtr->initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));
		pbRebarPtr->m_ptStart = ptEnd;
		pbRebarPtr->m_ptEnd = pbRebar.m_ptEnd;
		pbRebarPtr->addToProject(*pProject, modelP->getModelId());
	}
	else if (pbRebar.m_eRebarType == RebarType::Group)
	{
		CString strNodeNum;
		strNodeNum.Format(_T("%d"), pbRebar.m_nReferRebar_entityId);
		CString strNode = L"直筋";
		strNode += strNodeNum;

		uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pSelEnt->getEntityId());
		if (nRebarGroupId <= 0)
		{
			AfxMessageBox(L"在树上未找到拾取的钢筋所在的钢筋组！请检查");
			return;
		}
		ReinGroupData* pOldData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
		if (!pOldData || pOldData->m_vecRebar.size() <= 0)
		{
			BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"所选钢筋组无效！"));
			return;
		}
		ReinGroupData* pNewData = new ReinGroupData();
		double dRebarLength = 0;
		int nReferRebar_entityId = 0;
		wstring strPrefix;
		for (auto iter_id : pOldData->m_vecRebar)
		{
			BPEntityPtr iterEnt = pProject->getEntityById(iter_id);
			TbdpLineRebar iterRebar;
			iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			dRebarLength = iterRebar.m_ptStart.distance(iterRebar.m_ptEnd);
			int nCutNums = dRebarLength / dLength;
			GePoint3d ptEnd = iterRebar.m_ptStart;
			for (int i = 1; i <= nCutNums; i++)
			{
				auto pbRebarPtr = std::make_unique<TbdpLineRebar>();
				pbRebarPtr->initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
				pbRebarPtr->m_strPrefix = L"裁剪";
				pbRebarPtr->m_ptStart = ptEnd;
				ptEnd = ptEnd + vecRebarSE * dLength;
				pbRebarPtr->m_ptEnd = ptEnd;

				if (i > 1)
					pbRebarPtr->m_nReferRebar_entityId = pNewData->m_vecRebar[0].m_entityId;
				pbRebarPtr->addToProject(*pProject, iter_id.m_modelId); 
				pNewData->m_vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbRebarPtr->getDataKey()));
				if (i == 1)
				{
					pbRebarPtr->m_nReferRebar_entityId = pNewData->m_vecRebar[0].m_entityId;
					pbRebarPtr->replaceInProject(*pProject);
				}
				
				if (strPrefix.length() <= 0)
					strPrefix = iterRebar.m_strPrefix;
				if (nReferRebar_entityId == 0)
					nReferRebar_entityId = iterRebar.m_nReferRebar_entityId;
			}
			auto lastRebarPtr = std::make_unique<TbdpLineRebar>();
			lastRebarPtr->initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			lastRebarPtr->m_strPrefix = L"裁剪";
			lastRebarPtr->m_nReferRebar_entityId = pNewData->m_vecRebar[0].m_entityId;
			lastRebarPtr->m_ptStart = ptEnd;
			lastRebarPtr->m_ptEnd = iterRebar.m_ptEnd;
			lastRebarPtr->addToProject(*pProject, iter_id.m_modelId);
			pNewData->m_vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, lastRebarPtr->getDataKey()));
		}		
		bool bUpdata = ReinDataFun::UpdataReinGroupState(pOldData, 1);
		if (!bUpdata)
			return;
		RebarGroupManager::GetInstance()->SetRebarGroupEntityList(nRebarGroupId, pNewData->m_vecRebar);

		/*
		ReinBodyTreeDlg* TreeDlg = ReinBodyTreeDlg::getInstance();
		ReinDataFun::initReinGroupData(pProject->getEntityById(pNewData->m_vecRebar[0]), pNewData);
		HTREEITEM selectItem = TreeDlg->FindReinBodyTreeNode(nRebarGroupId);
		bool bUpdata = ReinDataFun::UpdataReinGroupState(pOldData, 1);
		if (!bUpdata)
			return;
		TreeDlg->m_tree.SetItemData(selectItem, DWORD_PTR(pNewData));
		RebarGroupManager::GetInstance()->SetRebarGroupData(nRebarGroupId, *pNewData);
		*/
	}
}

void LinkRebar()
{
	int nEntityNum = BPSelectionSetManager::getInstance().getCount();
	if (nEntityNum <= 0)
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"未选择需要搭接的直筋"));
		return;
	}
	BPProjectP pProject = BPSelectionSetManager::getInstance().getEntityByIndex(0)->getBPProject();

	double dLinkLength = 0;
	CString strLength;
	CEdit* pEdit = (CEdit*)LinkSettingDlg::getInstance()->GetDlgItem(IDC_EDIT_LINK_LENGTH);
	pEdit->GetWindowText(strLength);
	if (!strLength.IsEmpty())
		dLinkLength = _ttof(strLength);

	PString pstrClassName;
	vector<segLine> vecSegLine;
	int eGroupType = nEntityNum;
	for (int i = 0; i < nEntityNum; i++)
	{
		BPEntityPtr entPtr = BPSelectionSetManager::getInstance().getEntityByIndex(i);
		
		entPtr->getClassName(pstrClassName);
		if (pstrClassName != PBM_CLASS_LineRebar_W)
			return;

		TbdpLineRebar pbRebar;
		pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*entPtr));
		segLine pbLine;
		pbLine.nModelID = entPtr->getEntityId().m_modelId.getValue();
		pbLine.nEntityID = entPtr->getEntityId().m_entityId;
		pbLine.ptStart = pbRebar.m_ptStart;
		pbLine.ptEnd = pbRebar.m_ptEnd;
		eGroupType = eGroupType - pbRebar.m_eRebarType;
		vecSegLine.push_back(pbLine);
	}
	if (eGroupType == nEntityNum)
	{
		for (auto curLine : vecSegLine)
		{
			bool isConnected = false;
			BPEntityId OtherEntityId;
			for (const auto& otherLine : vecSegLine)
			{
				if (curLine.nEntityID == otherLine.nEntityID)
					continue;
				if (curLine.ptStart == otherLine.ptEnd || curLine.ptEnd == otherLine.ptStart)
				{
					OtherEntityId = BPEntityId(otherLine.nModelID, otherLine.nEntityID);
					isConnected = true;
					break;
				}
			}
			if (isConnected)
			{
				BPEntityPtr CurEntityPtr = pProject->getEntityById(BPEntityId(curLine.nModelID, curLine.nEntityID));
				BPEntityPtr OtherEntityPtr = pProject->getEntityById(OtherEntityId);
				TbdpLineRebar pbCurRebar, pbOtherRebar;
				pbCurRebar.initFromData(*BPDataUtil::getDataOnEntity(*CurEntityPtr));
				pbOtherRebar.initFromData(*BPDataUtil::getDataOnEntity(*OtherEntityPtr));
				TbdpRebarFace pbFace;
				BPEntityPtr faceEntity = pProject->getEntityById(BPEntityId(curLine.nModelID, pbCurRebar.m_nFaceID));
				pbFace.initFromData(*BPDataUtil::getDataOnEntity(*faceEntity));
				GeVec3d vecFace = GeVec3d::create(pbFace.m_VecNormal.x, pbFace.m_VecNormal.y, pbFace.m_VecNormal.z);
				GeVec3d vecLine = GeVec3d::createByStartEndNormalize(curLine.ptStart, curLine.ptEnd);
				GeVec3d vec = vecFace ^ vecLine;
				vec.normalize();
				if (pbCurRebar.m_ptStart == pbOtherRebar.m_ptEnd)
				{
					vec = -vec;
					pbCurRebar.m_ptStart = pbCurRebar.m_ptStart + vec * 2 * pbOtherRebar.m_dDiameter;
					vecLine = GeVec3d::createByStartEndNormalize(pbCurRebar.m_ptEnd, pbCurRebar.m_ptStart);
					pbCurRebar.m_ptStart = pbCurRebar.m_ptStart + vecLine * dLinkLength;
					pbCurRebar.m_dSAngle = 0;
					pbCurRebar.m_dSBuckRadius = 0;
					pbCurRebar.m_dSBuckLength = 0;
					pbCurRebar.m_dSBendRoatAngle = 0;
					pbCurRebar.replaceInProject(*pProject);

					pbOtherRebar.m_dEAngle = 0;
					pbOtherRebar.m_dEBuckRadius = 0;
					pbOtherRebar.m_dEBuckLength = 0;
					pbOtherRebar.m_dEBendRoatAngle = 0;
					pbOtherRebar.replaceInProject(*pProject);
				}
				else if (pbCurRebar.m_ptEnd == pbOtherRebar.m_ptStart)
				{
					pbCurRebar.m_ptEnd = pbCurRebar.m_ptEnd + vec * 2 * pbOtherRebar.m_dDiameter;
					vecLine = GeVec3d::createByStartEndNormalize(pbCurRebar.m_ptStart, pbCurRebar.m_ptEnd);
					pbCurRebar.m_ptEnd = pbCurRebar.m_ptEnd + vecLine * dLinkLength;
					pbCurRebar.m_dEAngle = 0;
					pbCurRebar.m_dEBuckRadius = 0;
					pbCurRebar.m_dEBuckLength = 0;
					pbCurRebar.m_dEBendRoatAngle = 0;
					pbCurRebar.replaceInProject(*pProject);

					pbOtherRebar.m_dSAngle = 0;
					pbOtherRebar.m_dSBuckRadius = 0;
					pbOtherRebar.m_dSBuckLength = 0;
					pbOtherRebar.m_dSBendRoatAngle = 0;
					pbOtherRebar.replaceInProject(*pProject);
				}
			}

		}
	}
	else if(eGroupType == 0)
	{
		vecSegLine.clear();
		BPEntityPtr entPtr = BPSelectionSetManager::getInstance().getEntityByIndex(0);
		TbdpLineRebar pbRebar;
		pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*entPtr));

		uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(entPtr->getEntityId());
		ReinGroupData* pOldData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
		vector<BPEntityId> vecRebar;
		if (pOldData == NULL)
			return;
		for (auto iter_Id : pOldData->m_vecRebar)
		{
			BPEntityPtr pbEntityPtr = pProject->getEntityById(iter_Id);
			TbdpLineRebar pbRebar;
			pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pbEntityPtr));
			segLine pbLine;
			pbLine.nModelID = pbEntityPtr->getEntityId().m_modelId.getValue();
			pbLine.nEntityID = pbEntityPtr->getEntityId().m_entityId;
			pbLine.ptStart = pbRebar.m_ptStart;
			pbLine.ptEnd = pbRebar.m_ptEnd;
			vecSegLine.push_back(pbLine);
		}
		auto curLine = vecSegLine.begin();
		while (curLine != vecSegLine.end())
		{
			bool isConnected = false;
			BPEntityId OtherEntityId;
			auto otherLine = vecSegLine.begin();

			while (otherLine != vecSegLine.end())
			{
				if (curLine->nEntityID == otherLine->nEntityID)
				{
					++otherLine;
					continue;
				}

				if (curLine->ptStart == otherLine->ptEnd || curLine->ptEnd == otherLine->ptStart)
				{
					OtherEntityId = BPEntityId(otherLine->nModelID, otherLine->nEntityID);
					isConnected = true;
					break;
				}
				++otherLine;
			}
			if (isConnected)
			{
				BPEntityPtr CurEntityPtr = pProject->getEntityById(BPEntityId(curLine->nModelID, curLine->nEntityID));
				BPEntityPtr OtherEntityPtr = pProject->getEntityById(OtherEntityId);
				TbdpLineRebar pbCurRebar, pbOtherRebar;
				pbCurRebar.initFromData(*BPDataUtil::getDataOnEntity(*CurEntityPtr));
				pbOtherRebar.initFromData(*BPDataUtil::getDataOnEntity(*OtherEntityPtr));
				pbCurRebar.m_strPrefix = L"搭接";
				pbOtherRebar.m_strPrefix = L"搭接";
				TbdpRebarFace pbFace;
				BPEntityPtr faceEntity = pProject->getEntityById(BPEntityId(curLine->nModelID, pbCurRebar.m_nFaceID));
				pbFace.initFromData(*BPDataUtil::getDataOnEntity(*faceEntity));
				GeVec3d vecFace = GeVec3d::create(pbFace.m_VecNormal.x, pbFace.m_VecNormal.y, pbFace.m_VecNormal.z);
				GeVec3d vecLine = GeVec3d::createByStartEndNormalize(curLine->ptStart, curLine->ptEnd);
				GeVec3d vec = vecFace ^ vecLine;
				vec.normalize();
				int nReferRebar_entityId = 0;
				if (pbCurRebar.m_ptStart == pbOtherRebar.m_ptEnd)
				{
					vec = -vec;
					pbCurRebar.m_ptStart = pbCurRebar.m_ptStart + vec * 2 * pbOtherRebar.m_dDiameter;
					vecLine = GeVec3d::createByStartEndNormalize(pbCurRebar.m_ptEnd, pbCurRebar.m_ptStart);
					pbCurRebar.m_ptStart = pbCurRebar.m_ptStart + vecLine * dLinkLength;
					pbCurRebar.m_dSAngle = 0;
					pbCurRebar.m_dSBuckRadius = 0;
					pbCurRebar.m_dSBuckLength = 0;
					pbCurRebar.m_dSBendRoatAngle = 0;
					pbCurRebar.addToProject(*pProject, pbCurRebar.m_nReferRebar_modelId);
					vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbCurRebar.getDataKey()));

					pbOtherRebar.m_dEAngle = 0;
					pbOtherRebar.m_dEBuckRadius = 0;
					pbOtherRebar.m_dEBuckLength = 0;
					pbOtherRebar.m_dEBendRoatAngle = 0;
					pbOtherRebar.addToProject(*pProject, pbCurRebar.m_nReferRebar_modelId);
					vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbOtherRebar.getDataKey()));

					if (nReferRebar_entityId == 0)
						nReferRebar_entityId = vecRebar[0].m_entityId;

					pbCurRebar.m_nReferRebar_entityId = nReferRebar_entityId;
					pbOtherRebar.m_nReferRebar_entityId = nReferRebar_entityId;
					pbCurRebar.replaceInProject(*pProject);
					pbOtherRebar.replaceInProject(*pProject);

				}
				else if (pbCurRebar.m_ptEnd == pbOtherRebar.m_ptStart)
				{
					pbCurRebar.m_ptEnd = pbCurRebar.m_ptEnd + vec * 2 * pbOtherRebar.m_dDiameter;
					vecLine = GeVec3d::createByStartEndNormalize(pbCurRebar.m_ptStart, pbCurRebar.m_ptEnd);
					pbCurRebar.m_ptEnd = pbCurRebar.m_ptEnd + vecLine * dLinkLength;
					pbCurRebar.m_dEAngle = 0;
					pbCurRebar.m_dEBuckRadius = 0;
					pbCurRebar.m_dEBuckLength = 0;
					pbCurRebar.m_dEBendRoatAngle = 0;
					pbCurRebar.addToProject(*pProject, pbCurRebar.m_nReferRebar_modelId);
					vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbCurRebar.getDataKey()));

					pbOtherRebar.m_dSAngle = 0;
					pbOtherRebar.m_dSBuckRadius = 0;
					pbOtherRebar.m_dSBuckLength = 0;
					pbOtherRebar.m_dSBendRoatAngle = 0;
					pbOtherRebar.addToProject(*pProject, pbCurRebar.m_nReferRebar_modelId);
					vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, pbOtherRebar.getDataKey()));

					if (nReferRebar_entityId == 0)
						nReferRebar_entityId = vecRebar[0].m_entityId;

					pbCurRebar.m_nReferRebar_entityId = nReferRebar_entityId;
					pbOtherRebar.m_nReferRebar_entityId = nReferRebar_entityId;
					pbCurRebar.replaceInProject(*pProject);
					pbOtherRebar.replaceInProject(*pProject);
				}

				++otherLine;
			}

			curLine = vecSegLine.erase(curLine);
		}
		
		//搭接分组
		ReinBodyTreeDlg* TreeDlg = ReinBodyTreeDlg::getInstance();
		bool bUpdata = ReinDataFun::UpdataReinGroupState(pOldData, 2);
		if (!bUpdata)
			return;
		RebarGroupManager::GetInstance()->SetRebarGroupEntityList(nRebarGroupId, vecRebar);

	}
	else
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请勿混选钢筋"));

		LinkSettingDlg::getInstance()->ShowWindow(SW_HIDE);
		return;
	}
}

void CreateCuttingOutDlg()
{
	if (!ReinDataFun::getCCLicense(L"钢筋裁剪"))
		return;

	CuttingOutDlg::getInstance()->ShowWindow(SW_SHOW);
}

void CreateLinkSettingDlg()
{
	if (!ReinDataFun::getCCLicense(L"钢筋搭接"))
		return;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"搭接设置"));
	LinkSettingDlg::getInstance()->ShowWindow(SW_SHOW);
}

void CancelCutting()
{
	if (!ReinDataFun::getCCLicense(L"取消裁剪"))
		return;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"取消裁剪"));
	BPEntityPtr selectEnt = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (!selectEnt)
		return;
	PString pstrClassName;
	selectEnt->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_LineRebar_W)
		return;
	TbdpLineRebar pbRebar;
	BPDataPtr RebarData = BPDataUtil::getDataOnEntity(*selectEnt);
	pbRebar.initFromData(*RebarData);
	
	ReinBodyTreeDlg* TreeDlg = ReinBodyTreeDlg::getInstance();
	uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(selectEnt->getEntityId());
	
	HTREEITEM GroupItem = TreeDlg->FindReinBodyTreeNode(nRebarGroupId);
	if (GroupItem == NULL)
		return;

	BPProjectP pProject = selectEnt->getBPProject();
	ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
	if (pData->StateStack.top() != GeometryState::CuttingChange)
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"当前钢筋组非裁剪所得！"));
		return;
	}
	for (auto& iter_Id : pData->m_vecRebar)//删除现实体
		pProject->getEntityById(iter_Id)->deleteFromModel();
	pData->m_vecRebar.clear();

	pData->StateStack.pop();
	CString strPrefix;
	if (pData->StateStack.size() == 0)
		strPrefix = L"";
	else
		strPrefix = getStrPrefixByStack_Top(pData->StateStack.top());

	vector<BPEntityId> vecRebar;
	for (auto& iter_Line : pData->vecCuttingData)//恢复原实体并加入到m_vecRebar
	{
		auto tempRebar = std::make_unique<TbdpLineRebar>();
		tempRebar->initFromData(*RebarData);
		tempRebar->m_ptStart = iter_Line.ptStart;
		tempRebar->m_ptEnd = iter_Line.ptEnd;
		tempRebar->m_strPrefix = strPrefix;
		tempRebar->addToProject(*pProject, iter_Line.nModelID);
		vecRebar.push_back(ReinDataFun::getEntityIdbyData(pProject, tempRebar->getDataKey()));
	}

	RebarGroupManager::GetInstance()->SetRebarGroupEntityList(nRebarGroupId, vecRebar);
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("RebarCuttingOut"), &CreateCuttingOutDlg);
BPToolsManager::registerFun(_T("LinkSetting"), &CreateLinkSettingDlg);
BPToolsManager::registerFun(_T("CancelCutting"), &CancelCutting);
AutoDoRegisterFunctionsEnd