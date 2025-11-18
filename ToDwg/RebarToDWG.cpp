#pragma once
#include "pch.h"
#include "RebarToDWG.h"
#include "ReinDataFun.h"

#include "adsarxfunc/ADSARXFUN.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"
#include "ExportDwg.h"
#include  "TBDP/Core/TbdpAlgorithm/TbLineString.h"
#include "adsarxfunc/ADSARXFUN.h"
#include "TbLineString.h"
#include "ReinBodyTreeDlg.h"
#include "TodwgFun.h"
#include <BimLogger.h>
#include "ToSixView.h"
#include "ToThreeView.h"
#include "RebarDim.h"



using namespace ReinDataFun;
using namespace TbdpAlgorithm;

RebarToDWG::RebarToDWG()
{
	
}

RebarToDWG::~RebarToDWG()
{
	
}




PString RebarToDWG::strDefaultPageName = L"图框A1";
//载入图幅 
void RebarToDWG::LoadPage()
{
	int m_Num = -1;
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	p3d::Utf8String strModelName = p3d::Utf8String(strDefaultPageName);
	PBModelInfoPtr ptrModelInfo = TodwgFun::CreateModel(strDefaultPageName);
	
	if (ptrModelInfo.isNull()) return;
	PModelId ModelId = ptrModelInfo->GetModelId();
	BPModelPtr ptrNewModel = pProject->getModelById(ModelId);
	PModelId test = pProject->getActiveModel()->getModelId();
	ptrNewModel->emptyContent();
	
	if (ExportDwg::LoadDwgFile(ptrModelInfo) == FALSE) return;
	pset<BPEntityId> entitySet;
	BPEntityUtil::getEntitiesOfModel(entitySet, *pProject, ptrNewModel->getModelId());
	for (auto entityId : entitySet)
	{
		BPEntityPtr EntPtr = pProject->getEntityById(entityId);
		
		TodwgFun::ConvertEntity(pProject, ptrNewModel, EntPtr);
	}

	TodwgFun::GetModelToView(pProject, strModelName);
}

void RebarToDWG::SavePage()
{
	ExportDwg::SaveDwgFile();
}

//  6视图+3视图  六视图满足90%以上需求，剩下下的由Cavalier (标准) Cabinet（常用）Isometric（轴测）解决
void RebarToDWG::CreateAllView()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	pset<BPEntityId> entitySet;
	BPEntityUtil::getEntitiesOfModel(entitySet, *pProject, pProject->getActiveModel()->getModelId());

	for (int i = 0; i < 6; i++)  ToSixView::CreateSixView(i, entitySet);
	for (int i = 0; i < 3; i++)  ToThreeView::CreateThreeView(i, entitySet);


	for (int i = 0; i < 6; i++)
	{
		p3d::Utf8String strModelName;
		P3DStringHelper::wCharToUtf8(strModelName, ToSixView::GetViewTypeName(i));
		TodwgFun::GetModelToView(pProject, strModelName, ToSixView::GetViewTypeCaption(i));
	}
	for (int i = 0; i < 3; i++)
	{
		p3d::Utf8String strModelName;
		P3DStringHelper::wCharToUtf8(strModelName, ToThreeView::GetAxisTypeName(i));
		TodwgFun::GetModelToView(pProject, strModelName, ToThreeView::GetAxisTypeCaption(i));
	}

}

void RebarToDWG::ExplodeEntities()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == NULL) return;
	pset<BPEntityId> entitySet;
	if (BPSelectionSetManager::getInstance().getCount() > 0) 	entitySet.insert(BPSelectionSetManager::getInstance().getEntityByIndex(0)->getEntityId());
	else
	{
		closeTracerPanel();
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择要炸碎的实体，右键确认......."));
		std::vector<AdsEntity> arrEnt;
		getEntity("请选择要炸碎的实体", arrEnt);
		if (arrEnt.size() == 0) return;
		for (int i = 0; i < arrEnt.size(); i++)
			entitySet.insert(BPEntityId(PModelId(arrEnt[i].modelId), PEntityId(arrEnt[i].entityId)));
	}

	TodwgFun::explodeEntities(entitySet);

}


AutoDoRegisterFunctionsBegin
    BPToolsManager::registerFun(_T("CVIEW"), &RebarToDWG::CreateAllView);
	BPToolsManager::registerFun(_T("LoadPage"), &RebarToDWG::LoadPage);
	BPToolsManager::registerFun(_T("SavePage"), &RebarToDWG::SavePage);
	BPToolsManager::registerFun(_T("EXP"), &RebarToDWG::ExplodeEntities);

AutoDoRegisterFunctionsEnd


