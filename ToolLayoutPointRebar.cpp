#pragma once
#include "pch.h"
#include "ToolLayoutPointRebar.h"
#include "ReinBodyTreeDlg.h"
#include "CreateReinFaceDlg.h"
#include "ReinforcementFace.h"
#include "adsarxfunc/ADSARXFUN.h"
using namespace ReinDataFun;


ToolLayoutPointRebar::ToolLayoutPointRebar()
{
	m_nStep = 0;
}

ToolLayoutPointRebar::~ToolLayoutPointRebar()
{
}

void ToolLayoutPointRebar::_onPostInstall()
{
	//调用基类
	T_Super::_onPostInstall();

	//打开捕捉
	BPSnap::getInstance().enableLocate(false);
	BPSnap::getInstance().enableSnap(true);
}

void ToolLayoutPointRebar::_onRestartTool()
{
	//重启工具
	ToolLayoutPointRebar* newTool = new ToolLayoutPointRebar();
	m_nStep = 0;
	newTool->installTool();
}

bool ToolLayoutPointRebar::_onDataButton(BIMBase::Core::BPBaseButtonEventCP ev)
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
		pointRein.m_vecPoints.push_back(ptCur);
		return false;
	}
	return true;
}

bool ToolLayoutPointRebar::_onResetButton(BIMBase::Core::BPBaseButtonEventCP ev)
{
	if (m_nStep == 0)
	{
		m_nStep = -1;
		//获取点击点所在的工程和模型ID
		::BIMBase::PModelId curModelId = ev->getViewport()->getTargetModel()->getModelId();
		BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
		if (pProject == nullptr)
			return false;

		ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
		DWORD_PTR dwData = TempDlg->m_tree.GetItemData(TempDlg->m_tree.GetSelectedItem());

		//添加构件到工程中
		pointRein.m_eRebarType = Tbdp::RebarType::Single;
		if (SUCCESS != pointRein.addToProject(*pProject, curModelId))
		{
			AfxMessageBox(L"Can not add to project!");
			return false;
		}


		ReinforcementBodyFaceData* pData = reinterpret_cast<ReinforcementBodyFaceData*>(dwData);
		if (pData == NULL)
		{
			pointRein.deleteFromProject(*pProject);
			AfxMessageBox(L"请在钢筋管理树上选择配筋面类节点！");
			return false;
		}

		::p3d::PString className;
		pProject->getEntityById(pData->m_entityId)->getClassName(className);

		if (className != PBM_CLASS_ReinforcementFace_W)
		{
			pointRein.deleteFromProject(*pProject);
			AfxMessageBox(L"请在钢筋管理树上选择配筋面再布置钢筋！");
			return false;
		}

		BPEntityId pointID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pointRein.getDataKey(), curModelId);
		pointRein.m_nID = pointID.getValue();
		pointRein.m_nReferRebar_modelId = pointID.m_modelId.getValue();
		pointRein.m_nReferRebar_entityId = pointID.m_entityId;
		pointRein.replaceInProject(*pProject);
		ReinDataFun::AddRebarIDToReinforcement(pointID);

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

void ToolLayoutPointRebar::_onDynamicFrame(BIMBase::Core::BPBaseButtonEventCP ev)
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
	if (pointRein.m_vecPoints.size() < 1)
		return;
	GePoint3d ptStart = pointRein.m_vecPoints[0];
	for (int i = 1; i < pointRein.m_vecPoints.size(); i++)
	{
		GeSegment3d tempLineInfo = GeSegment3d::create(ptStart, pointRein.m_vecPoints[i]);
		IGeCurveBasePtr tempigLine = IGeCurveBase::createSegment(tempLineInfo);
		ptStart = pointRein.m_vecPoints[i];
		ptrGraphics->addGeCurve(*tempigLine);
	}
	GeSegment3d lastLineInfo = GeSegment3d::create(pointRein.m_vecPoints[pointRein.m_vecPoints.size() - 1], *ev->getPoint());
	IGeCurveBasePtr lastigLine = IGeCurveBase::createSegment(lastLineInfo);
	ptrGraphics->addGeCurve(*lastigLine);

	BPGraphicsUtils::transformPhysicalGraphics(*ptrGraphics, pointRein.getPlacement().toTransform());
	ptrGraphics->finish();

	BPRedrawEntitys redrawElems;
	redrawElems.setDrawMode(BPDrawMode::enTempDraw);
	redrawElems.setDrawPurpose(BPDrawPurpose::enDynamics);
	redrawElems.setDynamicsViews(pViewport);
	redrawElems.doRedraw(ptrGraphics->getEntityR());
}

bool ToolLayoutPointRebar::_onModelMotion(BIMBase::Core::BPBaseButtonEventCP ev)
{
	if (!getDynamicsStarted())
		_beginDynamics();
	return true;
}
BPTool* CreatePointRebarTool()
{
	if (!ReinDataFun::getCCLicense(L"创建点筋"))
		return NULL;

	ToolLayoutPointRebar* tool = new ToolLayoutPointRebar();
	return tool;
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerTool("LayoutPointRebar", &CreatePointRebarTool);
AutoDoRegisterFunctionsEnd