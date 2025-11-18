#pragma once
#include"pch.h"
#include "TbdpLineRebar.h"
class RebarProperty : public IToolProperty
{
	enum RebarPropName
	{
		ReinNameL,
		PrefixL,
		ReinTypeL,
		ReinBodyL,
		ReinGradeL,
		RebarID,
		Order,
		Radius,
		Color,
		UnitWeight,

		StartOffsetL,
		EndOffsetL,

		SAngleType,
		SAngle,
		SBuckRadius,
		SBuckLength,
		SBendRoatAngle,

		EAngleType,
		EAngle,
		EBuckRadius,
		EBuckLength,
		EBendRoatAngle,

		RebarPropCount,
	};
	enum RebarGroupPropName
	{
		GroupName,
		Prefix,
		ReinType,
		ReinBody,
		ReinGrade,
		ReinRadius,
		ReinBucking,
		ReinColor,
		OrderG,
		UnitWeightG,

		StartOffset,
		EndOffset, 
		FaceOffset,
		CreateType,
		ReinNum,
		GEOffset,
		GroupOffset,
		
		LayerAngle,
		LayerNum,
		LayerOffset,
		LayerGroupOffset,
		LayerType,

		SAngleTypeG,
		SAngleG,
		SBuckRadiusG,
		SBuckLengthG,
		SBendRoatAngleG,

		EAngleTypeG,
		EAngleG,
		EBuckRadiusG,
		EBuckLengthG,
		EBendRoatAngleG,

		RebarGroupPropCount
	};
public:
	RebarProperty();
	~RebarProperty();

	//获取属性并且在属性框显示
	virtual void OnPropertyGet(std::vector<BPEntityP> const& refps, PBBimUIProperyList& lst)  override;
	//设置属性框中的值
	virtual TIErrorStatus OnPropertySet(std::vector<BPEntityP> const& refps, int index, PBBimUIPropertyItem const& item) override;


};