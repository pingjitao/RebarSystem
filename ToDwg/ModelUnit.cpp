#include "pch.h"
#include "ModelUnit.h"
#include <BimLogger.h>
#include "TodwgFun.h"
#include <rapidjson/document.h>
#include <rapidjson/encodedstream.h>
#include <rapidjson/reader.h>

using namespace rapidjson;

ModelUnit::ModelUnit()
{

}

ModelUnit::~ModelUnit()
{


}
BPModelPtr ModelUnit::GetModelByName(BPProjectP pProject, p3d::PString strModelName)
{
	//pProject->findModelIdByName(strModelName.c_str());
	BPModelPtr ptrNewModel = nullptr;
	BPModelArrayR    arr = pProject->getAllModelsCollection();
	for (auto item : arr)
	{
		PString strGetModelName = PString(item->getModelName().c_str(), P3DCharEncoding::Utf8);
		if (strGetModelName.compare(strModelName) == 0)
		{
			//BIMLog::BIMLogger::OutputLogInfo("Models<%s><%s>", item->getModelName().c_str(), strModelName.c_str());
			ptrNewModel = pProject->getModelById(item->getModelId());
			return ptrNewModel;
		}
		
	}
	return ptrNewModel;
}

PBModelInfoPtr ModelUnit::GetModelInfoByName(BPProjectP pProject, p3d::PString strModelName)
{
	PBModelInfoPtr ptrNewModelInfo = nullptr;
	BPModelArrayR    arr = pProject->getAllModelsCollection();
	for (auto item : arr)
	{
		PString strGetModelName = PString(item->getModelName().c_str(), P3DCharEncoding::Utf8);
		if (strGetModelName.compare(strModelName) == 0)
		{
			BPModelPtr ptrNewModel = pProject->getModelById(item->getModelId());
			if (ptrNewModel == nullptr) return nullptr;
			ptrNewModelInfo = PBModelInfoManager::Get().GetModelById(ptrNewModel->getModelId());
			return ptrNewModelInfo;
		}
	}
	return ptrNewModelInfo;
}

void ModelUnit::GetModelToView(BPProjectP pProject, p3d::PString strModelName, PString strViewCaption)
{
	int m_Num = -1;
	BPModelPtr ptrNewModel = GetModelByName(pProject, strModelName);
	if (ptrNewModel == nullptr) return;

	CFrameWnd* pView = BIMBase::FrameWork::BPUIFrameWorkUtil::createView();
	if (pView == nullptr) return;
	m_Num = BIMBase::FrameWork::BPUIFrameWorkUtil::getViewNumber(pView);

	Utf8String ModelName = ptrNewModel->getModelName();
	PString sname;
	P3DStringHelper::utf8ToWChar(sname, ModelName.c_str());
	CString caption = sname.c_str();
	if (strViewCaption.length() > 0) caption = strViewCaption.c_str();
	//caption = L"平面模型";
	BIMBase::FrameWork::BPUIFrameWorkUtil::setViewTitle(m_Num, caption);
	BPViewManager::getInstance().displayModelOnViewPort(ptrNewModel->getModelId(), m_Num);  //创建的新model在view中显示
	BIMBase::Core::BPViewController::fitView(m_Num);  //充满显示活动视口
	BPViewManager::setAllow3DManipulations(m_Num, BPViewManager::BPRotateAxisOption::enRotateNone);  //不可以做任何3D旋转
	//BPViewManager::getInstance().saveViewToPicture(m_Num, L"D:\\abc.jpg");
	//BPViewportP pViewport = BPViewManager::getInstance().getViewport(0);
	return;
}

BPModelPtr ModelUnit::CreateModel(p3d::PString strModelName, p3d::platform::P3DModelType modelType)
{
	P3DStatus status;
	BPModelPtr ptrNewModel = nullptr;
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == nullptr) return ptrNewModel;
	p3d::Utf8String utfModelName = p3d::Utf8String(strModelName);

	PBModelInfoPtr ptrModelInfo = TodwgFun::GetModelInfoByName(pProject, utfModelName);
	if (ptrModelInfo == nullptr)
	{
		BIMBase::Core::ModelTreeItemInfo modelTreeItemInfo;
		modelTreeItemInfo.m_modeldisplayName = strModelName.c_str();
		ptrNewModel = pProject->createNewModel(status, utfModelName, modelType, true, modelTreeItemInfo);
		ptrModelInfo = PBModelInfoManager::Get().createAnnotationModel(*pProject, ::PBBim::PBBimCore::PBBimDomain::BIMBaseTraffic, strModelName);
	}
	if (ptrModelInfo.isNull()) return ptrNewModel;

	PModelId ModelId = ptrModelInfo->GetModelId();
	ptrNewModel = pProject->getModelById(ModelId);
	ptrNewModel->emptyContent();
	return ptrNewModel;
}

GePoint3d ModelUnit::CalculateModelCenter(BPModelPtr pModel)
{
	if (!pModel) return GePoint3d::create(0, 0, 0);
	GeRange3d range3d;
	if (pModel->getRange(range3d) == p3d::P3DStatus::SUCCESS) 
	{
		GePoint3d center = (range3d.low + range3d.high) / 2.0;
		return center;
	}
	return GePoint3d::create(0, 0, 0);
}
bool ModelUnit::CurrentActiveModeIs3D()
{
	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return false;
	BPModelP pModel = pViewPort->getTargetModel();
	PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
	if (strModelName.compare(L"Taffic3DModel") < 0) return false;
	else return true;
}

