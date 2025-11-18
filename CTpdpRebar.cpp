#include "pch.h"
#include "CTpdpRebar.h"
#include "ReinDataFun.h"
#include "adsarxfunc/ADSARXFUN.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"
#include  "TBDP/Core/TbdpAlgorithm/TbLineString.h"
#include "adsarxfunc/ADSARXFUN.h"
#include "TbLineString.h"
#include "RebarSystemExport.h"
#include "ReinDataFun.h"
using namespace Tbdp;
using namespace ReinDataFun;
using namespace TbdpAlgorithm;

void testShow_ModleId_entId()
{

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	//得到拾取的实体指针
	BPEntityPtr ptrEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (ptrEntity.isNull())
		return;

	CString str;
	str.Format(_T("当前线的ID为：%d"), ptrEntity->getEntityId().getValue());//pbLine.getLineId());
	AfxMessageBox(str);

	//获取当模型id
	PModelId curModelId = pProject->getActiveModel()->getModelId();
	CString str2;
	str2.Format(_T("模型ID为： % d"), curModelId);//pbLine.getLineId());
	AfxMessageBox(str2);

}
const char* SerializeReinGroupData(const vector<BPEntityId> entityIdSet)
{
	p3d::Json::Value json;
	p3d::Json::Value entities;
	for (auto& id : entityIdSet)
	{
		p3d::Json::Value item;
		item["EntBodyPtrId"] = id.m_entityId;
		item["ModelId"] = id.m_modelId.m_id;
		entities.append(item);
	}
	json["Entities"] = entities;
	std::string jsonStr = json.toStyledString().c_str(); // 延长生命周期至函数结束
	char* buffer = new char[jsonStr.size() + 1]; // 堆内存分配
	strcpy_s(buffer, jsonStr.size() + 1, jsonStr.c_str());
	return buffer; // 返回堆地址
}
bool _API_ToCnet_FaceOffsetCuttingCreation(double dOffset)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return false;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return false;

	double point1[3];
	getPoint(nullptr, "", point1);
	GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

	int nStatus;
	PString psInfo;
	BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (NULL == vp)
		return false;

	BPPickDataPtr path = BPEntityLocateManager::getInstance().
		doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
	if (path == NULL)
	{
		AfxMessageBox(L"请拾取有效的平面！");
		return false;
	}
	TbdpRebarFace tempFace;
	GePlane3d tempPlane;
	GeCurveArrayPtr tempCurveArray = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
	//BPViewportP Viewport;
	BIMBase::Core::BPEntityP  pSelEnt = path->GetHeadElem();
	if (pSelEnt == nullptr)
		return false;
	BPGeomDetail datai = path->getGeomDetailCR();
	BPPickGeomType eTypePick = datai.getGeomType();
	if (eTypePick == BPPickGeomType::enSurface)
	{
		IGeometryCP ptrGeo = datai.getSurfaceGeometry();
		if (ptrGeo == NULL || !ptrGeo->isValidGeom())
			return false;
		IGeometry::GeometryType eTypeGeo = ptrGeo->getGeometryType();
		if (eTypeGeo == IGeometry::GeometryType::SolidBase)
			return false;
		else if (eTypeGeo == IGeometry::GeometryType::CurveArray)
		{
			if (ptrGeo->getAsGeCurveArray() != NULL)
			{
				IGeCurveBase::CurveBaseType curType = ptrGeo->getAsGeCurveArray()->at(0)->getCurveBaseType();
				tempFace.m_nFaceOutLineType = curType;

				if (curType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
				{
					tempFace.m_nFaceOutLineType = IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString;
					double length;
					GePoint3d centroid;
					ptrGeo->getAsGeCurveArray()->at(0)->getLengthAndCentroid(length, centroid);
					double dcTc = centroid.distance(tempPlane.origin);
					GeMatrix4d TransForm = datai.getTransform();
					TransForm.multiplyAndRenormalize(centroid, centroid);
					tempFace.m_ptOrigin = centroid;
					GeVec3d vec_coreTOcenter = GeVec3d::createByStartEnd(centroid, tempPlane.origin);
					pvector<GePoint3d> const* TempvecLineStringPoints = ptrGeo->getAsGeCurveArray()->at(0)->getLineStringCP();
					GePoint3d ptTemp;


					for (auto iter : *TempvecLineStringPoints)
					{
						ptTemp = iter;
						TransForm.multiplyAndRenormalize(ptTemp, iter);
						tempFace.m_vecPtFaceOutLine.push_back(ptTemp);
					}
					//tempFace.m_vecPtFaceOutLine.push_back(GePoint3d::create(iter.x + vec_coreTOcenter.x, iter.y + vec_coreTOcenter.y, iter.z + vec_coreTOcenter.z));
				}
				else if (curType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
				{
					GeEllipse3d arc = *ptrGeo->getAsGeCurveArray()->at(0)->getEllipseCP();
					if (!arc.isCircle())
						return false;
					GePoint3d ptVector0 = GePoint3d::create(arc.center.x + arc.vector0.x, arc.center.y + arc.vector0.y, arc.center.z + arc.vector0.z);
					GePoint3d ptVector90 = GePoint3d::create(arc.center.x + arc.vector90.x, arc.center.y + arc.vector90.y, arc.center.z + arc.vector90.z);
					double dRadius = ptVector0.distance(arc.center);
					GePoint3d ptCenter = GePoint3d::create(tempPlane.origin.x + 0.5 * dRadius, tempPlane.origin.y - 0.5 * dRadius, tempPlane.origin.z);
					GePoint3d ptTemp = GePoint3d::create(dRadius, 0, 0);
					tempFace.m_vecPtFaceOutLine.push_back(ptCenter);
					tempFace.m_vecPtFaceOutLine.push_back(ptTemp);

					CString strPos;
					strPos.Format(_T("%lf"), tempPlane.origin.x);
					strPos.Format(_T("%lf"), tempPlane.origin.y);
					strPos.Format(_T("%lf"), tempPlane.origin.z);
					strPos.Format(_T("%lf"), ptVector0.distance(arc.center));
				}
			}

		}
		else if (eTypeGeo == IGeometry::GeometryType::Polyface)//Polyface等构力回复
		{
			if (ptrGeo->getAsPolyfaceHeader() != NULL)
			{
				tempFace.m_VecNormal = GePoint3d::create(tempPlane.normal.x, tempPlane.normal.y, tempPlane.normal.z);
				size_t nOpen = 0;
				size_t nClose = 0;
				GeCurveArrayPtr ptrCurAry = ptrGeo->getAsPolyfaceHeader()->getBoundaryStrings(nOpen, nClose);
				IGeCurveBase::CurveBaseType PolyfaceCurType = ptrCurAry->at(0)->getCurveBaseType();
				if (PolyfaceCurType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
				{
					tempFace.m_nFaceOutLineType = IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString;
					TemplateVectorGePoint3dR vecPts = ptrGeo->getAsPolyfaceHeader()->getPointR();
					for (auto iter : vecPts)
					{
						CString str_x, str_y, str_z;
						str_x.Format(_T("%lf"), iter.x);
						str_y.Format(_T("%lf"), iter.y);
						str_z.Format(_T("%lf"), iter.z);
						tempFace.m_vecPtFaceOutLine.push_back(iter);
					}
				}
				else if (PolyfaceCurType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
					return true;
			}
		}
	}

	if (tempFace.m_vecPtFaceOutLine.size() != 0)
	{
		tempPlane = GePlane3d::createByThreePoints(tempFace.m_vecPtFaceOutLine[0], tempFace.m_vecPtFaceOutLine[1], tempFace.m_vecPtFaceOutLine[2]);
		GeVec3d vecFaceDir = tempPlane.normal;
		vecFaceDir.normalize();
		tempFace.m_VecNormal = GePoint3d::create(vecFaceDir.x, vecFaceDir.y, vecFaceDir.z);
		//tempFace.m_ptOrigin = tempPlane.origin;
		tempFace.m_dOffset = dOffset;
		if (tempFace.addToProject(*pProject, vp->getTargetModel()->getModelId()) != SUCCESS)
			AfxMessageBox(L"Add to project failed");
	}
}

const char* _API_ToCnet_CreateFaceBy3Pt(int ReinBodyId, Point3D point1, Point3D point2, Point3D point3, int ModelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;
	// 第一个点的转换
	GePoint3d n_point1;
	n_point1.x = point1.x;
	n_point1.y = point1.y;
	n_point1.z = point1.z;

	// 第二个点的转换
	GePoint3d n_point2;
	n_point2.x = point2.x;
	n_point2.y = point2.y;
	n_point2.z = point2.z;

	// 第三个点的转换
	GePoint3d n_point3;
	n_point3.x = point3.x;
	n_point3.y = point3.y;
	n_point3.z = point3.z;
	BPEntityId  EntID(ModelId, ReinBodyId);
	BPEntityPtr ReinBody = project->getEntityById(EntID);

	CString str2;
	str2.Format(_T("实体ID为： % d"), EntID);//pbLine.getLineId());

	if (!ReinBody.isValid())
		return  nullptr;

	BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*ReinBody);
	p3d::pvector<p3d::PolyfaceHandlePtr> meshData;
	if (!SolidCore::BPMeshMeans::convertToMesh(meshData, ReinBodyGraphic))
		return nullptr;
	TbdpRebarFace tempFace;
	p3d::GeCurveArrayPtr profiles;
	p3d::GeCurveArrayPtr TempProfiles;
	pvector<GePoint3d> vecLineStringPoints;
	GePlane3d plane = GePlane3d::createByThreePoints(n_point1, n_point2, n_point3);
	pvector<GeCurveArrayPtr> intersections;
	P3DStatus   stu_Intersection = p3d::platform::P3DMeshSolidMeans::getIntersectionsOfPlaneAndPolyfaces(intersections, plane.origin, plane.normal, meshData);
	if (stu_Intersection != SUCCESS)
		return false;
	for (auto iter_Curarr : intersections)
		ReinDataFun::getPointFromCurveArray(*TempProfiles, *iter_Curarr, vecLineStringPoints);
	tempFace.m_nFaceOutLineType = IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString;
	plane.approximatePlaneByPoints(vecLineStringPoints);
	tempFace.m_VecNormal = plane.normal;
	tempFace.m_ptOrigin = plane.origin;
	for (auto iter_pt : vecLineStringPoints)
		tempFace.m_vecPtFaceOutLine.push_back(iter_pt);
	if (tempFace.m_vecPtFaceOutLine.size() < 3)
	{
		AfxMessageBox(L"三点剖切失败！");
		return nullptr;
	}
	if (tempFace.addToProject(*project, ModelId) != SUCCESS)
	{
		AfxMessageBox(L"Add to paoject failed");
		return nullptr;
	}

	std::vector<BPEntityId> _entityIdvec;
	std::set<BPEntityId> entityIdSet;
	const char* entyjson = nullptr;

	BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempFace.getDataKey(), project);
	if (entityIdSet.size() == 1)
	{
		for (auto iterEntityID : entityIdSet)
			_entityIdvec.push_back(iterEntityID);

	}
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreateRein(int reinFaceId, Point3D ptStart, Point3D  ptEnd, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	// 第一个点的转换
	GePoint3d n_point1;
	n_point1.x = ptStart.x;
	n_point1.y = ptStart.y;
	n_point1.z = ptStart.z;

	// 第二个点的转换
	GePoint3d n_point2;
	n_point2.x = ptEnd.x;
	n_point2.y = ptEnd.y;
	n_point2.z = ptEnd.z;

	if (n_point1.distance(n_point2) < 1e-5)
		return false;
	TbdpLineRebar tempRebarp;
	tempRebarp.m_nFaceID = reinFaceId;
	tempRebarp.m_ptStart = n_point1;
	tempRebarp.m_ptEnd = n_point2;

 	if (tempRebarp.addToProject(*project, modelId) != SUCCESS)
	{
		AfxMessageBox(L"Add to paoject failed");
		return false;
	}
	const char* entyjson = nullptr;
	std::set<BPEntityId> entityIdSet;
	std::vector<BPEntityId> _entityIdvec;
	BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempRebarp.getDataKey(), project);
	if (entityIdSet.size() == 1)
	{
		for (auto iterEntityID : entityIdSet)
			_entityIdvec.push_back(iterEntityID);
	}
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreateLayoutRebarGroup2PlaneByFixOffset(int reinFaceId, int reinId, Point3D Start, Point3D End, double dFaceOffset, double dOffsetDis, double dStartOffset, double dEndtOffset, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	// 第一个点的转换
	GePoint3d ptStart;
	ptStart.x = Start.x;
	ptStart.y = Start.y;
	ptStart.z = Start.z;

	// 第二个点的转换
	GePoint3d ptEnd;
	ptEnd.x = End.x;
	ptEnd.y = End.y;
	ptEnd.z = End.z;

	BPEntityId  FaceID(modelId, reinFaceId);
	BPEntityPtr FaceBody = project->getEntityById(FaceID);
	BPDataPtr facedata = BPDataUtil::getDataOnEntity(*FaceBody);
	TbdpRebarFace reinFace;
	reinFace.initFromData(*facedata);

	BPEntityId  EntID(modelId, reinId);
	BPEntityPtr bpentBody = project->getEntityById(EntID);
	BPDataPtr entdata = BPDataUtil::getDataOnEntity(*bpentBody);
	TbdpLineRebar rein;
	rein.initFromData(*entdata);

	if (dOffsetDis <= 0.001 || ptStart.distance(ptEnd) <= dOffsetDis || !reinFace.isValidDataKey() || !rein.isValidDataKey())
		return nullptr;

	GeSegment3d seg, segRein;
	seg.setStartPoint(ptStart);
	seg.setEndPoint(ptEnd);
	segRein.setStartPoint(rein.m_ptStart);
	segRein.setEndPoint(rein.m_ptEnd);

	GePoint3d ptTemp;
	double closestParam;
	segRein.projectPointToSegment(ptTemp, closestParam, seg.point[0]);
	double dPtToReinLength = ptTemp.distance(seg.point[0]);
	double dVecLength = seg.point[0].distance(seg.point[1]);
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(seg.point[0], seg.point[1]);
	int nIdex = 0;
	vector<GePoint3d> vecPtFaceOutLine;
	for (auto iter_pt : reinFace.m_vecPtFaceOutLine)
		vecPtFaceOutLine.push_back(GePoint3d::create(
			iter_pt.x + reinFace.m_VecNormal.x * reinFace.m_dOffset,
			iter_pt.y + reinFace.m_VecNormal.y * reinFace.m_dOffset,
			iter_pt.z + reinFace.m_VecNormal.z * reinFace.m_dOffset));

	std::vector<BPEntityId> _entityIdvec;
	for (int i = 0; dPtToReinLength + dOffsetDis * i < dVecLength; i++)
	{
		TbdpLineRebar pbRein;
		pbRein.initFromData(*rein.getData(*project));
		pbRein.m_ptStart = GePoint3d::create(
			rein.m_ptStart.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.z + vecSE.z * (dFaceOffset + dOffsetDis * i));
		pbRein.m_ptEnd = GePoint3d::create(
			rein.m_ptEnd.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.z + vecSE.z * (dFaceOffset + dOffsetDis * i));

		GeSegment3d segTempRein = GeSegment3d::create(pbRein.m_ptStart, pbRein.m_ptEnd);
		for (int i = 0; i < vecPtFaceOutLine.size(); ++i)
		{
			GePoint3d pt1 = vecPtFaceOutLine[i];
			GePoint3d pt2 = vecPtFaceOutLine[(i + 1) % vecPtFaceOutLine.size()];

			GeSegment3d segFace = GeSegment3d::create(pt1, pt2);
			GePoint3d ptRein, ptFace;
			double dRein, dFace;
			bool dget = GeSegment3d::getIntersectPointOfTwoSegments(dRein, dFace, ptRein, ptFace, segTempRein, segFace);
			if (dget && dRein >= 0 && dRein <= 1 && dFace >= 0 && dFace <= 1)
			{
				if (nIdex == 0)
					pbRein.m_ptStart = ptRein;
				else if (nIdex == 1)
					pbRein.m_ptEnd = ptRein;

				nIdex++;
				if (nIdex >= 2)
					break;
			}
		}
		if (nIdex >= 2)
		{
			double dStarrtLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dEndtOffset;
			double dEndLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dStartOffset;
			GePoint3d ptMId = GePoint3d::create(
				(pbRein.m_ptStart.x + pbRein.m_ptEnd.x) / 2,
				(pbRein.m_ptStart.y + pbRein.m_ptEnd.y) / 2,
				(pbRein.m_ptStart.z + pbRein.m_ptEnd.z) / 2);
			GeVec3d  vecMS = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptStart);
			GeVec3d  vecME = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptEnd);
			pbRein.m_ptStart = GePoint3d::create(
				ptMId.x + dStarrtLength * vecMS.x,
				ptMId.y + dStarrtLength * vecMS.y,
				ptMId.z + dStarrtLength * vecMS.z);
			pbRein.m_ptEnd = GePoint3d::create(
				ptMId.x + dEndLength * vecME.x,
				ptMId.y + dEndLength * vecME.y,
				ptMId.z + dEndLength * vecME.z);
			pbRein.addToProject(*project, modelId);

			std::set<BPEntityId> entityIdSet;
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbRein.getDataKey(), project);
			if (entityIdSet.size() == 1)
			{
				for (auto iterEntityID : entityIdSet)
					_entityIdvec.push_back(iterEntityID);
			}
		}
		nIdex = 0;
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreateLayoutRebarGroup2PlaneByReinNum(int reinFaceId, int reinId, Point3D Start, Point3D End, double dFaceOffset, int nReinNum, double dStartOffset, double dEndtOffset, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	// 第一个点的转换
	GePoint3d ptStart;
	ptStart.x = Start.x;
	ptStart.y = Start.y;
	ptStart.z = Start.z;

	// 第二个点的转换
	GePoint3d ptEnd;
	ptEnd.x = End.x;
	ptEnd.y = End.y;
	ptEnd.z = End.z;

	BPEntityId  FaceID(modelId, reinFaceId);
	BPEntityPtr FaceBody = project->getEntityById(FaceID);
	BPDataPtr facedata = BPDataUtil::getDataOnEntity(*FaceBody);
	TbdpRebarFace reinFace;
	reinFace.initFromData(*facedata);

	BPEntityId  EntID(modelId, reinId);
	BPEntityPtr bpentBody = project->getEntityById(EntID);
	BPDataPtr entdata = BPDataUtil::getDataOnEntity(*bpentBody);
	TbdpLineRebar rein;
	rein.initFromData(*entdata);


	GeSegment3d seg, segRein;
	seg.setStartPoint(ptStart);
	seg.setEndPoint(ptEnd);
	segRein.setStartPoint(rein.m_ptStart);
	segRein.setEndPoint(rein.m_ptEnd);
	GePoint3d ptTemp;
	double closestParam;
	segRein.projectPointToSegment(ptTemp, closestParam, seg.point[0]);
	double dPtToReinLength = ptTemp.distance(seg.point[0]);
	double dVecLength = seg.point[0].distance(seg.point[1]);
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(seg.point[0], seg.point[1]);
	int nIdex = 0;
	vector<GePoint3d> vecPtFaceOutLine;
	for (auto iter_pt : reinFace.m_vecPtFaceOutLine)
		vecPtFaceOutLine.push_back(GePoint3d::create(
			iter_pt.x + reinFace.m_VecNormal.x * reinFace.m_dOffset,
			iter_pt.y + reinFace.m_VecNormal.y * reinFace.m_dOffset,
			iter_pt.z + reinFace.m_VecNormal.z * reinFace.m_dOffset));
	double dOffsetDis = (dVecLength - dFaceOffset) / nReinNum - 1;
	std::vector<BPEntityId> _entityIdvec;
	for (int i = 0; i < nReinNum; i++)
	{
		TbdpLineRebar pbRein;
		pbRein.initFromData(*rein.getData(*project));
		pbRein.m_ptStart = GePoint3d::create(
			rein.m_ptStart.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.z + vecSE.z * (dFaceOffset + dOffsetDis * i));
		pbRein.m_ptEnd = GePoint3d::create(
			rein.m_ptEnd.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.z + vecSE.z * (dFaceOffset + dOffsetDis * i));


		GeSegment3d segTempRein = GeSegment3d::create(pbRein.m_ptStart, pbRein.m_ptEnd);
		for (int i = 0; i < vecPtFaceOutLine.size(); ++i)
		{
			GePoint3d pt1 = vecPtFaceOutLine[i];
			GePoint3d pt2 = vecPtFaceOutLine[(i + 1) % vecPtFaceOutLine.size()];

			GeSegment3d segFace = GeSegment3d::create(pt1, pt2);
			GePoint3d ptRein, ptFace;
			double dRein, dFace;
			bool dget = GeSegment3d::getIntersectPointOfTwoSegments(dRein, dFace, ptRein, ptFace, segTempRein, segFace);
			if (dget && dRein >= 0 && dRein <= 1 && dFace >= 0 && dFace <= 1)
			{
				if (nIdex == 0)
					pbRein.m_ptStart = ptRein;
				else if (nIdex == 1)
					pbRein.m_ptEnd = ptRein;

				nIdex++;
				if (nIdex >= 2)
					break;
			}
		}
		if (nIdex >= 2)
		{
			double dStarrtLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dEndtOffset;
			double dEndLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dStartOffset;
			GePoint3d ptMId = GePoint3d::create(
				(pbRein.m_ptStart.x + pbRein.m_ptEnd.x) / 2,
				(pbRein.m_ptStart.y + pbRein.m_ptEnd.y) / 2,
				(pbRein.m_ptStart.z + pbRein.m_ptEnd.z) / 2);
			GeVec3d  vecMS = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptStart);
			GeVec3d  vecME = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptEnd);
			pbRein.m_ptStart = GePoint3d::create(
				ptMId.x + dStarrtLength * vecMS.x,
				ptMId.y + dStarrtLength * vecMS.y,
				ptMId.z + dStarrtLength * vecMS.z);
			pbRein.m_ptEnd = GePoint3d::create(
				ptMId.x + dEndLength * vecME.x,
				ptMId.y + dEndLength * vecME.y,
				ptMId.z + dEndLength * vecME.z);
			pbRein.addToProject(*project, modelId);
			std::set<BPEntityId> entityIdSet;
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbRein.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
			if (entityIdSet.size() == 1)
				for (auto iterEntityID : entityIdSet)
					_entityIdvec.push_back(iterEntityID);
		}
		nIdex = 0;
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreateLayoutRebarGroup2PlaneByPreciseOffset(int reinFaceId, int reinId, Point3D Start, Point3D End,
	double dFaceOffset, double _dOffsetDis, int  _nReinNum, double dStartOffset, double dEndtOffset, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	// 第一个点的转换
	GePoint3d ptStart;
	ptStart.x = Start.x;
	ptStart.y = Start.y;
	ptStart.z = Start.z;

	// 第二个点的转换
	GePoint3d ptEnd;
	ptEnd.x = End.x;
	ptEnd.y = End.y;
	ptEnd.z = End.z;

	BPEntityId  FaceID(modelId, reinFaceId);
	BPEntityPtr FaceBody = project->getEntityById(FaceID);
	BPDataPtr facedata = BPDataUtil::getDataOnEntity(*FaceBody);
	TbdpRebarFace reinFace;
	reinFace.initFromData(*facedata);

	BPEntityId  EntID(modelId, reinId);
	BPEntityPtr bpentBody = project->getEntityById(EntID);
	BPDataPtr entdata = BPDataUtil::getDataOnEntity(*bpentBody);
	TbdpLineRebar rein;
	rein.initFromData(*entdata);

	double dOffsetDis = _dOffsetDis;
	int nReinNum = _nReinNum;


	GeSegment3d seg, segRein;
	seg.setStartPoint(ptStart);
	seg.setEndPoint(ptEnd);
	segRein.setStartPoint(rein.m_ptStart);
	segRein.setEndPoint(rein.m_ptEnd);
	GePoint3d ptTemp;
	double closestParam;
	segRein.projectPointToSegment(ptTemp, closestParam, seg.point[0]);
	double dPtToReinLength = ptTemp.distance(seg.point[0]);
	double dVecLength = seg.point[0].distance(seg.point[1]);

	if (dOffsetDis * nReinNum + dFaceOffset > dVecLength)
	{
		AfxMessageBox(L"当前参数已超过钢筋布置范围，请重新输入参数");
		return nullptr;
	}
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(seg.point[0], seg.point[1]);
	int nIdex = 0;
	vector<GePoint3d> vecPtFaceOutLine;
	for (auto iter_pt : reinFace.m_vecPtFaceOutLine)
		vecPtFaceOutLine.push_back(GePoint3d::create(
			iter_pt.x + reinFace.m_VecNormal.x * reinFace.m_dOffset,
			iter_pt.y + reinFace.m_VecNormal.y * reinFace.m_dOffset,
			iter_pt.z + reinFace.m_VecNormal.z * reinFace.m_dOffset));

	std::vector<BPEntityId> _entityIdvec;
	for (int i = 0; i < nReinNum; i++)
	{
		TbdpLineRebar pbRein;
		pbRein.initFromData(*rein.getData(*project));
		pbRein.m_ptStart = GePoint3d::create(
			rein.m_ptStart.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptStart.z + vecSE.z * (dFaceOffset + dOffsetDis * i));
		pbRein.m_ptEnd = GePoint3d::create(
			rein.m_ptEnd.x + vecSE.x * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.y + vecSE.y * (dFaceOffset + dOffsetDis * i),
			rein.m_ptEnd.z + vecSE.z * (dFaceOffset + dOffsetDis * i));

		GeSegment3d segTempRein = GeSegment3d::create(pbRein.m_ptStart, pbRein.m_ptEnd);
		for (int i = 0; i < vecPtFaceOutLine.size(); ++i)
		{
			GePoint3d pt1 = vecPtFaceOutLine[i];
			GePoint3d pt2 = vecPtFaceOutLine[(i + 1) % vecPtFaceOutLine.size()];

			GeSegment3d segFace = GeSegment3d::create(pt1, pt2);
			GePoint3d ptRein, ptFace;
			double dRein, dFace;
			bool dget = GeSegment3d::getIntersectPointOfTwoSegments(dRein, dFace, ptRein, ptFace, segTempRein, segFace);
			if (dget && dRein >= 0 && dRein <= 1 && dFace >= 0 && dFace <= 1)
			{
				if (nIdex == 0)
					pbRein.m_ptStart = ptRein;
				else if (nIdex == 1)
					pbRein.m_ptEnd = ptRein;

				nIdex++;
				if (nIdex >= 2)
					break;
			}
		}
		if (nIdex >= 2)
		{
			double dStarrtLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dEndtOffset;
			double dEndLength = pbRein.m_ptStart.distance(pbRein.m_ptEnd) / 2 - dStartOffset;
			GePoint3d ptMId = GePoint3d::create(
				(pbRein.m_ptStart.x + pbRein.m_ptEnd.x) / 2,
				(pbRein.m_ptStart.y + pbRein.m_ptEnd.y) / 2,
				(pbRein.m_ptStart.z + pbRein.m_ptEnd.z) / 2);
			GeVec3d  vecMS = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptStart);
			GeVec3d  vecME = GeVec3d::createByStartEndNormalize(ptMId, pbRein.m_ptEnd);
			pbRein.m_ptStart = GePoint3d::create(
				ptMId.x + dStarrtLength * vecMS.x,
				ptMId.y + dStarrtLength * vecMS.y,
				ptMId.z + dStarrtLength * vecMS.z);
			pbRein.m_ptEnd = GePoint3d::create(
				ptMId.x + dEndLength * vecME.x,
				ptMId.y + dEndLength * vecME.y,
				ptMId.z + dEndLength * vecME.z);
			pbRein.addToProject(*project, modelId);
			std::set<BPEntityId> entityIdSet;
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbRein.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
			if (entityIdSet.size() == 1)
				for (auto iterEntityID : entityIdSet)
					for (auto iterEntityID : entityIdSet)
						_entityIdvec.push_back(iterEntityID);
		}
		nIdex = 0;
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}


const char* _API_ToCnet_CreateHoopRebar(int reinFaceId,Point3D* pointvec ,int count, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	if (!pointvec || count <= 0) return false;
	TbdpHoopRebar pbHoop;
	pbHoop.m_nFaceID = reinFaceId;
	// 示例：打印所有点
	for (int i = 0; i < count; ++i) 
	{

		GePoint3d point;
		point.x = pointvec[i].x;
		point.y = pointvec[i].y;
		point.z = pointvec[i].z;
		pbHoop.m_vecPoints.push_back(point);
	}
	if (pbHoop.addToProject(*project, modelId) != SUCCESS)
	{
		AfxMessageBox(L"Add to paoject failed");
		return false;
	}
	std::set<BPEntityId> entityIdSet;
	const char* entyjson = nullptr;
	std::vector<BPEntityId> _entityIdvec;
	BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbHoop.getDataKey(), project);
	if (entityIdSet.size() == 1)
	{
		for (auto iterEntityID : entityIdSet)
			_entityIdvec.push_back(iterEntityID);
	}
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreatreHoopGroupByOffset(int reinFaceId, int reinId, Point3D Start, Point3D End, double dFaceOffset, double dOffsetDis, double dStartOffset, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	// 第一个点的转换
	GePoint3d ptStart;
	ptStart.x = Start.x;
	ptStart.y = Start.y;
	ptStart.z = Start.z;

	// 第二个点的转换
	GePoint3d ptEnd;
	ptEnd.x = End.x;
	ptEnd.y = End.y;
	ptEnd.z = End.z;
	if (fabs(dOffsetDis) <= 0.001 || ptStart.distance(ptEnd) <= dOffsetDis)
		return nullptr;
 
	BPEntityId  FaceID(modelId, reinFaceId);
	BPEntityPtr FaceBody = project->getEntityById(FaceID);
	BPDataPtr facedata = BPDataUtil::getDataOnEntity(*FaceBody);
	if (!facedata || !facedata.isValid())
	{
		return nullptr;
	}
	TbdpRebarFace reinFace;
	reinFace.initFromData(*facedata);

	BPEntityId  EntID(modelId, reinId);
	BPEntityPtr bpentBody = project->getEntityById(EntID);
	BPDataPtr entdata = BPDataUtil::getDataOnEntity(*bpentBody);
	TbdpLineRebar rein;
	rein.initFromData(*entdata);

	GeVec3d vecReinFace = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);
	GePlane3d geFace(reinFace.m_ptOrigin, vecReinFace);
	GePoint3d retPoint, pt_Start;
	pt_Start = GePoint3d::create(ptStart.x, ptStart.y, ptStart.z);
	bool getShadow = geFace.projectPointToPlane(pt_Start, retPoint);
	if (!getShadow)
		return nullptr;

	double dLength_pt2Shadow = retPoint.distance(ptStart);
	GeVec3d vecF2LineS = GeVec3d::createByStartEndNormalize(retPoint, ptStart);

	GeVec3d vecLine = GeVec3d::createByStartEndNormalize(ptStart, ptEnd);
	double dAngel_F2L = vecReinFace.getAngleTo(vecLine);
	if ((fabs(cos(dAngel_F2L) - 1) > 1e-5 && (fabs(cos(dAngel_F2L) + 1) > 1e-5)))
		return nullptr;

	std::vector<BPEntityId> _entityIdvec;
	double dSegLength = ptStart.distance(ptEnd);
	double dInitLength = /*dLength_pt2Shadow + */  dFaceOffset;
	GeVec3d vecN_Face = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);
	for (int i = 0; fabs(dInitLength + dOffsetDis * i) < dSegLength; i++)
	{
		TbdpHoopRebar pbhoop;
		pbhoop.initFromData(*rein.getData(*project));
		for (int j = 0; j < pbhoop.m_vecPoints.size(); j++)
		{
			pbhoop.m_vecPoints[j] = GePoint3d::create(
				pbhoop.m_vecPoints[j].x + ((dInitLength + i * dOffsetDis) * vecN_Face.x),
				pbhoop.m_vecPoints[j].y + ((dInitLength + i * dOffsetDis) * vecN_Face.y),
				pbhoop.m_vecPoints[j].z + ((dInitLength + i * dOffsetDis) * vecN_Face.z));
		}
		pbhoop.addToProject(*project, modelId);

		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);
		if (entityIdSet.size() == 1)
		{
			for (auto iterEntityID : entityIdSet)
				_entityIdvec.push_back(iterEntityID);
		}
	}

	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreatreHoopGroupByReinNum(int reinFaceId, int reinId, Point3D Start, Point3D End, double dFaceOffset, int nReinNum, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	if (nReinNum <= 0)
		return nullptr;
	// 第一个点的转换
	GePoint3d ptStart;
	ptStart.x = Start.x;
	ptStart.y = Start.y;
	ptStart.z = Start.z;

	// 第二个点的转换
	GePoint3d ptEnd;
	ptEnd.x = End.x;
	ptEnd.y = End.y;
	ptEnd.z = End.z;


	BPEntityId  FaceID(modelId, reinFaceId);
	BPEntityPtr FaceBody = project->getEntityById(FaceID);
	BPDataPtr facedata = BPDataUtil::getDataOnEntity(*FaceBody);
	if (!facedata || !facedata.isValid())
	{
		return nullptr;
	}
	TbdpRebarFace reinFace;
	reinFace.initFromData(*facedata);

	BPEntityId  EntID(modelId, reinId);
	BPEntityPtr bpentBody = project->getEntityById(EntID);
	BPDataPtr entdata = BPDataUtil::getDataOnEntity(*bpentBody);
	TbdpLineRebar rein;
	rein.initFromData(*entdata);

	GeVec3d vecReinFace = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);
	GeVec3d vecN_Face = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);

	std::vector<BPEntityId> _entityIdvec;
	double dsegLength = ptStart.distance(ptEnd);
	double dOffsetDis = (dsegLength - dFaceOffset) / nReinNum - 1;
	for (int i = 0; i < nReinNum; i++)
	{
		TbdpHoopRebar pbhoop;
		pbhoop.initFromData(*rein.getData(*project));
		for (int j = 0; j < pbhoop.m_vecPoints.size(); j++)
		{
			pbhoop.m_vecPoints[j] = GePoint3d::create(
				pbhoop.m_vecPoints[j].x + ((dFaceOffset + i * dOffsetDis) * vecN_Face.x),
				pbhoop.m_vecPoints[j].y + ((dFaceOffset + i * dOffsetDis) * vecN_Face.y),
				pbhoop.m_vecPoints[j].z + ((dFaceOffset + i * dOffsetDis) * vecN_Face.z));
		}
		pbhoop.addToProject(*project, modelId);

		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);
		if (entityIdSet.size() == 1)
		{
			for (auto iterEntityID : entityIdSet)
				_entityIdvec.push_back(iterEntityID);
		}
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreatreHoopGroupByGroupOffset(int reinFaceId, int reinId, Point3D Start, Point3D End, double dFaceOffset, double dOffsetDis, int nReinNum, int modelId)
{
	if (fabs(dOffsetDis) <= 0.001 || nReinNum <= 0)
	{
		AfxMessageBox(L"输入参数不合理，请重新输入参数");
		return nullptr;
	}
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;
	GePoint3d ptStart;
	ptStart.x = Start.x;
	ptStart.y = Start.y;
	ptStart.z = Start.z;

	// 第二个点的转换
	GePoint3d ptEnd;
	ptEnd.x = End.x;
	ptEnd.y = End.y;
	ptEnd.z = End.z;

	BPEntityId  FaceID(modelId, reinFaceId);
	BPEntityPtr FaceBody = project->getEntityById(FaceID);
	BPDataPtr facedata = BPDataUtil::getDataOnEntity(*FaceBody);
	if (!facedata || !facedata.isValid())
	{
		return nullptr;
	}
	TbdpRebarFace reinFace;
	reinFace.initFromData(*facedata);

	BPEntityId  EntID(modelId, reinId);
	BPEntityPtr bpentBody = project->getEntityById(EntID);
	BPDataPtr entdata = BPDataUtil::getDataOnEntity(*bpentBody);
	TbdpLineRebar rein;
	rein.initFromData(*entdata);

	GeSegment3d segRein;
	segRein.setStartPoint(ptStart);
	segRein.setEndPoint(ptEnd);
	double dVecLength = ptStart.distance(ptEnd);
	if (dOffsetDis * nReinNum + dFaceOffset > dVecLength)
	{
		AfxMessageBox(L"当前参数已超过钢筋布置范围，请重新输入参数");
		return nullptr;
	}

	std::vector<BPEntityId> _entityIdvec;

	GeVec3d vecN_Face = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);
	for (int i = 0; i < nReinNum; i++)
	{
		TbdpHoopRebar pbhoop;
		pbhoop.initFromData(*rein.getData(*project));
		for (int j = 0; j < pbhoop.m_vecPoints.size(); j++)
		{
			pbhoop.m_vecPoints[j] = GePoint3d::create(
				pbhoop.m_vecPoints[j].x + ((dFaceOffset + i * dOffsetDis) * vecN_Face.x),
				pbhoop.m_vecPoints[j].y + ((dFaceOffset + i * dOffsetDis) * vecN_Face.y),
				pbhoop.m_vecPoints[j].z + ((dFaceOffset + i * dOffsetDis) * vecN_Face.z));
		}
		pbhoop.addToProject(*project, modelId);

		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);
		if (entityIdSet.size() == 1)
		{
			for (auto iterEntityID : entityIdSet)
				_entityIdvec.push_back(iterEntityID);
		}
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreatreGradualHoopGroup(int EntBodyPtrId, int reinFaceId, double dFaceOffset, double dStartOffset, double dOffsetDis, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	BPEntityId  FaceID(modelId, reinFaceId);
	BPEntityPtr FaceBody = project->getEntityById(FaceID);
	BPDataPtr facedata = BPDataUtil::getDataOnEntity(*FaceBody);
	if (!facedata || !facedata.isValid())
	{
		return nullptr;
	}
	TbdpRebarFace reinFace;
	reinFace.initFromData(*facedata);

	BPEntityId  EntID(modelId, EntBodyPtrId);
	BPEntityPtr EntBodyPtr = project->getEntityById(EntID);


	if (!EntBodyPtr || fabs(dOffsetDis) < 0.001)
	{
		return nullptr;
	}
	BPProjectP pProject = EntBodyPtr->getBPProject();
	GeVec3d vecface = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);

	BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*EntBodyPtr);
	p3d::pvector<p3d::PolyfaceHandlePtr> meshData;
	bool bConvert = SolidCore::BPMeshMeans::convertToMesh(meshData, ReinBodyGraphic);
	if (!bConvert)
	{
		AfxMessageBox(L"配筋体转换失败！");
		return nullptr;
	}
	std::vector<BPEntityId> _entityIdvec;
	vector<BPEntityId> vecEntityID;
	p3d::GeCurveArrayPtr TempProfiles;
	p3d::GeCurveArrayPtr profiles;
	pvector<GePoint3d> vecLineStringPoints;
	pvector<GeCurveArrayPtr> intersections;
	bool bGetFaceVec = false;
	for (int i = 1; ; i++)
	{
		intersections.clear();
		vecLineStringPoints.clear();
		GePoint3d origin = reinFace.m_ptOrigin + vecface * (dFaceOffset + dOffsetDis * i);
		GePlane3d plane = GePlane3d::createByOriginAndNormal(origin, vecface);
		P3DStatus stu_Intersection = p3d::platform::P3DMeshSolidMeans::getIntersectionsOfPlaneAndPolyfaces(intersections, plane.origin, plane.normal, meshData);
		if (stu_Intersection != SUCCESS)
			break;
		for (auto iter_Curarr : intersections)
			ReinDataFun::getPointFromCurveArray(*TempProfiles, *iter_Curarr, vecLineStringPoints);
		if (vecLineStringPoints.size() == 0 && !bGetFaceVec)
		{
			bGetFaceVec = true;
			vecface = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);
			i--;
			continue;
		}
		if (vecLineStringPoints.size() == 0)
		{
			break;
		}
		if (i != 1)
		{
			plane.approximatePlaneByPoints(vecLineStringPoints);
			if (plane.origin.distance(reinFace.m_ptOrigin) < 1e-5)
				break;
		}

		//旋转平面		
		vector<TbPoint3d> vecTPpoints;
		GeVec3d vec_Z = GeVec3d::create(0, 0, 1);
		GePoint3d ptOrg = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, plane.origin);

		for (auto iter_pt : vecLineStringPoints)
		{
			GePoint3d ptRoat = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, iter_pt);
			TbPoint3d tpPoint(ptRoat.x, ptRoat.y, ptRoat.z);
			vecTPpoints.push_back(tpPoint);
		}

		GePoint3d ptFirst = rotatePointToXOYPlane(plane.origin, plane.normal, vec_Z, vecLineStringPoints.front());
		TbPoint3d tpPoint(ptFirst.x, ptFirst.y, ptFirst.z);
		vecTPpoints.push_back(tpPoint);

		shared_ptr<TbLineString> vecLinesSPtr = TbLineString::CreateByQueue(vecTPpoints, true);
		double dOrgArea = vecLinesSPtr->GetArea();
		vecLinesSPtr->Offset(dStartOffset);
		double dNowArea = vecLinesSPtr->GetArea();
		if (dOrgArea < dNowArea)
		{
			vecLinesSPtr->Offset(-2 * dStartOffset);
		}

		TbdpHoopRebar pbHoop;
		pbHoop.m_eRebarType = Tbdp::RebarType::Group;
		pbHoop.m_bIsGradual = true;
		for (auto const tpPoint : vecLinesSPtr->GetVertexes())
		{
			GePoint3d tempPoint = GePoint3d::create(tpPoint.X(), tpPoint.Y(), tpPoint.Z());
			GePoint3d ptRoat = rotatePointToXOYPlane(ptOrg, vec_Z, plane.normal, tempPoint);
			pbHoop.m_vecPoints.push_back(ptRoat);
		}

		if (pbHoop.addToProject(*pProject, modelId) != SUCCESS)
			AfxMessageBox(L"Add to paoject failed");

		BPEntityId hoopID = BPEntityUtil::getPrimaryEntityWithData(*pProject, pbHoop.getDataKey(), modelId);
		vecEntityID.push_back(hoopID);
		pbHoop.m_nID = hoopID.getValue();
		pbHoop.m_nFaceID = BPEntityUtil::getPrimaryEntityWithData(*pProject, reinFace.getDataKey(), EntBodyPtr->getBPModel()->getModelId()).m_entityId;
		pbHoop.replaceInProject(*pProject);

		if (TempProfiles != NULL)
			TempProfiles->clear();

		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbHoop.getDataKey(), project);
		if (entityIdSet.size() == 1)
		{
			for (auto iterEntityID : entityIdSet)
				_entityIdvec.push_back(iterEntityID);
		}
	}
	if (vecEntityID.size() == 0)
	{
		AfxMessageBox(L"创建渐变箍筋组失败！");
		return nullptr;
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreatePointRebar(Point3D* pointvec,int count, int ModelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	TbdpPointRebar pbPoint;
	// 示例：打印所有点
	for (int i = 0; i < count; ++i)
	{

		GePoint3d point;
		point.x = pointvec[i].x;
		point.y = pointvec[i].y;
		point.z = pointvec[i].z;
		pbPoint.m_vecPoints.push_back(point);
	}
	if (pbPoint.addToProject(*project, ModelId) != SUCCESS)
	{
		AfxMessageBox(L"Add to paoject failed");
		return false;
	}

	std::set<BPEntityId> entityIdSet;
	std::vector<BPEntityId> _entityIdvec;
	BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbPoint.getDataKey(), project);
	if (entityIdSet.size() == 1)
	{
		for (auto iterEntityID : entityIdSet)
			_entityIdvec.push_back(iterEntityID);
	}

	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreateFreePoint(int EntBodyPtrId, Point3D* pointvec, int count, int modelId )
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	BPEntityId  EntID(modelId, EntBodyPtrId);
	BPEntityPtr EntBodyPtr = project->getEntityById(EntID);
	if (!EntBodyPtr || count <= 0)
	{
		return nullptr;
	}

	std::vector<BPEntityId> _entityIdvec;
	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*EntBodyPtr));
	// 示例：打印所有点
	for (int i = 0; i < count; ++i)
	{
		GePoint3d point;
		TbdpPointRebar tempPtRebar;
		tempPtRebar.m_eRebarType = RebarType::Group;

		point.x = pointvec[i].x;
		point.y = pointvec[i].y;
		point.z = pointvec[i].z;
		GeVec3d vecMove = GeVec3d::createByStartEnd(pbPointRebar.m_vecPoints[0], point);
		for (auto iter_RebarPt : pbPointRebar.m_vecPoints)
			tempPtRebar.m_vecPoints.push_back(iter_RebarPt + vecMove);
		tempPtRebar.addToProject(*project, modelId);

		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempPtRebar.getDataKey(), project);
		if (entityIdSet.size() == 1)
		{
			for (auto iterEntityID : entityIdSet)
				_entityIdvec.push_back(iterEntityID);
		}
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreateLineArray(Point3D Start, Point3D End, int EntBodyPtrId, int eCreateType, double dOffset, int nReinNum, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;
	GePoint3d ptStart;
	ptStart.x = Start.x;
	ptStart.y = Start.y;
	ptStart.z = Start.z;

	// 第二个点的转换
	GePoint3d ptEnd;
	ptEnd.x = End.x;
	ptEnd.y = End.y;
	ptEnd.z = End.z;

	BPEntityId  EntID(modelId, EntBodyPtrId);
	BPEntityPtr EntBodyPtr = project->getEntityById(EntID);

	if (ptStart.distance(ptEnd) < 0.001 || EntBodyPtr == NULL || eCreateType < 0 || eCreateType >2 || (dOffset <= 0 && nReinNum <= 0))
		return nullptr;

	PString pstrClassName;
	EntBodyPtr->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_PointRebar_W)
		return nullptr;

	vector<GePoint3d> vecPts;
	double dDistance = ptStart.distance(ptEnd);
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(ptStart, ptEnd);
	switch (eCreateType)
	{
	case 0:
	{
		if (dOffset <= 0)
			return nullptr;
		int  nNum = dDistance / dOffset + 1;
		for (int i = 0; i < nNum; i++)
		{
			GePoint3d tempPoint = ptStart + vecSE * i * dOffset;
			vecPts.push_back(tempPoint);
		}
		break;
	}
	case 1:
	{
		if (nReinNum <= 0)
			return nullptr;
		double dTempOffset = dDistance / (nReinNum - 1);
		for (int i = 0; i < nReinNum; i++)
		{
			GePoint3d tempPoint = ptStart + vecSE * i * dTempOffset;
			vecPts.push_back(tempPoint);
		}
		break;
	}
	case 2:
	{
		if (dOffset * nReinNum > dDistance)
			return nullptr;
		else
		{
			for (int i = 0; i < nReinNum; i++)
			{
				GePoint3d tempPoint = ptStart + vecSE * i * dOffset;
				vecPts.push_back(tempPoint);
			}
		}
		break;
	}
	default:
		return nullptr;
	}

	BPProjectP pProject = EntBodyPtr->getBPProject();
	BPModelP Model = EntBodyPtr->getBPModel();
	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*EntBodyPtr));
	std::vector<BPEntityId> _entityIdvec;
	for (auto iter_pt : vecPts)
	{
		TbdpPointRebar tempPtRebar;
		GeVec3d vecMove = GeVec3d::createByStartEnd(pbPointRebar.m_vecPoints[0], iter_pt);
		for (auto iter_RebarPt : pbPointRebar.m_vecPoints)
			tempPtRebar.m_vecPoints.push_back(iter_RebarPt + vecMove);
		tempPtRebar.addToProject(*pProject, Model->getModelId());

		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempPtRebar.getDataKey(), pProject);
		if (entityIdSet.size() == 1)
			for (auto iterEntityID : entityIdSet)
				_entityIdvec.push_back(iterEntityID);
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

const char* _API_ToCnet_CreateLoopArray(Point3D center, Point3D normal, double rad, int cirId, int EntBodyPtrId, int nReinNum, int modelId)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return nullptr;

	BPProjectP project = pProjectManager->getMainProject();
	if (project == nullptr)
		return nullptr;

	BPEntityId  CirID(modelId, cirId);
	BPEntityPtr CirBody = project->getEntityById(CirID);
	BPDataPtr cirdata = BPDataUtil::getDataOnEntity(*CirBody);

	GePoint3d circenter;
	circenter.x = center.x;
	circenter.y = center.y;
	circenter.z = center.z;

	GeVec3d cirnormal = GeVec3d::create(normal.x, normal.y, normal.z);

	GeEllipse3d cir = GeEllipse3d::createByCircle(circenter, cirnormal, rad);

	BPEntityId  EntID(modelId, EntBodyPtrId);
	BPEntityPtr EntBodyPtr = project->getEntityById(EntID);

	if (!EntBodyPtr || nReinNum <= 0)
	{
		return nullptr;
	}

	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*EntBodyPtr));
	int nPointNum = nReinNum;
	double dOffsetAngle = 2 * M_PI / nPointNum;//把2π等分
	vector<GePoint3d> vecPts;
	//GePoint3d center = cir.center;
	GePoint3d pointA = cir.getPointByAnglePara(0);
	GePoint3d pointB = cir.getPointByAnglePara(M_PI / 2);
	GeVec3d  vecOA = GeVec3d::createByStartEndNormalize(circenter, pointA);
	GeVec3d  vecOB = GeVec3d::createByStartEndNormalize(circenter, pointB);
	GeVec3d vecArc = vecOA ^ vecOB;//GeVec3d::create(0, 0, 1);//datai.getSurfaceNormal();
	vecArc.normalize();

	std::vector<BPEntityId> _entityIdvec;
	for (int i = 0; i < nPointNum; i++)
	{
		TbdpPointRebar tempPtRebar;
		double dRotationAngle = i * dOffsetAngle;
		for (auto iter_RebarPt : pbPointRebar.m_vecPoints)
		{
			GePoint3d rotatedPoint = ReinDataFun::rotatePoint(// 旋转点
				iter_RebarPt,
				circenter,
				vecArc,
				dRotationAngle);
			tempPtRebar.m_vecPoints.push_back(rotatedPoint);
		}
		tempPtRebar.addToProject(*project, modelId);
		std::set<BPEntityId> entityIdSet;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempPtRebar.getDataKey(), project);
		if (entityIdSet.size() == 1)
		{
			for (auto iterEntityID : entityIdSet)
				_entityIdvec.push_back(iterEntityID);

		}
	}
	const char* entyjson = nullptr;
	entyjson = SerializeReinGroupData(_entityIdvec);
	return entyjson;
}

bool _API_ToCnet_Show2D_or_3D()
{
	for (int i = 0; i < BPSelectionSetManager::getInstance().getCount(); i++)
	{
		BPEntityPtr EntPtr = BPSelectionSetManager::getInstance().getEntityByIndex(i);
		if (!EntPtr)
			return false;
		BPProjectP pProject = EntPtr->getBPProject();
		PString pstrClassName;
		EntPtr->getClassName(pstrClassName);
		BPDataPtr dataPtr = BPDataUtil::getDataOnEntity(*EntPtr);
		if (!dataPtr)
		{
			AfxMessageBox(L"所选实体数据无效！");
			return false;
		}
		if (pstrClassName == PBM_CLASS_LineRebar_W)
		{
			TbdpLineRebar tempRebar;
			tempRebar.initFromData(*dataPtr);
			tempRebar.m_eShowType = 1 - tempRebar.m_eShowType;
			tempRebar.replaceInProject(*pProject);
		}
		else if (pstrClassName == PBM_CLASS_HoopRein_W)
		{
			TbdpHoopRebar tempHoop;
			tempHoop.initFromData(*dataPtr);
			tempHoop.m_eShowType = 1 - tempHoop.m_eShowType;
			tempHoop.replaceInProject(*pProject);
		}
		else if (pstrClassName == PBM_CLASS_PointRebar_W)
		{
			TbdpPointRebar tempPointRebar;
			tempPointRebar.initFromData(*dataPtr);

			tempPointRebar.m_eShowType = 1 - tempPointRebar.m_eShowType;
			tempPointRebar.replaceInProject(*pProject);

		}
		return true;
	}
}

bool _API_ToCnet_GetAllRebarFromReinforcementBody(std::vector<int> vecRebars, int iReinforcementBodyID)
{
	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return false;
	BPModelP pModel = pViewPort->getTargetModel();
	BIMBase::PModelId modelId = pModel->getModelId();
	BPEntityId  ReinforcementBodyID(modelId.m_id, iReinforcementBodyID);
	vector<BPEntityId> arrRebars;
	for (int i = 0; i < vecRebars.size(); i++)
	{
		BPEntityId entID(modelId.m_id, vecRebars.at(i));
		arrRebars.push_back(entID);
	}
	return RebarSystemExport::GetAllRebarFromReinforcementBody(arrRebars, ReinforcementBodyID);
}


bool _API_ToCnet_GetAllRebarGroupFromReinforcementBody(std::vector<ReinGroup_Data> Rebars, int iReinforcementBody)
{
	return false;
	//RebarSystemExport::GetAllRebarGroupFromReinforcementBody(vector<ReinDataFun::ReinGroupData*>&vecRebars, BPEntityId ReinforcementBodyID);
}


void  FreeJsonBuffer(const char* ptr)
{
	delete[] ptr; // 安全释放堆内存
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(L"testShow_ModleId_entId", testShow_ModleId_entId);
AutoDoRegisterFunctionsEnd