// ArrayDlg.cpp: 实现文件
//

#include "pch.h"
#include "ArrayDlg.h"
#include "afxdialogex.h"
#include "ReinBodyTreeDlg.h"
#include "adsarxfunc/ADSARXFUN.h"

#include "RebarGroupManager.h"

using namespace ReinDataFun;
#define KEY_DOWN(VK_NONAME) ((GetAsyncKeyState(VK_NONAME) & 0x8000) ? 1:0) //监测鼠标左右键


/*-------------------------------------------------- LineArrayDlg 对话框 --------------------------------------------------*/
IMPLEMENT_DYNAMIC(LineArrayDlg, CDialogEx)
LineArrayDlg* LineArrayDlg::_LineArrayDlgPtr = NULL;
LineArrayDlg::LineArrayDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_LINE_ARRAY, pParent)
{

}

LineArrayDlg::~LineArrayDlg()
{
}

void LineArrayDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_CBIndex(pDX, IDC_ARRAY_TYPE_COMBO, m_nArrayType);
	DDX_Text(pDX, IDC_OFFSET_EDIT, m_dOffset);
	DDX_Text(pDX, IDC_POINT_NUM_EDIT, m_nPtNum);
}

BOOL LineArrayDlg::OnInitDialog()
{
	CenterWindow(this);

	CComboBox* CreateFun = (CComboBox*)GetDlgItem(IDC_ARRAY_TYPE_COMBO);
	CreateFun->AddString(_T("按固定间距平均分布"));
	CreateFun->AddString(_T("按固定数量平均分布"));
	CreateFun->AddString(_T("按精确间距分布"));
	CreateFun->SetCurSel(0);

	CEdit* numEdit = (CEdit*)GetDlgItem(IDC_POINT_NUM_EDIT);
	if (numEdit)
		numEdit->EnableWindow(false);
	return true;
}

LineArrayDlg* LineArrayDlg::getInstance()
{
	if (_LineArrayDlgPtr == NULL)
	{
		_LineArrayDlgPtr = new LineArrayDlg();
		PBBimModuleResourceOverride resOverride;
		_LineArrayDlgPtr->Create(IDD_DLG_LINE_ARRAY, NULL); // pParentWnd通常是主窗口或父窗口的指针
	}

	_LineArrayDlgPtr->ShowWindow(SW_SHOW);
	_LineArrayDlgPtr->CenterWindow();
	return _LineArrayDlgPtr;
}


BEGIN_MESSAGE_MAP(LineArrayDlg, CDialogEx)
	ON_BN_CLICKED(IDC_USING_BTN, &LineArrayDlg::OnBnClickedUsingBtn)
	ON_CBN_SELCHANGE(IDC_ARRAY_TYPE_COMBO, &LineArrayDlg::OnCbnSelchangeArrayTypeCombo)
END_MESSAGE_MAP()


// LineArrayDlg 消息处理程序
void LineArrayDlg::OnCbnSelchangeArrayTypeCombo()
{
	// TODO: 在此添加控件通知处理程序代码
	CComboBox* pArrayFun = (CComboBox*)GetDlgItem(IDC_ARRAY_TYPE_COMBO);
	if (pArrayFun != NULL)
	{
		int nSel = pArrayFun->GetCurSel(); // 获取当前选择的索引
		CEdit* OffsetEdit = (CEdit*)GetDlgItem(IDC_OFFSET_EDIT);
		CEdit* NumEdit = (CEdit*)GetDlgItem(IDC_POINT_NUM_EDIT);
		if (!OffsetEdit || !NumEdit)
			return;
		
		switch (nSel)
		{
		case 0:
		{
			OffsetEdit->EnableWindow(true);
			NumEdit->EnableWindow(false);
			break;
		}
		case 1:
		{
			OffsetEdit->EnableWindow(false);
			NumEdit->EnableWindow(true);
			break;
		}
		case 2:
		{
			OffsetEdit->EnableWindow(true);
			NumEdit->EnableWindow(true);
			break;
		}
		default:
		{
			return;
			break;
		}
		}
		CEdit* pEdit = (CEdit*)GetDlgItem(IDC_EDIT_OFFSET_DISTANCE);
		if (pEdit != NULL)
		{
			if (nSel == 1) // 如果选择为1，则禁用编辑框
			{
				pEdit->EnableWindow(FALSE);
			}
			else // 否则启用编辑框
			{
				pEdit->EnableWindow(TRUE);
			}
		}
	}
}

void LineArrayDlg::OnBnClickedUsingBtn()
{
	// TODO: 在此添加控件通知处理程序代码
	ShowWindow(SW_HIDE);
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请依次选择起点和终点"));

	double pointStart[3];
	getPoint(nullptr, "请选择起点", pointStart);
	GePoint3d ptPickStart = GePoint3d::create(pointStart[0], pointStart[1], pointStart[2]);

	double pointEnd[3];
	getPoint(nullptr, "请选择终点", pointEnd);
	GePoint3d ptPickEnd = GePoint3d::create(pointEnd[0], pointEnd[1], pointEnd[2]);
	GeVec3d vecSE = GeVec3d::createByStartEndNormalize(ptPickStart, ptPickEnd);
	
	double dDistance = ptPickStart.distance(ptPickEnd);
	vector<GePoint3d> vecPts;

	CEdit* pOffsetEdit = (CEdit*)GetDlgItem(IDC_OFFSET_EDIT);
	CEdit* pPtNumEdit = (CEdit*)GetDlgItem(IDC_POINT_NUM_EDIT);
	CString strOffset,strPtNum;
	pOffsetEdit->GetWindowText(strOffset);
	pPtNumEdit->GetWindowText(strPtNum);
	CComboBox* pArrayType = (CComboBox*)GetDlgItem(IDC_ARRAY_TYPE_COMBO);
	int nArrayType = pArrayType->GetCurSel();
	switch (nArrayType)
	{
	case 0:
	{	
		double dOffset = _tstof(strOffset);
		int  nNum = dDistance / dOffset + 1;
		for (int i = 0; i < nNum; i++)
		{
			GePoint3d tempPoint = ptPickStart + vecSE * i * dOffset;
			vecPts.push_back(tempPoint);
		}
		break;
	}
	case 1:
	{
		int nPtNNum = _ttoi(strPtNum);
		double dOffset = dDistance / (nPtNNum - 1);
		for (int i = 0; i < nPtNNum; i++)
		{
			GePoint3d tempPoint = ptPickStart + vecSE * i * dOffset;
			vecPts.push_back(tempPoint);
		}
		break;
	}
	case 2:
	{
		double dOffset = _tstof(strOffset);
		int nPtNNum = _ttoi(strPtNum);
		if (dOffset * nPtNNum > dDistance)
		{
			AfxMessageBox(L"间距*点数 大于 拾取的起止点长度！请修改");
			ShowWindow(SW_SHOW);
		}
		else 
		{
			for (int i = 0; i < nPtNNum; i++)
			{
				GePoint3d tempPoint = ptPickStart + vecSE * i * dOffset;
				vecPts.push_back(tempPoint);
			}
		}
		break;
	}
	default:
	{
		return;
		break;
	}
	}

	
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择需要布置点筋的钢筋"));
	AdsEntity ent;
	double posPick[3] = { 0 };
	int nEntNum = getEntity("", ent, posPick);
	if (ent.modelId < 0 || ent.entityId <= 0)
		return;

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	if (pProject->getActiveModel()->getModelId() != ent.modelId)
		return;
	BPEntityId pickID = BPEntityId(ent.modelId, ent.entityId);
	BPEntityPtr pickEntPtr = pProject->getEntityById(pickID);
	if (!pickEntPtr)
		return;
	PModelId  modelID = pickEntPtr->getBPModel()->getModelId();
	PString pstrClassName;
	pickEntPtr->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_PointRebar_W)
		return;
	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*pickEntPtr));

	if (ReinBodyTreeDlg::getInstance() == NULL)
		return; 
	
	pickEntPtr->getEntityId().m_entityId;
	CString strTreeNodeName,strID;
	strID.Format(_T("%d"), pickEntPtr->getEntityId().m_entityId);
	strTreeNodeName = L"点筋" + strID;

	uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pickEntPtr->getEntityId());
	if (nRebarGroupId <= 0)
	{
		AfxMessageBox(L"在树上未找到拾取的钢筋所在的钢筋组！请检查");
		return;
	}
	ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
	/*
	HTREEITEM FindItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strTreeNodeName, 4);
	if (FindItem == NULL)
	{
		AfxMessageBox(L"在树上未找到拾取的钢筋所在的钢筋组！请检查");
		return;
	}
	HTREEITEM dataItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(FindItem);
	DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(dataItem);
	ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
	*/
	for (auto &iter_pt : vecPts)
	{
		TbdpPointRebar tempPtRebar;
		tempPtRebar.m_eRebarType = RebarType::Group;
		tempPtRebar.m_nReferRebar_modelId = pickEntPtr->getEntityId().m_modelId.getValue();
		tempPtRebar.m_nReferRebar_entityId = pickEntPtr->getEntityId().m_entityId;
		GeVec3d vecMove = GeVec3d::createByStartEnd(pbPointRebar.m_vecPoints[0], iter_pt);
		for (auto &iter_RebarPt : pbPointRebar.m_vecPoints)
			tempPtRebar.m_vecPoints.push_back(iter_RebarPt + vecMove);
		tempPtRebar.addToProject(*pProject, modelID);

		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempPtRebar.getDataKey(), pProject);
		if (entityIdSet.size() == 1)
			for (auto iterEntityID : entityIdSet)
				pData->m_vecRebar.push_back(iterEntityID);
	}
	// 这里和其他方式不同... 将新建的 点筋 追加入 选择点筋所在的 钢筋组
	RebarGroupManager::GetInstance()->AppendRebarGroupEntityList(nRebarGroupId, pData->m_vecRebar);
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"点筋排布完成"));
}



/*-------------------------------------------------- LoopArrayDlg 对话框 --------------------------------------------------*/ 

IMPLEMENT_DYNAMIC(LoopArrayDlg, CDialogEx)
LoopArrayDlg* LoopArrayDlg::_LoopArrayDlgPtr = NULL;
LoopArrayDlg::LoopArrayDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DLG_LOOP_ARRAY, pParent)
{

}

LoopArrayDlg::~LoopArrayDlg()
{
}

void LoopArrayDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_HOOP_NUM, m_nPtNum);
}

LoopArrayDlg* LoopArrayDlg::getInstance()
{
	if (_LoopArrayDlgPtr == NULL)
	{
		_LoopArrayDlgPtr = new LoopArrayDlg();
		PBBimModuleResourceOverride resOverride;
		_LoopArrayDlgPtr->Create(IDD_DLG_LOOP_ARRAY, NULL); // pParentWnd通常是主窗口或父窗口的指针
	}

	_LoopArrayDlgPtr->ShowWindow(SW_SHOW);
	_LoopArrayDlgPtr->CenterWindow();
	return _LoopArrayDlgPtr;
}


BEGIN_MESSAGE_MAP(LoopArrayDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &LoopArrayDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// LoopArrayDlg 消息处理程序
void LoopArrayDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	UpdateData(TRUE);
	if (m_nPtNum <= 0)
	{
		AfxMessageBox(L"请输入大于0的数！");
	}
	ShowWindow(SW_HIDE);

	double point1[3];
	getPoint(nullptr, "", point1);
	GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

	int nStatus;
	PString psInfo;
	BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (NULL == vp)
		return;
	BPPickDataPtr path = BPEntityLocateManager::getInstance().
		doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
	if (path == NULL)
	{
		AfxMessageBox(L"请拾取有效的圆类曲线！");
		return;
	}
		
	BIMBase::Core::BPEntityP  pSelEnt = path->GetHeadElem();
	if (pSelEnt == nullptr)
		return;
	BPGeomDetail datai = path->getGeomDetailCR();
	
	BPPickGeomType eTypePick = datai.getGeomType();
	if (eTypePick == BPPickGeomType::enArc)
	{
		IGeCurveBaseCP ptrGeoBase = datai.getCurveBase();
		if (ptrGeoBase == NULL || !ptrGeoBase->isValidGeom())
			return;
		GeEllipse3d arc;
		if (!ptrGeoBase->getEllipse(arc))
			return;
		
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择需要布置点筋的钢筋"));
		AdsEntity ent;
		double posPick[3] = { 0 };
		int nEntNum = getEntity("", ent, posPick);
		if (ent.modelId <= 0 || ent.entityId <= 0)
			return;

		BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
		if (pProjectManager == nullptr)
			return;
		BPProjectP pProject = pProjectManager->getMainProject();
		if (pProject == nullptr)
			return;
		if (pProject->getActiveModel()->getModelId() != ent.modelId)
			return;
		BPEntityId pickID = BPEntityId(ent.modelId, ent.entityId);
		BPEntityPtr pickEntPtr = pProject->getEntityById(pickID);
		if (!pickEntPtr)
			return;
		PModelId  modelID = pickEntPtr->getBPModel()->getModelId();
		PString pstrClassName;
		pickEntPtr->getClassName(pstrClassName);
		if (pstrClassName != PBM_CLASS_PointRebar_W)
			return;
		TbdpPointRebar pbPointRebar;
		pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*pickEntPtr));

		pickEntPtr->getEntityId().m_entityId;
		CString strTreeNodeName, strID;
		strID.Format(_T("%llu"), pickEntPtr->getEntityId().m_entityId);
		strTreeNodeName = L"点筋" + strID;

		uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pickEntPtr->getEntityId());
		if (nRebarGroupId <= 0)
		{
			AfxMessageBox(L"在树上未找到拾取的钢筋所在的钢筋组！请检查");
			return;
		}
		ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
		/*
		HTREEITEM FindItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strTreeNodeName, 4);
		if (FindItem == NULL)
		{
			AfxMessageBox(L"在树上未找到拾取的钢筋所在的钢筋组！请检查");
			return;
		}
			
		HTREEITEM dataItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(FindItem);
		DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(dataItem);
		ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
		*/

		UpdateData(TRUE);
		int nPointNum = m_nPtNum;
		double dOffsetAngle = 2 * M_PI / nPointNum;//把2π等分
		vector<GePoint3d> vecPts;
		GePoint3d center = arc.center;
		GeVec3d  vecOA = GeVec3d::createByStartEndNormalize(center,arc.getPointByAnglePara(0));
		GeVec3d  vecOB = GeVec3d::createByStartEndNormalize(center, arc.getPointByAnglePara(M_PI / 2));
		GeVec3d vecArc = vecOA ^ vecOB;//GeVec3d::create(0, 0, 1);//datai.getSurfaceNormal();
		vecArc.normalize();
		GeMatrix4d TransForm = datai.getTransform();
		TransForm.multiplyAndRenormalize(center, center);
		for (int i = 0; i < nPointNum; i++)
		{
			TbdpPointRebar tempPtRebar;
			tempPtRebar.m_eRebarType = RebarType::Group;
			tempPtRebar.m_nReferRebar_modelId = pickEntPtr->getEntityId().m_modelId.getValue();
			tempPtRebar.m_nReferRebar_entityId = pickEntPtr->getEntityId().m_entityId;
			double dRotationAngle = i * dOffsetAngle;
			for (auto iter_RebarPt : pbPointRebar.m_vecPoints)
			{							
				GePoint3d rotatedPoint = ReinDataFun::rotatePoint(// 旋转点
					iter_RebarPt,
					center,
					vecArc,
					dRotationAngle);
				tempPtRebar.m_vecPoints.push_back(rotatedPoint);
			}
			tempPtRebar.addToProject(*pProject, modelID);

			std::set<BPEntityId> entityIdSet;
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempPtRebar.getDataKey(), pProject);
			if (entityIdSet.size() == 1)
				for (auto iterEntityID : entityIdSet)
					pData->m_vecRebar.push_back(iterEntityID);
		}
		RebarGroupManager::GetInstance()->AppendRebarGroupEntityList(nRebarGroupId, pData->m_vecRebar);
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"点筋排布完成"));
	}
	else
	{
		AfxMessageBox(L"请拾取圆类曲线！");
		return;
	}
}

void CreateFreePoint()
{
	if (!ReinDataFun::getCCLicense(L"自由绘制点筋"))
		return;
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPGraphicsPtr ptrPhysicalGeometry = pProject->getActiveModel()->createPhysicalGraphics();
	if (ptrPhysicalGeometry.isNull())
		return ;
	pProject->getActiveModel()->getModelId();;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"点筋排布创建方式：自由绘制点(Esc键结束)"));
	
	vector<GePoint3d> vecPts;
	vector<BPEntityId> vecEntitys;
	while (!KEY_DOWN(VK_ESCAPE))
	{
		//选择点
		double point1[3];
		getPoint(nullptr, "", point1);
		GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);
		vecPts.push_back(ptPick);
		GeSphereInfo sphereInfo(ptPick, 10);
		IGeSolidBasePtr ptrExtrusion = IGeSolidBase::createGeSphere(sphereInfo);

		BPGraphicsPtr ptrPhysicalGeometry = pProject->getActiveModel()->createPhysicalGraphics();
		if (ptrPhysicalGeometry.isNull())
			return;
		ptrPhysicalGeometry->addGeSolidBase(*ptrExtrusion);
		vecEntitys.push_back(ptrPhysicalGeometry->save());
	}
	
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择需要布置点筋的钢筋"));

	AdsEntity ent;
	double posPick[3] = { 0 };
	int nEntNum = getEntity("", ent, posPick);
	if (ent.modelId <= 0 || ent.entityId <= 0)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	if (pProject->getActiveModel()->getModelId() != ent.modelId)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	BPEntityId pickID = BPEntityId(ent.modelId, ent.entityId);
	BPEntityPtr pickEntPtr = pProject->getEntityById(pickID);
	if (!pickEntPtr)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	PModelId  modelID = pickEntPtr->getBPModel()->getModelId();
	PString pstrClassName;
	pickEntPtr->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_PointRebar_W)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*pickEntPtr));

	pickEntPtr->getEntityId().m_entityId;
	CString strTreeNodeName, strID;
	strID.Format(_T("%llu"), pickEntPtr->getEntityId().m_entityId);
	strTreeNodeName = L"点筋" + strID;
#if 1
	uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pickEntPtr->getEntityId());
	if (nRebarGroupId <= 0)
	{
		AfxMessageBox(L"在树上未找到拾取的钢筋所在的钢筋组！请检查");
		return;
	}
	ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
#else
	HTREEITEM FindItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strTreeNodeName, 4);
	if (FindItem == NULL)
	{
		AfxMessageBox(L"在树上未找到拾取的钢筋所在的钢筋组！请检查");
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	HTREEITEM dataItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(FindItem);
	DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(dataItem);
	ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
#endif

	// 创建新的点筋位置
	vector<BPEntityId> vecPointRebars;
	for (auto &iter_pt : vecPts)
	{
		// 按照每个点循环...
		TbdpPointRebar tempPtRebar;
		tempPtRebar.m_eRebarType = RebarType::Group;
		tempPtRebar.m_nReferRebar_modelId = pickEntPtr->getEntityId().m_modelId.getValue();
		tempPtRebar.m_nReferRebar_entityId = pickEntPtr->getEntityId().m_entityId;
		GeVec3d vecMove = GeVec3d::createByStartEnd(pbPointRebar.m_vecPoints[0], iter_pt);
		for (auto &iter_RebarPt : pbPointRebar.m_vecPoints)
		{
			tempPtRebar.m_vecPoints.push_back(iter_RebarPt + vecMove);
		}
		tempPtRebar.addToProject(*pProject, modelID);

		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempPtRebar.getDataKey(), pProject);
		if (entityIdSet.size() == 1)
		{
			for (auto &iterEntityID : entityIdSet)
			{
				//pData->m_vecRebar.push_back(iterEntityID);
				vecPointRebars.push_back(iterEntityID);
			}
		}
	}
	// 这里和其他方式不同... 将新建的 点筋 追加入 选择点筋所在的 钢筋组
	RebarGroupManager::GetInstance()->AppendRebarGroupEntityList(nRebarGroupId, vecPointRebars);

	//ReinBodyTreeDlg::getInstance()->m_tree.SetItemData(dataItem, DWORD_PTR(pData));

	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"点筋排布完成"));
	for (auto iter_ID : vecEntitys)
	{
		pProject->getEntityById(iter_ID)->deleteFromModel();
	}
}

void CreateLineArrayDlg()
{
	if (!ReinDataFun::getCCLicense(L"线性阵列点筋"))
		return;

	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"点筋排布创建方式：线性阵列"));
	LineArrayDlg::getInstance();
}

void CreateLoopArrayDlg()
{
	if (!ReinDataFun::getCCLicense(L"环形阵列点筋"))
		return;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"点筋排布创建方式：环形阵列"));
	LoopArrayDlg::getInstance();
	
}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("CreateFreePoint"), &CreateFreePoint);
BPToolsManager::registerFun(_T("CreateLineArrayDlg"), &CreateLineArrayDlg);
BPToolsManager::registerFun(_T("CreateLoopArrayDlg"), &CreateLoopArrayDlg);
AutoDoRegisterFunctionsEnd


