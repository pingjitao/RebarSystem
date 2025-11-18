#pragma once
#include "pch.h"
#include "ToolCreateReinFaceBy3pt.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"
#include "CreateReinFaceDlg.h"
#include "ReinBodyTreeDlg.h"

ToolCreateReinFaceBy3pt::ToolCreateReinFaceBy3pt()
{
	m_vecPts.clear();
	BPApplication::getInstance().getProjectManager()->getMainProject()->getTransactionManager().startTransactionGroup(true);
	m_curveArray = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		__super ::_exitTool();
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		__super ::_exitTool();

	ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
	BPEntityId bodyID = BPSelectionSetManager::getInstance().getEntityByIndex(0)->getEntityId();
	HTREEITEM bodyItem = TempDlg->FindReinBodyTreeNode(bodyID);
	DWORD_PTR dwData = TempDlg->m_tree.GetItemData(bodyItem);

	ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
	if (pData == NULL)
	{
		AfxMessageBox(L"请在钢筋管理树上选择配筋面类节点！");
		__super ::_exitTool();
	}

	m_ptrReinBody = pProject->getEntityById(pData->m_bindEntityId);
	m_ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*m_ptrReinBody);
	bool bConvert = SolidCore::BPMeshMeans::convertToMesh(m_meshData, m_ReinBodyGraphic);
	if (!bConvert)
	{
		AfxMessageBox(L"转换失败！");
		__super ::_exitTool();
	}
}

ToolCreateReinFaceBy3pt::~ToolCreateReinFaceBy3pt()
{
	BPApplication::getInstance().getProjectManager()->getMainProject()->getTransactionManager().endTransactionGroup();

	BPTempUcsMngr::deactivate();
	BPClassNamePickFilter::getProvider().removeFromBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_PR_WORKPLAN, BPPickGeomType::enAll);
	BPClassNameSnapFilter::getProvider().removeFromBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_PR_WORKPLAN);

	BPClassNamePickFilter::getProvider().removeFromBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_SKETCH_CONTOUR, BPPickGeomType::enAll);
	BPClassNameSnapFilter::getProvider().removeFromBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_SKETCH_CONTOUR);

	m_vecPts.clear();
}

void ToolCreateReinFaceBy3pt::_onPostInstall()
{
	__super::_onPostInstall();
	BPSnap::getInstance().enableLocate(true);
	BPSnap::getInstance().enableSnap(true);
	BPSnap::getInstance().enableUCSPlane(false);

	BPEntityLocateManager::getInstance().setFilterFunction(nullptr);

	BPClassNamePickFilter::getProvider().addToBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_PR_WORKPLAN, BPPickGeomType::enAll);
	BPClassNameSnapFilter::getProvider().addToBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_PR_WORKPLAN);

	BPClassNamePickFilter::getProvider().addToBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_SKETCH_CONTOUR, BPPickGeomType::enAll);
	BPClassNameSnapFilter::getProvider().addToBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_SKETCH_CONTOUR);

	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"当前剖切方式为:三点剖切，请依次左键选择三点，右键结束。"));
}

void ToolCreateReinFaceBy3pt::_onRestartTool()
{
	ToolCreateReinFaceBy3pt* newTool = new ToolCreateReinFaceBy3pt();
	newTool->installTool();
}

bool ToolCreateReinFaceBy3pt::_onDataButton(BPBaseButtonEventCP ev)
{
	if (m_nStep == 0)
	{
		m_vecPts.push_back(*ev->getPoint());
		m_nStep = 1;
		return false;
	}
	else if (m_nStep == 1)
	{
		m_vecPts.push_back(*ev->getPoint());
		m_nStep = 2;
		return false;
	}
	else if (m_nStep == 2)
	{
		m_nStep = 0;
		m_vecPts.push_back(*ev->getPoint());	
		GeVec3d v01 = GeVec3d::createByStartEndNormalize(m_vecPts[0], m_vecPts[1]);
		GeVec3d v02 = GeVec3d::createByStartEndNormalize(m_vecPts[0], m_vecPts[2]);
		GeVec3d v01x02 = v01 ^ v02;
		if (v01x02.isZero())
		{
			AfxMessageBox(L"所选三点共线！");
			__super::_exitTool();
		}
		return false;
	}
	return false;
}

bool ToolCreateReinFaceBy3pt::_onResetButton(BPBaseButtonEventCP ev)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return false;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return false;
	::BIMBase::PModelId curModelId = ev->getViewport()->getTargetModel()->getModelId();

	if (m_vecPts.size() != 3)
		return  false;
	p3d::GeCurveArrayPtr profiles;
	p3d::GeCurveArrayPtr TempProfiles;
	pvector<GePoint3d> vecLineStringPoints;
	GePlane3d plane = GePlane3d::createByThreePoints(m_vecPts[0], m_vecPts[1], m_vecPts[2]);
	pvector<GeCurveArrayPtr> intersections;
	P3DStatus   stu_Intersection = p3d::platform::P3DMeshSolidMeans::getIntersectionsOfPlaneAndPolyfaces(intersections, plane.origin, plane.normal, m_meshData);
	if (stu_Intersection != SUCCESS)
		return false;

	for (auto iter_Curarr : intersections)
		ReinDataFun::getPointFromCurveArray(*TempProfiles, *iter_Curarr, vecLineStringPoints);

	m_face.m_nFaceOutLineType = IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString;
	plane.approximatePlaneByPoints(vecLineStringPoints);
	m_face.m_VecNormal = plane.normal;
	m_face.m_ptOrigin = plane.origin;
	m_face.m_nReinforcementBodyID = m_ptrReinBody->getEntityId().m_entityId;
	for (auto iter_pt : vecLineStringPoints)
	{
		m_face.m_vecPtFaceOutLine.push_back(iter_pt);
	}
	if (m_face.m_vecPtFaceOutLine.size() < 3)
	{
		AfxMessageBox(L"三点剖切失败！");
		__super ::_exitTool();
		return false;
	}
	if (m_face.addToProject(*pProject, ev->getViewport()->getTargetModel()->getModelId()) != SUCCESS)
		AfxMessageBox(L"Add to paoject failed");

	__super ::_exitTool();
	return false;
}

void ToolCreateReinFaceBy3pt::_exitTool()
{
	//清理临时图像
	//ToolReinCommonFun::DeleteEntity(m_reinEleId);
	__super ::_exitTool();
}

BPToolP CreateToolReinFaceBy3pt()
{
	if (!ReinDataFun::getCCLicense(L"三点剖面"))
		return NULL;

	ToolCreateReinFaceBy3pt* tool = new ToolCreateReinFaceBy3pt();
	return tool;
}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerTool(L"layoutReinFaceBy3pt", &CreateToolReinFaceBy3pt);
AutoDoRegisterFunctionsEnd