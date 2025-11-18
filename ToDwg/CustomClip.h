#pragma once




class CustomClip
{
protected:

	virtual ~CustomClip();

public:
    CustomClip();
	static GeCurveArrayPtr GetCurveArrayByPickEntity(BPEntityPtr& ptrEnt);
	static BPModelP GetOrCreateModel(BPProjectP project, std::string modelName);

};