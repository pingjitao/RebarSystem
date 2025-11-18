#pragma once
#include "pch.h"
#include "TbdpHoopRebar.h"
#include "ReinDataFun.h"

#define Property_ForceType					"ForceType"

#define Property_FaceOffset					"FaceOffset"			// 平面内偏移
#define Property_FaceOutOffset				"FaceOutOffset"			// 平面外偏移
#define Property_FaceID						"FaceID"
#define Property_vecPoints					"vecPoints"
#define Property_IsGradual					"IsGradual"				// 是否渐变 

#define Property_SAngleType			   	   "SAngleType"
#define Property_SAngle				   	   "SAngle"					// 起点弯头弯折角度
#define Property_SBuckRadius		   	   "SBuckRadius"			// 起点弯头弯折半径
#define Property_SBuckLength		   	   "SBuckLength"			// 起点弯头弯折长度

#define Property_EAngleType			   	   "EAngleType"
#define Property_EAngle		   			   "EAngle"					// 终点弯头弯折角度
#define Property_EBuckRadius		   	   "EBuckRadius"			// 终点弯头弯折半径
#define Property_EBuckLength		   	   "EBuckLength"			// 终点弯头弯折长度

#define Property_ReferRebarModelID		   "ReferRebarModelID"
#define Property_ReferRebarEntityID		   "ReferRebarEntityID"

#define Property_ReferBendMissType		   "BendMissType"

TbdpHoopRebar::TbdpHoopRebar()
{
}

TbdpHoopRebar::~TbdpHoopRebar()
{
}

::p3d::P3DStatus TbdpHoopRebar::_copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const
{
	if (T_Super::_copyToData(instance, project) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	P3DStatus status;

	status = instance.setValue(Property_ForceType, BPValue(this->m_eForceType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_FaceOffset, BPValue(this->m_dFaceOffset));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_FaceOutOffset, BPValue(this->m_dFaceOutOffset));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR; 

	status = instance.setValue(Property_FaceID, BPValue(this->m_nFaceID));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	instance.clearArray(Property_vecPoints);
	status = instance.addArrayElements(Property_vecPoints, this->m_vecPoints.size());
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	for (int i = 0; i < m_vecPoints.size(); i++)
	{
		status = instance.setValue(Property_vecPoints, (BPValue)m_vecPoints.at(i), i);
		if (P3DStatus::SUCCESS != status)
			return P3DStatus::ERROR;
	}
	
	status = instance.setValue(Property_IsGradual, BPValue(this->m_bIsGradual));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_SAngleType, BPValue(this->m_nSAngleType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_SAngle, BPValue(this->m_dSAngle));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_SBuckRadius, BPValue(this->m_dSBuckRadius));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_SBuckLength, BPValue(this->m_dSBuckLength));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_EAngleType, BPValue(this->m_nEAngleType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_EAngle, BPValue(this->m_dEAngle));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_EBuckRadius, BPValue(this->m_dEBuckRadius));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_EBuckLength, BPValue(this->m_dEBuckLength));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_ReferRebarModelID, BPValue(this->m_nReferRebar_modelId));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_ReferRebarEntityID, BPValue(this->m_nReferRebar_entityId));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_ReferBendMissType, BPValue(this->m_eBendMissType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	return SUCCESS;
}

::p3d::P3DStatus TbdpHoopRebar::_initFromData(BIMBase::Core::BPDataCR instance)
{
	if (T_Super::_initFromData(instance) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	BPValue value;
	P3DStatus status;

	status = instance.getValue(value, Property_ForceType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eForceType = value.getInteger();

	status = instance.getValue(value, Property_FaceOffset);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dFaceOffset = value.getDouble();

	status = instance.getValue(value, Property_FaceOutOffset);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dFaceOutOffset = value.getDouble();

	status = instance.getValue(value, Property_FaceID);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nFaceID = value.getInteger();

	status = instance.getValue(value, Property_RebarType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eRebarType = value.getInteger();

	status = instance.getValue(value, Property_IsGradual);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_bIsGradual = value.getBoolean();

	status = instance.getValue(value, Property_vecPoints);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	int nArrayCount = value.getArrayInfo().GetCount();
	for (int i = 0; i < nArrayCount; i++)
	{
		status = instance.getValue(value, Property_vecPoints, i);
		if (P3DStatus::SUCCESS != status)
			return P3DStatus::ERROR;
		m_vecPoints.push_back(value.getPoint3D());
	}

	status = instance.getValue(value, Property_ShowType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eShowType = value.getInteger();

	status = instance.getValue(value, Property_SAngleType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nSAngleType = value.getInteger();

	status = instance.getValue(value, Property_SAngle);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dSAngle = value.getDouble();

	status = instance.getValue(value, Property_SBuckRadius);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dSBuckRadius = value.getDouble();

	status = instance.getValue(value, Property_SBuckLength);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dSBuckLength = value.getDouble();

	status = instance.getValue(value, Property_EAngleType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nEAngleType = value.getInteger();

	status = instance.getValue(value, Property_EAngle);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dEAngle = value.getDouble();

	status = instance.getValue(value, Property_EBuckRadius);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dEBuckRadius = value.getDouble();

	status = instance.getValue(value, Property_EBuckLength);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dEBuckLength = value.getDouble();

	status = instance.getValue(value, Property_ReferRebarModelID);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nReferRebar_modelId = value.getInteger();
	
	status = instance.getValue(value, Property_ReferRebarEntityID);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nReferRebar_entityId = value.getInteger();

	status = instance.getValue(value, Property_ReferBendMissType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eBendMissType = value.getInteger();

	return SUCCESS;
}

BIMBase::Core::BPGraphicsPtr TbdpHoopRebar::_createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics)
{

	BPModelPtr ptrModel = project.getModelById(modelId);
	if (ptrModel.isNull())
		return NULL;
	BPGraphicsPtr ptrGraphics = ptrModel->createPhysicalGraphics();
	if (ptrGraphics.isNull())
		return NULL;

	//创建起始横截面
	GeCurveArrayPtr ptrOutLinesCir = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
	//创建扫掠线
	GeCurveArrayPtr ptrOutLines = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Open);

	bool bGetPoint = false;

	UInt32 nColor = BPColorUtil::getEntityColor(m_nColor, project, true);
	BPSymbology symbColor;
	symbColor.style = 0;
	symbColor.weight = 5;
	symbColor.color = nColor; //颜色

	if (m_vecPoints.size() <= 2)
		return NULL;

	vector<segLine> vecLine;
	segLine tempLine;
	GePoint3d ptStart = m_vecPoints[0];
	for (int i = 1; i < m_vecPoints.size(); i++)
	{
		tempLine.ptStart = ptStart;
		tempLine.ptEnd = m_vecPoints[i];
		vecLine.push_back(tempLine);
		ptStart = m_vecPoints[i]; 
	}
	//起点弯头
	BPEntityId entFaceID(modelId, m_nFaceID);
	BPEntityPtr facePtr = project.getEntityById(entFaceID);
	p3d::PString pstrName;
	facePtr->getClassName(pstrName);
	if (pstrName != PBM_CLASS_ReinforcementFace_W)
		return NULL;
	TbdpRebarFace  face;
	face.initFromData(*BPDataUtil::getDataOnEntity(*facePtr));
	GeVec3d vecFace = GeVec3d::create(face.m_VecNormal.x, face.m_VecNormal.y, face.m_VecNormal.z);

	double dPISAngle = M_PI - m_dSAngle * M_PI / 180.0;
	GeVec3d vecCir = GeVec3d::createByStartEnd(m_vecPoints[0], m_vecPoints[1]);
	GePoint3d ptLast = GePoint3d::create(0, 0, 0);

	tempLine = vecLine[0];
	GePoint3d ptLastArcEnd;
	GePoint3d lastStartPt, lastEndPt, nowStartPt, nowEndPt;
	pvector<GePoint3d> pts;
	for (int j = 1; j < vecLine.size(); j++)
	{
		segLine loopLine = vecLine[j];
		lastStartPt = tempLine.ptStart;
		lastEndPt = tempLine.ptEnd;
		nowStartPt = loopLine.ptStart;
		nowEndPt = loopLine.ptEnd;
		tempLine = vecLine[j];
		if (lastEndPt.distance(nowStartPt) > 2 * m_dRebarBucking)
			continue;

		GeVec3d last = GeVec3d::createByStartEndNormalize(lastEndPt, lastStartPt);
		GeVec3d now = GeVec3d::createByStartEndNormalize(nowStartPt, nowEndPt);
		GeVec3d vecAngle = last + now;
		vecAngle.normalize();
		double theta = last.getAngleTo(now);
		if (theta < 1e-5 || fabs(theta - M_PI) < 1e-5)
			return NULL;
		double dRadius = m_dRebarBucking / sin(theta / 2);

		GePoint3d ptOffsetAngle = ReinDataFun::getPointByVecAndDistance(lastEndPt, vecAngle, m_dFaceOffset / sin(theta / 2));
		GePoint3d Cir_O = ReinDataFun::getPointByVecAndDistance(ptOffsetAngle, vecAngle, dRadius);

		double dO2Line = m_dRebarBucking / tan(theta / 2);
		GePoint3d t1 = ReinDataFun::getPointByVecAndDistance(ptOffsetAngle, last, dO2Line);
		GePoint3d t2 = ReinDataFun::getPointByVecAndDistance(ptOffsetAngle, now, dO2Line);

		double dAngle2Mid = ptOffsetAngle.distance(Cir_O) - m_dRebarBucking;
		GePoint3d arcMid = ReinDataFun::getPointByVecAndDistance(ptOffsetAngle, vecAngle, dAngle2Mid);


		GeSegment3d temp1Line = GeSegment3d::create(lastStartPt, t1);
		GeSegment3d temp2Line = GeSegment3d::create(t2, nowEndPt);

		GePoint3d retPonit;
		double closestParam;
		GeVec3d VecDir;

		if (temp1Line.projectPointToSegment(retPonit, closestParam, Cir_O))
		{
			VecDir = GeVec3d::createByStartEndNormalize(retPonit, Cir_O);
			lastStartPt = GePoint3d::create(lastStartPt.x + m_dFaceOffset * VecDir.x, lastStartPt.y + m_dFaceOffset * VecDir.y, lastStartPt.z + m_dFaceOffset * VecDir.z);
			//t1 = GePoint3d::create(t1.x + m_dFaceOffset * VecDir.x, t1.y + m_dFaceOffset * VecDir.y, t1.z + m_dFaceOffset * VecDir.z);

			if (j == 1)
			{
				temp1Line = GeSegment3d::create(lastStartPt, t1);
				if (m_eBendMissType == 1)
					temp1Line.point[0] += vecFace * m_dDiameter * 5 / 2;
			}
			else
				temp1Line = GeSegment3d::create(ptLastArcEnd, t1);
			if (!bGetPoint)
			{
				GePoint3d cirStart, cirEnd;
				temp1Line.getStartPoint(cirStart);
				temp1Line.getEndPoint(cirEnd);
				GeEllipse3d bottomCirInfo = GeEllipse3d::createByCircle(cirStart, GeVec3d::createByStartEnd(cirStart, cirEnd), m_dDiameter);
				IGeCurveBasePtr igbttom = IGeCurveBase::createEllipse(bottomCirInfo);
				ptrOutLinesCir->push_back(igbttom);
				bGetPoint = true;
			}

			pts.clear();
			pts.push_back(temp1Line.point[0]);
			pts.push_back(temp1Line.point[1]);
			IGeCurveBasePtr igt1Line = IGeCurveBase::createLineString(pts);
			ptrOutLines->push_back(igt1Line);

			ptrGraphics->addGeCurve(*igt1Line, symbColor);

			if (j == 1)//因为圆角的弯折半径，所以创建起点弯头传入的起止点为temp1Line
			{
				GeCurveArrayPtr curArryStart = ReinDataFun::CreateReinBend(pts[1], pts[0], vecFace, dPISAngle, m_dSBuckRadius, m_dSBuckLength, vecCir, ptLast);

				if (curArryStart != NULL)
				{
					GeCurveArrayPtr ptrStartCir = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
					GeEllipse3d CirInfo = GeEllipse3d::createByCircle(ptLast, vecCir, m_dDiameter);
					IGeCurveBasePtr igbttom = IGeCurveBase::createEllipse(CirInfo);
					ptrStartCir->push_back(igbttom);

					GeSweptBodyInfo sweptBodyStart(curArryStart, ptrStartCir, true);
					IGeSolidBasePtr ptrSweep = IGeSolidBase::createGeSweptBody(sweptBodyStart);
					if (curArryStart->size() == 2 && ptrSweep->isValidNum() && m_eShowType == 1)
						ptrGraphics->addGeSolidBase(*ptrSweep, symbColor);

					ptrGraphics->addGeCurveArray(*curArryStart, symbColor);
				}
			}
		}
		if (temp2Line.projectPointToSegment(retPonit, closestParam, Cir_O))
		{
			VecDir = GeVec3d::createByStartEndNormalize(retPonit, Cir_O);
			nowEndPt = GePoint3d::create(nowEndPt.x + m_dFaceOffset * VecDir.x, nowEndPt.y + m_dFaceOffset * VecDir.y, nowEndPt.z + m_dFaceOffset * VecDir.z);
			//t2 = GePoint3d::create(t2.x + m_dFaceOffset * VecDir.x, t2.y + m_dFaceOffset * VecDir.y, t2.z + m_dFaceOffset * VecDir.z);
			temp2Line = GeSegment3d::create(t2, nowEndPt);
		}

		GeEllipse3d  ArcLine = GeEllipse3d::createByPointsOnEllipse(t1, arcMid, t2);
		IGeCurveBasePtr igArcLine = IGeCurveBase::createEllipse(ArcLine);
		ptrOutLines->push_back(igArcLine);
		ptrGraphics->addGeCurve(*igArcLine, symbColor);

		if (j == vecLine.size() - 1)
		{
			pts.clear();
			pts.push_back(temp2Line.point[0]);
			if (m_eBendMissType == 2)
				temp2Line.point[1] += vecFace * m_dDiameter * 5 / 2;
			pts.push_back(temp2Line.point[1]);
			IGeCurveBasePtr igTempLine = IGeCurveBase::createLineString(pts);
			ptrOutLines->push_back(igTempLine);
			ptrGraphics->addGeCurve(*igTempLine, symbColor);
		}

		ptLastArcEnd = t2;
		tempLine.ptStart = vecLine[j].ptStart;
		tempLine.ptEnd = vecLine[j].ptEnd;


	}
	//终点弯头
	double dPIEAngle = M_PI - m_dEAngle * M_PI / 180.0;
	GeCurveArrayPtr curArryEnd = ReinDataFun::CreateReinBend(pts[0], pts[1], vecFace, dPIEAngle, m_dEBuckRadius, m_dEBuckLength, vecCir, ptLast);
	if (curArryEnd != NULL)
	{
		ptrOutLines->addCurveBaseFromCurveArray(*curArryEnd);
		ptrGraphics->addGeCurveArray(*curArryEnd, symbColor);
	}

	if (ptrOutLines->size() <= 0 || !bGetPoint)
		return NULL;
	GeSweptBodyInfo sweptBody(ptrOutLines, ptrOutLinesCir, true);
	IGeSolidBasePtr ptrSweep = IGeSolidBase::createGeSweptBody(sweptBody);
	if (ptrSweep->isValidNum() && m_eShowType == 1)
		ptrGraphics->addGeSolidBase(*ptrSweep, symbColor);

	return ptrGraphics;
}