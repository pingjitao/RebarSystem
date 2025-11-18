#pragma once
#include "pch.h"
#include <ctime>
#include "ExportDwg.h"
#include "BPUIFrameWork/BPProgressBall.h"
#include "OdWriteEx/OdWriteEx.h"
#include "direct.h"
#include <BimLogger.h>
#include "TodwgFun.h"


#pragma comment(lib, "BPWriteReadEx.lib")
static BIMBase::FrameWork::BPProgressBall* s_proxy = nullptr;
BOOL readDwgFile(LPCTSTR fileName,
	PBModelInfoR model,
	GeTransformCR matrix = GeTransform::createIdentityMatrix(),
	COLORREF     backColor = RGB(0, 0, 0),
	void(*ptrMeterProgressFun)(int Pos) = nullptr,
	bool bIsMTMode = false,
	bool bEnablePartialLoading = false,
	bool bDisableSvcsOutput = false,
	bool bDsableRecompute = false,
	bool bDsableDump = false,
	bool bEnableAcisAudit = false
);

BOOL  ExportDwg::LoadDwgFile(PBModelInfoPtr ptrModelInfo)
{
	GeTransform tran;
	tran.setByIdentityMatrix();
	GePoint3d pt = GePoint3d::create(0, 0, 0);
	////tran.setByOriginAndVectors(m_ptFrameInnerRD, GeVec3d::create(scal, 0, 0), GeVec3d::create(0, scal, 0), GeVec3d::create(0, 0, scal));
	tran.setByOriginAndVectors(pt, GeVec3d::create(1, 0, 0), GeVec3d::create(0, 1, 0), GeVec3d::create(0, 0, 1));
	const wchar_t* varDwgFileName = TodwgFun::OpenDwgFile().GetString();
	if (wcslen(varDwgFileName) == 0) return FALSE;
	P3DFileName sFilePath(varDwgFileName);
	BIMBase::FrameWork::ProgressCtrlTypeInfo info;
	info.b_DisplayPercent = false;
	BIMBase::FrameWork::BPProgressBall proxy(info);
	std::wstring sText = _T("正在导入图框信息，请稍候........");
	proxy.setPBProgressStatusText(sText);

	void(*ptrMeterProgressFun)(int nPos) = [](int nPos)
	{
		BIMBase::FrameWork::ProgressCtrlTypeInfo info;
		info.b_DisplayPercent = false;
		if (s_proxy == nullptr)
		{
			std::wstring sText = _T("导入dwg文件中");
			s_proxy = new BIMBase::FrameWork::BPProgressBall(info);
			s_proxy->setPBProgressStatusText(sText);
		}
		if (nPos < 100 && s_proxy)
		{
			s_proxy->setPBProgressPos(nPos);
		}
		else if (nPos == 101)
		{
			s_proxy->close();
			delete s_proxy;
			s_proxy = nullptr;
		}

	};
	return readDwgFile(sFilePath.c_str(), *ptrModelInfo, tran, RGB(255, 255, 25), ptrMeterProgressFun);

}




Utf8CP ExportDwg::getToolName()
{ 
	return "ExportDwg"; 
}

PBBimCore::PBModelInfoPtr  ExportDwg::getModelInfo(PString sName)
{
	BPProjectPtr project = BPProject::getMainProject();
	if (project == nullptr)
		return nullptr;
	T_PBModelInfoPtrArrayCR modelInfoArray = PBModelInfoManager::Get().GetAllModels();
	for (PBModelInfoPtr modelInfoPtr : modelInfoArray)
	{
		if (modelInfoPtr == nullptr)
			continue;
		PModelId id = modelInfoPtr->GetModelId();
		PString name = modelInfoPtr->GetDisplayedName();
		if (sName == name)//说明这个图纸已经生成了
		{
			P3DModelUtil::DeleteElementsInModel(*project, id, true);
			return modelInfoPtr;
		}
	}
	CString sguid = PString(BPDataUtil::generateGuidString().c_str()).c_str();
	BIMBase::Core::ModelTreeItemInfo modelTreeItemInfo;
	PBStoreyModelViewInfoPtr modelview = PBStoreyModelViewManager::Get().createSheet(*project, modelTreeItemInfo);
	if (modelview == nullptr)
		return nullptr;
	PBSheetModelInfoP sheetmodel = dynamic_cast<PBSheetModelInfoP>(modelview->GetModelInfo().get());
	if (sheetmodel == nullptr)
		return nullptr;
	sheetmodel->SetScale(100);
	sheetmodel->SetDisplayedName(sName);
	sheetmodel->SetModelType(PBModelType::Sheet);
	sheetmodel->replaceInProject(*project);
	return sheetmodel;
}



void ExportDwg::doImportDwgDemo()
{

	const wchar_t* varDwgFileName = TodwgFun::OpenDwgFile().GetString();
	if (wcslen(varDwgFileName) == 0) return;
	P3DFileName sFilePath(varDwgFileName);
	BIMBase::FrameWork::ProgressCtrlTypeInfo info;
	info.b_DisplayPercent = false;
	BIMBase::FrameWork::BPProgressBall proxy(info);
	std::wstring sText = _T("正在导入图框信息，请稍候........");
	proxy.setPBProgressStatusText(sText);

	void(*ptrMeterProgressFun)(int nPos) = [](int nPos)
	{
		BIMBase::FrameWork::ProgressCtrlTypeInfo info;
		info.b_DisplayPercent = false;
		if (s_proxy == nullptr)
		{
			std::wstring sText = _T("导入dwg文件中");
			s_proxy = new BIMBase::FrameWork::BPProgressBall(info);
			s_proxy->setPBProgressStatusText(sText);
		}
		if (nPos < 100 && s_proxy)
		{
			s_proxy->setPBProgressPos(nPos);
		}
		else if (nPos == 101)
		{
			s_proxy->close();
			delete s_proxy;
			s_proxy = nullptr;
		}

	};


	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;

	
	/*
	*
				vector<int> vct;
			BPViewManager::getInstance().getAllActiveViewports(vct);  //获取所有视口

	p3d::Utf8String sModelName("ToDwg_TK_A1");
	P3DStringHelper::wCharToUtf8(sModelName, L"ToDwg_TK_A1");
	p3d::platform::P3DModelType modelType = p3d::platform::P3DModelType::enPhysical;
	BIMBase::Core::ModelTreeItemInfo modelTreeItemInfo;
	BPModelPtr ptrNewModel = pProject->createNewModel(status, sModelName, modelType, true, modelTreeItemInfo);
	if (ptrNewModel.isNull()) return;
	ptrNewModel->emptyContent();
	*/
	//pProject->deleteModel



	BPModelPtr ptrNewModel = TodwgFun::GetModelByName(pProject, "TafficPlaneModel");
	if (ptrNewModel == NULL) return;
	ptrNewModel->emptyContent();
	PBModelInfoPtr ptrModelInfo = PBModelInfoManager::Get().GetModelById(ptrNewModel->getModelId());
	if (ptrModelInfo == nullptr) return;

	GeTransform tran;
	tran.setByIdentityMatrix();
	GePoint3d pt = GePoint3d::create(0, 0, 0);
	tran.setByOriginAndVectors(pt, GeVec3d::create(1, 0, 0), GeVec3d::create(0, 1, 0), GeVec3d::create(0, 0, 1));

	BOOL bTemp = readDwgFile(sFilePath.c_str(), *ptrModelInfo, tran, RGB(255, 255, 25), ptrMeterProgressFun);
	if (bTemp)
	{
		int m_Num = -1;
		PModelId ModelId = ptrNewModel->getModelId();
		vector<int> vct;
		BPViewManager::getInstance().getAllActiveViewports(vct);  //获取所有视口
		if (vct.size() <= 1)
		{
			CFrameWnd* pView = BIMBase::FrameWork::BPUIFrameWorkUtil::createView();
			if (pView == nullptr) return;
			m_Num = BIMBase::FrameWork::BPUIFrameWorkUtil::getViewNumber(pView);
		}
		else
		{
			for (auto view : vct)
			{
				CString  varMsg = L"";
				BIMBase::FrameWork::BPUIFrameWorkUtil::getView(view)->GetWindowTextW(varMsg);
				PString text = varMsg;
				//BIMLog::BIMLogger::OutputLogInfo("view<%s><%d><%d>", BIMLog::BIMLogger::UnicoudeToUTF8(text.c_str()), vct.size(), view);
				if (view != 0) m_Num = view;
			}
		}


		Utf8String ModelName = ptrNewModel->getModelName();
		PString sname;
		P3DStringHelper::utf8ToWChar(sname, ModelName.c_str());
		CString caption = sname.c_str();
		caption = L"平面模型";
		BIMBase::FrameWork::BPUIFrameWorkUtil::setViewTitle(m_Num, caption);

		BPViewManager::getInstance().displayModelOnViewPort(ModelId, m_Num);  //创建的新model在view中显示
		BIMBase::Core::BPViewController::fitView(m_Num);  //充满显示活动视口
		//BPViewportP pViewport = BPViewManager::getInstance().getViewport(m_Num);
		//if (pViewport == nullptr) return;
		//pViewport->lookAtVolume(range);
		BPViewManager::setAllow3DManipulations(m_Num, BPViewManager::BPRotateAxisOption::enRotateNone);  //不可以做任何3D旋转
	}


}


BOOL  ExportDwg::SaveDwgFile()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return false;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return true;
	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return false;
	BPModelP pModel = pViewPort->getTargetModel();
	PModelId modelId = pModel->getModelId();
	PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
	strModelName += L".Dwg";
	CString filePath = TodwgFun::SaveFileDialog(strModelName.c_str());
	if (filePath.GetLength() == 0) return false;
	if (filePath.MakeLower().Find(L".dwg") <= 0) return false;
	::p3d::pset<BPEntityId> elementIdSet;
	if (P3DStatus::ERROR == BPEntityUtil::getEntitiesOfModel(elementIdSet, *pProject, modelId)) return false;
	if (elementIdSet.empty()) return false;

	PBBim::PBBimCore::PBBimDomain domain = PBUserEnvironment::getInstance()->getDefaultDomain();
	GeTransform trans = GeTransform::createIdentityMatrix();
	pvector<ppair<GeTransform, pset<BPEntityId>> > pairTransElementSet;
	pairTransElementSet.push_back(make_pair(trans, elementIdSet));
	outPutDwgFilePure(filePath, pairTransElementSet);

	return true;
}


void ExportDwg::doExportDwgDemo()
{

	//保存路径
	std::wstring wstrPath = _T("D:\\");

	BPProjectP pProject = BIMBase::Core::BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == NULL)
	{
		return;
	}
	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort)
	{
		return;
	}
	
	BPModelP pModel = pViewPort->getTargetModel();
	PModelId modelId = pModel->getModelId();
	
	::p3d::pset<BPEntityId> elementIdSet;
	pvector<ppair<GeTransform, pset<BPEntityId>> > pairTransElementSet;

	if (P3DStatus::ERROR== BPEntityUtil::getEntitiesOfModel(elementIdSet, *pProject, modelId)) return;


	PString pstrClassName;
	if (!elementIdSet.empty())
	{
		PBBim::PBBimCore::PBBimDomain domain = PBUserEnvironment::getInstance()->getDefaultDomain();
		GeTransform trans = GeTransform::createIdentityMatrix();
		//wstring wStrprojectName = wstrPath + getFileName();
		wchar_t* str = L"D:\\testA.dwg";

		P3DFileName sFilePath(str);
		pairTransElementSet.push_back(make_pair(trans, elementIdSet));

		
		string temp = "";

		for (auto iter : elementIdSet)
		{
			BPEntityPtr ptrEntity = pProject->getEntityById(iter);
			if (!ptrEntity.isValid()) continue;
			if (ptrEntity->is3DEntity()) temp = "3DEntity";
			if (ptrEntity->isGraphics()) temp = "Graphics";
			ptrEntity->getClassName(pstrClassName);
			BIMLog::BIMLogger::OutputLogInfo("AAAAAAAAtype<%s>ClassName<%s> ptrGraphic type<%d>", temp, TodwgFun::WcharToChar(pstrClassName.c_str()));
			BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*ptrEntity);
			for (auto iter : *ptrGraphic)
			{
				auto eType = iter->getType();
				//BIMLog::BIMLogger::OutputLogInfo("elementIdSet count<%d>ptrGraphic count<%d> ptrGraphic type<%d>", elementIdSet.size(), ptrGraphic->getSize(), eType);

				switch (eType)
				{
				case BPGraphics::Entry::Type::None:  //条目类型无效
				{
					break;
				}
				case BPGraphics::Entry::Type::GeCurveBase:  //条目类型是基本曲线
				{
					p3d::IGeCurveBaseP curvebase = iter->getAsGeCurveBaseP();
					break;
				}
				case BPGraphics::Entry::Type::GeCurveArray:  //条目类型是曲线、带曲线多边形、带洞多边形
				{
					p3d::GeCurveArrayP curves = iter->getAsGeCurveArrayP();
					if (curves == nullptr) continue;
					vector<GePoint3d> linePoint;
					for (auto curve : *curves)
					{
						
						switch (curve->getCurveBaseType())
						{
						case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Invalid:
						{
							break;
						}
						case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Segment:
						{
							IGeCurveBasePtr ptrCurbase = curve;
							if (ptrCurbase != nullptr)
							{
								GePoint3d pointA = GePoint3d::create(0, 0, 0);
								GePoint3d pointB = GePoint3d::create(0, 0, 0);
								ptrCurbase->getStartEndPoint(pointA, pointB);
							}
							break;
						}
						case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString:
						{
							pvector<GePoint3d> const* points = curve->getLineStringCP();
							
							if (points == NULL) continue;
							int nPoints = points->size();
							if (nPoints <= 0) continue;
							for (int j = 0; j < nPoints - 1; j++)
							{
								BIMLog::BIMLogger::OutputLogInfo("CURVE_BASE_TYPE_LineString<%f,%f,%f>", points->at(j).x, points->at(j).y, points->at(j).z);
							}
							break;
						}

						case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse:
						{
							GeEllipse3d arc;
							if (!curve->getEllipse(arc)) continue;
							BIMLog::BIMLogger::OutputLogInfo("Ellipse<%f,%f,%f>", arc.center.x, arc.center.y, arc.center.z);
							break;
						}
						case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_BsplineCurve:
						{
							break;
						}
						case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_InterpolationCurve:
						{
							break;
						}

						default:
							break;
						}


						BIMLog::BIMLogger::OutputLogInfo("elementIdSet count<%d>ptrGraphic count<%d> ptrGraphic type<%d>GeCurveArray count<%d>CurveBaseType<%d>", elementIdSet.size(), ptrGraphic->getSize(), eType, curves->size(), curve->getCurveBaseType());

					}
				}
				case BPGraphics::Entry::Type::Polyface:  //条目类型是多面体
				{
					p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
				}
				case BPGraphics::Entry::Type::GeBsplineCurve: //条目类型是B样条曲线
				{
					//p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
					break;
				}
				case BPGraphics::Entry::Type::GeBsplineSurface: //条目类型是B样条曲面
				{
					//p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
					break;
				}
				case BPGraphics::Entry::Type::GeSolidBase:  //条目类型是基本体
				{
					//p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
					break;
				}
				case BPGraphics::Entry::Type::Text:   //条目类型是文本
				{
					BPTextPtr curve = iter->getAsTextEntP();
					p3d::WCharCP text = curve->getString();
					p3d::GeRange2dCP range = curve->getExtents();

					
					//string varText = p3d::Utf8String(text);
					//BIMLog::BIMLogger::OutputLogInfo("text<%s><%f,%f><%f,%f>Origin<%f,%f>", varText.c_str(), range->low.x, range->low.y,range->high.x, range->high.y, curve->getOrigin().x, curve->getOrigin().y);
					break;
				}
				case BPGraphics::Entry::Type::SolidEntity:  //条目类型是实体
				{
					//p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
					break;
				}
				default:
					break;
				}

			}


		}

		outPutDwgFilePure(str, pairTransElementSet);

	}
}

std::wstring ExportDwg::getFileName()
{
	tm t;   //tm结构指针
	time_t now;  //声明time_t类型变量
	time(&now);      //获取系统日期和时间
	localtime_s(&t, &now);   //获取当地日期和时间
	wstring str = L"outPutDwg";
	str = str + L"_" + to_wstring(t.tm_year + 1900) + L"_";	//年
	str = str + to_wstring(t.tm_mon + 1) + L"_";			//月
	str = str + to_wstring(t.tm_mday) + L"_";				//日
	str = str + to_wstring(t.tm_hour) + L"_";				//时
	str = str + to_wstring(t.tm_min) + L"_";				//分
	str = str + to_wstring(t.tm_sec);						//秒
	str += L".dwg";
	return str;
}

void InputDwg()
{
	CString varFile = TodwgFun::OpenDwgFile();
	::BCGPMessageBox(AfxGetMainWnd()->GetSafeHwnd(),(LPCTSTR)varFile, _T("提示信息"), MB_OK);

}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("OutDwg"), &ExportDwg::doExportDwgDemo);
BPToolsManager::registerFun(_T("InputDwg"), &ExportDwg::doImportDwgDemo);
AutoDoRegisterFunctionsEnd