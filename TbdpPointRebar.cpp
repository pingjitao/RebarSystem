#include"pch.h"
#include"TbdpPointRebar.h"
#include "ReinDataFun.h"

#define Property_ForceType					"ForceType"

#define Property_StartOffset				"StartOffset"		// 起点保护层
#define Property_EndOffset					"EndOffset"			// 终点保护层
#define Property_FaceOffset					"FaceOffset"		// 平面内偏移
#define Property_FaceOutOffset				"FaceOutOffset"		// 平面外偏移
#define Property_FaceID						"FaceID"
#define Property_vecPoints					"vecPoints"
#define Property_ReferRebarModelID		    "ReferRebarModelID"
#define Property_ReferRebarEntityID		    "ReferRebarEntityID"
TbdpPointRebar::TbdpPointRebar()
{
}

TbdpPointRebar::~TbdpPointRebar()
{
}

::p3d::P3DStatus TbdpPointRebar::_copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const
{
	if (T_Super::_copyToData(instance, project) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	P3DStatus status;

	status = instance.setValue(Property_ForceType, BPValue(this->m_eForceType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_StartOffset, BPValue(this->m_dStartOffset));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_EndOffset, BPValue(this->m_dEndOffset));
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

	status = instance.setValue(Property_ReferRebarModelID, BPValue(this->m_nReferRebar_modelId));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_ReferRebarEntityID, BPValue(this->m_nReferRebar_entityId));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	return SUCCESS;
}

::p3d::P3DStatus TbdpPointRebar::_initFromData(BIMBase::Core::BPDataCR instance)
{
	if (T_Super::_initFromData(instance) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	BPValue value;
	P3DStatus status;

	status = instance.getValue(value, Property_ForceType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eForceType = value.getInteger();

	status = instance.getValue(value, Property_StartOffset);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dStartOffset = value.getDouble();

	status = instance.getValue(value, Property_EndOffset);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dEndOffset = value.getDouble();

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

	status = instance.getValue(value, Property_ReferRebarModelID);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nReferRebar_modelId = value.getInteger();

	status = instance.getValue(value, Property_ReferRebarEntityID);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nReferRebar_entityId = value.getInteger();

	return SUCCESS;
}

BIMBase::Core::BPGraphicsPtr TbdpPointRebar::_createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics)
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

	if (m_vecPoints.size() <= 1)
		return NULL;


	//创建扫掠线
	GeCurveArrayPtr ptrOutLines = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Open);


	//创建起始横截面
	GeCurveArrayPtr ptrOutLinesCir = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
	GeVec3d vecCir = GeVec3d::createByStartEnd(m_vecPoints[0], m_vecPoints[1]);
	GeEllipse3d bottomCirInfo = GeEllipse3d::createByCircle(m_vecPoints[0], vecCir, m_dDiameter);
	IGeCurveBasePtr igbttom = IGeCurveBase::createEllipse(bottomCirInfo);
	ptrOutLinesCir->push_back(igbttom);


	GePoint3d ptLast = m_vecPoints[0];
	GePoint3d ptLastStart = m_vecPoints[0];
	for (int i = 1; i < m_vecPoints.size() - 1; i++)
	{
		GePoint3d ptA = m_vecPoints[i - 1];
		GePoint3d ptB = m_vecPoints[i];
		GePoint3d ptC = m_vecPoints[i + 1];
		GeVec3d vecBA = GeVec3d::createByStartEndNormalize(ptB, ptA);
		GeVec3d vecBC = GeVec3d::createByStartEndNormalize(ptB, ptC);
		GeVec3d vecB_O = vecBA + vecBC;
		vecB_O.normalize();

		double dAngleABC = vecBA.getAngleTo(vecBC);

		double dCotTheta = (1 + cos(dAngleABC)) / sin(dAngleABC);
		GePoint3d ptLastA = m_vecPoints[i] + (vecBA * (m_dRebarBucking * dCotTheta));
		GePoint3d ptLastC = m_vecPoints[i] + (vecBC * (m_dRebarBucking * dCotTheta));
		GePoint3d pt_Arc_Middle = ptB + vecB_O * (m_dRebarBucking / sin(dAngleABC / 2) - m_dRebarBucking);

		if (i == 1)
		{
			GeSegment3d tempLineInfo = GeSegment3d::create(ptA, ptLastA);
			IGeCurveBasePtr tempigLine = IGeCurveBase::createSegment(tempLineInfo);
			ptrOutLines->push_back(tempigLine);
			ptrGraphics->addGeCurve(*tempigLine, symbColor);
		}
		else
		{
			GeSegment3d tempLineInfo = GeSegment3d::create(ptLast, ptLastA);
			IGeCurveBasePtr tempigLine = IGeCurveBase::createSegment(tempLineInfo);
			ptrOutLines->push_back(tempigLine);
			ptrGraphics->addGeCurve(*tempigLine, symbColor);
		}
		GeEllipse3d  ArcLine = GeEllipse3d::createByPointsOnEllipse(ptLastA, pt_Arc_Middle, ptLastC);
		IGeCurveBasePtr igArcLine = IGeCurveBase::createEllipse(ArcLine);
		ptrOutLines->push_back(igArcLine);
		ptrGraphics->addGeCurve(*igArcLine, symbColor);

		ptLast = ptLastC;
	}
	GeSegment3d lastLineInfo = GeSegment3d::create(ptLast, m_vecPoints.back());
	IGeCurveBasePtr lastigLine = IGeCurveBase::createSegment(lastLineInfo);
	ptrOutLines->push_back(lastigLine);
	ptrGraphics->addGeCurve(*lastigLine, symbColor);

	GeSweptBodyInfo sweptBody(ptrOutLines, ptrOutLinesCir, true);
	IGeSolidBasePtr ptrSweep = IGeSolidBase::createGeSweptBody(sweptBody);
	if (ptrSweep->isValidNum() && m_eShowType == 1)
		ptrGraphics->addGeSolidBase(*ptrSweep, symbColor);

	return ptrGraphics;
}
