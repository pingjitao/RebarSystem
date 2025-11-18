#pragma once

class  TbdpRebarFace;
typedef TbdpRebarFace const& TbdpRebarFaceCR;
typedef TbdpRebarFace& TbdpRebarFaceR;
typedef TbdpRebarFace* TbdpRebarFaceP;
class __declspec(dllexport)TbdpRebarFace : public BIMBase::Data::BPGraphicElement
{
	DefineSuper(BPGraphicElement)
public:
	TbdpRebarFace();
	~TbdpRebarFace();
	virtual Utf8String	 _getSchemaName() const override { return PBM_SCHEMA_Rebar; };
	virtual Utf8String	 _getClassName() const override { return PBM_CLASS_ReinforcementFace; };

	//写
	virtual ::p3d::P3DStatus _copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const override;
	//读
	virtual ::p3d::P3DStatus _initFromData(BIMBase::Core::BPDataCR	instance) override;
	//创
	virtual BIMBase::Core::BPGraphicsPtr _createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics) override;

public:
	int m_nFaceOutLineType;//面轮廓类型
	double  m_dOffset;
	vector<GePoint3d> m_vecPtFaceOutLine;
	GePoint3d m_VecNormal;
	GePoint3d m_ptOrigin;
	vector<int> m_vecRebarID;
	int m_nReinforcementBodyID;
private:
	CREATE(TbdpRebarFace);

};
EXTENSION(TbdpRebarFace);

