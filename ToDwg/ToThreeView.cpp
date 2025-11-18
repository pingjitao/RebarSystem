#include "pch.h"
#include "ToThreeView.h"
#include <BimLogger.h>
#include "adsarxfunc/ADSARXFUN.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"
#include "RebarDim.h"
#include "TodwgFun.h"
//
/*
alphaDeg:投影方向与屏幕X轴夹角(°)   betaDeg:投影方向与屏幕Y轴夹角(°)
名称	           alphaDeg  	betaDeg  	效果
标准 Cavalier	    45°	      45°	无缩短，直观但略显“拉伸”               斜等轴测	“45° 斜角，无透视，长度不变”
Cabinet（常用）	    30°	      45°	深度方向长度 ×0.5，立体感好、不遮挡     斜二轴测	“30° 斜角，深度减半，常用施工图”
Isometric（轴测）	30°	      60°	等轴测，三轴比例相等，国标推荐           正等轴测	“30°/60°，三轴等长，立体感强”
*/
ToThreeView::ToThreeView()
{

}

ToThreeView::~ToThreeView()
{


}

GeMatrix4d ToThreeView::CreateAxisProjection(double alphaDeg, double betaDeg)
{
    const double pi = 3.14159265358979323846;
    double alpha = alphaDeg * pi / 180.0;
    double beta = betaDeg * pi / 180.0;

    // 轴测投影方向（单位向量）
    double dx = cos(alpha) * cos(beta);
    double dy = sin(alpha) * cos(beta);
    double dz = sin(beta);

    // 轴测投影矩阵（平行投影，列主序）
    GeMatrix4d m;
    m.array4d[0][0] = 1.0;  m.array4d[0][1] = 0.0;  m.array4d[0][2] = 0.0;  m.array4d[0][3] = 0.0;
    m.array4d[1][0] = 0.0;  m.array4d[1][1] = 1.0;  m.array4d[1][2] = 0.0;  m.array4d[1][3] = 0.0;
    m.array4d[2][0] = 0.0;  m.array4d[2][1] = 0.0;  m.array4d[2][2] = 0.0;  m.array4d[2][3] = 0.0;
    m.array4d[3][0] = 0.0;  m.array4d[3][1] = 0.0;  m.array4d[3][2] = 0.0;  m.array4d[3][3] = 1.0;

    // 把 Z 分量压到 0，X/Y 按方向拉伸
    m.array4d[0][0] = 1.0;           // X 不变
    m.array4d[1][0] = 0.0;
    m.array4d[2][0] = 0.0;

    m.array4d[0][1] = 0.0;
    m.array4d[1][1] = 1.0;           // Y 不变
    m.array4d[2][1] = 0.0;

    m.array4d[0][2] = -dx;           // X 受 Z 影响
    m.array4d[1][2] = -dy;           // Y 受 Z 影响
    m.array4d[2][2] = 0.0;           // Z 被压扁
    return m;
}



GeMatrix4d ToThreeView::GetPresetAxis(AxisType type)
{
    switch (type)
    {
    case Cavalier:  return CreateAxisProjection(45.0, 45.0);
    case Cabinet:   return CreateAxisProjection(30.0, 45.0);
    case Isometric: return CreateAxisProjection(30.0, 60.0);
    default:        return CreateAxisProjection(30.0, 45.0);
    }
}
// 4×4 列主阵 * 3D 点（w=1）
GePoint3d ToThreeView::MultiplyMatrixPoint(const GeMatrix4d& m, const GePoint3d& p)
{
    double x = m.array4d[0][0] * p.x + m.array4d[0][1] * p.y + m.array4d[0][2] * p.z + m.array4d[0][3];
    double y = m.array4d[1][0] * p.x + m.array4d[1][1] * p.y + m.array4d[1][2] * p.z + m.array4d[1][3];
    double z = m.array4d[2][0] * p.x + m.array4d[2][1] * p.y + m.array4d[2][2] * p.z + m.array4d[2][3];
    return GePoint3d::create(x, y, z);
}



// 投影函数 // 轴测 2D
IGeCurveBasePtr ToThreeView::ProjectLine(const IGeCurveBasePtr& c3, const GeMatrix4d& m)
{
    GePoint3d s3, e3;
    c3->getStartEndPoint(s3, e3);

    GePoint3d pt_star = MultiplyMatrixPoint(m, s3);
    GePoint3d pt_end = MultiplyMatrixPoint(m, e3);

    GeSegment3d seg = GeSegment3d::create(pt_star, pt_end);
    return IGeCurveBase::createSegment(seg);
}
WCharCP ToThreeView::GetAxisTypeName(int iType)
{
    const WCharCP arrAxisType[3] = { L"NineView_Cavalier", L"NineView_Cabinet", L"NineView_Isometric" };
    if ((iType < 0) || (iType >= 3)) return L"";
    return arrAxisType[iType];
}
WCharCP ToThreeView::GetAxisTypeCaption(int iType)
{
    const WCharCP arrAxisType[3] = { L"斜等轴测", L"斜二轴测", L"正等轴测" };
    if ((iType < 0) || (iType >= 3)) return L"";
    return arrAxisType[iType];
}

void ToThreeView::CreateThreeView(int iType, const pset<BPEntityId> entitySet, bool Convert)
{
    if ((iType < 0) || (iType >= 3)) return;
    AxisType vt = static_cast<AxisType>(iType);
    GeMatrix4d axisMat = GetPresetAxis(vt);   // 或动态 α,β
    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)	return;
    BPProjectP pProject = pProjectManager->getMainProject();
    if (pProject == nullptr)  return;
    PString sModelName = GetAxisTypeName(iType);
    PBModelInfoPtr ptrNewModel = TodwgFun::CreateModel(sModelName);
    if (ptrNewModel.isNull()) return;
    pProject->getModelById(ptrNewModel->GetModelId())->emptyContent();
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
                if (eType == BPGraphics::Entry::Type::GeCurveArray)  //条目类型是曲线、带曲线多边形、带洞多边形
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
                            IGeCurveBasePtr addline = ProjectLine(ptrCurbase, axisMat);
                            GePoint3d pt_star, pt_end;
                            addline->getStartEndPoint(pt_star, pt_end);
                            BPModelLinePtr line = BPModelLine::create();
                            line->SetStartPoint(pt_star);
                            line->SetEndPoint(pt_end);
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
                                ::p3d::P3DStatus status = line->addToProject(*pProject, pModel->getModelId());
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
                                pt_star = MultiplyMatrixPoint(axisMat, pt_star);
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
                                        ::p3d::P3DStatus status = line->addToProject(*pProject, pModel->getModelId());
                                    }
                                    else
                                    {
                                        BPPolylineEntityPtr pline = BPPolylineEntity::create();
                                        for (int j = 0; j < vctPoints.size(); j++) pline->addVertex(vctPoints.at(j));
                                        ::p3d::P3DStatus status = pline->addToProject(*pProject, pModel->getModelId());
                                    }
                                }
                            }
                        }
                        else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
                        {
                            GeEllipse3d arc;
                            curve->getEllipse(arc);
                            double radius = 0.0;
                            if (!arc.isCircle(radius)) continue;
                            GePoint3d startPoint = GePoint3d::create(0, 0, 0);
                            GePoint3d endPoint = GePoint3d::create(0, 0, 0);
                            arc.getStartEndPoints(startPoint, endPoint);
                            startPoint = MultiplyMatrixPoint(axisMat, startPoint);
                            endPoint = MultiplyMatrixPoint(axisMat, endPoint);
                            GePoint3d middlePoint = arc.getPointByProportPara(0.5);
                            middlePoint = MultiplyMatrixPoint(axisMat, middlePoint);
                            //BPModelArc3dPtr pArc = BPModelArc3d::Create(startPoint, middlePoint, endPoint);
                           // if (pArc->Length() == 0.0) continue;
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
                                    ::p3d::P3DStatus status = line->addToProject(*pProject, pModel->getModelId());
                                }
                                else
                                {
                                    BPModelArc3dPtr pArc = BPModelArc3d::Create(startPoint, middlePoint, endPoint);
                                    if (pArc.isValid() && pArc->Length() != 0.0)
                                    {
                                        ::p3d::P3DStatus status = pArc->addToProject(*pProject, pModel->getModelId());
                                    }
                                    else
                                    {
                                        // 如果创建弧失败，回退到创建线段
                                        BPModelLinePtr line = BPModelLine::create();
                                        line->SetStartPoint(startPoint);
                                        line->SetEndPoint(endPoint);
                                        ::p3d::P3DStatus status = line->addToProject(*pProject, pModel->getModelId());
                                    }
                                }
                            }
                        }
                        else
                        {
                            BIMLog::BIMLogger::OutputLogInfo("未处理的几何数据<%d>", cType);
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
//BPToolsManager::registerFun(_T("ThreeView"), &ToThreeView::ThreeView);

AutoDoRegisterFunctionsEnd