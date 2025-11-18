#pragma once
#include "pch.h"
#include "TbdpLineRebar.h"
#include "ReinDataFun.h"

#define Property_ptStart			   	   "ptStart"
#define Property_ptEnd			   		   "ptEnd"

#define Property_StartOffset			   "StartOffset"
#define Property_EndOffset			   	   "EndOffset"
#define Property_FaceID			   		   "FaceID"

#define Property_SAngleType			   	   "SAngleType"
#define Property_SAngle				   	   "SAngle"
#define Property_SBuckRadius		   	   "SBuckRadius"
#define Property_SBuckLength		   	   "SBuckLength"
#define Property_SBendRoatAngle			   "SBendRoatAngle"

#define Property_EAngleType			   	   "EAngleType"
#define Property_EAngle		   			   "EAngle"
#define Property_EBuckRadius		   	   "EBuckRadius"
#define Property_EBuckLength		   	   "EBuckLength"
#define Property_EBendRoatAngle			   "EBendRoatAngle"

#define Property_ShowType				   "ShowType"
#define Property_ReferRebarModelID		   "ReferRebarModelID"
#define Property_ReferRebarEntityID		   "ReferRebarEntityID"



TbdpLineRebar::TbdpLineRebar()
{
}

TbdpLineRebar::~TbdpLineRebar()
{
}

::p3d::P3DStatus TbdpLineRebar::_copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const
{
	if (T_Super::_copyToData(instance, project) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	P3DStatus status;

	status = instance.setValue(Property_ptStart, BPValue(this->m_ptStart));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_ptEnd, BPValue(this->m_ptEnd));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_StartOffset, BPValue(this->m_dStartOffset));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_EndOffset, BPValue(this->m_dEndOffset));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_FaceID, BPValue(this->m_nFaceID));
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

	status = instance.setValue(Property_SBendRoatAngle, BPValue(this->m_dSBendRoatAngle));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_EBendRoatAngle, BPValue(this->m_dEBendRoatAngle));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	return SUCCESS;
}

::p3d::P3DStatus TbdpLineRebar::_initFromData(BIMBase::Core::BPDataCR instance)
{
	if (T_Super::_initFromData(instance) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	BPValue value;
	P3DStatus status;

	status = instance.getValue(value, Property_ptStart);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_ptStart = value.getPoint3D();

	status = instance.getValue(value, Property_ptEnd);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_ptEnd = value.getPoint3D();

	status = instance.getValue(value, Property_StartOffset);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dStartOffset = value.getDouble();

	status = instance.getValue(value, Property_EndOffset);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dEndOffset = value.getDouble();

	status = instance.getValue(value, Property_FaceID);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nFaceID = value.getInteger(); 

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

	status = instance.getValue(value, Property_SBendRoatAngle);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dSBendRoatAngle = value.getDouble();

	status = instance.getValue(value, Property_EBendRoatAngle);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dEBendRoatAngle = value.getDouble();

	return SUCCESS;
}

BIMBase::Core::BPGraphicsPtr TbdpLineRebar::_createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics)
{
	BPModelPtr ptrModel = project.getModelById(modelId);
	if (ptrModel.isNull())
		return NULL;
	BPGraphicsPtr ptrGraphics = ptrModel->createPhysicalGraphics();
	if (ptrGraphics.isNull())
		return NULL;

	UInt32 nColor = BPColorUtil::getEntityColor(m_nColor, project, true);
	BPSymbology symbColor;
	symbColor.style = 0;
	symbColor.weight = 5;
	symbColor.color = nColor; //颜色

	//创建扫掠线
	GeCurveArrayPtr ptrOutLines = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Open);
	GeVec3d vecCir = GeVec3d::createByStartEnd(m_ptStart, m_ptEnd);
	GePoint3d ptLast = m_ptEnd;

	//创建起始横截面
	GeCurveArrayPtr ptrOutLinesCir = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
	GeEllipse3d bottomCirInfo = GeEllipse3d::createByCircle(ptLast, vecCir, m_dDiameter);
	IGeCurveBasePtr igbttom = IGeCurveBase::createEllipse(bottomCirInfo);
	ptrOutLinesCir->push_back(igbttom);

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
	double dSBendRoatAngle = M_PI - m_dSBendRoatAngle * M_PI / 180.0;
	GeCurveArrayPtr curArryStart = ReinDataFun::CreateReinBend(m_ptEnd, m_ptStart, vecFace, dPISAngle, m_dSBuckRadius, m_dSBuckLength, vecCir, ptLast, dSBendRoatAngle);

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

	//2.直筋	
	GeSegment3d LineInfo = GeSegment3d::create(m_ptStart, m_ptEnd);
	IGeCurveBasePtr igLine = IGeCurveBase::createSegment(LineInfo);
	ptrOutLines->push_back(igLine);

	double dPIEAngle = M_PI - m_dEAngle * M_PI / 180.0;
	double dEBendRoatAngle = M_PI - m_dEBendRoatAngle * M_PI / 180.0;
	GeCurveArrayPtr curArryEnd = ReinDataFun::CreateReinBend(m_ptStart, m_ptEnd, vecFace, dPIEAngle, m_dEBuckRadius, m_dEBuckLength, vecCir, ptLast, dEBendRoatAngle);
	if (curArryEnd != NULL)
	{
		ptrOutLines->addCurveBaseFromCurveArray(*curArryEnd);
		ptrGraphics->addGeCurveArray(*curArryEnd, symbColor);
	}
	ptrGraphics->addGeCurve(*igLine, symbColor);

	GeSweptBodyInfo sweptBody(ptrOutLines, ptrOutLinesCir, true);
	IGeSolidBasePtr ptrSweep = IGeSolidBase::createGeSweptBody(sweptBody);
	if (ptrSweep->isValidNum() && m_eShowType == 1)
		ptrGraphics->addGeSolidBase(*ptrSweep, symbColor);
	return ptrGraphics;//GeTorusPipeInfo
}