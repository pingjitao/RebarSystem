#pragma once
#include "pch.h"
#include "ToAnyView.h"
#include <BimLogger.h>
#include "adsarxfunc/ADSARXFUN.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"

//三点确定面，任意视角投影
ToAnyView::ToAnyView()
{

}

ToAnyView::~ToAnyView()
{


}
//
static IGeCurveBasePtr GetLine(const Line2d line)
{
    GePoint2d pt_star;
    pt_star.x = line.s.x;
    pt_star.y = line.s.y;
    GePoint2d pt_end;
    pt_end.x = line.e.x;
    pt_end.y = line.e.y;
    GeSegment3d seg = GeSegment3d::create(pt_star, pt_end);
    return IGeCurveBase::createSegment(seg);
  
}
static IGeCurveBasePtr GetLine(const GePoint3d pt_star, const GePoint3d pt_end)
{
    GeSegment3d curveSegment;
    curveSegment.setStartPoint(pt_star);
    curveSegment.setEndPoint(pt_end);
    return IGeCurveBase::createSegment(curveSegment);
}
// 4×4 列主阵 * 3D 点（w=1）
inline GePoint3d MultiplyMatrixPoint(const GeMatrix4d& m,const GePoint3d& p)
{
    double x = m.array4d[0][0] * p.x + m.array4d[0][1] * p.y + m.array4d[0][2] * p.z + m.array4d[0][3];
    double y = m.array4d[1][0] * p.x + m.array4d[1][1] * p.y + m.array4d[1][2] * p.z + m.array4d[1][3];
    double z = m.array4d[2][0] * p.x + m.array4d[2][1] * p.y + m.array4d[2][2] * p.z + m.array4d[2][3];
    return GePoint3d::create(x, y, z);
}
/*
ArbitraryView MakeArbitraryView(const GePoint3d& origin,const GePoint3d& ptX,const GePoint3d& ptY)
{
    // 1. 局部基向量
    GeVec3d vxRaw = GeVec3d::createByStartEnd(origin, ptX);  // 向量 origin→ptX
    vxRaw.normalize();                                       // 就地归一化
    GeVec3d vx = vxRaw;                                      // 单位向量

    GeVec3d vyRaw = GeVec3d::createByStartEnd(origin, ptY);   // origin→ptY
    GeVec3d vz = (vx ^ vyRaw);                              // 叉积
    vz.normalize();                                          // 单位化 z
    GeVec3d vy = (vz ^ vx);

    // 2. 构造 4×4 视图矩阵（列主序）
    GeMatrix4d mat;
    mat.array4d[0][0] = vx.x;  mat.array4d[0][1] = vy.x;  mat.array4d[0][2] = vz.x;  mat.array4d[0][3] = -origin.x;
    mat.array4d[1][0] = vx.y;  mat.array4d[1][1] = vy.y;  mat.array4d[1][2] = vz.y;  mat.array4d[1][3] = -origin.y;
    mat.array4d[2][0] = vx.z;  mat.array4d[2][1] = vy.z;  mat.array4d[2][2] = vz.z;  mat.array4d[2][3] = -origin.z;
    mat.array4d[3][0] = 0.0;   mat.array4d[3][1] = 0.0;   mat.array4d[3][2] = 0.0;   mat.array4d[3][3] = 1.0;

    return { mat };
}
ArbitraryView MakeArbitraryView(const GePoint3d& origin, const GePoint3d& ptX, const GePoint3d& ptY)
{
    // 1. 局部基向量
    GeVec3d vxRaw = GeVec3d::createByStartEnd(origin, ptX);
    vxRaw.normalize();
    GeVec3d vx = vxRaw;
    GeVec3d vyRaw = GeVec3d::createByStartEnd(origin, ptY);
    GeVec3d vz = vx ^ vyRaw;   
    vz.normalize();
    GeVec3d vy = (vz ^ vx);
    
    // 2. 构造 4×4 视图矩阵（列主序）
    GeMatrix4d mat;
    mat.array4d[0][0] = vx.x;  mat.array4d[0][1] = vy.x;  mat.array4d[0][2] = vz.x;  mat.array4d[0][3] = -origin.x;
    mat.array4d[1][0] = vx.y;  mat.array4d[1][1] = vy.y;  mat.array4d[1][2] = vz.y;  mat.array4d[1][3] = -origin.y;
    mat.array4d[2][0] = vx.z;  mat.array4d[2][1] = vy.z;  mat.array4d[2][2] = vz.z;  mat.array4d[2][3] = -origin.z;
    mat.array4d[3][0] = 0.0;   mat.array4d[3][1] = 0.0;   mat.array4d[3][2] = 0.0;   mat.array4d[3][3] = 1.0;
    mat.array4d[0][3] = -(vx.x * origin.x + vx.y * origin.y + vx.z * origin.z); mat.array4d[1][3] = -(vy.x * origin.x + vy.y * origin.y + vy.z * origin.z); mat.array4d[2][3] = -(vz.x * origin.x + vz.y * origin.y + vz.z * origin.z);mat.array4d[3][3] = 1.0;
    return { mat };
}

ArbitraryView MakeArbitraryView(const GePoint3d& origin, const GePoint3d& ptX, const GePoint3d& ptY)
{
    // 1. 先算局部基向量
    GeVec3d vx = GeVec3d::createByStartEnd(origin, ptX);
    vx.normalize();
    GeVec3d vyRaw = GeVec3d::createByStartEnd(origin, ptY);
    GeVec3d vz = (vyRaw ^ vx);  // 注意顺序：vy × vx 让 z 朝外
    vz.normalize();
    GeVec3d vy = (vz ^ vx);
    vy.normalize();
    // 2. 列主序 4×4：把“局部→世界”写成“世界→局部”
    GeMatrix4d mat;
    for (int i = 0; i < 3; ++i) {
        mat.array4d[i][0] = vx[i];   // 第 0 列：局部 X
        mat.array4d[i][1] = vy[i];   // 第 1 列：局部 Y
        mat.array4d[i][2] = vz[i];   // 第 2 列：局部 Z
        mat.array4d[i][3] = -(vx[i] * origin.x + vy[i] * origin.y + vz[i] * origin.z); // 平移
    }
    mat.array4d[3][0] = mat.array4d[3][1] = mat.array4d[3][2] = 0.0;
    mat.array4d[3][3] = 1.0;
    return { mat };
}
*/
ArbitraryView MakeArbitraryView(const GePoint3d& origin, const GePoint3d& ptX, const GePoint3d& ptY)
{
    // 1. 先算局部基向量
    GeVec3d vx = GeVec3d::createByStartEnd(origin, ptX);
    vx.normalize();
    GeVec3d vyRaw = GeVec3d::createByStartEnd(origin, ptY);
    GeVec3d vz = (vyRaw ^ vx);  // 注意顺序：vy × vx 让 z 朝外
    vz.normalize();
    GeVec3d vy = (vz ^ vx);
    vy.normalize();
    // 2. 列主序 4×4：把“局部→世界”写成“世界→局部”
    GeMatrix4d mat;
    for (int i = 0; i < 3; ++i) {
        mat.array4d[i][0] = vx[i];   // 第 0 列：局部 X
        mat.array4d[i][1] = vy[i];   // 第 1 列：局部 Y
        mat.array4d[i][2] = vz[i];   // 第 2 列：局部 Z
        mat.array4d[i][3] = -(vx[i] * origin.x + vy[i] * origin.y + vz[i] * origin.z); // 平移
    }
    mat.array4d[3][0] = mat.array4d[3][1] = mat.array4d[3][2] = 0.0;
    mat.array4d[3][3] = 1.0;
    return { mat };
}
static Point2d ProjectPoint(const GePoint3d& p, const ArbitraryView& av)
{
    GePoint3d pv = MultiplyMatrixPoint(av.worldToLocal, p);
    return Point2d(pv.x, pv.y);   // 平行投影直接取 x、y
}
/*
static Line2d Project(const IGeCurveBasePtr& curve3,const ArbitraryView& av)
{
    GePoint3d s3, e3;
    curve3->getStartEndPoint(s3, e3);

    Point2d s2 = ProjectPoint(s3, av);
    Point2d e2 = ProjectPoint(e3, av);

    
    // 保持 3D 长度
    double len3d = s3.distance(e3);
    double dx = e2.x - s2.x;
    double dy = e2.y - s2.y;
    double l2d = sqrt(dx * dx + dy * dy);
    if (l2d < 1e-9) { dx = 1.0; dy = 0.0; l2d = 1.0; }
    dx /= l2d; dy /= l2d;

    e2.x = s2.x + dx * len3d;
    e2.y = s2.y + dy * len3d;
    
    return Line2d(s2, e2);
}
*/

static Line2d Project(const IGeCurveBasePtr& curve3, const ArbitraryView& av)
{
    GePoint3d s3, e3;
    curve3->getStartEndPoint(s3, e3);

    Point2d s2 = ProjectPoint(s3, av);
    Point2d e2 = ProjectPoint(e3, av);

    // 1. 3D 方向向量
    GeVec3d dir3 = (e3 - s3);
    dir3.normalize();
    // 2. 投影到 2D 的方向分量（只取 x,y）
    double dx = dir3.x * av.worldToLocal.array4d[0][0] + dir3.y * av.worldToLocal.array4d[0][1] + dir3.z * av.worldToLocal.array4d[0][2];
    double dy = dir3.x * av.worldToLocal.array4d[1][0] + dir3.y * av.worldToLocal.array4d[1][1] + dir3.z * av.worldToLocal.array4d[1][2];

    double len3d = s3.distance(e3);
    e2.x = s2.x + dx * len3d;
    e2.y = s2.y + dy * len3d;

    return Line2d(s2, e2);
}

void ToAnyView::AnyView(GePoint3d pt1, GePoint3d pt2, GePoint3d pt3)
{
    ArbitraryView av = MakeArbitraryView(pt1,pt2,pt3);
  //  BIMLog::BIMLogger::OutputLogInfo("B origin<%f,%f,%f>ptX<%f,%f,%f>ptY<%f,%f,%f>", pt1.x, pt1.y, pt1.z, pt2.x, pt2.y, pt2.z, pt3.x, pt3.y, pt3.z);
   // for (int i = 0; i < 4; ++i)
   //     BIMLog::BIMLogger::OutputLogInfo("%f %f %f %f\n", av.worldToLocal.array4d[i][0], av.worldToLocal.array4d[i][1], av.worldToLocal.array4d[i][2], av.worldToLocal.array4d[i][3]);

    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)	return;
    BPProjectP pProject = pProjectManager->getMainProject();
    if (pProject == nullptr)  return;

    P3DStatus status;
    p3d::Utf8String sModelName("ToDwgModel剖面AA");
    P3DStringHelper::wCharToUtf8(sModelName, L"ToDwgModel剖面AA");

    p3d::platform::P3DModelType modelType = p3d::platform::P3DModelType::enPhysical;
    BIMBase::Core::ModelTreeItemInfo modelTreeItemInfo;
    BPModelPtr ptrNewModel = pProject->createNewModel(status, sModelName.c_str(), modelType, true, modelTreeItemInfo);
    if (ptrNewModel.isNull()) return;
    ptrNewModel->emptyContent();

    PString pstrClassName;
    pset<BPEntityId> entitySet;
    BPEntityUtil::getEntitiesOfModel(entitySet, *pProject, pProject->getActiveModel()->getModelId());
   
    for (auto entityId : entitySet)
    {
        BPEntityPtr EntPtr = pProject->getEntityById(entityId);
        EntPtr->getClassName(pstrClassName);
        if ((pstrClassName == L"TbdpRebar") || (pstrClassName == L"TbdpPointRebar"))
        {
            BPGraphicsPtr ptrGraphicAdd = ptrNewModel->createPhysicalGraphics();
            BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*EntPtr);
           // GeTransform trans = ptrGraphic->getTransform();
            if ((!ptrGraphic.isValid()) || (ptrGraphic->isEmpty())) continue;
            for (auto iter = ptrGraphic->begin(); iter != ptrGraphic->end(); iter++)
            {
                auto eType = (*iter)->getType();
                // BIMLog::BIMLogger::OutputLogInfo("Entity<%s>ptrGraphic count<%d> ptrGraphic type<%d>", BIMLog::BIMLogger::UnicoudeToUTF8(pstrClassName.c_str()), ptrGraphic->getSize(), eType);
                if (eType == BPGraphics::Entry::Type::GeCurveArray)  //条目类型是曲线、带曲线多边形、带洞多边形
                {
                    p3d::GeCurveArrayP curves = (*iter)->getAsGeCurveArrayP();
                    for (auto curve : *curves)
                    {
                        IGeCurveBase::CurveBaseType cType = curve->getCurveBaseType();
                       // BIMLog::BIMLogger::OutputLogInfo("Entity<%s>ptrGraphic count<%d> curves count<%d> ptrGraphic type<%d>curve type<%d>", BIMLog::BIMLogger::UnicoudeToUTF8(pstrClassName.c_str()), ptrGraphic->getSize(), curves->size(), eType, cType);
                        if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Segment)
                        {
                            IGeCurveBasePtr ptrCurbase = curve;
                            if (ptrCurbase != nullptr) continue;
                           // ptrCurbase->setByTransform(trans);
                            Line2d line = Project(ptrCurbase, av);
                            IGeCurveBasePtr addline = GetLine(line);
                            ptrGraphicAdd->addGeCurve(*addline);
                            
                        }
                        else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
                        {
                            pvector<GePoint3d> const* vecLineStringPoints = curve->getLineStringCP();
                            if (vecLineStringPoints == NULL) continue;
                            int nPoints = vecLineStringPoints->size();

                            if (nPoints <= 0) continue;
                            for (int j = 0; j < nPoints - 1; j++)
                            {
                                GeSegment3d curveSegment;
                                curve->getSegmentInLineString(curveSegment, j);
                                //BIMLog::BIMLogger::OutputLogInfo("nPoints<%d>getLength<%f>", nPoints, curveSegment.getLength());
                                if (curveSegment.getLength() < 0.001) continue;
                                GePoint3d pt_star, pt_end;
                                curveSegment.getStartAndEndPoints(pt_star, pt_end);
                               // BIMLog::BIMLogger::OutputLogInfo("A pt_star<%f,%f,%f> pt_end<%f,%f,%f>", pt_star.x, pt_star.y, pt_star.z, pt_end.x, pt_end.y, pt_end.z);
                                Line2d line = Project(IGeCurveBase::createSegment(curveSegment), av);
                                IGeCurveBasePtr addline = GetLine(line);
                                addline->getStartEndPoint(pt_star, pt_end);
                               // BIMLog::BIMLogger::OutputLogInfo("B pt_star<%f,%f,%f> pt_end<%f,%f,%f>", pt_star.x, pt_star.y, pt_star.z, pt_end.x, pt_end.y, pt_end.z);
                                 ptrGraphicAdd->addGeCurve(*addline);
                            }
                        }
                        else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
                        {
                            GeEllipse3d arc;
                            curve->getEllipse(arc);
                            double radius = 0.0;
                            if (!arc.isCircle(radius)) continue;
                            GePoint3d pt_star, pt_end, pt_center;
                            arc.getStartEndPoints(pt_star, pt_end);
                            
                            pt_center = arc.getPointByProportPara(0.5); 
                            pt_star = MultiplyMatrixPoint(av.worldToLocal, pt_star);
                            pt_end = MultiplyMatrixPoint(av.worldToLocal, pt_end);
                            pt_center = MultiplyMatrixPoint(av.worldToLocal, pt_center);
                            IGeCurveBasePtr ptrEllip = IGeCurveBase::createEllipse(GeEllipse3d::createByPointsOnEllipse(pt_star, pt_center, pt_end));
                            ptrGraphicAdd->addGeCurve(*ptrEllip);
                        }
                    }
                }
            }
            ptrGraphicAdd->finish();
            BPEntityId SLIDE = ptrGraphicAdd->save();
        }

    }

    PModelId ModelId = ptrNewModel->getModelId();
    CFrameWnd* pView = BIMBase::FrameWork::BPUIFrameWorkUtil::createView();
    if (pView == nullptr) return;
    int m_Num = BIMBase::FrameWork::BPUIFrameWorkUtil::getViewNumber(pView);
    Utf8String ModelName = ptrNewModel->getModelName();
    PString sname;
    P3DStringHelper::utf8ToWChar(sname, ModelName.c_str());
    CString caption = sname.c_str();
    BIMBase::FrameWork::BPUIFrameWorkUtil::setViewTitle(m_Num, caption);
    BPViewManager::getInstance().displayModelOnViewPort(ModelId, m_Num);  //创建的新model在view中显示
    BIMBase::Core::BPViewController::fitView(m_Num);  //充满显示活动视口
    BPViewManager::setAllow3DManipulations(m_Num, BPViewManager::BPRotateAxisOption::enRotateNone);  //不可以做任何3D旋转
}

AutoDoRegisterFunctionsBegin

AutoDoRegisterFunctionsEnd