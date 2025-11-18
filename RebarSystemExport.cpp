#pragma once
#include "pch.h"
#include "RebarSystemExport.h"
#include "ReinDataFun.h"

#include "adsarxfunc/ADSARXFUN.h"
#include "P3DMeshSolid/P3DMeshSolidMeans.h"

#include "TBDP/Core/TbdpAlgorithm/TbLineString.h"
#include "adsarxfunc/ADSARXFUN.h"
#include "TbLineString.h"
#include "ReinBodyTreeDlg.h"

#define KEY_DOWN(VK_NONAME) ((GetAsyncKeyState(VK_NONAME) & 0x8000) ? 1:0) //监测鼠标左右键

using namespace ReinDataFun;
using namespace TbdpAlgorithm;
void RebarSystemExport::CreateReinforcementBody(BPEntityPtr ptrEntity)
{

}

BPEntityPtr RebarSystemExport::FaceOffsetCuttingCreation(BPProjectP pProject, BPGeomDetail datai,double dOffset)
{
	TbdpRebarFace tempFace;
	GePlane3d tempPlane;

	BPPickGeomType eTypePick = datai.getGeomType();
	if (eTypePick == BPPickGeomType::enSurface)
	{
		IGeometryCP ptrGeo = datai.getSurfaceGeometry();
		if (ptrGeo == NULL || !ptrGeo->isValidGeom())
			return NULL;
		IGeometry::GeometryType eTypeGeo = ptrGeo->getGeometryType();
		if (eTypeGeo == IGeometry::GeometryType::SolidBase)
			return NULL;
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
						return NULL;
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
					return NULL;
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
		if (tempFace.addToProject(*pProject, pProject->getActiveModel()->getModelId()) != SUCCESS)
		{
			AfxMessageBox(L"Add to project failed");
			return NULL;
		}
		std::set<BPEntityId> entityIdSet;
		BPEntityPtr retEntPtr = NULL;
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempFace.getDataKey(), pProject);
		if (entityIdSet.size() == 1)
		{
			for (auto iterEntityID : entityIdSet)
				retEntPtr = pProject->getEntityById(iterEntityID);
			return retEntPtr;
		}
		return NULL;
	}
}

BPEntityPtr RebarSystemExport::CreateFaceBy3Pt(BPProjectP pProject, BIMBase::PModelId ModelId, BPEntityPtr ReinBody, vector<GePoint3d>& vecPts)
{
	if (!ReinBody.isValid() || vecPts.size() != 3)
		return NULL;

	BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*ReinBody);
	p3d::pvector<p3d::PolyfaceHandlePtr> meshData;
	if (!SolidCore::BPMeshMeans::convertToMesh(meshData, ReinBodyGraphic))
		return NULL;

	TbdpRebarFace tempFace;
	p3d::GeCurveArrayPtr profiles;
	p3d::GeCurveArrayPtr TempProfiles;
	pvector<GePoint3d> vecLineStringPoints;
	GePlane3d plane = GePlane3d::createByThreePoints(vecPts[0], vecPts[1], vecPts[2]);
	pvector<GeCurveArrayPtr> intersections;
	P3DStatus   stu_Intersection = p3d::platform::P3DMeshSolidMeans::getIntersectionsOfPlaneAndPolyfaces(intersections, plane.origin, plane.normal, meshData);
	if (stu_Intersection != SUCCESS)
		return NULL;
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
		return NULL;
	}
	if (tempFace.addToProject(*pProject, ModelId) != SUCCESS)
	{
		AfxMessageBox(L"Add to paoject failed");
		return NULL;
	}

	std::set<BPEntityId> entityIdSet;
	BPEntityPtr retEntPtr = NULL;
	BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempFace.getDataKey(), pProject);
	if (entityIdSet.size() == 1)
	{
		for (auto iterEntityID : entityIdSet)
			retEntPtr = pProject->getEntityById(iterEntityID);
		return retEntPtr;
	}
	else
		return NULL;
}

BPEntityPtr RebarSystemExport::CreateRein(BPProjectP pProject, BIMBase::PModelId ModelId, BPEntityPtr entFace, GePoint3d& ptStart, GePoint3d& ptEnd)
{
	if (ptStart.distance(ptEnd) < 1e-5 || !entFace.isValid())
		return NULL;

	p3d::PString pstrName;
	entFace->getClassName(pstrName);
	if (pstrName != PBM_CLASS_ReinforcementFace_W)
		return NULL;

	TbdpLineRebar tempRebarp;
	tempRebarp.m_nFaceID = entFace->getEntityId().m_entityId;
	tempRebarp.m_ptStart = ptStart;
	tempRebarp.m_ptEnd = ptEnd; 

	if (tempRebarp.addToProject(*pProject, ModelId) != SUCCESS)
	{
		AfxMessageBox(L"Add to paoject failed");
		return NULL;
	}

	std::set<BPEntityId> entityIdSet;
	BPEntityPtr retEntPtr = NULL;
	BPDataUtil::getAllBindingEntityFromData(entityIdSet, tempRebarp.getDataKey(), pProject);
	if (entityIdSet.size() == 1)
	{
		for (auto iterEntityID : entityIdSet)
			retEntPtr = pProject->getEntityById(iterEntityID);
		return retEntPtr;
	}
	else
		return NULL;
}

bool RebarSystemExport::CreateLayoutRebarGroup2PlaneByFixOffset(vector<BPEntityId>& vecRebar,TbdpRebarFace& reinFace, TbdpLineRebar& rein, GePoint3d& ptStart, GePoint3d& ptEnd, double dFaceOffset, double dOffsetDis, double dStartOffset, double dEndtOffset, PModelId modelId)
{
	if (dOffsetDis <= 0.001 || ptStart.distance(ptEnd) <= dOffsetDis || !reinFace.isValidDataKey() || !rein.isValidDataKey())
		return false;

	BPProjectP  project = rein.getProject();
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
			BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbRein.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
			if (entityIdSet.size() == 1)
				for (auto iterEntityID : entityIdSet)
					vecRebar.push_back(iterEntityID);
		}
		nIdex = 0;
	}
	return true;
}

bool RebarSystemExport::CreateLayoutRebarGroup2PlaneByReinNum(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein, GePoint3d& ptStart, GePoint3d& ptEnd, double dFaceOffset, int nReinNum, double dStartOffset, double dEndtOffset, PModelId modelId)
{
	if (nReinNum <= 0)
		return false;

	BPProjectP  project = rein.getProject();

	GeSegment3d seg = GeSegment3d::create(ptStart,ptEnd);
	GeSegment3d segRein = GeSegment3d::create(rein.m_ptStart, rein.m_ptEnd);

	GePoint3d ptTemp,ptIn;
	ptIn = GePoint3d::create(ptStart.x, ptStart.y, ptStart.z);
	double closestParam;
	segRein.projectPointToSegment(ptTemp, closestParam, ptIn);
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
					vecRebar.push_back(iterEntityID);
		}
		nIdex = 0;
	}
	return true;
}

bool RebarSystemExport::CreateLayoutRebarGroup2PlaneByPreciseOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein, GePoint3d& ptStart, GePoint3d& ptEnd, double dFaceOffset, CString strGroupOffsetRG, double dStartOffset, double dEndtOffset, PModelId modelId)
{
	if (strGroupOffsetRG.GetLength() <= 2)
		return false;
	int starPos = strGroupOffsetRG.Find(_T('*'));
	if (starPos == -1 || starPos == 0 || starPos == strGroupOffsetRG.GetLength() - 1)
		return false;

	CString strOffsetDis = strGroupOffsetRG.Left(starPos);
	CString strReinNum = strGroupOffsetRG.Mid(starPos + 1);
	double dOffsetDis = _ttof(strOffsetDis.GetString());
	int nReinNum = _ttoi(strReinNum.GetString());

	BPProjectP  project = rein.getProject();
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
		return false;
	}
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(seg.point[0], seg.point[1]);
	int nIdex = 0;
	vector<GePoint3d> vecPtFaceOutLine;
	for (auto iter_pt : reinFace.m_vecPtFaceOutLine)
		vecPtFaceOutLine.push_back(GePoint3d::create(
			iter_pt.x + reinFace.m_VecNormal.x * reinFace.m_dOffset,
			iter_pt.y + reinFace.m_VecNormal.y * reinFace.m_dOffset,
			iter_pt.z + reinFace.m_VecNormal.z * reinFace.m_dOffset));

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
					vecRebar.push_back(iterEntityID);
		}
		nIdex = 0;
	}
	return true;
}

BPEntityPtr RebarSystemExport::CreateHoopRebar(BPProjectP pProject, BIMBase::PModelId ModelId, BPEntityPtr entFace, vector<GePoint3d>& vecPts)
{
	if (vecPts.size() <= 2 || !entFace.isValid())
		return NULL;
	

	p3d::PString pstrName;
	entFace->getClassName(pstrName);
	if (pstrName != PBM_CLASS_ReinforcementFace_W)
		return NULL;

	TbdpHoopRebar pbHoop;
	pbHoop.m_nFaceID = entFace->getEntityId().m_entityId;
	for (auto it : vecPts)
	{
		pbHoop.m_vecPoints.push_back(it);
	}
	if (pbHoop.addToProject(*pProject, ModelId) != SUCCESS)
	{
		AfxMessageBox(L"Add to paoject failed");
		return NULL;
	}

	std::set<BPEntityId> entityIdSet;
	BPEntityPtr retEntPtr = NULL;
	BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbHoop.getDataKey(), pProject);
	if (entityIdSet.size() == 1)
	{
		for (auto iterEntityID : entityIdSet)
			retEntPtr = pProject->getEntityById(iterEntityID);
		return retEntPtr;
	}
	else
		return NULL;
}

bool RebarSystemExport::CreatreHoopGroupByOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& rein, GePoint3d& ptStart, GePoint3d& ptEnd, double dFaceOffset, double dOffsetDis, double dStartOffset, PModelId modelId)
{
	if (fabs(dOffsetDis) <= 0.001 || ptStart.distance(ptEnd) <= dOffsetDis)
		return false;
	BPProjectP project = rein.getProject();

	GeVec3d vecReinFace = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);
	GePlane3d geFace(reinFace.m_ptOrigin, vecReinFace);
	GePoint3d retPoint, pt_Start;
	pt_Start = GePoint3d::create(ptStart.x, ptStart.y, ptStart.z);
	bool getShadow = geFace.projectPointToPlane(pt_Start, retPoint);
	if (!getShadow)
		return false;

	double dLength_pt2Shadow = retPoint.distance(ptStart);
	GeVec3d vecF2LineS = GeVec3d::createByStartEndNormalize(retPoint, ptStart);
	                                                                                            
	GeVec3d vecLine = GeVec3d::createByStartEndNormalize(ptStart, ptEnd);
	double dAngel_F2L = vecReinFace.getAngleTo(vecLine);
	if ((fabs(cos(dAngel_F2L) - 1) > 1e-5 && (fabs(cos(dAngel_F2L) + 1) > 1e-5)))
		return false;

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
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
		if (entityIdSet.size() == 1)
			for (auto iterEntityID : entityIdSet)
				vecRebar.push_back(iterEntityID);
	}
	return true;
}

bool RebarSystemExport::CreatreHoopGroupByReinNum(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& rein, GePoint3d& ptStart, GePoint3d& ptEnd, double dFaceOffset, int nReinNum, PModelId modelId)
{
	if (nReinNum <= 0)
		return false;
	BPProjectP  project = rein.getProject();

	GeVec3d vecReinFace = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);
	GeVec3d vecN_Face = GeVec3d::create(-reinFace.m_VecNormal.x, -reinFace.m_VecNormal.y, -reinFace.m_VecNormal.z);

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
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
		if (entityIdSet.size() == 1)
			for (auto iterEntityID : entityIdSet)
				vecRebar.push_back(iterEntityID);
	}
	return true;
}

bool RebarSystemExport::CreatreHoopGroupByGroupOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& rein, GePoint3d& ptStart, GePoint3d& ptEnd, double dFaceOffset, double dOffsetDis, int nReinNum, PModelId modelId)
{
	if (fabs(dOffsetDis) <= 0.001 || nReinNum <= 0)
	{
		AfxMessageBox(L"输入参数不合理，请重新输入参数");
		return false;
	}

	BPProjectP  project = rein.getProject();
	GeSegment3d segRein;
	segRein.setStartPoint(ptStart);
	segRein.setEndPoint(ptEnd);
	double dVecLength = ptStart.distance(ptEnd);
	if (dOffsetDis * nReinNum + dFaceOffset > dVecLength)
	{
		AfxMessageBox(L"当前参数已超过钢筋布置范围，请重新输入参数");
		return false;
	}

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
		BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbhoop.getDataKey(), project);//std::set<BPEntityId>& entityIdSet, BPDataKeyCR dataKey, BPProjectP project
		if (entityIdSet.size() == 1)
			for (auto iterEntityID : entityIdSet)
				vecRebar.push_back(iterEntityID);
	}
	return true;
}

bool RebarSystemExport::CreatreGradualHoopGroup(vector<BPEntityId>& vecRebar, BPEntityPtr EntBodyPtr, TbdpRebarFace& reinFace,double dFaceOffset, double dStartOffset, double dOffsetDis, PModelId modelId)
{
	if (!EntBodyPtr || fabs(dOffsetDis) < 0.001)
	{
		return false;
	}
	BPProjectP pProject = EntBodyPtr->getBPProject();
	GeVec3d vecface = GeVec3d::create(reinFace.m_VecNormal.x, reinFace.m_VecNormal.y, reinFace.m_VecNormal.z);

	BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*EntBodyPtr);
	p3d::pvector<p3d::PolyfaceHandlePtr> meshData;
	bool bConvert = SolidCore::BPMeshMeans::convertToMesh(meshData, ReinBodyGraphic);
	if (!bConvert)
	{
		AfxMessageBox(L"配筋体转换失败！");
		return false;
	}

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
	}
	if (vecEntityID.size() == 0)
	{
		AfxMessageBox(L"创建渐变箍筋组失败！");
		return false;
	}
	return true;
}

BPEntityPtr RebarSystemExport::CreatePointRebar(BPProjectP pProject, BIMBase::PModelId ModelId, vector<GePoint3d>& vecPts)
{
	if (vecPts.size() < 2)
	{
		return false;
	}
	TbdpPointRebar pbPoint;
	for (auto it : vecPts)
	{
		pbPoint.m_vecPoints.push_back(it);
	}
	if (pbPoint.addToProject(*pProject, ModelId) != SUCCESS)
	{
		AfxMessageBox(L"Add to paoject failed");
		return false;
	}

	std::set<BPEntityId> entityIdSet;
	BPEntityPtr retEntPtr = NULL;
	BPDataUtil::getAllBindingEntityFromData(entityIdSet, pbPoint.getDataKey(), pProject);
	if (entityIdSet.size() == 1)
	{
		for (auto iterEntityID : entityIdSet)
			retEntPtr = pProject->getEntityById(iterEntityID);
		return retEntPtr;
	}
	else
		return NULL;
}

bool RebarSystemExport::CreateFreePoint(vector<BPEntityId>& vecRebar, vector<GePoint3d> vecPts, BPEntityPtr EntBodyPtr, PModelId modelId)
{
	if (!EntBodyPtr || vecPts.size() <= 0)
	{
		return false;
	}
	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*EntBodyPtr));
	BPProjectP pProject = EntBodyPtr->getBPProject();
	for (auto iter_pt : vecPts)
	{
		TbdpPointRebar tempPtRebar;
		tempPtRebar.m_eRebarType = RebarType::Group;
		GeVec3d vecMove = GeVec3d::createByStartEnd(pbPointRebar.m_vecPoints[0], iter_pt);
		for (auto iter_RebarPt : pbPointRebar.m_vecPoints)
			tempPtRebar.m_vecPoints.push_back(iter_RebarPt + vecMove);
		tempPtRebar.addToProject(*pProject, modelId);
	}
	return true;
}

bool RebarSystemExport::CreateLineArray(vector<BPEntityId>& vecRebar, GePoint3d ptStart, GePoint3d ptEnd, BPEntityPtr EntBodyPtr, int eCreateType, double dOffset, int nReinNum)
{
	if (ptStart.distance(ptEnd) < 0.001 || EntBodyPtr == NULL || eCreateType < 0 || eCreateType >2 || (dOffset <= 0 && nReinNum <= 0))
		return false;

	PString pstrClassName;
	EntBodyPtr->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_PointRebar_W)
		return false;

	vector<GePoint3d> vecPts;
	double dDistance = ptStart.distance(ptEnd);
	GeVec3d  vecSE = GeVec3d::createByStartEndNormalize(ptStart, ptEnd);
	switch (eCreateType)
	{
	case 0:
	{
		if (dOffset <= 0)
			return false;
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
			return false;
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
			return false;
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
		return false;
	}

	BPProjectP pProject = EntBodyPtr->getBPProject();
	BPModelP Model = EntBodyPtr->getBPModel();
	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*EntBodyPtr));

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
				vecRebar.push_back(iterEntityID);
	}
	return true;
}

bool RebarSystemExport::CreateLoopArray(vector<BPEntityId>& vecRebar, GeEllipse3d cir, GeMatrix4d TransForm, BPEntityPtr EntBodyPtr, int nReinNum)
{
	if (!EntBodyPtr || nReinNum <= 0)
	{
		return false;
	}
	BPProjectP pProject = EntBodyPtr->getBPProject();
	PModelId modelId = EntBodyPtr->getBPModel()->getModelId();
	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*EntBodyPtr));
	int nPointNum = nReinNum;
	double dOffsetAngle = 2 * M_PI / nPointNum;//把2π等分
	vector<GePoint3d> vecPts;
	GePoint3d center = cir.center;
	GeVec3d  vecOA = GeVec3d::createByStartEndNormalize(center, cir.getPointByAnglePara(0));
	GeVec3d  vecOB = GeVec3d::createByStartEndNormalize(center, cir.getPointByAnglePara(M_PI / 2));
	GeVec3d vecArc = vecOA ^ vecOB;//GeVec3d::create(0, 0, 1);//datai.getSurfaceNormal();
	vecArc.normalize();
	TransForm.multiplyAndRenormalize(center, center);
	for (int i = 0; i < nPointNum; i++)
	{
		TbdpPointRebar tempPtRebar;
		double dRotationAngle = i * dOffsetAngle;
		for (auto iter_RebarPt : pbPointRebar.m_vecPoints)
		{
			GePoint3d rotatedPoint = ReinDataFun::rotatePoint(// 旋转点
				iter_RebarPt,
				center,
				vecArc,
				dRotationAngle);
			tempPtRebar.m_vecPoints.push_back(rotatedPoint);
		}
		tempPtRebar.addToProject(*pProject, modelId);
	}
	return true;
}
bool RebarSystemExport::Show2D_or_3D()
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

bool RebarSystemExport::GetAllRebarFromReinforcementBody(vector<BPEntityId>& vecRebars,BPEntityId ReinforcementBodyID)
{
	CTreeCtrlEx&  tree = ReinBodyTreeDlg::getInstance()->m_tree;
	std::vector<HTREEITEM> vecItems = GetNodesAtDepthBFS(ReinBodyTreeDlg::getInstance()->m_tree, 1);
	
	for (auto nodeItem : vecItems)
	{
		DWORD_PTR dwData = tree.GetItemData(nodeItem);
		ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
		if (pData->m_bindEntityId == ReinforcementBodyID)
		{
			vecRebars = pData->vecRebars;
			return true;
		}
	}

	return false;
}

bool RebarSystemExport::GetAllRebarGroupFromReinforcementBody(vector<ReinDataFun::ReinGroupData*>& vecRebars, BPEntityId ReinforcementBody)
{
	CTreeCtrlEx& tree = ReinBodyTreeDlg::getInstance()->m_tree;
	std::vector<HTREEITEM> vecItems = GetNodesAtDepthBFS(ReinBodyTreeDlg::getInstance()->m_tree, 1);
	HTREEITEM bodyItem = NULL;
	for (auto nodeItem : vecItems)
	{
		DWORD_PTR dwData = tree.GetItemData(nodeItem);
		ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(dwData);
		if (pData->m_bindEntityId == ReinforcementBody)
		{
			bodyItem = nodeItem;
			break;
		}
	}
	if (bodyItem == NULL)
		return false;
	vector<HTREEITEM> RebarGroupItems;
	CString strItem = tree.GetItemText(bodyItem);
	ReinDataFun::GetReinforcementRebarGroupItems(RebarGroupItems, bodyItem);
	if (RebarGroupItems.size() <= 0)
		return false;

	for (auto it : RebarGroupItems)
	{
		HTREEITEM  patantItem = tree.GetParentItem(it);
		
		DWORD_PTR dwData = tree.GetItemData(patantItem);
		ReinGroupData* tempGroupData = reinterpret_cast<ReinGroupData*>(dwData);
		vecRebars.push_back(tempGroupData);
	}

	return true;
}


#include "RebarEditTool.h"
void MoveRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform)
{
	_apiMoveRebar(refps, transform);
}

void CopyRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform)
{
	_apiCopyRebar(refps, transform);
}

void RotateRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform)
{
	_apiRotateRebar(refps, transform);
}

void DeleteRebar(std::vector<BPEntityPtr> const& refps)
{
	_apiDeleteRebar(refps);
}

// 钢筋组操作接口..
#include "RebarGroupManager.h"

uint64_t AddGroup(BPEntityId bodyId, ReinDataFun::ReinGroupData& data, uint64_t groupId)
{
	return RebarGroupManager::GetInstance()->AddGroup(bodyId, data, groupId);
}

uint64_t AddGroup(uint64_t parent, ReinDataFun::ReinGroupData& data, uint64_t groupId)
{
	return RebarGroupManager::GetInstance()->AddGroup(parent, data, groupId);
}

bool RemoveGroup(uint64_t idx)
{
	return RebarGroupManager::GetInstance()->RemoveGroup(idx);
}

LPCTSTR GetGroupName(uint64_t idx)
{
	return RebarGroupManager::GetInstance()->GetGroupName(idx);
}

bool SetGroupName(uint64_t idx, LPCTSTR lpName)
{
	return RebarGroupManager::GetInstance()->SetGroupName(idx, lpName);
}

bool HasGroupChildren(uint64_t idx)
{
	return RebarGroupManager::GetInstance()->HasGroupChildren(idx);
}

bool GetGroupChildrens(uint64_t groupIdx, vector<uint64_t>& childs)
{
	return RebarGroupManager::GetInstance()->GetGroupChildrens(groupIdx, childs);
}

bool RemoveEntityFromGroup(BPEntityId entityId)
{
	return RebarGroupManager::GetInstance()->RemoveEntityFromGroup(entityId);
}

bool SetRebarGroupData(uint64_t groupIdx, ReinDataFun::ReinGroupData& data)
{
	return RebarGroupManager::GetInstance()->SetRebarGroupData(groupIdx, data);
}

ReinDataFun::ReinGroupData* GetRebarGroupData(uint64_t groupIdx)
{
	return RebarGroupManager::GetInstance()->GetRebarGroupData(groupIdx);
}

bool GetRebarGroupEntitiesRecursion(uint64_t groupIdx, OUT vector<BPEntityId>& entities, int32_t max_depth)
{
	return RebarGroupManager::GetInstance()->GetRebarGroupEntitiesRecursion(groupIdx, entities, max_depth);
}

uint64_t FindRebarGroupId(BPEntityId rebarEntityId)
{
	return RebarGroupManager::GetInstance()->FindRebarGroupId(rebarEntityId);
}

uint64_t GetRebarGroupBodyId(BPEntityId rebarEntityId)
{
	return RebarGroupManager::GetInstance()->GetRebarGroupBodyId(rebarEntityId);
}

bool SetRebarGroupEntityList(uint64_t groupIdx, vector<BPEntityId>& vecRebars)
{
	return RebarGroupManager::GetInstance()->SetRebarGroupEntityList(groupIdx, vecRebars);
}

bool GetRebarGroupEntityList(uint64_t groupIdx, OUT vector<BPEntityId>& vecRebars)
{
	return RebarGroupManager::GetInstance()->GetRebarGroupEntityList(groupIdx, vecRebars);
}

bool AppendRebarGroupEntityList(uint64_t groupIdx, vector<BPEntityId>& vecRebars)
{
	return RebarGroupManager::GetInstance()->AppendRebarGroupEntityList(groupIdx, vecRebars);
}

uint64_t GetRebarGroupParentId(uint64_t groupIdx)
{
	return RebarGroupManager::GetInstance()->GetRebarGroupParentId(groupIdx);
}

uint64_t MergeRebarGroup(uint64_t parent, LPCTSTR groupName, vector<uint64_t>& vecGroupIds)
{
	return RebarGroupManager::GetInstance()->MergeRebarGroup(parent, groupName, vecGroupIds);
}

bool SplitRebarGroup(uint64_t groupId)
{
	return RebarGroupManager::GetInstance()->SplitRebarGroup(groupId);
}

bool GetRebarSetsByBodyId(BPEntityId bodyId, OUT vector<BPEntityId> vecRebarEntities)
{
	return RebarGroupManager::GetInstance()->GetRebarSetsByBodyId(bodyId, vecRebarEntities);
}

bool GetRebarSetsByBodyFaceId(BPEntityId faceId, OUT vector<BPEntityId> vecRebarEntities)
{
	return RebarGroupManager::GetInstance()->GetRebarSetsByBodyFaceId(faceId, vecRebarEntities);
}

BPEntityId GetReinBodyIdByFaceId(BPEntityId faceId)
{
	return RebarGroupManager::GetInstance()->GetReinBodyIdByFaceId(faceId);
}

// ------------------------------------------ test 用例函数 ---------------------------------------------------
void TestFaceOffset()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return ;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return ;

	double point1[3];
	getPoint(nullptr, "", point1);
	GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

	int nStatus;
	PString psInfo;
	BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (NULL == vp)
		return ;

	BPPickDataPtr path = BPEntityLocateManager::getInstance().
		doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
	if (path == NULL)
	{
		AfxMessageBox(L"请拾取有效的平面！");
		return ;
	}
	
	GeCurveArrayPtr tempCurveArray = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);

	BIMBase::Core::BPEntityP  pSelEnt = path->GetHeadElem();
	if (pSelEnt == nullptr)
		return ;
	BPGeomDetail datai = path->getGeomDetailCR();
	RebarSystemExport::FaceOffsetCuttingCreation(pProject, datai, 0);
}

void TestCreateFaceBy3Pt()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return;
	BPModelP ptrNowModel = pProject->loadModelById(pProject->getActiveModel()->getModelId());

	vector<GePoint3d> vecTempPts;
	double TempPoint[3];
	for (int i = 0; i < 3; i++)
	{		
		getPoint(nullptr, "选择点", TempPoint);
		vecTempPts.push_back(GePoint3d::create(TempPoint[0], TempPoint[1], TempPoint[2]));
	}
	
	RebarSystemExport::CreateFaceBy3Pt(pProject, ptrNowModel->getModelId(), BPSelectionSetManager::getInstance().getEntityByIndex(0), vecTempPts);
}

void TestCreateRein()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return;
	BPModelP ptrNowModel = pProject->loadModelById(pProject->getActiveModel()->getModelId());

	vector<GePoint3d> vecTempPts;
	double TempPoint[3];
	for (int i = 0; i < 2; i++)
	{
		getPoint(nullptr, "选择点", TempPoint);
		vecTempPts.push_back(GePoint3d::create(TempPoint[0], TempPoint[1], TempPoint[2]));
	}

	BPEntityPtr entSelect = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	RebarSystemExport::CreateRein(pProject, ptrNowModel->getModelId(), entSelect, vecTempPts[0], vecTempPts[1]);
}

void TestCreateLayoutRebarGroup2PlaneByFixOffset()
{
	vector<BPEntityId> vecRebar;
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	TbdpRebarFace reinFace;
	TbdpLineRebar rein;
	BPEntityPtr tempEnt;

	std::vector<AdsEntity> arrEnt;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择对应的配筋面和作为偏移基准的钢筋："));
	BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (pViewPort == nullptr)
		return;
	::p3d::pset<::BIMBase::BPEntityId> entities;
	for (int i = 0; i < 2; i++)
	{
		getEntity("选择对应的配筋面和作为偏移基准的钢筋", arrEnt);
		if (arrEnt.size() != 1)
			return;

		tempEnt = pProject->getEntityById(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		PString pstrClassName;
		tempEnt->getClassName(pstrClassName);
		if (pstrClassName == PBM_CLASS_ReinforcementFace_W)
			reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));
		else if (pstrClassName == PBM_CLASS_LineRebar_W)
			rein.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));

		entities.insert(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		BIMBase::Core::BPViewShowUtil::hideEntities(entities, pViewPort->getViewNumber(), true);
		arrEnt.clear();
		pViewPort->forceHealImmediate();
	}
	BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
	pViewPort->forceHealImmediate();
	PModelId modelId = tempEnt->getBPModel()->getModelId();

	vector<GePoint3d> vecRectPts;
	vecRectPts.clear();
	int nEntityID = getFaceRange3d(reinFace, vecRectPts);
	tempEnt->getBPProject()->getEntityById((BPEntityId(modelId,nEntityID)))->deleteFromModel();
	double  dDiagonallineLength = 0.0;
	for (auto iter_pt : vecRectPts)
		if (vecRectPts[0].distance(iter_pt) > dDiagonallineLength)
			dDiagonallineLength = vecRectPts[0].distance(iter_pt);
	GePoint3d ptReinMid = GePoint3d::create(
		(rein.m_ptStart.x + rein.m_ptEnd.x) / 2,
		(rein.m_ptStart.y + rein.m_ptEnd.y) / 2,
		(rein.m_ptStart.z + rein.m_ptEnd.z) / 2);
	GeVec3d vecMS = GeVec3d::createByStartEndNormalize(ptReinMid, rein.m_ptStart);
	rein.m_ptStart = GePoint3d::create(
		ptReinMid.x + vecMS.x * 0.5 * dDiagonallineLength,
		ptReinMid.y + vecMS.y * 0.5 * dDiagonallineLength,
		ptReinMid.z + vecMS.z * 0.5 * dDiagonallineLength);
	GeVec3d vecME = GeVec3d::createByStartEndNormalize(ptReinMid, rein.m_ptEnd);
	rein.m_ptEnd = GePoint3d::create(
		ptReinMid.x + vecME.x * 0.5 * dDiagonallineLength,
		ptReinMid.y + vecME.y * 0.5 * dDiagonallineLength,
		ptReinMid.z + vecME.z * 0.5 * dDiagonallineLength);

	//选择点
	double point1[3];
	getPoint(nullptr, "选择排列起点", point1);
	GePoint3d ptStart = GePoint3d::create(point1[0], point1[1], point1[2]);
	double point2[3];
	getPoint(nullptr, "选择排列终点", point2);
	GePoint3d ptEnd = GePoint3d::create(point2[0], point2[1], point2[2]);

	tempEnt->getBPProject()->getEntityById((BPEntityId(modelId, nEntityID)))->deleteFromModel();
	RebarSystemExport::CreateLayoutRebarGroup2PlaneByReinNum(vecRebar, reinFace, rein, ptStart, ptEnd, 200, 8, 300, 100, modelId);
}
void TestCreateHoopRebar()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return;
	BPModelP ptrNowModel = pProject->loadModelById(pProject->getActiveModel()->getModelId());

	vector<GePoint3d> vecTempPts;
	double TempPoint[3];
	for (int i = 0; i < 4; i++)
	{
		getPoint(nullptr, "选择点", TempPoint);
		vecTempPts.push_back(GePoint3d::create(TempPoint[0], TempPoint[1], TempPoint[2]));
	}

	BPEntityPtr entSelect = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	RebarSystemExport::CreateHoopRebar(pProject, ptrNowModel->getModelId(), entSelect, vecTempPts);//箍筋
	//RebarSystemExport::CreatePointRebar(pProject, ptrNowModel->getModelId(), vecTempPts);//单钢筋

}
void TestCreatePointRebar()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (!pProjectManager)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
		return;
	BPModelP ptrNowModel = pProject->loadModelById(pProject->getActiveModel()->getModelId());

	vector<GePoint3d> vecTempPts;
	double TempPoint[3];
	for (int i = 0; i < 4; i++)
	{
		getPoint(nullptr, "选择点", TempPoint);
		vecTempPts.push_back(GePoint3d::create(TempPoint[0], TempPoint[1], TempPoint[2]));
	}

	RebarSystemExport::CreatePointRebar(pProject, ptrNowModel->getModelId(), vecTempPts);//单钢筋
}
void TestCreatreHoopGroupByOffset()
{
	vector<BPEntityId> vecRebar;
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	TbdpRebarFace reinFace;
	TbdpHoopRebar rein;
	BPEntityPtr tempEnt;

	std::vector<AdsEntity> arrEnt;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择对应的配筋面和作为偏移基准的钢筋："));
	BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (pViewPort == nullptr)
		return;
	::p3d::pset<::BIMBase::BPEntityId> entities;
	for (int i = 0; i < 2; i++)
	{
		getEntity("选择对应的配筋面和作为偏移基准的钢筋", arrEnt);
		if (arrEnt.size() != 1)
			return;

		tempEnt = pProject->getEntityById(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		PString pstrClassName;
		tempEnt->getClassName(pstrClassName);
		if (pstrClassName == PBM_CLASS_ReinforcementFace_W)
			reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));
		else if (pstrClassName == PBM_CLASS_HoopRein_W)
			rein.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));

		entities.insert(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		BIMBase::Core::BPViewShowUtil::hideEntities(entities, pViewPort->getViewNumber(), true);
		arrEnt.clear();
		pViewPort->forceHealImmediate();
	}
	BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
	pViewPort->forceHealImmediate();
	PModelId modelId = tempEnt->getBPModel()->getModelId();
	//选择点
	double point1[3];
	getPoint(nullptr, "选择排列起点", point1);
	GePoint3d ptStart = GePoint3d::create(point1[0], point1[1], point1[2]);
	double point2[3];
	getPoint(nullptr, "选择排列终点", point2);
	GePoint3d ptEnd = GePoint3d::create(point2[0], point2[1], point2[2]);

	RebarSystemExport::CreatreHoopGroupByOffset(vecRebar, reinFace, rein, ptStart, ptEnd, 200, 100, 100, modelId);
	//RebarSystemExport::CreatreHoopGroupByReinNum(vecRebar, reinFace, rein, ptStart, ptEnd, 200, 10, 300, 100, modelId);
	//RebarSystemExport::CreatreHoopGroupByGroupOffset(vecRebar, reinFace, rein, ptStart, ptEnd, 200,100, 8,modelId);
}

void TestCreatreHoopGroupByReinNum()
{
	vector<BPEntityId> vecRebar;
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	TbdpRebarFace reinFace;
	TbdpHoopRebar rein;
	BPEntityPtr tempEnt;

	std::vector<AdsEntity> arrEnt;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择对应的配筋面和作为偏移基准的钢筋："));
	BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (pViewPort == nullptr)
		return;
	::p3d::pset<::BIMBase::BPEntityId> entities;
	for (int i = 0; i < 2; i++)
	{
		getEntity("选择对应的配筋面和作为偏移基准的钢筋", arrEnt);
		if (arrEnt.size() != 1)
			return;

		tempEnt = pProject->getEntityById(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		PString pstrClassName;
		tempEnt->getClassName(pstrClassName);
		if (pstrClassName == PBM_CLASS_ReinforcementFace_W)
			reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));
		else if (pstrClassName == PBM_CLASS_HoopRein_W)
			rein.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));

		entities.insert(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		BIMBase::Core::BPViewShowUtil::hideEntities(entities, pViewPort->getViewNumber(), true);
		arrEnt.clear();
		pViewPort->forceHealImmediate();
	}
	BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
	pViewPort->forceHealImmediate();
	PModelId modelId = tempEnt->getBPModel()->getModelId();
	//选择点
	double point1[3];
	getPoint(nullptr, "选择排列起点", point1);
	GePoint3d ptStart = GePoint3d::create(point1[0], point1[1], point1[2]);
	double point2[3];
	getPoint(nullptr, "选择排列终点", point2);
	GePoint3d ptEnd = GePoint3d::create(point2[0], point2[1], point2[2]);

	RebarSystemExport::CreatreHoopGroupByReinNum(vecRebar, reinFace, rein, ptStart, ptEnd, 200, 100, modelId);
}
void TestCreatreHoopGroupByGroupOffset()
{
	vector<BPEntityId> vecRebar;
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	TbdpRebarFace reinFace;
	TbdpHoopRebar rein;
	BPEntityPtr tempEnt;

	std::vector<AdsEntity> arrEnt;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择对应的配筋面和作为偏移基准的钢筋："));
	BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (pViewPort == nullptr)
		return;
	::p3d::pset<::BIMBase::BPEntityId> entities;
	for (int i = 0; i < 2; i++)
	{
		getEntity("选择对应的配筋面和作为偏移基准的钢筋", arrEnt);
		if (arrEnt.size() != 1)
			return;

		tempEnt = pProject->getEntityById(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		PString pstrClassName;
		tempEnt->getClassName(pstrClassName);
		if (pstrClassName == PBM_CLASS_ReinforcementFace_W)
			reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));
		else if (pstrClassName == PBM_CLASS_HoopRein_W)
			rein.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));

		entities.insert(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		BIMBase::Core::BPViewShowUtil::hideEntities(entities, pViewPort->getViewNumber(), true);
		arrEnt.clear();
		pViewPort->forceHealImmediate();
	}
	BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
	pViewPort->forceHealImmediate();
	PModelId modelId = tempEnt->getBPModel()->getModelId();
	//选择点
	double point1[3];
	getPoint(nullptr, "选择排列起点", point1);
	GePoint3d ptStart = GePoint3d::create(point1[0], point1[1], point1[2]);
	double point2[3];
	getPoint(nullptr, "选择排列终点", point2);
	GePoint3d ptEnd = GePoint3d::create(point2[0], point2[1], point2[2]);

	RebarSystemExport::CreatreHoopGroupByGroupOffset(vecRebar, reinFace, rein, ptStart, ptEnd, 200,100, 100,modelId);
}
void TestCreatreGradualHoopGroup()
{
	vector<BPEntityId> vecRebar;
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	if (pProject == nullptr)
		return;

	TbdpRebarFace reinFace;
	TbdpHoopRebar rein;
	BPEntityPtr tempEnt;
	BPEntityPtr  EntFacePtr;

	std::vector<AdsEntity> arrEnt;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择对应的配筋面和作为偏移基准的钢筋："));
	BIMBase::Core::BPViewportP pViewPort = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (pViewPort == nullptr)
		return;
	::p3d::pset<::BIMBase::BPEntityId> entities;
	for (int i = 0; i < 2; i++)
	{
		getEntity("选择对应的配筋面和作为偏移基准的钢筋", arrEnt);
		if (arrEnt.size() != 1)
			return;

		tempEnt = pProject->getEntityById(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		PString pstrClassName;
		tempEnt->getClassName(pstrClassName);
		if (pstrClassName == PBM_CLASS_ReinforcementFace_W)
		{
			reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));
		}
		else
		{
			EntFacePtr = tempEnt;
		}
		entities.insert(BPEntityId(PModelId(arrEnt[0].modelId), PEntityId(arrEnt[0].entityId)));
		BIMBase::Core::BPViewShowUtil::hideEntities(entities, pViewPort->getViewNumber(), true);
		arrEnt.clear();
		pViewPort->forceHealImmediate();
	}
	BIMBase::Core::BPViewShowUtil::showEntities(entities, pViewPort->getViewNumber(), true);
	pViewPort->forceHealImmediate();
	PModelId modelId = EntFacePtr->getBPModel()->getModelId();
	RebarSystemExport::CreatreGradualHoopGroup(vecRebar, EntFacePtr, reinFace,2, 200, 10,  modelId);
}
void TestCreateFreePoint()
{
	vector<BPEntityId> vecRebar;
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPGraphicsPtr ptrPhysicalGeometry = pProject->getActiveModel()->createPhysicalGraphics();
	if (ptrPhysicalGeometry.isNull())
		return;
	pProject->getActiveModel()->getModelId();;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"点筋排布创建方式：自由绘制点(Esc键结束)"));

	vector<GePoint3d> vecPts;
	vector<BPEntityId> vecEntitys;
	while (!KEY_DOWN(VK_ESCAPE))
	{
		//选择点
		double point1[3];
		getPoint(nullptr, "", point1);
		GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);
		vecPts.push_back(ptPick);
		GeSphereInfo sphereInfo(ptPick, 10);
		IGeSolidBasePtr ptrExtrusion = IGeSolidBase::createGeSphere(sphereInfo);

		BPGraphicsPtr ptrPhysicalGeometry = pProject->getActiveModel()->createPhysicalGraphics();
		if (ptrPhysicalGeometry.isNull())
			return;
		ptrPhysicalGeometry->addGeSolidBase(*ptrExtrusion);
		vecEntitys.push_back(ptrPhysicalGeometry->save());
	}

	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择需要布置点筋的钢筋"));

	AdsEntity ent;
	double posPick[3] = { 0 };
	int nEntNum = getEntity("", ent, posPick);
	if (ent.modelId <= 0 || ent.entityId <= 0)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	if (pProject->getActiveModel()->getModelId() != ent.modelId)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	BPEntityId pickID = BPEntityId(ent.modelId, ent.entityId);
	BPEntityPtr pickEntPtr = pProject->getEntityById(pickID);
	if (!pickEntPtr)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	PModelId  modelID = pickEntPtr->getBPModel()->getModelId();
	PString pstrClassName;
	pickEntPtr->getClassName(pstrClassName);
	if (pstrClassName != PBM_CLASS_PointRebar_W)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
	TbdpPointRebar pbPointRebar;
	pbPointRebar.initFromData(*BPDataUtil::getDataOnEntity(*pickEntPtr));
	PModelId modelId = pickEntPtr->getBPModel()->getModelId();
	RebarSystemExport::CreateFreePoint(vecRebar, vecPts, pickEntPtr, modelId);
}
void TestCreateLoopArray()
{
	vector<BPEntityId> vecRebar;
	vecRebar.clear();
	double point1[3];
	getPoint(nullptr, "", point1);
	GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

	int nStatus;
	PString psInfo;
	BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (NULL == vp)
		return;
	BPPickDataPtr path = BPEntityLocateManager::getInstance().
		doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
	if (path == NULL)
	{
		AfxMessageBox(L"请拾取有效的圆类曲线！");
		return;
	}

	BIMBase::Core::BPEntityP  pSelEnt = path->GetHeadElem();
	if (pSelEnt == nullptr)
		return;
	BPGeomDetail datai = path->getGeomDetailCR();

	BPPickGeomType eTypePick = datai.getGeomType();
	if (eTypePick == BPPickGeomType::enArc)
	{
		IGeCurveBaseCP ptrGeoBase = datai.getCurveBase();
		if (ptrGeoBase == NULL || !ptrGeoBase->isValidGeom())
			return;
		GeEllipse3d arc;
		if (!ptrGeoBase->getEllipse(arc))
			return;

		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择需要布置点筋的钢筋"));
		AdsEntity ent;
		double posPick[3] = { 0 };
		int nEntNum = getEntity("", ent, posPick);
		if (ent.modelId <= 0 || ent.entityId <= 0)
			return;

		BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
		if (pProjectManager == nullptr)
			return;
		BPProjectP pProject = pProjectManager->getMainProject();
		if (pProject == nullptr)
			return;
		if (pProject->getActiveModel()->getModelId() != ent.modelId)
			return;
		BPEntityId pickID = BPEntityId(ent.modelId, ent.entityId);
		BPEntityPtr pickEntPtr = pProject->getEntityById(pickID);
		if (!pickEntPtr)
			return;
		PModelId  modelID = pickEntPtr->getBPModel()->getModelId();
		PString pstrClassName;
		pickEntPtr->getClassName(pstrClassName);
		if (pstrClassName != PBM_CLASS_PointRebar_W)
			return;
		GeMatrix4d TransForm = datai.getTransform();
		RebarSystemExport::CreateLoopArray(vecRebar, arc, TransForm, pickEntPtr, 20);
	}
	else
	{
		AfxMessageBox(L"请拾取圆类曲线！");
		return;
	}
}
void  TestShow2D_or_3D()
{
	vector<BPEntityId> vecRebar;
	vecRebar.clear();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPGraphicsPtr ptrPhysicalGeometry = pProject->getActiveModel()->createPhysicalGraphics();
	if (ptrPhysicalGeometry.isNull())
		return;
	pProject->getActiveModel()->getModelId();;
	vector<BPEntityId> vecEntitys;
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择需要布置点筋的钢筋"));
	AdsEntity ent;
	double posPick[3] = { 0 };
	int nEntNum = getEntity("", ent, posPick);
	BPEntityId pickID = BPEntityId(ent.modelId, ent.entityId);
	BPEntityPtr pickEntPtr = pProject->getEntityById(pickID);
	if (!pickEntPtr)
	{
		for (auto iter_ID : vecEntitys)
			pProject->getEntityById(iter_ID)->deleteFromModel();
		return;
	}
		RebarSystemExport::Show2D_or_3D();
}

void TestCreateLineArray()
{
	BPEntityPtr pickEntPtr = BPSelectionSetManager::getInstance().getEntityByIndex(0);

	vector<GePoint3d> vecPts;
	for (int i = 0; i < 2; i++)
	{
		//选择点
		double point1[3];
		getPoint(nullptr, "", point1);
		GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

		vecPts.push_back(ptPick);
	}

	vector<BPEntityId> vecRebar;
	//RebarSystemExport::CreateLineArray(vecRebar, vecPts[0], vecPts[1], pickEntPtr, 0, 200, 20);
	//RebarSystemExport::CreateLineArray(vecRebar, vecPts[0], vecPts[1], pickEntPtr, 1, 200, 30);
	RebarSystemExport::CreateLineArray(vecRebar, vecPts[0], vecPts[1], pickEntPtr, 2, 200, 10);
}

void TestMoveRebar()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
	{
		return;
	}
	BPProjectP pProject = pProjectManager->getMainProject();
	if (!pProject)
	{
		return;
	}

	double point1[3];
	getPoint(nullptr, "", point1);
	GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);
	
	auto pActiveModel = pProject->getActiveModel();
	if (!pActiveModel)
	{
		return;
	}

	if (BPSelectionSetManager::getInstance().getCount() <= 0)
	{
		return;
	}
	
	auto en = BPSelectionSetManager::getInstance().getEntityByIndex(0);

	// x->getClassName();
	
	// 获取当前视口(后面 BPEntityLocateManager::getInstance().doLocatePickData 使用)
	auto vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (!vp)
	{
		return;
	}
	int nStatus;
	PString psInfo;
	// 获取选择 数据
	BPPickDataPtr pickData = BPEntityLocateManager::getInstance().doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
	if (pickData == NULL)
	{
		AfxMessageBox(L"请拾取有效的平面！");
		return;
	}
#if 0
	// 获取选择 实体 类名.
	p3d::PString strClassName("");
	strClassName.append(L"UNKNOWN");
	pickData->getEntity()->getClassName(strClassName);
	
	AfxMessageBox(strClassName.c_str());
#endif
	std::vector<BPEntityPtr> entitys;
	entitys.push_back(pickData->getHeadEntity());
	
	// 手动构建一个 沿Z轴平移的 转换.
	GeTransform transform;
	transform.setByValues(
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, -100
	);
	MoveRebar(entitys, transform);
}

void TestGetrebarAndRebarGroup()
{
	vector<BPEntityId> vecRebarIDs;
	if (BPSelectionSetManager::getInstance().getCount() != 1)
		return;
	BPEntityPtr selsctPtr =BPSelectionSetManager::getInstance().getEntityByIndex(0);
	RebarSystemExport::GetAllRebarFromReinforcementBody(vecRebarIDs, selsctPtr->getEntityId());

	vector<ReinDataFun::ReinGroupData*> vecRebars;
	RebarSystemExport::GetAllRebarGroupFromReinforcementBody(vecRebars, selsctPtr->getEntityId());
	int nNum = 0;
}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(L"TestFaceOffset", &TestFaceOffset);
BPToolsManager::registerFun(L"TestCreateFaceBy3Pt", &TestCreateFaceBy3Pt);
BPToolsManager::registerFun(L"TestCreateRein", &TestCreateRein);
BPToolsManager::registerFun(L"TestFixOffset", &TestCreateLayoutRebarGroup2PlaneByFixOffset); 
BPToolsManager::registerFun(L"TestCreateHoopRebar", &TestCreateHoopRebar); 
BPToolsManager::registerFun(L"TestCreatePointRebar", &TestCreatePointRebar);
BPToolsManager::registerFun(L"TestCreatreHoopGroupByOffset", &TestCreatreHoopGroupByOffset); 
BPToolsManager::registerFun(L"TestCreatreHoopGroupByReinNum", &TestCreatreHoopGroupByReinNum);
BPToolsManager::registerFun(L"TestCreatreHoopGroupByGroupOffset", &TestCreatreHoopGroupByGroupOffset);

BPToolsManager::registerFun(L"TestCreatreGradualHoopGroup", &TestCreatreGradualHoopGroup);
BPToolsManager::registerFun(L"TestCreateFreePoint", &TestCreateFreePoint); 
BPToolsManager::registerFun(L"TestCreateLineArray", &TestCreateLineArray);
BPToolsManager::registerFun(L"TestCreateLoopArray", &TestCreateLoopArray);
BPToolsManager::registerFun(L"TestShow2D_or_3D", &TestShow2D_or_3D);

BPToolsManager::registerFun(L"TestMoveRebar", &TestMoveRebar);
BPToolsManager::registerFun(L"TestGetrebarAndRebarGroup", &TestGetrebarAndRebarGroup);
AutoDoRegisterFunctionsEnd