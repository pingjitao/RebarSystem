#pragma once
class ModelUnit
{
protected:

	virtual ~ModelUnit();

public:
	ModelUnit();

	static BPModelPtr GetModelByName(BPProjectP pProject, p3d::PString strModelName);
	static PBModelInfoPtr GetModelInfoByName(BPProjectP pProject, p3d::PString strModelName);
	static void GetModelToView(BPProjectP pProject, p3d::PString strModelName, PString strViewCaption = L"");
	static BPModelPtr CreateModel(p3d::PString strModelName, p3d::platform::P3DModelType modelType = P3DModelType::enSheet);
	static GePoint3d CalculateModelCenter(BPModelPtr pModel);
	static bool CurrentActiveModeIs3D();
};

