#include "pch.h"
#include "CustomClip.h"
#include "CustomCilpUtil.h"

wstring m_sClipId = L"";
CustomClip::CustomClip()
{



}

CustomClip::~CustomClip()
{


}
// 获取拾取实体的面
GeCurveArrayPtr CustomClip::GetCurveArrayByPickEntity(BPEntityPtr& ptrEnt)
{
	BPProjectP mainproject = BPProject::getActiveProject();
	//定义一个数组，用于存储三维点的坐标x、y、z值
	double p[3];
	//第一个参数const double* basept:基准点，若不为NULL,则以该点为基准点显示皮筋线
	//第二个参数const char* prompt：提示字符串
	//第三个参数double* rlt:用户在界面上选择的坐标
	//返回值：0:ok 1:cancel 2:error 3:keyword 4:point3d 5:none
	getPoint(NULL, "拾取单点", p);
	//将函数输出的坐标构造成点
	GePoint3d pt = GePoint3d::create(p[0], p[1], p[2]);
	IBPProjectManagerP pProjectManager = BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) return nullptr;
	BPProjectPtr ptrProject = pProjectManager->getMainProject();
	if (ptrProject == nullptr) return nullptr;
	BPModelBaseP pModel = ptrProject->getActiveModel();
	if (pModel == nullptr) return nullptr;
	int status = 0; PString pInfo;
	BPViewportP pView = BPViewManager::getInstance().getActivedViewport();
	BPPickDataPtr path = BPEntityLocateManager::getInstance().doLocatePickData(status, pInfo, true, &pt, pView, 0).get();
	if (path == nullptr) return false;
	ptrEnt = path->getCursorEntity();
	if (ptrEnt.isNull()) return false;
	if (!path.isNull() && path.isValid())
	{
		BPEntityPtr ent = path->getEntity();
		if (ent.isValid())
		{
			BPGeomDetail detal = path->getGeomDetailCR();
			GeMatrix4d matRix = detal.getTransform();
			GeTransform trans = GeTransform::createIdentityMatrix();
			bool bmat = trans.set(matRix);
			BPPickGeomType eTypePick = detal.getGeomType();
			if (eTypePick == BPPickGeomType::enSurface)
			{
				::p3d::IGeometryPtr ptrGeo = detal.getSurfacePrimitive();
				if (ptrGeo != nullptr)
				{
					bool bGeometry = ptrGeo->setByTransform(trans);
					IGeometry::GeometryType eTypeGeo = ptrGeo->getGeometryType();
					if (eTypeGeo == p3d::IGeometry::GeometryType::CurveArray)
					{
						return ptrGeo->getAsGeCurveArray();

					}
				}
			}
		}
	}

	return nullptr;
}

BPModelP CustomClip::GetOrCreateModel(BPProjectP project, std::string modelName)
{
	BPModelArray models = project->getAllModelsCollection();

	bool isFoundModel = false;
	BPModelP model = project->getActiveModel()->toBPModel();
	for (int i = 0; i < models.size(); i++)
	{
		if (models.at(i)->getModelName() == modelName.c_str())
		{
			model = models.at(i)->toBPModel();
			isFoundModel = true;
			break;
		}
	}

	if (!isFoundModel)
	{
		ModelTreeItemInfo* treeInfo = new ModelTreeItemInfo();
		P3DStatus status;
		CString strModelName = CString(modelName.c_str());
		Utf8String utf = Utf8String(strModelName.GetString());
		model = project->createNewModel(status, utf, P3DModelType::enPhysical, true, *treeInfo);
	}
	return model;
}

void GenerateCustomClipTest()
{
	BPEntityPtr ptrEnt = BPEntity::create();
	GeCurveArrayPtr ptrCurve = CustomClip::GetCurveArrayByPickEntity(ptrEnt);
	GeRange3d range;
    ptrEnt->getRange(range);

	// 1、根据指定的实体和指定的曲面创建剖面框
	m_sClipId = CustomCilpUtil::GenerateClipByCurve(ptrCurve, ptrEnt);

	// 2、根据指定的曲面和指定的剖面框高度创建剖面框
	//GeRange3d rangeEnt;
	// ptrEnt->getRange(rangeEnt);
	//m_sClipId = CustomCilpUtil::GenerateClipByCurve(ptrCurve, (rangeEnt.high.z - rangeEnt.low.z) / 15, 1.5, 0);

	// 3、根据指定剖面框的点集（四个点）和指定的剖面框高度创建剖面框
	//GePoint3d pt1 = GePoint3d::create(0, 0, 0);
	//GePoint3d pt2 = GePoint3d::create(1000, 0, 0);
	//GePoint3d pt3 = GePoint3d::create(1000, 1000, 0);
	//GePoint3d pt4 = GePoint3d::create(0, 1000, 0);
	//vector<GePoint3d>vctPts;
	//vctPts.push_back(pt1);
	//vctPts.push_back(pt2);
	//vctPts.push_back(pt3);
	//vctPts.push_back(pt4);
	//m_sClipId = CustomCilpUtil::GenerateClipByCurve(vctPts, 500, 1.5, 0);

}

void RotateClipBoxByAngleTest()
{
	// 根据指定的剖面框ID将当前的剖面框旋转指定角度
	bool bRes = CustomCilpUtil::RotateClipBoxByAngle(m_sClipId, 45);

}



void ShowViewport(BPProjectP project, std::string stdmodelName, std::string stdviewTitle)
{
	// 先关闭打开的视口，重新创建--》防止显示的视口下的模型空间不是活动的模型空间导致闪退的问题
	auto model = CustomClip::GetOrCreateModel(project, stdmodelName);
	vector<int> viewArray;
	BPViewManager::getInstance().getAllActiveViewports(viewArray);
	for (int i = 0; i < viewArray.size(); i++)
	{
		int viewIndex = viewArray[i];
		BPViewportP view = BPViewManager::getInstance().getViewport(viewIndex);
		if (view->getTargetModel()->getModelId().m_id == model->getModelId().m_id)
		{
			SendMessage(BPUIFrameWorkUtil::getView(viewIndex)->m_hWnd, WM_CLOSE, 0, 0);
			break;
		}
	}
	// 重新创建视口
	auto viewHandle = BPUIFrameWorkUtil::createView();
	int viewNum = BPUIFrameWorkUtil::getViewNumber(viewHandle);
	// 设置不允许3d操作
	auto sta = BPViewManager::setAllow3DManipulations(viewNum, BPViewManager::BPRotateAxisOption::enRotateNone);
	CString strTitle(stdviewTitle.c_str());
	BPUIFrameWorkUtil::setViewTitle(viewNum, strTitle);
	BPViewManager::getInstance().displayModelOnViewPort(*model, viewNum);
	BPEntityArray tableEntities;
	BPEntityUtil::getEntitiesOfModel(tableEntities, *project, model->getModelId());
	auto newView = BPViewManager::getInstance().getViewport(viewNum);
	newView->zoomToEntity(tableEntities);
	// 刷新活动视口
	BPViewManager::getInstance().getActivedViewport()->forceHealImmediate();
}

void ProducePictureTest()
{
	BPProjectP pPro = BPProject::getActiveProject();
	if (pPro == nullptr)return;
	BPModelP pActiveModel = pPro->getActiveModel()->toBPModel();
	if (pActiveModel == nullptr) return;
	BPModelP pModel = CustomClip::GetOrCreateModel(pPro, "测试模型空间");
	if (pModel == nullptr) return;

	// 1、根据指定的剖面框ID、指定模型空间名称，指定视口名称和指定角度进行出图
	//vector<BPGraphicsPtr> vctGra, vctBoxGra;
	//bool bRes = CustomCilpUtil::ProducePicture(m_sClipId, "测试模型空间", vctGra, vctBoxGra);
	//BPGraphicsPtr ptrGra = pModel->createPhysicalGraphics();
	//BPGraphicsUtils::insertGraphics(ptrGra, vctGra);
	//BPGraphicsUtils::insertGraphics(ptrGra, vctBoxGra);
	//ptrGra->save();

	// 2、根据指定的剖面框ID、指定实体ID集合、指定模型空间名称，指定视口名称和指定角度进行出图
	//pset<BPEntityId>psEntId;
	//BPEntityUtil::getEntitiesOfModel(psEntId, *pPro, pActiveModel->getModelId());
	//vector<Int64>vctEntId;
	//for (auto it = psEntId.begin(); it != psEntId.end(); it++)
	//{
	//	vctEntId.push_back(it->getValue());
	//}
	//vector<BPGraphicsPtr> vctGra1, vctBoxGra1;
	//bool bRes1 = CustomCilpUtil::ProducePicture(m_sClipId, vctEntId, "测试模型空间", vctGra1, vctBoxGra);
	//BPGraphicsPtr ptrGra1 = pModel->createPhysicalGraphics();
	//BPGraphicsUtils::insertGraphics(ptrGra1, vctGra1);
	//BPGraphicsUtils::insertGraphics(ptrGra1, vctBoxGra1);
	//ptrGra1->save();

	// 3、根据指定的剖面框ID、指定实体ID集合、指定模型空间名称生成图形的CurveArray
	pset<BPEntityId>psEntId;
	BPEntityUtil::getEntitiesOfModel(psEntId, *pPro, pActiveModel->getModelId());
	vector<Int64>vctEntId;
	for (auto it = psEntId.begin(); it != psEntId.end(); it++)
	{
		vctEntId.push_back(it->getValue());
	}
	vector<GeCurveArrayPtr> vctCurve, vctBoxCurve;
	bool bRes = CustomCilpUtil::ProducePicture(m_sClipId, vctEntId, vctCurve, vctBoxCurve);
	BPGraphicsPtr ptrGra = pModel->createPhysicalGraphics();
	for (int i = 0; i < vctCurve.size(); i++)
	{
		ptrGra->addGeCurveArray(*vctCurve[i]);
	}
	for (int i = 0; i < vctBoxCurve.size(); i++)
	{
		ptrGra->addGeCurveArray(*vctBoxCurve[i]);
	}
	ptrGra->save();

	ShowViewport(pPro, "测试模型空间", "出图结果");

}


AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun("GenerateCustomClipTest", &GenerateCustomClipTest);
BPToolsManager::registerFun("RotateClipBoxByAngleTest", &RotateClipBoxByAngleTest);
BPToolsManager::registerFun("ProducePictureTest", &ProducePictureTest);
AutoDoRegisterFunctionsEnd