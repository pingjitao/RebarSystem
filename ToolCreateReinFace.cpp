#pragma once
#include "pch.h"
#include "ToolCreateReinFace.h"
#include "CreateReinFaceDlg.h"
using namespace ReinDataFun;

ToolCreateReinFace::ToolCreateReinFace()
{
	BPApplication::getInstance().getProjectManager()->getMainProject()->getTransactionManager().startTransactionGroup(true);
	m_curveArray = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
}

ToolCreateReinFace::~ToolCreateReinFace()
{
	BPApplication::getInstance().getProjectManager()->getMainProject()->getTransactionManager().endTransactionGroup();

	BPTempUcsMngr::deactivate();
	BPClassNamePickFilter::getProvider().removeFromBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_PR_WORKPLAN, BPPickGeomType::enAll);
	BPClassNameSnapFilter::getProvider().removeFromBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_PR_WORKPLAN);

	BPClassNamePickFilter::getProvider().removeFromBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_SKETCH_CONTOUR, BPPickGeomType::enAll);
	BPClassNameSnapFilter::getProvider().removeFromBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_SKETCH_CONTOUR);
}

void ToolCreateReinFace::_getSelectObject(BPBaseButtonEventCP ev)
{
	if (ev == nullptr)
		return;

	int nErrorCode;
	p3d::PString reasonDesc;
	BIMBase::Core::BPPickDataPtr path = BIMBase::Core::BPEntityLocateManager::getInstance().doLocatePickData(nErrorCode, reasonDesc, true, ev->getPoint(), ev->getViewport());
	if (path.isNull())
		return;

	BIMBase::Core::BPEntityP  pSelEnt = path->GetHeadElem();
	if (pSelEnt == nullptr)
		return;
	IBPObjectPtr ptrObject = BPObjectExtensionManager::getInstance().getBPObject(*pSelEnt);
	if (ptrObject.isNull())
		return;

	//选中的是剖面，进行存储
	m_ptrSection = dynamic_cast<PBPrSectionP>(ptrObject.get());
	if (m_ptrSection != NULL)
		return;
	//vector<GePoint3d> vecPt = m_ptrSection->getvecBorderPts();

	auto it = std::find_if(m_vctOtherObjects.begin(), m_vctOtherObjects.end(), [&](const IBPObjectPtr& tmp) { return ptrObject->getDataKey() == tmp->getDataKey(); });
	if (it == m_vctOtherObjects.end())
		m_vctOtherObjects.push_back(ptrObject);
}

void ToolCreateReinFace::PB_OnPostInstall()
{
	__super::PB_OnPostInstall();
	BPSnap::getInstance().enableLocate(true);
	BPSnap::getInstance().enableSnap(true);
	BPSnap::getInstance().enableUCSPlane(false);

	BPEntityLocateManager::getInstance().setFilterFunction(nullptr);

	BPClassNamePickFilter::getProvider().addToBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_PR_WORKPLAN, BPPickGeomType::enAll);
	BPClassNameSnapFilter::getProvider().addToBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_PR_WORKPLAN);

	BPClassNamePickFilter::getProvider().addToBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_SKETCH_CONTOUR, BPPickGeomType::enAll);
	BPClassNameSnapFilter::getProvider().addToBlackList(PBM_SCHEMA_PARADESIGN, PB_CLS_SKETCH_CONTOUR);

	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"当前剖切方式为:面偏移剖切，请左键选择实体的面，右键结束。"));
}

void ToolCreateReinFace::PB_OnRestartTool()
{
	ToolCreateReinFace* newTool = new ToolCreateReinFace();
	newTool->installTool();
}

bool ToolCreateReinFace::PB_OnDataButton(BPBaseButtonEventCP ev)
{
	m_face.m_vecPtFaceOutLine.clear();
	int nStatus;
	PString psInfo;
	BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (NULL == vp)
		return false;

	BPPickDataPtr path = BPEntityLocateManager::getInstance().
		doLocatePickData(nStatus, psInfo, true, ev->getPoint(), vp, 0).get();
	if (path == NULL)
		return false;
	BIMBase::Core::BPEntityP  pSelEnt = path->GetHeadElem();
	if (pSelEnt == nullptr)
		return false;
	m_face.m_nReinforcementBodyID =  pSelEnt->getEntityId().m_entityId;
	BPGeomDetail datai = path->getGeomDetailCR();
	BPPickGeomType eTypePick = datai.getGeomType();
	if (eTypePick == BPPickGeomType::enSurface)
	{
		IGeometryCP ptrGeo = datai.getSurfaceGeometry();
		if (ptrGeo == NULL  || !ptrGeo->isValidGeom())
			return false;
		IGeometry::GeometryType eTypeGeo = ptrGeo->getGeometryType();
		if (eTypeGeo == IGeometry::GeometryType::SolidBase)
			return false;
		else if (eTypeGeo == IGeometry::GeometryType::CurveArray)
		{
			BIMBase::Core::BPEntity entity(BPEntityId(-1), *BPProject::getActiveProject());
			GeRotMatrix rotView;
			if (ReinDataFun::findSolidFace(m_plane, rotView, ev, m_vctOtherObjects, entity, m_curveArray))
			{
				if (!ToolFuncWork::getBool("IsInGraphicModelEnv", false) || (m_pViewport && m_pViewport->getViewNumber() != 0))
					ReinDataFun::TransViewByRotMatrixAndEntity(rotView, entity, m_plane.origin);//视口旋转至选择平面上
				if (ptrGeo->getAsGeCurveArray() != NULL)
				{
					IGeCurveBase::CurveBaseType curType = ptrGeo->getAsGeCurveArray()->at(0)->getCurveBaseType();
					m_face.m_nFaceOutLineType = curType;
					m_face.m_VecNormal = GePoint3d::create(m_plane.normal.x, m_plane.normal.y, m_plane.normal.z);
					if (curType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
					{
						m_face.m_nFaceOutLineType = IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString;
						double length;
						GePoint3d centroid;
						ptrGeo->getAsGeCurveArray()->at(0)->getLengthAndCentroid(length, centroid);
						double dcTc = centroid.distance(m_plane.origin);
						GeVec3d vec_coreTOcenter = GeVec3d::createByStartEnd(centroid, m_plane.origin);
						pvector<GePoint3d> const* TempvecLineStringPoints = ptrGeo->getAsGeCurveArray()->at(0)->getLineStringCP();
						for (auto iter : *TempvecLineStringPoints)
							m_face.m_vecPtFaceOutLine.push_back(GePoint3d::create(iter.x + vec_coreTOcenter.x, iter.y + vec_coreTOcenter.y, iter.z + vec_coreTOcenter.z));
					}
					else if (curType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
					{			
						GeEllipse3d arc = *ptrGeo->getAsGeCurveArray()->at(0)->getEllipseCP();
						if (!arc.isCircle())
							return false;
						GePoint3d ptVector0 = GePoint3d::create(arc.center.x + arc.vector0.x, arc.center.y + arc.vector0.y, arc.center.z + arc.vector0.z);
						GePoint3d ptVector90 = GePoint3d::create(arc.center.x + arc.vector90.x, arc.center.y + arc.vector90.y, arc.center.z + arc.vector90.z);
						double dRadius = ptVector0.distance(arc.center);
						GePoint3d ptCenter = GePoint3d::create(m_plane.origin.x + 0.5 * dRadius, m_plane.origin.y - 0.5 * dRadius, m_plane.origin.z);
						GePoint3d ptTemp = GePoint3d::create(dRadius, 0, 0);
						m_face.m_vecPtFaceOutLine.push_back(ptCenter);
						m_face.m_vecPtFaceOutLine.push_back(ptTemp);
						
						CString strPos;
						strPos.Format(_T("%lf"), m_plane.origin.x);
						strPos.Format(_T("%lf"), m_plane.origin.y);
						strPos.Format(_T("%lf"), m_plane.origin.z);
						strPos.Format(_T("%lf"), ptVector0.distance(arc.center));
					}
				}
			}
		}
		else if (eTypeGeo == IGeometry::GeometryType::Polyface)//Polyface等构力回复
		{
			if (ptrGeo->getAsPolyfaceHeader() != NULL)
			{
				BIMBase::Core::BPEntity entity(BPEntityId(-1), *BPProject::getActiveProject());
				GeRotMatrix rotView;
				if (ReinDataFun::findSolidFace(m_plane, rotView, ev, m_vctOtherObjects, entity, m_curveArray))
					if (!ToolFuncWork::getBool("IsInGraphicModelEnv", false) || (m_pViewport && m_pViewport->getViewNumber() != 0))
						ReinDataFun::TransViewByRotMatrixAndEntity(rotView, entity, m_plane.origin);//视口旋转至选择平面上

				m_face.m_VecNormal = GePoint3d::create(m_plane.normal.x, m_plane.normal.y, m_plane.normal.z);
				size_t nOpen = 0;
				size_t nClose = 0;
				GeCurveArrayPtr ptrCurAry = ptrGeo->getAsPolyfaceHeader()->getBoundaryStrings(nOpen, nClose);
				IGeCurveBase::CurveBaseType PolyfaceCurType = ptrCurAry->at(0)->getCurveBaseType();
				if (PolyfaceCurType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
				{
					m_face.m_nFaceOutLineType = IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString;
					TemplateVectorGePoint3dR vecPts = ptrGeo->getAsPolyfaceHeader()->getPointR();
					for (auto iter : vecPts)
					{
						CString str_x, str_y, str_z;
						str_x.Format(_T("%lf"), iter.x);
						str_y.Format(_T("%lf"), iter.y);
						str_z.Format(_T("%lf"), iter.z);
						m_face.m_vecPtFaceOutLine.push_back(iter);
					}
				}
				else if (PolyfaceCurType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
					return true;
			}
		}
	}
	else 
		return false;
}

bool ToolCreateReinFace::PB_OnResetButton(BPBaseButtonEventCP ev)
{
	if (m_face.m_vecPtFaceOutLine.size() == 0)
		return false;
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return false;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return false;
	
	CreateReinFaceDlg* temp = CreateReinFaceDlg::getInstance();
	temp->ShowWindow(SW_HIDE);
	m_face.m_dOffset = temp->m_dOffset;
	m_face.m_ptOrigin = m_plane.origin;
	if (m_face.addToProject(*pProject, ev->getViewport()->getTargetModel()->getModelId()) != SUCCESS)
		AfxMessageBox(L"Add to paoject failed");

	__super ::PB_ExitTool();
	return false;
}

void ToolCreateReinFace::PB_ExitTool()
{
	TOOLSETTINGMODELESSDLG_CLOSE
	//清理临时图像
	//ToolReinCommonFun::DeleteEntity(m_reinEleId);
	__super ::PB_ExitTool();
}

void ToolCreateReinFace::_onReceive(Utf8CP messageType, JsonValueCR messageDataObj)
{//清理图像
	string msgtype = messageType;
}

void ToolCreateReinFace::_onRedrawInit(BPViewContextP vc)
{
	if (vc)
		vc->clearZ();
}

bool ToolCreateReinFace::_findSection(GePlane3d& plane, GeRotMatrix& rot, BPBaseButtonEventCP ev)
{
	if (ev == nullptr)
		return false;

	int nErrorCode;
	p3d::PString reasonDesc;
	BIMBase::Core::BPPickDataPtr path = BIMBase::Core::BPEntityLocateManager::getInstance().doLocatePickData(nErrorCode, reasonDesc, true, ev->getPoint(), ev->getViewport());
	if (path.isNull())
		return false;

	BIMBase::Core::BPEntityP  pSelEnt = path->GetHeadElem();
	if (pSelEnt == nullptr)
		return false;

	PBBimCore::PBObjectPtr ptrObject = dynamic_cast<PBObjectP>(BPObjectExtensionManager::Get().getBPObject(*pSelEnt).get());
	if (ptrObject.isNull())
		return false;

	return true;
}

BPToolP createToolCreateReinFace()
{
	if (!ReinDataFun::getCCLicense(L"创建配筋面"))
		return NULL;

	ToolCreateReinFace* tool = new ToolCreateReinFace();
	return tool;
}

void TestReinFace()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getActiveProject();
	if (pProject == nullptr)
		return;

	BPModelP ptrNowModel = BPViewManager::getInstance().getActivedViewport()->getTargetModel();
	if (ptrNowModel == NULL)
		return;

	TbdpRebarFace face;
	if (face.addToProject(*pProject, ptrNowModel->getModelId()) != SUCCESS)
		AfxMessageBox(L"Add to paoject failed");

}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerTool(L"layoutReinFace", &createToolCreateReinFace);
BPToolsManager::registerFun(L"TestReinFace", &TestReinFace);
AutoDoRegisterFunctionsEnd
