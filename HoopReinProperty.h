#pragma once
#include"pch.h"
#include "TbdpHoopRebar.h"
class HoopReinProperty : public IToolProperty
{
	enum HoopReinPropName
	{
		ReinName = 0,
		Prefix,
		ForceType,
		ReinBody,
		ReinGrade,
		ID,
		Order,
		Diameter,
		ReinBucking,
		ReinColor,
		UnitWeight,

		FaceOffset,
		FaceOutOffset,

		SAngleType,
		SAngle,
		SBuckRadius,
		SBuckLength,
		SLineLength,

		EAngleType,
		EAngle,
		EBuckRadius,
		EBuckLength,
		ELineLength,
		BendMissType,

		HoopReinPropCount
	};

	enum HoopReinGroupPropName
	{
		GReinName = 0,
		GPrefix,
		GForceType,
		GReinBody,
		GReinGrade,
		GDiameter,
		GReinBucking,
		GReinColor,
		OrderG,
		UnitWeightG,

		GFaceOffset,
		GFaceOutOffset,

		GCreateType,
		GReinNum,
		GGEOffset,
		GGroupOffset,

		SAngleTypeG,
		SAngleG,
		SBuckRadiusG,
		SBuckLengthG,
		SLineLengthG,

		EAngleTypeG,
		EAngleG,
		EBuckRadiusG,
		EBuckLengthG,
		ELineLengthG,
		BendMissTypeG,

		GHoopReinGroupPropCount
	};
public:
	HoopReinProperty();
	~HoopReinProperty();

	//获取属性并且在属性框显示
	virtual void OnPropertyGet(std::vector<BPEntityP> const& refps, PBBimUIProperyList& lst)  override;
	//设置属性框中的值
	virtual TIErrorStatus OnPropertySet(std::vector<BPEntityP> const& refps, int index, PBBimUIPropertyItem const& item) override;
};