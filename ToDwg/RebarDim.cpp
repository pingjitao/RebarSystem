
#pragma once
#include "pch.h"
#include "RebarDim.h"
#include <BimLogger.h>
#include "adsarxfunc/ADSARXFUN.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"
#include "IndexDimEntity.h"
RebarDim::RebarDim()
{

}

RebarDim::~RebarDim()
{


}

#pragma comment (lib, "TbdpAnnotation.lib")
#pragma comment (lib, "SheetManagerNet.lib")
//  索引标注   

void RebarDim::dim(BPProjectP pProject, BPModelBaseP pModel, vector <GePoint3d> m_GroupPts, BPEntityCR m_pPathEntity, GePoint3d m_OffsetPoint, vector <GePoint3d> m_LeaderlinePts)
{
	//创建索引标注对象
	TbdpAnnotation::IndexDimEntityP pEntity = TbdpAnnotation::IndexDimEntity::create();
	pEntity->SetGroupPoints(m_GroupPts);
	BPGraphicsPtr pPathGraphics = BPGraphics::getGraphicsFromEntity(m_pPathEntity);// 设置索引标注的路径(同一方向最佳)，该路径必须穿过所有点集组
	pEntity->SetPath(pPathGraphics);
	//设置索引标注的偏移点，该点与路径的相对关系(点在路径的左侧 / 右侧)决定了示线的绘制方向
	pEntity->SetOffsetPoint(m_OffsetPoint);
	//设置引线的路径点(根据该点集绘制引线，如果第一个点与连接线不相交，则会取连接线最近的点作为交点》
	pEntity->SetLeaderLinePoints(m_LeaderlinePts);
	// 设置标注文字
	pEntity->SetAnntationContext(L"标注文字");

	// 设置编号文字
	pEntity->SetCode(L"01");
	//添加到项目中
	int iStatus = pEntity->addToProject(*pProject, pModel->getModelId());
	
}


void RebarDim::CreateDim()
{
	//	获取项目
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getActiveProject();
	//	获取活动模型空间
	BPModelBaseP pModel = pProject->getActiveModel();

	//	创建长为200的线段作为钢筋放置截面
	BPGraphicsPtr pGraphics = pModel->createPhysicalGraphics();
	GePoint3d startPt = GePoint3d::create(0, 0, 0);
	GePoint3d endPt = GePoint3d::create(200, 0, 0);
	pvector<GePoint3d> pts = { startPt, endPt };
	IGeCurveBasePtr pCurve = IGeCurveBase::createLineString(pts);
	GeCurveArrayPtr arr = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_None);
	arr->add(pCurve);
	pGraphics->addGeCurveArray(*arr);
	pGraphics->save();

	//	在创建的线段上取若干个点作为钢筋横截面中心点，这里取3个
	GePoint3d Pt0 = GePoint3d::create(50, 0, 0);
	GePoint3d Pt1 = GePoint3d::create(100, 0, 0);
	GePoint3d Pt2 = GePoint3d::create(150, 0, 0);
	vector<GePoint3d> centerPts = { Pt0, Pt1, Pt2 };
	TbdpAnnotation::IndexDimEntityPtr pEntity = TbdpAnnotation::IndexDimEntity::create();

	//	设置索引标注的点集组
	pEntity->SetGroupPoints(centerPts);
	//	设置索引标注的路径
	pEntity->SetPath(pGraphics);
	//	设置索引标注的偏移点，主要确定偏移量的多少，这里向Y轴偏移50
	GePoint3d offsetPoint = GePoint3d::create(50, 50, 0);
	pEntity->SetOffsetPoint(offsetPoint);
	//	设置引线的路径点
	GePoint3d leaderPt0 = GePoint3d::create(300, 100, 0);
	vector<GePoint3d> leaderPts = { leaderPt0 };
	pEntity->SetLeaderLinePoints(leaderPts);
	//	设置标注文字
	pEntity->SetAnntationContext(L"测试文字");
	//	设置编号文字
	pEntity->SetCode(L"01");

	//	添加到项目中
	pEntity->addToProject(*pProject, pModel->getModelId());
}







/// <summary>
/// 创建标注样式
/// </summary>
/// <param name="pProject"></param>
/// <param name="strStyleName">样式名称</param>
/// <param name="scale">比例</param>
/// <returns></returns>
BPDimensionStylePtr RebarDim::CreateDimStyle(BPProjectP pProject,PString strStyleName, double scale)
{
	BPDimensionStylePtr pStyle = BPDimensionStyle::create(strStyleName.c_str(), *pProject);
	if (!pStyle.isValid())	return nullptr;
	pStyle->addToProject();
	pStyle->setDimtad(1);//控制文字位置
	pStyle->setDimse1(true);//尺寸界限是否显示
	pStyle->setDimse2(true);//

	pStyle->setDimdec(0);
	pStyle->setDimrnd(0);

	pStyle->setDimscale(scale);
	double txtH = 500;
	pStyle->setDimtxt(txtH);
	double dGap = 20;
	double dDist1 = 200;
	double dDist2 = 200;
	double dXieLenTmp = 300;
	double dXieLen = 300;
	double dDist3 = 0.1;
	int16_t iArrow = 3;
	pStyle->setDimgap(dGap);
	pStyle->setDimdle(dDist1);
	pStyle->setDimexe(dDist2);
	pStyle->setDimexo(dDist3);
	pStyle->setDimatfit(iArrow);
	pStyle->setDimasz(dXieLenTmp);
	pStyle->setDimtsz(dXieLen);

	pStyle->setDimtix(true);
	BPColorDef textClr;
	textClr.m_rgb.red = 255;
	textClr.m_rgb.green = 0;
	textClr.m_rgb.blue = 0;

	UInt32 txtcolor = BPColorUtil::getEntityColor(textClr, *pProject, true);
	pStyle->setDimclrt(txtcolor);
	BPColorDef dimClr;
	dimClr.m_rgb.red = 0;
	dimClr.m_rgb.green = 255;
	dimClr.m_rgb.blue = 0;

	UInt32 dimcolor2 = BPColorUtil::getEntityColor(dimClr, *pProject, true);
	pStyle->setDimclrd(dimcolor2);//尺寸线颜色
	pStyle->setDimclre(dimcolor2);
	pStyle->replace(pStyle->getName().c_str(), pProject);

	return pStyle;
}
/// <summary>
/// 线性标注
/// </summary>
/// <param name="pProject"></param>
/// <param name="modelID"></param>
/// <param name="ptFirst"></param>
/// <param name="ptSecond"></param>
/// <param name="strStyleName"></param>
/// <returns></returns>
void RebarDim::AddDimension(BPProjectP pProject, PModelId modelID, GePoint3d ptFirst, GePoint3d ptSecond, PString strStyleName)
{
	//绘制选中对象的标注
	BIMBase::Data::BPPlacement dimPlace;

	GeVec3d dirVec = GeVec3d::createByStartEndNormalize(ptFirst, ptSecond);
	double ang = GeVec3d::create(1., 0., 0.).angleTo2D(dirVec);
	GeVec3d vOffset = dirVec;
	vOffset.rotate2D(PI / 2);

	vOffset = vOffset * 2000;
	GePoint3d textPoint = ptFirst;
	dirVec = dirVec * 0.5;
	textPoint = textPoint + vOffset;

	BIMBase::Data::BPDimensionLinear linearDim(dimPlace, textPoint, ptFirst, ptSecond, textPoint, L"", ang);
	linearDim.setDimstyle(strStyleName);
	linearDim.addToProject(*pProject, modelID);
	//BPGraphicsPtr  graphicsPtr = linearDim.createPhysicalGraphics(*pProject, modelID, true);
	//return graphicsPtr;
}
/// <summary>
/// 连续线性标注
/// </summary>
/// <param name="pProject"></param>
/// <param name="modelID"></param>
/// <param name="m_vctPoint"></param>
/// <param name="strStyleName"></param>
void RebarDim::AddDimension(BPProjectP pProject, PModelId modelID, vector<GePoint3d> m_vctPoint, PString strStyleName)
{
	BIMBase::Data::BPPlacement dimPlace;
	vector<GePoint3d> vctPoint;
	vector<GePoint3d> vctTextPoint;
	vector<PString> vctText;
	double ang = 0;
	for (auto point : m_vctPoint)
	{
		vctPoint.push_back(point);
	}

	for (int i = 1; i < vctPoint.size(); i++)
	{
		GeVec3d dirVec = GeVec3d::createByStartEndNormalize(vctPoint[i-1], vctPoint[i]);
		ang = GeVec3d::create(1., 0., 0.).angleTo2D(dirVec);
		GeVec3d vOffset = dirVec;
		vOffset.rotate2D(PI / 2);
		vOffset = vOffset * 2000;
		GePoint3d textPoint = vctPoint[i-1] + vOffset;
		vctTextPoint.push_back(textPoint);
		vctText.push_back(L"");
	}
	BIMBase::Data::BPDimensionLinearContinuous linearDim(dimPlace, vctTextPoint, vctPoint, vctTextPoint.back(), vctText, 0);
	linearDim.setDimstyle(strStyleName);
	linearDim.addToProject(*pProject, modelID);
	//BPGraphicsPtr  graphicsPtr = linearDim.createPhysicalGraphics(*pProject, modelID, true);
	//return graphicsPtr;
}