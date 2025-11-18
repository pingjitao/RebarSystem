#pragma once
#include "pch.h"
#include "TbdpLineRebar.h"
#include "ToolLayoutHoopRebar.h"
#include "ReinBodyTreeDlg.h"
#include "CreateReinFaceDlg.h"
#include "ReinforcementFace.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"
#include "adsarxfunc/ADSARXFUN.h"
#include  "TBDP/Core/TbdpAlgorithm/TbLineString.h"
using namespace ReinDataFun;
using namespace TbdpAlgorithm;
ToolLayoutHoopRebar::ToolLayoutHoopRebar()
{
	m_nStep = 0;
}

ToolLayoutHoopRebar::~ToolLayoutHoopRebar()
{

}

void ToolLayoutHoopRebar::_onPostInstall()
{
	//调用基类
	T_Super::_onPostInstall();

	//打开捕捉
	BPSnap::getInstance().enableLocate(false);
	BPSnap::getInstance().enableSnap(true);
}

void ToolLayoutHoopRebar::_onRestartTool()
{
	//重启工具
	ToolLayoutHoopRebar* newTool = new ToolLayoutHoopRebar();
	m_nStep = 0;
	newTool->installTool();
}

bool ToolLayoutHoopRebar::_onDataButton(BIMBase::Core::BPBaseButtonEventCP ev)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return false;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return false;

	//获取鼠标屏幕点击的点
	GePoint3d ptCur = *ev->getPoint();
	if (m_nStep == 0)
	{
		hoopRein.m_vecPoints.push_back(ptCur);
		return false;
	}
	return true;
}

bool ToolLayoutHoopRebar::_onResetButton(BIMBase::Core::BPBaseButtonEventCP ev)
{
	if (m_nStep == 0)
	{
		m_nStep = -1;
		//获取点击点所在的工程和模型ID
		::BIMBase::PModelId curModelId = ev->getViewport()->getTargetModel()->getModelId();
		BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
		if (pProject == nullptr)
			return false;

		//添加构件到工程中
		hoopRein.m_eRebarType = Tbdp::RebarType::Single;
		if (SUCCESS != hoopRein.addToProject(*pProject, curModelId))
		{
			AfxMessageBox(L"Can not add to project!");
			return false;
		}

		ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
		DWORD_PTR dwData = TempDlg->m_tree.GetItemData(TempDlg->m_tree.GetSelectedItem());

		ReinforcementBodyFaceData* pData = reinterpret_cast<ReinforcementBodyFaceData*>(dwData);
		if (pData == NULL)
		{
			hoopRein.deleteFromProject(*pProject);
			AfxMessageBox(L"请在钢筋管理树上选择配筋面类节点！");
			return false;
		}

		::p3d::PString className;
		pProject->getEntityById(pData->m_entityId)->getClassName(className);

		if (className != PBM_CLASS_ReinforcementFace_W)
		{
			hoopRein.deleteFromProject(*pProject);
			AfxMessageBox(L"请在钢筋管理树上选择配筋面再布置钢筋！");
			return false;
		}
		BPEntityId hoopID = BPEntityUtil::getPrimaryEntityWithData(*pProject, hoopRein.getDataKey(), curModelId);
		pData->m_vecRebar.push_back(hoopID);
		BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*pProject->getEntityById(pData->m_entityId));
		TbdpRebarFace pbFace;
		pbFace.initFromData(*BPDataUtil::getDataOnEntity(*pProject->getEntityById(pData->m_entityId)));
		BPEntityId rebarID = BPEntityUtil::getPrimaryEntityWithData(*pProject, hoopRein.getDataKey(), curModelId);
		pbFace.m_vecRebarID.push_back(rebarID.getValue());
		pbFace.replaceInProject(*pProject);
		hoopRein.m_nFaceID = pData->m_entityId.getValue();
		hoopRein.m_nID = hoopID.getValue();
		hoopRein.m_nReferRebar_modelId = hoopID.m_modelId.getValue();
		hoopRein.m_nReferRebar_entityId = hoopID.m_entityId;
		//平面内偏移
		HTREEITEM hSeItem = TempDlg->m_tree.GetSelectedItem();
		HTREEITEM hRootItem = OnGetRootNode(TempDlg->m_tree, hSeItem);
		DWORD_PTR RootData = TempDlg->m_tree.GetItemData(hRootItem);
		ReinforcementBodyData* TempData = reinterpret_cast<ReinDataFun::ReinforcementBodyData*>(RootData);
		if (TempData)
		{
			hoopRein.m_dFaceOffset = _ttof(TempData->m_strProtectiveLayer);
		}
		hoopRein.replaceInProject(*pProject);
		ReinDataFun::AddRebarIDToReinforcement(rebarID);
	
		//获取当前视图，强制刷新界面
		BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
		if (NULL == pViewPort) 
			return false;
		else 
		{
			pViewPort->updateView();
			_onRestartTool();
			return true;
		}
		return false;
	}
	else if (m_nStep == -1)
	{
		_exitTool();
		return false;
	}
	return true;
}

void ToolLayoutHoopRebar::_onDynamicFrame(BIMBase::Core::BPBaseButtonEventCP ev)
{
	if (m_nStep == -1)
		return;
	if (NULL == ev)
		return;
	BPViewportP pViewport = ev->getViewport();
	if (NULL == pViewport)
		return;
	BPModelP pModel = pViewport->getTargetModel();
	if (pModel == nullptr)
		return;
	BPGraphicsPtr ptrGraphics = pModel->createPhysicalGraphics();
	if (hoopRein.m_vecPoints.size() < 1)
		return;
	GePoint3d ptStart = hoopRein.m_vecPoints[0];
	for (int i = 1; i < hoopRein.m_vecPoints.size(); i++)
	{
		GeSegment3d tempLineInfo = GeSegment3d::create(ptStart, hoopRein.m_vecPoints[i]);
		IGeCurveBasePtr tempigLine = IGeCurveBase::createSegment(tempLineInfo);
		ptStart = hoopRein.m_vecPoints[i];
		ptrGraphics->addGeCurve(*tempigLine);
	}
	GeSegment3d lastLineInfo = GeSegment3d::create(hoopRein.m_vecPoints[hoopRein.m_vecPoints.size() - 1], *ev->getPoint());
	IGeCurveBasePtr lastigLine = IGeCurveBase::createSegment(lastLineInfo);
	ptrGraphics->addGeCurve(*lastigLine);

	BPGraphicsUtils::transformPhysicalGraphics(*ptrGraphics, hoopRein.getPlacement().toTransform());
	ptrGraphics->finish();

	BPRedrawEntitys redrawElems;
	redrawElems.setDrawMode(BPDrawMode::enTempDraw);
	redrawElems.setDrawPurpose(BPDrawPurpose::enDynamics);
	redrawElems.setDynamicsViews(pViewport);
	redrawElems.doRedraw(ptrGraphics->getEntityR());
}

bool ToolLayoutHoopRebar::_onModelMotion(BIMBase::Core::BPBaseButtonEventCP ev)
{
	if (!getDynamicsStarted())
		_beginDynamics();
	return true;
}
BPTool* CreateHoopReinTool()
{
	if (!ReinDataFun::getCCLicense(L"创建箍筋"))
		return NULL;

	ToolLayoutHoopRebar* tool = new ToolLayoutHoopRebar();
	return tool;
}

void CreateGradualHoopGroup()
{
	if (!ReinDataFun::getCCLicense(L"创建渐变箍筋"))
		return;

	if (BPSelectionSetManager::getInstance().getCount() != 1)
	{
		AfxMessageBox(L"请选择唯一配筋面");
		return;
	}
	BPEntityPtr  EntFacePtr = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	BPProjectP pProject = EntFacePtr->getBPProject();
	PModelId ModelID = EntFacePtr->getBPModel()->getModelId();
	PString pstrClassName;
	EntFacePtr->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_ReinforcementFace_W)
	{
		AfxMessageBox(L"请选择唯一配筋面");
		return;
	}
	TbdpRebarFace pbFace;
	pbFace.initFromData(*BPDataUtil::getDataOnEntity(*EntFacePtr));

	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	HTREEITEM  SelectItem = TempDlg->m_tree.GetSelectedItem();
	HTREEITEM  SelectParaItem = TempDlg->m_tree.GetParentItem(SelectItem);
	int nLevel = GetTreeNodeLevel(&TempDlg->m_tree, SelectItem);
	if (nLevel != 3 || TempDlg->m_tree.GetItemText(SelectParaItem) != L"配筋组")
	{
		AfxMessageBox(L"请在树上选择对应配筋组");
		return;
	}
	ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(TempDlg->m_tree.GetItemData(SelectItem));
	DWORD_PTR  Select_P_P_ItemData = TempDlg->m_tree.GetItemData(TempDlg->m_tree.GetParentItem(SelectParaItem));
	ReinforcementBodyData* pBodyData = reinterpret_cast<ReinforcementBodyData*>(Select_P_P_ItemData);
	BPEntityPtr  EntBodyPtr = pProject->getEntityById(pBodyData->m_bindEntityId);
	if (!EntBodyPtr)
	{
		return;
	}
	GeVec3d vecface = GeVec3d::create(pbFace.m_VecNormal.x, pbFace.m_VecNormal.y, pbFace.m_VecNormal.z);

	BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*EntBodyPtr);
	p3d::pvector<p3d::PolyfaceHandlePtr> meshData;
	bool bConvert = SolidCore::BPMeshMeans::convertToMesh(meshData, ReinBodyGraphic);
	if (!bConvert)
	{
		AfxMessageBox(L"配筋体转换失败！");
		return;
	}

	vector<BPEntityId> vecEntityID;
	p3d::GeCurveArrayPtr TempProfiles;
	p3d::GeCurveArrayPtr profiles;
	pvector<GePoint3d> vecLineStringPoints;
	pvector<GeCurveArrayPtr> intersections;
	bool bGetFaceVec = false;
	int nReferRebar_modelId = 0;// pickEntPtr->getEntityId().m_modelId.getValue();
	int nReferRebar_entityId = 0;// pickEntPtr->getEntityId().m_entityId;
	for (int i = 1; ; i++)
	{
		intersections.clear();
		vecLineStringPoints.clear();
		GePoint3d origin = pbFace.m_ptOrigin + vecface * 200 * i;
		GePlane3d plane = GePlane3d::createByOriginAndNormal(origin, vecface);
		P3DStatus stu_Intersection = p3d::platform::P3DMeshSolidMeans::getIntersectionsOfPlaneAndPolyfaces(intersections, plane.origin, plane.normal, meshData);
		if (stu_Intersection != SUCCESS)
			break;
		for (auto iter_Curarr : intersections)
			ReinDataFun::getPointFromCurveArray(*TempProfiles, *iter_Curarr, vecLineStringPoints);
		if (vecLineStringPoints.size() == 0 && !bGetFaceVec)
		{
			bGetFaceVec = true;
			vecface = GeVec3d::create(-pbFace.m_VecNormal.x, -pbFace.m_VecNormal.y, -pbFace.m_VecNormal.z);
			i--;
			continue;
		}
		if (vecLineStringPoints.size() == 0)
		{
			break;
		}
		if (i != 1)
		{
			plane.approximatePlaneByPoints(vecLineStringPoints);
			if (plane.origin.distance(pbFace.m_ptOrigin) < 1e-5)
				break;
		}
		//旋转平面		
		vector<TbPoint3d> vecTPpoints;
		GeVec3d vec_Z = GeVec3d::create(0, 0, 1);
		GePoint3d ptOrg = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, plane.origin);

		for (auto iter_pt : vecLineStringPoints)
		{
			GePoint3d ptRoat = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, iter_pt);
			TbPoint3d tpPoint(ptRoat.x, ptRoat.y, ptRoat.z);
			vecTPpoints.push_back(tpPoint);
		}

		GePoint3d ptFirst = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, vecLineStringPoints.front());
		TbPoint3d tpPoint(ptFirst.x, ptFirst.y, ptFirst.z);
		vecTPpoints.push_back(tpPoint);

		shared_ptr<TbLineString> vecLinesSPtr = TbLineString::CreateByQueue(vecTPpoints, true);
		double dOrgArea = vecLinesSPtr->GetArea();
		vecLinesSPtr->Offset(100);
		double dNowArea = vecLinesSPtr->GetArea();
		if (dOrgArea < dNowArea)
		{
			vecLinesSPtr->Offset(-2 * 100);
		}

		TbdpHoopRebar pbHoop;
		pbHoop.m_eRebarType = Tbdp::RebarType::Group;
		pbHoop.m_bIsGradual = true;
		for (auto tpPoint : vecLinesSPtr->GetVertexes())
		{
			GePoint3d tempPoint = GePoint3d::create(tpPoint.X(), tpPoint.Y(), tpPoint.Z());
			GePoint3d ptRoat = rotatePointToXOYPlane(ptOrg, vec_Z, plane.normal, tempPoint);
			pbHoop.m_vecPoints.push_back(ptRoat);
		}
		
		if (pbHoop.addToProject(*pProject, ModelID) != SUCCESS)
			AfxMessageBox(L"Add to paoject failed");

		BPEntityId hoopID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pbHoop.getDataKey(), ModelID);
		vecEntityID.push_back(hoopID);
		pbHoop.m_nID = hoopID.getValue();
		pbHoop.m_nFaceID = EntFacePtr->getEntityId().m_entityId;
		if (i == 1)
		{
			nReferRebar_modelId = hoopID.m_modelId.getValue();
			nReferRebar_entityId = hoopID.m_entityId;
		}
		pbHoop.m_nReferRebar_modelId = nReferRebar_modelId;
		pbHoop.m_nReferRebar_entityId = nReferRebar_entityId;
		pbHoop.m_strPrefix = L"渐变";
		pbHoop.replaceInProject(*pProject);

		if (TempProfiles != NULL)
			TempProfiles->clear();
	}
	if (vecEntityID.size() == 0)
	{
		AfxMessageBox(L"创建渐变箍筋组失败！");
		return;
	}
	BPEntityPtr ptrEntity = pProject->getEntityById(vecEntityID[0]);
	CString strRebarName,strID;
	strID.Format(_T("%d"), vecEntityID[0].m_entityId);
	strRebarName = L"渐变箍筋" + strID;
	HTREEITEM hChildItem = TempDlg->m_tree.InsertItem(strRebarName, TempDlg->m_tree.GetSelectedItem(), TVI_FIRST);
	ReinData* TempReinData = new ReinData();
	TempReinData->m_strName = strRebarName;
	TempReinData->m_bindReinId = ptrEntity->getEntityId();
	TempDlg->m_tree.SetItemData(hChildItem, DWORD_PTR(TempReinData));
	ReinGroupData* tempRebarGroupData = new ReinGroupData();
	for (auto iter_RebarID : vecEntityID)
		tempRebarGroupData->m_vecRebar.push_back(iter_RebarID);
	tempRebarGroupData->m_eCreateTypeRG = 0;
	tempRebarGroupData->m_dStartOffsetRG = 0;
	tempRebarGroupData->m_dGEOffsetRG = 100;

	tempRebarGroupData->BodyID = pBodyData->m_bindEntityId;
	tempRebarGroupData->FaceID = EntFacePtr->getEntityId();
	tempRebarGroupData->ReferReinID = vecEntityID[0];
	tempRebarGroupData->bIsGradual = true;
	TempDlg->m_tree.SetItemData(TempDlg->m_tree.GetSelectedItem(), DWORD_PTR(tempRebarGroupData));

	TempDlg->m_tree.SortChildren(TempDlg->m_tree.GetSelectedItem());
	TempDlg->m_tree.EnsureVisible(TempDlg->m_tree.GetSelectedItem());
	TempDlg->m_tree.Expand(TempDlg->m_tree.GetSelectedItem(), TVE_EXPAND);
	TempDlg->m_tree.Invalidate();
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerTool("LayoutHoopRebar", &CreateHoopReinTool);
BPToolsManager::registerFun(_T("CreateGradualHoopGroup"), &CreateGradualHoopGroup);
AutoDoRegisterFunctionsEnd