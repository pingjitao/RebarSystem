#pragma once
#include "pch.h"
#include "ReinforcementFace.h"



using namespace PBBim::ParametricDesignModel;


#define Property_FaceOutLineType           "FaceOutLineType"
#define Property_vecPtFaceOutLine          "vecPtFaceOutLine"
#define Property_vecNormal			   	   "vecNormal"
#define Property_Offset			   		   "Offset"
#define Property_ptOrigin				   "ptOrigin"
#define Property_vecRebarID				   "vecRebarID"
#define Property_ReinforcementBodyID	   "ReinforcementBodyID"
TbdpRebarFace::TbdpRebarFace()
{
	m_dOffset = 0.0;
}

TbdpRebarFace::~TbdpRebarFace()
{
}

::p3d::P3DStatus TbdpRebarFace::_copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const
{
	if (T_Super::_copyToData(instance, project) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	P3DStatus status;

	status = instance.setValue(Property_FaceOutLineType, BPValue(this->m_nFaceOutLineType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.clearArray(Property_vecPtFaceOutLine);//copy
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	status = instance.addArrayElements(Property_vecPtFaceOutLine, m_vecPtFaceOutLine.size());
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	for (int i = 0; i < m_vecPtFaceOutLine.size(); i++)
	{
		status = instance.setValue(Property_vecPtFaceOutLine, (BPValue)m_vecPtFaceOutLine[i], i);
		if (P3DStatus::SUCCESS != status)
			return P3DStatus::ERROR;
	}

	status = instance.setValue(Property_vecNormal, BPValue(this->m_VecNormal));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_Offset, BPValue(this->m_dOffset));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_ptOrigin, BPValue(this->m_ptOrigin));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	
	status = instance.clearArray(Property_vecRebarID);//copy
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	status = instance.addArrayElements(Property_vecRebarID, m_vecRebarID.size());
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	for (int i = 0; i < m_vecRebarID.size(); i++)
	{
		status = instance.setValue(Property_vecRebarID, (BPValue)m_vecRebarID[i], i);
		if (P3DStatus::SUCCESS != status)
			return P3DStatus::ERROR;
	}

	status = instance.setValue(Property_ReinforcementBodyID, BPValue(this->m_nReinforcementBodyID));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	return SUCCESS;
}

::p3d::P3DStatus TbdpRebarFace::_initFromData(BIMBase::Core::BPDataCR instance)
{
	if (T_Super::_initFromData(instance) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	BPValue value;
	P3DStatus status;

	status = instance.getValue(value, Property_FaceOutLineType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nFaceOutLineType = value.getInteger();

	status = instance.getValue(value, Property_vecPtFaceOutLine);//init
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	int nstrArrayCount = value.getArrayInfo().GetCount();
	for (int i = 0; i < nstrArrayCount; i++)
	{
		status = instance.getValue(value, Property_vecPtFaceOutLine, i);
		if (P3DStatus::SUCCESS != status)
			return P3DStatus::ERROR;
		m_vecPtFaceOutLine.push_back(value.getPoint3D());
	}

	status = instance.getValue(value, Property_vecNormal);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_VecNormal = value.getPoint3D();
	
	status = instance.getValue(value, Property_Offset);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dOffset = value.getDouble();

	status = instance.getValue(value, Property_ptOrigin);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_ptOrigin = value.getPoint3D();

	status = instance.getValue(value, Property_vecRebarID);//init
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	int nArrayIDCount = value.getArrayInfo().GetCount();
	for (int i = 0; i < nArrayIDCount; i++)
	{
		status = instance.getValue(value, Property_vecRebarID, i);
		if (P3DStatus::SUCCESS != status)
			return P3DStatus::ERROR;
		m_vecRebarID.push_back(value.getInteger());
	}

	status = instance.getValue(value, Property_ReinforcementBodyID);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nReinforcementBodyID = value.getInteger();

	return SUCCESS;
}

BIMBase::Core::BPGraphicsPtr TbdpRebarFace::_createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics)
{
    BPModelPtr ptrModel = project.getModelById(modelId);
    if (ptrModel.isNull())
        return NULL;
    BPGraphicsPtr ptrGraphics = ptrModel->createPhysicalGraphics();
    if (ptrGraphics.isNull())
        return NULL;
	if (m_vecPtFaceOutLine.size() < 2)
		return NULL;

	BIMBase::BPColorDef FontColorDef(255, 0, 255);
	UInt32 nColor = BPColorUtil::getEntityColor(FontColorDef, project, true);
	BPSymbology symbLine;
	symbLine.style = 0;  
	symbLine.weight = 1;  
	symbLine.color = nColor; 

	for (auto& iter_pt : m_vecPtFaceOutLine)
		iter_pt = GePoint3d::create(iter_pt.x + m_VecNormal.x * m_dOffset, iter_pt.y + m_VecNormal.y * m_dOffset, iter_pt.z + m_VecNormal.z * m_dOffset);
	

	GeCurveArrayPtr tempCurveArray = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
	switch (m_nFaceOutLineType)
	{
	case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString:
	{
		for (int i = 1; i < m_vecPtFaceOutLine.size(); i++)
		{
			GePoint3d pt1 = m_vecPtFaceOutLine[i - 1];
			GePoint3d pt2 = m_vecPtFaceOutLine[i];
			GeSegment3d LineInfo = GeSegment3d::create(pt1, pt2);
			IGeCurveBasePtr Line = IGeCurveBase::createSegment(LineInfo);
			tempCurveArray->push_back(Line);
		}
		GeSegment3d LineInfo = GeSegment3d::create(m_vecPtFaceOutLine[0], m_vecPtFaceOutLine[m_vecPtFaceOutLine.size() - 1]);
		IGeCurveBasePtr Line = IGeCurveBase::createSegment(LineInfo);
		tempCurveArray->push_back(Line);
		break;
	}
	case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse:
	{
		GePoint3d ptCenter = m_vecPtFaceOutLine[0];
		double  dRadius = m_vecPtFaceOutLine[1].x;
		GeEllipse3d ellipse = GeEllipse3d::createByCircle(ptCenter, GeVec3d::create(m_VecNormal.x, m_VecNormal.y, m_VecNormal.z), dRadius);
		IGeCurveBasePtr ptrCircle = IGeCurveBase::createEllipse(ellipse);
		tempCurveArray->push_back(ptrCircle);
		break;
	}
	default:
		return NULL;
	}

	ptrGraphics->addGeCurveArray(*tempCurveArray, symbLine);

	ptrGraphics->finish();
	return ptrGraphics;
}
