#pragma once
#include "pch.h"
#include "TbdpRebar.h"
#include "ReinDataFun.h"

Tbdp::TbdpRebar::TbdpRebar()
{
}

Tbdp::TbdpRebar::~TbdpRebar()
{
}

::p3d::P3DStatus Tbdp::TbdpRebar::_copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const
{
	if (T_Super::_copyToData(instance, project) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	P3DStatus status;

	status = instance.setValue(Property_RebarName, BPValue(this->m_strRebarName.c_str()));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_Prefix, BPValue(this->m_strPrefix.c_str()));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_RebarType, BPValue(this->m_eRebarType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_RebarBody, BPValue(this->m_strRebarBody.c_str()));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_RebarGrade, BPValue(this->m_eRebarGrade));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_Diameter, BPValue(this->m_dDiameter));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_RebarBucking, BPValue(this->m_dRebarBucking));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_Color, BPValue(Tbdp::Color_ColorToPoint(this->m_nColor)));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_UnitWeight, BPValue(this->m_dUnitWeight));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_ConnectionType, BPValue(this->m_eConnectionType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_SegmentLength, BPValue(this->m_dSegmentLength));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_AcrossCuttingLength, BPValue(this->m_dAcrossCuttingLength));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_RebarID, BPValue(this->m_nID));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_Order, BPValue(this->m_strOrder.c_str()));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	status = instance.setValue(Property_ShowType, BPValue(this->m_eShowType));
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;

	return SUCCESS;
}

::p3d::P3DStatus Tbdp::TbdpRebar::_initFromData(BIMBase::Core::BPDataCR instance)
{
	if (T_Super::_initFromData(instance) != P3DStatus::SUCCESS)
		return P3DStatus::ERROR;

	BPValue value;
	P3DStatus status;

	status = instance.getValue(value, Property_RebarName);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_strRebarName = value.getWString().c_str();

	status = instance.getValue(value, Property_Prefix);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_strPrefix = value.getWString().c_str();

	status = instance.getValue(value, Property_RebarType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eRebarType = value.getInteger();

	status = instance.getValue(value, Property_RebarBody);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_strRebarBody = value.getWString().c_str();

	status = instance.getValue(value, Property_RebarGrade);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eRebarGrade = value.getInteger();

	status = instance.getValue(value, Property_Diameter);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dDiameter = value.getDouble();

	status = instance.getValue(value, Property_RebarBucking);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dRebarBucking = value.getDouble();

	status = instance.getValue(value, Property_Color);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nColor = Tbdp::Color_PointToColor(value.getPoint3D());

	status = instance.getValue(value, Property_UnitWeight);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dUnitWeight = value.getDouble();

	status = instance.getValue(value, Property_ConnectionType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eConnectionType = value.getInteger();

	status = instance.getValue(value, Property_SegmentLength);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dSegmentLength = value.getDouble();

	status = instance.getValue(value, Property_AcrossCuttingLength);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_dAcrossCuttingLength = value.getDouble();

	status = instance.getValue(value, Property_RebarID);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_nID = value.getInteger();

	status = instance.getValue(value, Property_Order);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_strOrder = value.getWString().c_str();

	status = instance.getValue(value, Property_ShowType);
	if (P3DStatus::SUCCESS != status)
		return P3DStatus::ERROR;
	m_eShowType = value.getInteger();

	return SUCCESS;
}

BIMBase::BPColorDef Tbdp::Color_PointToColor(GePoint3d ptColor)
{
	BIMBase::BPColorDef nColorDef(ptColor.x, ptColor.y, ptColor.z);
	return nColorDef;
}

GePoint3d Tbdp::Color_ColorToPoint(BIMBase::BPColorDef Color)
{
	GePoint3d retPtColor = GePoint3d::create(Color.m_rgb.red, Color.m_rgb.green, Color.m_rgb.blue);
	return retPtColor;
}
