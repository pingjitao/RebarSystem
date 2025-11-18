#pragma once
#include "pch.h"
#include "ToSixView.h"
#include <BimLogger.h>
#include "adsarxfunc/ADSARXFUN.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"
#include "RebarDim.h"
#include "TodwgFun.h"
ToSixView::ToSixView()
{

}

ToSixView::~ToSixView()
{


}


WCharCP ToSixView::GetViewTypeName(int iType)
{
    const WCharCP arrViewType[6] = { L"NineView_Front", L"NineView_Back", L"NineView_Left", L"NineView_Right", L"NineView_Top", L"NineView_Bottom" };
    if ((iType < 0) || (iType >= 6)) return L"";
    return arrViewType[iType];
}
WCharCP ToSixView::GetViewTypeCaption(int iType)
{
    const WCharCP arrViewType[6] = { L"前视图", L"后视图", L"左视图", L"右视图", L"俯视图", L"仰视图" };
    if ((iType < 0) || (iType >= 6)) return L"";
    return arrViewType[iType];
}


Point2d ToSixView::Project(const GePoint3d p3, ViewType vt)
{
    switch (vt)
    {
    case ViewType::Front:  return Point2d(p3.x, p3.z);
    case ViewType::Back:   return Point2d(p3.x, p3.z);
    case ViewType::Left:   return Point2d(p3.y, p3.z);
    case ViewType::Right:  return Point2d(p3.y, p3.z);
    case ViewType::Top:    return Point2d(p3.x, p3.y);
    case ViewType::Bottom: return Point2d(p3.x, p3.y);
    default: return Point2d();
    }
}

// 新增的基于自定义平面的投影函数
Point2d ToSixView::Project(const GePoint3d p3, const GePoint3d& planeOrigin, const GeVec3d& planeXAxis, const GeVec3d& planeYAxis)
{
    // 计算点相对于平面原点的向量
    GeVec3d vecToPt = GeVec3d::createByStartEnd(planeOrigin, p3);

    // 在自定义平面的X轴和Y轴上投影
    double x = vecToPt * planeXAxis;  // 点积得到在X轴上的投影长度
    double y = vecToPt * planeYAxis;  // 点积得到在Y轴上的投影长度

    return Point2d(x, y);
}



void ToSixView::CreateSixView(int iType, const pset<BPEntityId> entitySet, bool Convert)
{
    if ((iType < 0) || (iType >= 6)) return;
    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)	return;
    BPProjectP pProject = pProjectManager->getMainProject();
    if (pProject == nullptr)  return;
    PString sModelName = GetViewTypeName(iType);
    PBModelInfoPtr ptrNewModel = TodwgFun::CreateModel(sModelName);
    if (ptrNewModel.isNull()) return;
    BPModelPtr  pModel = pProject->getModelById(ptrNewModel->GetModelId());
    pModel->emptyContent();

    PString pstrClassName;
    ViewType vt = static_cast<ViewType>(iType);
    for (auto entityId : entitySet)
    {
        BPEntityPtr EntPtr = pProject->getEntityById(entityId);
        BIMBase::Core::BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*EntPtr);
        EntPtr->getClassName(pstrClassName);
        if (pstrClassName == PBM_CLASS_LineRebar_W || pstrClassName == PBM_CLASS_HoopRein_W || pstrClassName == PBM_CLASS_PointRebar_W)
        {
            BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*EntPtr);
            GeCurveArrayPtr ptrCurve = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_None);
            GeTransform trans = ptrGraphic->getTransform();
            if ((!ptrGraphic.isValid()) || (ptrGraphic->isEmpty())) continue;
            for (auto iter = ptrGraphic->begin(); iter != ptrGraphic->end(); iter++)
            {
                auto eType = (*iter)->getType();
                if (eType == BPGraphics::Entry::Type::GeCurveArray)  //项目中常见的线、多段线、圆弧等
                {
                    p3d::GeCurveArrayP curves = (*iter)->getAsGeCurveArrayP();
                    for (auto curve : *curves)
                    {
                        IGeCurveBase::CurveBaseType cType = curve->getCurveBaseType();
                        if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Segment)
                        {
                            IGeCurveBasePtr ptrCurbase = curve;
                            if (ptrCurbase == nullptr) continue;
                            // ptrCurbase->setByTransform(trans);
                            GePoint3d pt_star, pt_end;
                            ptrCurbase->getStartEndPoint(pt_star, pt_end);
                            Point2d pt2d = Project(pt_star, vt);
                            pt_star = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            pt2d = Project(pt_end, vt);
                            pt_end = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            if (!Convert)
                            {
                                GeSegment3d segment = GeSegment3d::create(pt_star, pt_end);
                                IGeCurveBasePtr ptrCurbaseNew = IGeCurveBase::createSegment(segment);
                                ptrCurve->add(ptrCurbaseNew);
                            }
                            else
                            {
                                BPModelLinePtr line = BPModelLine::create();
                                line->SetStartPoint(pt_star);
                                line->SetEndPoint(pt_end);
                                ::p3d::P3DStatus status = line->addToProject(*pProject, ptrNewModel->getModelId());
                            }
                        }
                        else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
                        {
                            IGeCurveBasePtr ptrCurbase = curve;
                            if (ptrCurbase == nullptr) continue;
                            // ptrCurbase->setByTransform(trans);
                            pvector<GePoint3d> const* vecLineStringPoints = curve->getLineStringCP();
                            if (vecLineStringPoints == NULL) continue;
                            int nPoints = vecLineStringPoints->size();
                            if (nPoints <= 0) continue;
                            pvector <GePoint3d> vctPoints;
                            for (int j = 0; j < nPoints; j++)
                            {
                                GePoint3d pt_star = vecLineStringPoints->at(j);
                                Point2d pt2d = Project(pt_star, vt);
                                pt_star = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                                vctPoints.push_back(pt_star);
                            }

                            if (vctPoints.size() > 0)
                            {
                                if (!Convert)
                                {
                                    if (vctPoints.size() == 2)
                                    {
                                        GeSegment3d segment = GeSegment3d::create(vctPoints.at(0), vctPoints.at(1));
                                        IGeCurveBasePtr ptrCurbaseNew = IGeCurveBase::createSegment(segment);
                                        ptrCurve->add(ptrCurbaseNew);
                                    }
                                    else
                                    {
                                        GeCurveArrayPtr ptrCurveArray = GeCurveArray::createLinestringArray(vctPoints, GeCurveArray::BOUNDARY_TYPE_None);
                                        ptrCurve->add(ptrCurveArray);
                                        GeCurveArrayPtr ptrTemptCurveVector = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_None);
                                        TodwgFun::getSinglePathFormCurveVector(*ptrTemptCurveVector, *ptrCurveArray);
                                        for (int i = 0; i < ptrTemptCurveVector->size(); i++)
                                        {
                                            ptrCurve->add(ptrTemptCurveVector->at(i));
                                        }
                                    }

                                }
                                else
                                {
                                    if (vctPoints.size() == 2)
                                    {
                                        BPModelLinePtr line = BPModelLine::create();
                                        line->SetStartPoint(vctPoints.at(0));
                                        line->SetEndPoint(vctPoints.at(1));
                                        ::p3d::P3DStatus status = line->addToProject(*pProject, ptrNewModel->getModelId());
                                        //line->setCode("13888966956"); 获取不到ID 绑定不了，可能通过这些信息建立关联
                                    }
                                    else
                                    {
                                        BPPolylineEntityPtr pline = BPPolylineEntity::create();
                                        for (int j = 0; j < vctPoints.size(); j++) pline->addVertex(vctPoints.at(j));
                                        ::p3d::P3DStatus status = pline->addToProject(*pProject, ptrNewModel->getModelId());
                                    }
                                }
                            }
                        }
                        else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
                        {
                            GeEllipse3d arc;
                            curve->getEllipse(arc);
                            double radius = 0.0;
                            bool isCircle = arc.isCircle(radius);
                            GePoint3d startPoint = GePoint3d::create(0, 0, 0);
                            GePoint3d endPoint = GePoint3d::create(0, 0, 0);
                            arc.getStartEndPoints(startPoint, endPoint);
                            Point2d pt2d = Project(startPoint, vt);
                            startPoint = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            pt2d = Project(endPoint, vt);
                            endPoint = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            pt2d = Project(arc.getPointByProportPara(0.5), vt);
                            GePoint3d middlePoint = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            if (!Convert)
                            {
                                // 检查三点是否能构成有效椭圆弧
                                GeVec3d startToEnd = GeVec3d::createByStartEnd(startPoint, endPoint);
                                GeVec3d startToMid = GeVec3d::createByStartEnd(startPoint, middlePoint);
                                // 如果三点共线，则创建线段而不是椭圆弧
                                if ((startToEnd ^ startToMid).magnitude() < 1e-10) {
                                    // 三点共线，创建线段
                                    GeSegment3d segment = GeSegment3d::create(startPoint, endPoint);
                                    IGeCurveBasePtr ptrCurbaseNew = IGeCurveBase::createSegment(segment);
                                    ptrCurve->add(ptrCurbaseNew);
                                }
                                else {
                                    // 三点不共线，尝试创建椭圆弧
                                    try {
                                        IGeCurveBasePtr ptrEllip = IGeCurveBase::createEllipse(GeEllipse3d::createByPointsOnEllipse(startPoint, middlePoint, endPoint));
                                        if (!ptrCurve.isNull()) ptrCurve->add(ptrEllip);
                                    }
                                    catch (...) {
                                        // 如果创建椭圆弧失败，回退到创建线段
                                        GeSegment3d segment = GeSegment3d::create(startPoint, endPoint);
                                        IGeCurveBasePtr ptrCurbaseNew = IGeCurveBase::createSegment(segment);
                                        ptrCurve->add(ptrCurbaseNew);
                                    }
                                }
                            }
                            else
                            {
                                // 修复：在创建BPModelArc3d之前进行验证
                                // 检查三点是否能构成有效椭圆弧
                                GeVec3d startToEnd = GeVec3d::createByStartEnd(startPoint, endPoint);
                                GeVec3d startToMid = GeVec3d::createByStartEnd(startPoint, middlePoint);
                                // 如果三点共线，则创建线段而不是椭圆弧
                                if ((startToEnd ^ startToMid).magnitude() < 1e-10) {
                                    // 三点共线，创建线段
                                    BPModelLinePtr line = BPModelLine::create();
                                    line->SetStartPoint(startPoint);
                                    line->SetEndPoint(endPoint);
                                    ::p3d::P3DStatus status = line->addToProject(*pProject, ptrNewModel->getModelId());
                                }
                                else {
                                    BPModelArc3dPtr pArc = BPModelArc3d::Create(startPoint, middlePoint, endPoint);
                                    if (pArc.isValid() && pArc->Length() != 0.0) {
                                        ::p3d::P3DStatus status = pArc->addToProject(*pProject, ptrNewModel->getModelId());
                                    }
                                    else {
                                        // 如果创建弧失败，回退到创建线段
                                        BPModelLinePtr line = BPModelLine::create();
                                        line->SetStartPoint(startPoint);
                                        line->SetEndPoint(endPoint);
                                        ::p3d::P3DStatus status = line->addToProject(*pProject, ptrNewModel->getModelId());
                                    }
                                }
                            }
                        }
                        else
                        {
                            BIMLog::BIMLogger::OutputLogInfo("未处理的类型cType<%d>", cType);
                        }
                    }
                }
                else 
                {
                    BIMLog::BIMLogger::OutputLogInfo("未处理的类型eType<%d>", eType);
                }
               
            }
            if (!Convert)
            {
                BPGraphicsPtr ptrGraphicNew = pModel->createPhysicalGraphics();
                if (!ptrCurve.isNull()) ptrGraphicNew->addGeCurveArray(*ptrCurve);
                BPEntityId entID = ptrGraphicNew->save();
                
                if (ptrData.isValid())
                {
                    BPDataUtil::bindEntityToData(entID, ptrData->getDataKey(), pProject);
                }
            }
        }
    }
}


// 新增的基于自定义四点平面创建六视图的函数  只用到三个点

void ToSixView::CreateSixView(int iType, const pset<BPEntityId> entitySet, const GePoint3d& p1, const GePoint3d& p2, const GePoint3d& p3, const GePoint3d& p4, bool Convert)
{
    if ((iType < 0) || (iType >= 6)) return;

    // 通过三点定义一个平面
    GePlane3d customPlane = GePlane3d::createByThreePoints(p1, p2, p3);

    // 计算平面的X轴和Y轴
    GeVec3d xAxis = GeVec3d::createByStartEnd(p1, p2);
    xAxis.normalize();  // 标准化X轴

    // Y轴通过X轴和法向量的叉积计算得到
    GeVec3d yAxis = customPlane.normal ^ xAxis;
    yAxis.normalize();  // 标准化Y轴

    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)	return;
    BPProjectP pProject = pProjectManager->getMainProject();
    if (pProject == nullptr)  return;
    PString sModelName = GetViewTypeName(iType);
    PBModelInfoPtr ptrNewModel = TodwgFun::CreateModel(sModelName);
    if (ptrNewModel.isNull()) return;
    BPModelPtr  pModel = pProject->getModelById(ptrNewModel->GetModelId());
    pModel->emptyContent();

    PString pstrClassName;
    for (auto entityId : entitySet)
    {
        BPEntityPtr EntPtr = pProject->getEntityById(entityId);
        EntPtr->getClassName(pstrClassName);
        if (pstrClassName == PBM_CLASS_LineRebar_W || pstrClassName == PBM_CLASS_HoopRein_W || pstrClassName == PBM_CLASS_PointRebar_W)
        {
            BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*EntPtr);
            GeCurveArrayPtr ptrCurve = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_None);
            GeTransform trans = ptrGraphic->getTransform();
            if ((!ptrGraphic.isValid()) || (ptrGraphic->isEmpty())) continue;
            for (auto iter = ptrGraphic->begin(); iter != ptrGraphic->end(); iter++)
            {
                auto eType = (*iter)->getType();
                if (eType == BPGraphics::Entry::Type::GeCurveArray)  //项目中常见的线、多段线、圆弧等
                {
                    p3d::GeCurveArrayP curves = (*iter)->getAsGeCurveArrayP();
                    for (auto curve : *curves)
                    {
                        IGeCurveBase::CurveBaseType cType = curve->getCurveBaseType();
                        if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Segment)
                        {
                            IGeCurveBasePtr ptrCurbase = curve;
                            if (ptrCurbase == nullptr) continue;
                            // ptrCurbase->setByTransform(trans);
                            GePoint3d pt_star, pt_end;
                            ptrCurbase->getStartEndPoint(pt_star, pt_end);
                            Point2d pt2d = Project(pt_star, p1, xAxis, yAxis);
                            pt_star = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            pt2d = Project(pt_end, p1, xAxis, yAxis);
                            pt_end = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            if (!Convert)
                            {
                                GeSegment3d segment = GeSegment3d::create(pt_star, pt_end);
                                IGeCurveBasePtr ptrCurbaseNew = IGeCurveBase::createSegment(segment);
                                ptrCurve->add(ptrCurbaseNew);
                            }
                            else
                            {
                                
                                BPModelLinePtr line = BPModelLine::create();
                                line->SetStartPoint(pt_star);
                                line->SetEndPoint(pt_end);
                                ::p3d::P3DStatus status = line->addToProject(*pProject, ptrNewModel->getModelId());
                            }
                        }
                        else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
                        {
                            IGeCurveBasePtr ptrCurbase = curve;
                            if (ptrCurbase == nullptr) continue;
                            // ptrCurbase->setByTransform(trans);
                            pvector<GePoint3d> const* vecLineStringPoints = curve->getLineStringCP();
                            if (vecLineStringPoints == NULL) continue;
                            int nPoints = vecLineStringPoints->size();
                            if (nPoints <= 0) continue;
                            pvector <GePoint3d> vctPoints;
                            for (int j = 0; j < nPoints; j++)
                            {
                                GePoint3d pt_star = vecLineStringPoints->at(j);
                                Point2d pt2d = Project(pt_star, p1, xAxis, yAxis);
                                pt_star = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                                vctPoints.push_back(pt_star);
                            }

                            if (vctPoints.size() > 0)
                            {
                                if (!Convert)
                                {
                                    if (vctPoints.size() == 2)
                                    {
                                        GeSegment3d segment = GeSegment3d::create(vctPoints.at(0), vctPoints.at(1));
                                        IGeCurveBasePtr ptrCurbaseNew = IGeCurveBase::createSegment(segment);
                                        ptrCurve->add(ptrCurbaseNew);
                                    }
                                    else
                                    {
                                        GeCurveArrayPtr ptrCurveArray = GeCurveArray::createLinestringArray(vctPoints, GeCurveArray::BOUNDARY_TYPE_None);
                                        ptrCurve->add(ptrCurveArray);
                                        GeCurveArrayPtr ptrTemptCurveVector = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_None);
                                        TodwgFun::getSinglePathFormCurveVector(*ptrTemptCurveVector, *ptrCurveArray);
                                        for (int i = 0; i < ptrTemptCurveVector->size(); i++)
                                        {
                                            ptrCurve->add(ptrTemptCurveVector->at(i));
                                        }
                                    }

                                }
                                else
                                {
                                    if (vctPoints.size() == 2)
                                    {
                                        BPModelLinePtr line = BPModelLine::create();
                                        line->SetStartPoint(vctPoints.at(0));
                                        line->SetEndPoint(vctPoints.at(1));
                                        ::p3d::P3DStatus status = line->addToProject(*pProject, ptrNewModel->getModelId());
                                    }
                                    else
                                    {
                                        BPPolylineEntityPtr pline = BPPolylineEntity::create();
                                        for (int j = 0; j < vctPoints.size(); j++) pline->addVertex(vctPoints.at(j));
                                        ::p3d::P3DStatus status = pline->addToProject(*pProject, ptrNewModel->getModelId());
                                    }
                                }
                            }
                        }
                        else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
                        {
                            GeEllipse3d arc;
                            curve->getEllipse(arc);
                            double radius = 0.0;
                            bool isCircle = arc.isCircle(radius);
                            GePoint3d startPoint = GePoint3d::create(0, 0, 0);
                            GePoint3d endPoint = GePoint3d::create(0, 0, 0);
                            arc.getStartEndPoints(startPoint, endPoint);
                            Point2d pt2d = Project(startPoint, p1, xAxis, yAxis);
                            startPoint = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            pt2d = Project(endPoint, p1, xAxis, yAxis);
                            endPoint = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            pt2d = Project(arc.getPointByProportPara(0.5), p1, xAxis, yAxis);
                            GePoint3d middlePoint = GePoint3d::create(pt2d.x, pt2d.y, 0.0);
                            if (!Convert)
                            {
                                // 检查三点是否能构成有效椭圆弧
                                GeVec3d startToEnd = GeVec3d::createByStartEnd(startPoint, endPoint);
                                GeVec3d startToMid = GeVec3d::createByStartEnd(startPoint, middlePoint);
                                // 如果三点共线，则创建线段而不是椭圆弧
                                if ((startToEnd ^ startToMid).magnitude() < 1e-10) 
                                {
                                    // 三点共线，创建线段
                                    GeSegment3d segment = GeSegment3d::create(startPoint, endPoint);
                                    IGeCurveBasePtr ptrCurbaseNew = IGeCurveBase::createSegment(segment);
                                    ptrCurve->add(ptrCurbaseNew);
                                }
                                else 
                                {
                                    // 三点不共线，尝试创建椭圆弧
                                    try {
                                        IGeCurveBasePtr ptrEllip = IGeCurveBase::createEllipse(GeEllipse3d::createByPointsOnEllipse(startPoint, middlePoint, endPoint));
                                        if (!ptrCurve.isNull()) ptrCurve->add(ptrEllip);
                                    }
                                    catch (...) 
                                    {
                                        // 如果创建椭圆弧失败，回退到创建线段
                                        GeSegment3d segment = GeSegment3d::create(startPoint, endPoint);
                                        IGeCurveBasePtr ptrCurbaseNew = IGeCurveBase::createSegment(segment);
                                        ptrCurve->add(ptrCurbaseNew);
                                    }
                                }
                            }
                            else
                            {
                                // 检查三点是否能构成有效椭圆弧
                                GeVec3d startToEnd = GeVec3d::createByStartEnd(startPoint, endPoint);
                                GeVec3d startToMid = GeVec3d::createByStartEnd(startPoint, middlePoint);
                                // 如果三点共线，则创建线段而不是椭圆弧
                                if ((startToEnd ^ startToMid).magnitude() < 1e-10) 
                                {
                                    // 三点共线，创建线段
                                    BPModelLinePtr line = BPModelLine::create();
                                    line->SetStartPoint(startPoint);
                                    line->SetEndPoint(endPoint);
                                    ::p3d::P3DStatus status = line->addToProject(*pProject, ptrNewModel->getModelId());
                                }
                                else 
                                {
                                    BPModelArc3dPtr pArc = BPModelArc3d::Create(startPoint, middlePoint, endPoint);
                                    if (pArc.isValid() && pArc->Length() != 0.0) 
                                    {
                                        ::p3d::P3DStatus status = pArc->addToProject(*pProject, ptrNewModel->getModelId());
                                    }
                                    else 
                                    {
                                        // 如果创建弧失败，回退到创建线段
                                        BPModelLinePtr line = BPModelLine::create();
                                        line->SetStartPoint(startPoint);
                                        line->SetEndPoint(endPoint);
                                        ::p3d::P3DStatus status = line->addToProject(*pProject, ptrNewModel->getModelId());
                                        
                                        
                                    }
                                }
                            }
                        }
                        else
                        {
                            BIMLog::BIMLogger::OutputLogInfo("未处理的类型<%d>", cType);
                        }
                    }
                }
            }
            if (!Convert)
            {
                BPGraphicsPtr ptrGraphicNew = pModel->createPhysicalGraphics();
                if (!ptrCurve.isNull()) ptrGraphicNew->addGeCurveArray(*ptrCurve);
                BPEntityId entID = ptrGraphicNew->save();
                BIMBase::Core::BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*EntPtr);
                if (ptrData.isValid())
                {
                    BPDataUtil::bindEntityToData(entID, ptrData->getDataKey(), pProject);
                }
            }
        }
    }
}

AutoDoRegisterFunctionsBegin

AutoDoRegisterFunctionsEnd