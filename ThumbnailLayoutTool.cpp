#include "pch.h"
#include "ThumbnailLayoutTool.h"
#include "XThumbnailDrawApi.h"
#include "ThumbnailView.h"

using namespace XTHUMBNAIL;
ThumbnailLayoutTool::ThumbnailLayoutTool(const XTHUMBNAIL::XThumbnail* thumbnail, BPEntityId faceId)
	: m_lpThumbnail(thumbnail), m_FaceEntityId(faceId)
{
	BPEntityPtr lpEntity = BPProject::getActiveProject()->getEntityById(m_FaceEntityId);

	if (lpEntity.isValid())
	{
		TbdpRebarFace face;
		vector<GePoint3d> facePoints;
		face.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));

		m_vecFacePoints = face.m_vecPtFaceOutLine;
	}
}

ThumbnailLayoutTool::~ThumbnailLayoutTool()
{

}

//进行数据或状态初始化等操作
void ThumbnailLayoutTool::_onPostInstall() //启动工具之后调用
{
	T_Super::_onPostInstall();

	BPTempUcsMngr::deactivate(); //关闭ucs（ucs为用户坐标系），使用世界坐标系

	//打开捕捉
	BPSnap::getInstance().enableLocate(false);
	BPSnap::getInstance().enableSnap(true);

	xlog("ThumbnailLayoutTool::_onPostInstall");
}

//重启工具
void ThumbnailLayoutTool::_onRestartTool()
{
	//ThumbnailLayoutTool* lpTool = new ThumbnailLayoutTool();
	//lpTool->installTool();
}

// 鼠标左键按下事件
bool ThumbnailLayoutTool::_onDataButton(BPBaseButtonEventCP evt) // BPBaseButtonEventCP —— 按钮事件的上下文参数
{
	if (m_lpThumbnail == nullptr)
	{
		_exitTool();
		return true;
	}
	
	// 
	if (m_vecFacePoints.empty())
	{
		_exitTool();
		AfxMessageBox(_T("配筋面坐标点为空！"));
		return true;
	}
	int32_t modelId = m_FaceEntityId.m_modelId.m_id;

	GePoint3dCP point = evt->getPoint();
	const int32_t index = XTHUMBNAIL::detectionRectEdge(m_vecFacePoints, *point);
	if (index < 0)
	{
		_exitTool();
		AfxMessageBox(_T("请选择步筋面的边来确定确定坐标原点."));
		return true;
	}

	if (m_lpThumbnail->classType == _T(PBM_CLASS_LineRebar))
	{
		TbdpLineRebar rebar;
		vector<GePoint3d> m_vecPoints;
		m_vecPoints = std::move(_Api2DLineToPlane3DByEdge(m_lpThumbnail->points, m_vecFacePoints, *point, m_nOriginPointIdx));
		rebar.m_ptStart = m_vecPoints[0];
		rebar.m_ptEnd = m_vecPoints[1];
		rebar.m_nReferRebar_modelId = modelId;
		rebar.m_nFaceID = m_FaceEntityId.m_entityId;

		//Start
		rebar.m_nSAngleType = m_lpThumbnail->endpoints[0].Type;
		rebar.m_dSAngle = m_lpThumbnail->endpoints[0].Angle;					// 弯折角度
		rebar.m_dSBuckRadius = m_lpThumbnail->endpoints[0].BuckRadius;			// 弯折半径
		rebar.m_dSBuckLength = m_lpThumbnail->endpoints[0].BuckLength;			// 弯折长度
		rebar.m_dSBendRoatAngle = m_lpThumbnail->endpoints[0].BendRoatAngle;	// 端头转角

		//End
		rebar.m_nEAngleType = m_lpThumbnail->endpoints[1].Type;
		rebar.m_dEAngle = m_lpThumbnail->endpoints[1].Angle;
		rebar.m_dEBuckRadius = m_lpThumbnail->endpoints[1].BuckRadius;
		rebar.m_dEBuckLength = m_lpThumbnail->endpoints[1].BuckLength;
		rebar.m_dEBendRoatAngle = m_lpThumbnail->endpoints[1].BendRoatAngle;

		rebar.addToProject(*BPProject::getActiveProject(), modelId);
	}
	else if (m_lpThumbnail->classType == _T(PBM_CLASS_HoopRein))
	{
		TbdpHoopRebar rebar;
		rebar.m_vecPoints = std::move(_Api2DPointToPlane3D(m_lpThumbnail->points, m_vecFacePoints, m_nOriginPointIdx));
		rebar.m_nReferRebar_modelId = modelId;
		rebar.m_nFaceID = m_FaceEntityId.m_entityId;

		//Start
		rebar.m_nSAngleType = m_lpThumbnail->endpoints[0].Type;
		rebar.m_dSAngle = m_lpThumbnail->endpoints[0].Angle;					// 弯折角度
		rebar.m_dSBuckRadius = m_lpThumbnail->endpoints[0].BuckRadius;			// 弯折半径
		rebar.m_dSBuckLength = m_lpThumbnail->endpoints[0].BuckLength;			// 弯折长度
	//	rebar.m_dSBendRoatAngle = m_lpThumbnail->endpoints[0].BendRoatAngle;	// 端头转角

		//End
		rebar.m_nEAngleType = m_lpThumbnail->endpoints[1].Type;
		rebar.m_dEAngle = m_lpThumbnail->endpoints[1].Angle;
		rebar.m_dEBuckRadius = m_lpThumbnail->endpoints[1].BuckRadius;
		rebar.m_dEBuckLength = m_lpThumbnail->endpoints[1].BuckLength;
	//	rebar.m_dEBendRoatAngle = m_lpThumbnail->endpoints[1].BendRoatAngle;

		rebar.addToProject(*BPProject::getActiveProject(), modelId);
	}
	else if (m_lpThumbnail->classType == _T(PBM_CLASS_PointRebar))
	{
		TbdpPointRebar rebar;
		rebar.m_vecPoints = std::move(_Api2DPointToPlane3D(m_lpThumbnail->points, m_vecFacePoints, m_nOriginPointIdx));
		rebar.m_nReferRebar_modelId = modelId;
		rebar.m_nFaceID = m_FaceEntityId.m_entityId;
		rebar.addToProject(*BPProject::getActiveProject(), modelId);
	}
	else
	{
		AfxMessageBox(_T("无法确定简图钢筋类型"));
		return true;
	}

	_exitTool();

	return true;
}

// 鼠标右键按下事件
bool ThumbnailLayoutTool::_onResetButton(BPBaseButtonEventCP evt)
{
	_exitTool();

	return true;
}

// 动态绘制(绘制线段)
void ThumbnailLayoutTool::_onDynamicFrame(BPBaseButtonEventCP evt)
{
	T_Super::_onDynamicFrame(evt);

	if (m_nOriginPointIdx < 0 || m_lpThumbnail == nullptr)
	{
		return;
	}

	BPProjectP project = BPApplication::getInstance().getProjectManager()->getMainProject();

	//定义显示样式
	BIMBase::BPColorDef FontColorDef(255, 0, 255);
	UInt32 FontColor = BPColorUtil::getEntityColor(FontColorDef, *project, true);
	BPSymbology SymbLine;
	SymbLine.style = 2;			//线型
	SymbLine.weight = 1;		//线宽
	SymbLine.color = FontColor; //颜色

	pvector<GePoint3d> lines;
	vector<GePoint3d> polying;
	if (m_lpThumbnail->points.size() == 2)
	{
		// 线段 布置 方式 不一样..
		GePoint3dCP point = evt->getPoint();
		polying = std::move(_Api2DLineToPlane3DByEdge(m_lpThumbnail->points, m_vecFacePoints, *point, m_nOriginPointIdx));
	}
	else
	{
		polying = std::move(_Api2DPointToPlane3D(m_lpThumbnail->points, m_vecFacePoints, m_nOriginPointIdx));
		
	}
	for (auto& x : polying)
	{
		lines.push_back(x);
	}

	IGeCurveBasePtr ptrLine = IGeCurveBase::createLineString(lines);
	if (ptrLine.isNull())
	{
		return;
	}
	
	BPModelP pModel = BPViewManager::getInstance().getActivedViewport()->getTargetModel();
	if (pModel == nullptr)
	{
		return;
	}

	BPGraphicsPtr ptrGraphic = pModel->createPhysicalGraphics();
	ptrGraphic->addGeCurve(*ptrLine.get(), SymbLine);
	if (SUCCESS != ptrGraphic->finish())
	{
		return;
	}

	BPRedrawEntitys redrawElems;
	redrawElems.setDrawMode(BPDrawMode::enTempDraw);		// 临时绘图
	redrawElems.setDrawPurpose(BPDrawPurpose::enDynamics);	// 动态绘图
	redrawElems.setDynamicsViews(evt->getViewport());
	redrawElems.doRedraw(ptrGraphic->getEntityR());
}

//鼠标移动事件
bool ThumbnailLayoutTool::_onModelMotion(BPBaseButtonEventCP evt)
{
	xlog("ThumbnailLayoutTool::_onModelMotion");

	GePoint3dCP point = evt->getPoint();

	const int32_t index = XTHUMBNAIL::detectionRectEdge(m_vecFacePoints, *point);

	// 如果是线段则 随时绘制...
	if ((m_lpThumbnail && m_lpThumbnail->points.size() == 2) || index != m_nOriginPointIdx)
	{
		_beginDynamics();

		m_nOriginPointIdx = index;
	}

	return T_Super::_onModelMotion(evt);
}


//对工具进行注册
BPTool* StartThumbnailLayoutTool()
{
	const XThumbnail* thumbnail = ThumbnailView::GetInstance()->GetCurrentSelectThumbnail();
	if (thumbnail == nullptr)
	{
		AfxMessageBox(_T("请选择需要布置的简图！"));
		return nullptr;
	}
	// 获取当前需要恢复的面
	if (BPSelectionSetManager::getInstance().getCount() != 1)
	{
		AfxMessageBox(_T("请选择唯一的配筋面！"));
		return nullptr;
	}

	BPEntityPtr lpEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (!lpEntity->isValid())
	{
		return nullptr;
	}

	PString strClassName;
	lpEntity->getClassName(strClassName);

	if (strClassName != _T(PBM_CLASS_ReinforcementFace))
	{
		AfxMessageBox(_T("请选择配筋面实体！"));
		return nullptr;
	}

	return new ThumbnailLayoutTool(thumbnail, lpEntity->getEntityId());
}
//注册命令
AutoDoRegisterFunctionsBegin
BPToolsManager::registerTool("StartThumbnailLayoutTool", &StartThumbnailLayoutTool);
AutoDoRegisterFunctionsEnd
