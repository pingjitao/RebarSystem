#pragma once
#include"pch.h"
#include "TbdpHoopRebar.h"
class PointReinProperty : public IToolProperty
{
	enum PointReinPropName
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

		StartOffset,
		EndOffset,
		FaceOffset,
		FaceOutOffset,

		PointReinPropCount
	};

	enum PointReinGroupPropName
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

		GStartOffset,
		GEndOffset,
		GFaceOffset,
		GFaceOutOffset,

		GPointReinGroupPropCount
	};
public:
	PointReinProperty();
	~PointReinProperty();

	//获取属性并且在属性框显示
	virtual void OnPropertyGet(std::vector<BPEntityP> const& refps, PBBimUIProperyList& lst)  override;
	//设置属性框中的值
	virtual TIErrorStatus OnPropertySet(std::vector<BPEntityP> const& refps, int index, PBBimUIPropertyItem const& item) override;
};
