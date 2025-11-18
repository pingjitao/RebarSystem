#pragma once
#include "pch.h"

#include "ParametricDesign/ParametricDesignModel/ParametricDesignModelAPI.h"
#include "ParametricDesign/ParametricDesignTool/PBUserToolBase.h"
#include "ParametricDesign/ParametricDesignModel/PBPrSection.h"
using namespace PBBim::ParametricDesignModel;

class ReinforcementBody;
typedef ReinforcementBody const& ReinforcementBodyCR;
typedef ReinforcementBody& ReinforcementBodyR;
typedef ReinforcementBody* ReinforcementBodyP;
typedef RefCountedPtr<ReinforcementBody> ReinforcementBodyPtr;

class __declspec(dllexport)ReinforcementBody : public BIMBase::Data::BPNonGraphicElement
{
	DefineSuper(BPNonGraphicElement)
public:
	ReinforcementBody();
	~ReinforcementBody();

	virtual Utf8String	 _getSchemaName() const override { return PBM_SCHEMA_Rebar; };
	virtual Utf8String	 _getClassName() const override { return PBM_CLASS_ReinforcementBody; };

	//写数据
	//virtual ::p3d::P3DStatus _copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const override;
	//读数据
	//virtual ::p3d::P3DStatus _initFromData(BIMBase::Core::BPDataCR	instance) override;

	::p3d::P3DStatus __createNoGraphicElement(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId,BPEntityId entityID);
public:
	void bindReinWithObjects();

public:
	int eBodyType;			//配筋体类别
	int eConcreteGrade;		//混凝土等级
	CString m_strName;		//配筋体名称
	int m_nEntityID;		//绑定的实体ID
	vector<PBPrSectionPtr> vecFaceGroup;//剖切面组
private:
	CREATE(ReinforcementBody);

};
EXTENSION(ReinforcementBody);