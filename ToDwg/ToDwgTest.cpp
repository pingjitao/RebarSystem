#pragma once
#include "pch.h"
#include "ToDwgTest.h"
#include "TodwgFun.h"
#include <BimLogger.h>
#include "adsarxfunc/ADSARXFUN.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"
#include "RebarDim.h"
#include "ExportDwg.h"
#include "BPBlockEntityManager.h"
#include "TableUnit.h"
#include "JsonUnit.h"
#include "ModelUnit.h"
#include <iostream>
#include "ReinDataFun.h"

ToDwgTest::ToDwgTest()
{


	
}

ToDwgTest::~ToDwgTest()
{
	

}



void TableTest()
{	
	//RebarDim::CreateDim();




/*
	PString pstrClassName;
	for (auto entityId : entitySet)
	{
		BPEntityPtr EntPtr = pProject->getEntityById(entityId);
		EntPtr->getClassName(pstrClassName);
		BIMBase::Core::BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*EntPtr);
		if (ptrData.isValid())
		{
			if (pstrClassName == PBM_CLASS_LineRebar_W)
			{
				TbdpLineRebar tempRebar;
				tempRebar.initFromData(*ptrData);
				BIMBase::BPDataKey dataKey = ptrData->getDataKey();
				BPEntityId entityID = BPEntityUtil::getPrimaryEntityWithData(*pProject, ptrData->getDataKey(), pProject->getActiveModel()->getModelId());
				BIMLog::BIMLogger::OutputLogInfo("dDiameter<%f>m_modelId<%d><%d>entityID<%d><%d>", tempRebar.m_dDiameter, entityId.m_modelId, entityId.m_entityId, entityID.m_modelId, entityID.m_entityId);
				
			}
			
			//BIMBase::BPDataKey dataKey = ptrData->getDataKey();
			//BPEntityId entityID = BPEntityUtil::getPrimaryEntityWithData(*pProject, ptrData->getDataKey(), pProject->getActiveModel()->getModelId());
			//BPEntityPtr bindEntPtr = pProject->getEntityById(entityID);
			//bindEntPtr->getClassName(pstrClassName);

		}
	}






	

	



	return;

	closeTracerPanel();
	enableInputNumInCmd();
	BPSnap::getInstance().enableLocate(false);
	BPSnap::getInstance().enableSnap(true);
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请输入插入比例 默认（1:100）"));
	int scale = 100;
	double reaScale = 100.0;
	emptyCmdString();
	setPermitCmdInputEmpty(true);

	int iStatus = getInt("请输入插入比例 默认（1:100）", scale);
	std::string command = getCmdString();
	iStatus = getDouble("请输入插入比例 默认（1:100）", reaScale);
	char str[128];
	iStatus = getInput(str);



	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;

	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return;
	BPModelP pModel = pViewPort->getTargetModel();
	PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
	if (strModelName.compare(L"Taffic3DModel") < 0)
	{
		AfxMessageBox(L"请打开默认三维模型！");
		return;
	}
	vector< SteelBar>arrSteelBar;
	vector<BPEntityId> ids = ReinDataFun::GetAllRebarID();
	arrSteelBar = ReinDataFun::GetAllRebarGroupDetailsData(ids);

	
	for (int i = 0; i < ids.size(); i++)
	{
		SteelBar steelBar;
		BPEntityPtr entityPtr = pProject->getEntityById(ids.at(i));
		if (entityPtr == nullptr) continue;
		TbdpLineRebar iterRebar;
		iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*entityPtr));
		steelBar.entityID = entityPtr->getEntityId();
		steelBar.Order.Format(_T("%d"), i);
		steelBar.diameter = iterRebar.m_dDiameter;
		steelBar.length = 970;
		steelBar.num = 1;
		steelBar.totalLength = 970;
		steelBar.unitWeight = 86.0;
		steelBar.totalWeight = 86.0;
		arrSteelBar.push_back(steelBar);
	}
	
	
	strModelName = L"ToDWG_Default";
	BPModelPtr ptrTargetModel = ModelUnit::GetModelByName(pProject, strModelName);
	if (ptrTargetModel == nullptr)
	{
		ptrTargetModel = ModelUnit::CreateModel(strModelName);
	}
	TableStyle tStyle = TableStyle();
	{
		ColumnStyle item = ColumnStyle();
		item.varCaption = "部位";
		item.ColWidth = 120;
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "序号";
		item.ColWidth = 120;
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "型式";
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "规格";
		item.ColWidth = 140;
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "根数";
		item.ColWidth = 120;
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "单根长(mm)";
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "总长(m)";
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "总重(kg)";
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "备注";
		item.ColWidth = 120;
		tStyle.Columns.push_back(item);
	}
	TableUnit::CreateTableTemplate(ptrTargetModel->getModelId(), arrSteelBar, tStyle);
	*/
}



void refTree()
{

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	PString sModelName = L"Table";
	PBBimCore::PBModelInfoPtr modelInfoPtr = TodwgFun::getModelInfo(sModelName);
	if (!modelInfoPtr.isValid()) return;
	Utf8String varCode = "统计表模板";
	std::string strJson = TodwgFun::ReadJsonFile("d:\\servicepage.json");

	Utf8String utfJson = strJson.c_str();
	//BIMLog::BIMLogger::OutputLogInfo("varJson<%s>", utfJson.c_str());
	BPTableEntityP table = TableUnit::CreateTable(modelInfoPtr, utfJson.c_str(), varCode);

	//BPTableEntityP table = TodwgFun::drawTable(modelInfoPtr);
	TodwgFun::GetModelToView(pProject, pProject->getModelById(modelInfoPtr->GetModelId())->getModelName());

	//BIMLog::BIMLogger::OutputLogInfo("varCode<%s>UserDescription<%s>UserLabel<%s>", table->getCode().c_str(), table->getUserDescription(),table->getUserLabel().c_str());
		

}

void TreeInit()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return;
	BPModelP pModel = pViewPort->getTargetModel();
	PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
	if (strModelName.compare(L"Taffic3DModel") < 0)
	{
		AfxMessageBox(L"请打开默认三维模型！");
		return;
	}
	pset<BPEntityId> entitySet;
	if (BPSelectionSetManager::getInstance().getCount() > 0) entitySet.insert(BPSelectionSetManager::getInstance().getEntityByIndex(0)->getEntityId());
	else
	{
		/*   单选
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择钢筋体"));
		AdsEntity ent;
		double posPick[3] = { 0 };
		int nEntNum = getEntity("", ent, posPick);
		if (ent.modelId < 0 || ent.entityId <= 0)	return;
		BPEntityId pickID = BPEntityId(ent.modelId, ent.entityId);
		entitySet.insert(pickID);
		*/
		closeTracerPanel();
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择钢筋体"));
		std::vector<AdsEntity> arrEnt;
		getEntity("请选择钢筋体", arrEnt);
		if (arrEnt.size() == 0) return;
		for (int i = 0; i < arrEnt.size(); i++)
			entitySet.insert(BPEntityId(PModelId(arrEnt[i].modelId), PEntityId(arrEnt[i].entityId)));
	}

	strModelName = L"NineView_Front";
	BPModelPtr ptrTargetModel = ModelUnit::GetModelByName(pProject, strModelName);
	if (ptrTargetModel == nullptr)
	{
		ptrTargetModel = ModelUnit::CreateModel(strModelName);
	}
	//BPGraphicsPtr curveArrayPtr = TableUnit::GetThumbnailRebar(ptrTargetModel, entitySet,260,40,2);
	//if (curveArrayPtr != nullptr) curveArrayPtr->save();
	
	
	
	
	//TableUnit::jsontest();
	
	
}

void AddMText()
{
	/*
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	BPModelPtr pModel = pProject->getModelById(pProject->getActiveModel()->getModelId());
	if (pModel == nullptr)	return;
	BPMTextEntityPtr mtext = TodwgFun::CreateMText(L"中国人民", 5000.0, 5000.0);
	

	mtext->addToModel(*pProject,pModel->getModelId());
	Utf8String pstrClassName = "";
	pstrClassName = mtext->getClassName();
	BIMLog::BIMLogger::OutputLogInfo("pstrClassName<%s>getClassNameCustom<%s>", pstrClassName.c_str(), BIMLog::BIMLogger::UnicoudeToUTF8(mtext->getClassNameCustom().c_str()));
	BIMLog::BIMLogger::OutputLogInfo("MTextEntity<%s>", BIMLog::BIMLogger::UnicoudeToUTF8(mtext->content().c_str()));
	*/
}

void Table()
{

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;

	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return;
	BPModelP pModel = pViewPort->getTargetModel();
	PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
	if (strModelName.compare(L"Taffic3DModel") < 0)
	{
		AfxMessageBox(L"请打开默认三维模型！");
		return;
	}
	pset<BPEntityId> entitySet;
	if (BPSelectionSetManager::getInstance().getCount() > 0) entitySet.insert(BPSelectionSetManager::getInstance().getEntityByIndex(0)->getEntityId());
	else
	{
		closeTracerPanel();
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择钢筋体"));
		std::vector<AdsEntity> arrEnt;
		getEntity("请选择钢筋体", arrEnt);
		if (arrEnt.size() == 0) return;
		for (int i = 0; i < arrEnt.size(); i++)
			entitySet.insert(BPEntityId(PModelId(arrEnt[i].modelId), PEntityId(arrEnt[i].entityId)));
	}

	strModelName = L"NineView_Front";
	BPModelPtr ptrTargetModel = ModelUnit::GetModelByName(pProject, strModelName);
	if (ptrTargetModel == nullptr)
	{
		ptrTargetModel = ModelUnit::CreateModel(strModelName);
	}
	
	//BPGraphicsPtr curveArrayPtr = TableUnit::GetThumbnailRebar(ptrTargetModel, entitySet, 260, 40, 2);
	//std::string strJson = TodwgFun::ReadJsonFile("d:\\servicepage.json");
	//std::vector<std::string> testlist = ExtractMemberNamesFromJsonString(strJson);



	//PString strValue = PString(strJson.c_str(), P3DCharEncoding::Utf8);
	//

	//TableUnit::CreateTable(ptrTargetModel->getModelId(), strJson, "", curveArrayPtr);
	
}

void InsertBlock()
{
	
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	PString strBlockDefName = L"A1";
	if (!BIMBase::Core::BPBlockEntityManager::getInstance().isExistedBlockName(strBlockDefName, pProject)) return;
	BPModelPtr pModel = pProject->getModelById(pProject->getActiveModel()->getModelId());
	if (pModel == nullptr)	return;
	/*
	BPEntityPtr blockDef = BPEntity::create();
	p3d::StatusInt es = BIMBase::Core::BPBlockEntityManager::getInstance().getSharedBlockDefByName(*blockDef, strBlockDefName, pProject);
	if ((blockDef == nullptr) || (es != 0))	return;
	*/
	BPEntityPtr blockRef = BPEntity::create();
	p3d::GePoint3d origin = p3d::GePoint3d::create(0.0, 0.0, 0.0);
	//p3d::GeRotMatrix rotMatrix = p3d::GeRotMatrix::createIdentityMatrix();
	p3d::GeRotMatrix rotMatrix = p3d::GeRotMatrix::createByDirectionScale(GeVector3d::create(0.0,0.0,0.0),0.1);
	p3d::StatusInt es = BIMBase::Core::BPBlockEntityManager::getInstance().createSharedBlock(*blockRef, origin,rotMatrix, strBlockDefName, *pModel);
	//BIMBase::Data::BPSharedBlockEntityPtr sharedBlockEntity = dynamic_cast<BPSharedBlockEntityP>(blockRef.get());
	//sharedBlockEntity->setScale(GePoint3d::create(0.1, 0.1, 1));

	if (es == 0) blockRef->addToModel();
}

void AddBlockDef()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	BPModelBaseP pModel = pProject->getActiveModel();
	if (pModel == nullptr)	return;
	BPEntityArray childEntities = BPEntityArray::BPEntityArray();
	


	PString strDefaultPageName = L"A1";
	p3d::Utf8String strModelName = p3d::Utf8String(strDefaultPageName);
	PBModelInfoPtr ptrModelInfo = TodwgFun::GetModelInfoByName(pProject, strModelName);
	if (ptrModelInfo == nullptr)
	{
		TodwgFun::CreateModel(strDefaultPageName);
		ptrModelInfo = PBModelInfoManager::Get().createAnnotationModel(*pProject, ::PBBim::PBBimCore::PBBimDomain::BIMBaseTraffic, TodwgFun::CharToWchar(strModelName.c_str()));
	}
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
		childEntities.insert(*EntPtr);
		//TodwgFun::ConvertEntity(pProject, ptrNewModel, EntPtr);
	}

	p3d::PStringCR sharedBlockDefName = L"A0";
	BIMBase::Core::BPEntityPtr sharedBlockDefEntity = BIMBase::Core::BPEntity::create();
	//BPSharedBlockDefEntityPtr  sharedBlockDefEntity = BPSharedBlockDefEntity::create();
	

	P3DStatus es = BIMBase::Core::BPBlockEntityManager::getInstance().createSharedBlockDef(*sharedBlockDefEntity, *pProject, sharedBlockDefName, childEntities);
	BIMLog::BIMLogger::OutputLogInfo("P3DStatus<%d>count<%d>", es, childEntities.getCount());
	
}
void BlockDefList()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;

	p3d::pvector<p3d::PString> blockList = BIMBase::Core::BPBlockEntityManager::getInstance().getAllBlockNames(pProject);
	for (auto strName : blockList)
	{
		//BIMLog::BIMLogger::OutputLogInfo("BlockName<%s>", BIMLog::BIMLogger::UnicoudeToUTF8(strName.c_str()));

	}



}

void CreateModel()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	p3d::platform::P3DModelType modelType = p3d::platform::P3DModelType::enSheet;
	p3d::Utf8String strModelName;
	P3DStringHelper::wCharToUtf8(strModelName, L"剖面图1");
	/*
	BPModelPtr ptrNewModel = TodwgFun::GetModelByName(pProject, strModelName);
	if (ptrNewModel == nullptr)
	{
		ptrNewModel = TodwgFun::CreateModel(pProject,strModelName);
	}*/

	//PBModelInfoPtr ptrModelInfo = TodwgFun::CreateModel(pProject, strModelName);  // PBModelInfoManager::Get().GetModelById(ptrNewModel->getModelId());

	PBModelInfoPtr ptrModelInfo = PBModelInfoManager::Get().createAnnotationModel(*pProject, ::PBBim::PBBimCore::PBBimDomain::BIMBaseTraffic, TodwgFun::CharToWchar(strModelName.c_str()));
	

	if (ptrModelInfo == nullptr)
	{
		BIMLog::BIMLogger::OutputLogInfo("Models<%s> ModelInfo is null", strModelName.c_str());
	}
	else
	{
		//BIMLog::BIMLogger::OutputLogInfo("Models<%s> ModelInfo is not null GetDisplayedName<%s>", strModelName.c_str(), BIMLog::BIMLogger::UnicoudeToUTF8(ptrModelInfo->GetDisplayedName().c_str()));
		//BIMLog::BIMLogger::OutputLogInfo("Models<%s> ModelInfo is not null GetDisplayedName<%s>", strModelName.c_str(), TodwgFun::WcharToChar(ptrModelInfo->GetDisplayedName().c_str()));
	}



}
void PrintEntityInModel()
{
	
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	pset<BPEntityId> RebarEntitySet;
	BPModelPtr pModel = pProject->getModelById(pProject->getActiveModel()->getModelId());
	if (pModel == nullptr)	return;
	
	CustomCilpUtil::ClearModel(pProject, "NineView_Front");
	pset<BPEntityId> entitySet;
	BPEntityUtil::getEntitiesOfModel(entitySet, *pProject, pModel->getModelId());
	for (auto entityId : entitySet)
	{
		BPEntityPtr EntPtr = pProject->getEntityById(entityId);
		PString pstrClassName = L"";
		
		EntPtr->getClassName(pstrClassName);
		BIMLog::BIMLogger::OutputLogInfo("pstrClassName<%s>", TodwgFun::WcharToChar(pstrClassName.c_str()));
		if (pstrClassName.find(L"Rebar") >= 0) 
		{
			BPGraphicsPtr ptrEntGra = BPGraphics::getGraphicsFromEntity(*EntPtr);
			if (ptrEntGra == nullptr) continue;
			
			auto entry = *(ptrEntGra->begin());
			auto typeLine = entry->getType();
			GeCurveArrayPtr ptrLine = entry->getAsGeCurveArrayP();
			if (ptrLine == nullptr) continue;
			RebarEntitySet.insert(EntPtr->getEntityId());

		}
	}

	
}

void PrintModes()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	std::vector<p3d::Utf8String> arr = TodwgFun::GetAllModelNames(pProject);
	for (auto item : arr)
	{
		p3d::Utf8String strModelName;
		BIMLog::BIMLogger::OutputLogInfo("Models<%s><%d>", item.c_str(), arr.size());
	}
}

void PrintModeInfo()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;

	T_PBModelInfoPtrArrayCR modelInfoArray = PBModelInfoManager::Get().GetAllModels();
	for (PBModelInfoPtr modelInfoPtr : modelInfoArray)
	{
		if (modelInfoPtr == nullptr) continue;
		PString name = modelInfoPtr->GetDisplayedName();
		BPModelPtr ptrNewModel = pProject->getModelById(modelInfoPtr->GetModelId());
		BIMLog::BIMLogger::OutputLogInfo("ModelName<%s><%d>ModelInfo<%s>", ptrNewModel->getModelName().c_str(), modelInfoArray.size(), TodwgFun::WcharToChar(name.c_str()));
	}
}



void GetModelToView()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	p3d::Utf8String strModelName;
	P3DStringHelper::wCharToUtf8(strModelName, L"Front");
	TodwgFun::GetModelToView(pProject, strModelName);

}

void Createline()
{
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == nullptr) return;
	BPModelBaseP pModel = pProject->getActiveModel();
	if (pModel == nullptr)	return;
	//创建线对象
	BPModelLinePtr line = BPModelLine::create();
	line->SetStartPoint(GePoint3d::create(1000, 1000, 0));
	line->SetEndPoint(GePoint3d::create(4000, 1000, 0));
	//将对象保存到model
	::p3d::P3DStatus status = line->addToProject(*pProject, pModel->getModelId());
	vector <GePoint3d> m_GroupPts;
	GePoint3d pt_star, pt_end;
	pt_star = line->GetStartPoint();
	pt_end = line->GetEndPoint();
	double len = pt_star.distance(pt_end);
	GeVec3d dir = (pt_end - pt_star);
	dir.normalize();

	for (double t = 0.0; t <= 1.0 + 1e-6; t += 0.25)
	{
		m_GroupPts.push_back(pt_star + dir * (t * len));
	}
	GePoint3d m_OffsetPoint = GePoint3d::create(0.0, 500, 0.0);
	vector <GePoint3d> m_LeaderlinePts;
	m_LeaderlinePts.push_back(pt_end);
	m_LeaderlinePts.push_back(GePoint3d::create(4200, 2500, 0.0));
	m_LeaderlinePts.push_back(GePoint3d::create(4800, 2500, 0.0));
}

void DimTest()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	p3d::Utf8String strModelName;
	P3DStringHelper::wCharToUtf8(strModelName, L"Front");
	BPModelPtr ptrNewModel = TodwgFun::GetModelByName(pProject, strModelName);
	if (ptrNewModel == nullptr) return;
	PString strStyleName = L"连续线性标注";
	RebarDim::CreateDimStyle(pProject, strStyleName, 100);
	//BPEntityVectorP ptrGraphic = ptrNewModel->getGraphicEntitys();
	PString pstrClassName;
	pset<BPEntityId> entitySet;
	BPEntityUtil::getEntitiesOfModel(entitySet, *pProject, pProject->getActiveModel()->getModelId());
	vector<GePoint3d> m_vctPoint;
	for (auto entityId : entitySet)
	{
		BPEntityPtr EntPtr = pProject->getEntityById(entityId);
		EntPtr->getClassName(pstrClassName);
		
		if (pstrClassName == L"PBLine3d")
		{
			BPDataPtr dataPtr = BPDataUtil::getDataOnEntity(*EntPtr);
			BPModelLine line;
			line.initFromData(*dataPtr);
			//BPModelLinePtr line = static_cast<BPModelLinePtr>(EntPtr.get());
			m_vctPoint.push_back(line.GetStartPoint());
			m_vctPoint.push_back(line.GetEndPoint());
			//// RebarDim::AddDimension(pProject, ptrNewModel->getModelId(), pt_star, pt_end, strStyleName);
			BIMLog::BIMLogger::OutputLogInfo("pstrClassName<%s><%f>", TodwgFun::WcharToChar(pstrClassName.c_str()), line.GetStartPoint().x);
		}
	}
	if (m_vctPoint.size() > 1) RebarDim::AddDimension(pProject, ptrNewModel->getModelId(), m_vctPoint, strStyleName);


}


AutoDoRegisterFunctionsBegin

BPToolsManager::registerFun(_T("TableTest"), &TableTest);

BPToolsManager::registerFun(_T("refTree"), &refTree);

BPToolsManager::registerFun(_T("TreeInit"), &TreeInit);

BPToolsManager::registerFun(_T("DimTest"), &DimTest);
BPToolsManager::registerFun(_T("Createline"), &Createline);
  BPToolsManager::registerFun(_T("GetModelToView"), &GetModelToView);
  BPToolsManager::registerFun(_T("CreateModel"), &CreateModel);
  BPToolsManager::registerFun(_T("PrintModes"), &PrintModes);
  BPToolsManager::registerFun(_T("PrintModeInfo"), &PrintModeInfo);
  BPToolsManager::registerFun(_T("PrintEntityInModel"), &PrintEntityInModel);
  

  BPToolsManager::registerFun(_T("AddMText"), &AddMText);
  BPToolsManager::registerFun(_T("Table"), &Table);
  BPToolsManager::registerFun(_T("AddBlockDef"), &AddBlockDef);
  BPToolsManager::registerFun(_T("BlockDefList"), &BlockDefList);
  BPToolsManager::registerFun(_T("InsertBlock"), &InsertBlock);




AutoDoRegisterFunctionsEnd

