#pragma once
#include "pch.h"
#include "ParametricDesign/ParametricDesignModel/ParametricDesignModelAPI.h"
#include "ParametricDesign/ParametricDesignTool/PBUserToolBase.h"
#include "ParametricDesign/ParametricDesignModel/PBPrSection.h"
#include "ParametricDesign/ParametricCore/SelPolyfaceInfo.h"
#include "ReinDataFun.h"
#include "ReinforcementFace.h"

using namespace PBBim::ParametricDesignModel;
using namespace ReinDataFun;

class  ToolCreateReinFace :public PBEditToolBase
{
	DEFINE_P_SUPER(PBEditToolBase)
public:
	ToolCreateReinFace();
	virtual ~ToolCreateReinFace();

	vector<IBPObjectPtr> m_vctOtherObjects;

	void _getSelectObject(BPBaseButtonEventCP ev);
	PBPrSection face;

protected:
	virtual Utf8CP	PB_GetToolId() const override { return "layoutReinFace"; }
	virtual void PB_OnPostInstall() override;
	virtual void PB_OnRestartTool() override;
	virtual bool PB_OnDataButton(BPBaseButtonEventCP ev) override;
	virtual bool PB_OnResetButton(BPBaseButtonEventCP ev) override;
	virtual void PB_ExitTool()override;
	virtual void _onReceive(Utf8CP messageType, JsonValueCR messageDataObj) override;
	virtual void _onRedrawInit(BPViewContextP) override;
protected:
	bool      _findSection(GePlane3d& plane, GeRotMatrix& rot, BPBaseButtonEventCP ev);
	GeCurveArrayPtr m_curveArray;

protected:
	BPViewportP m_pViewport; //所选平面所在视口

private:
	TbdpRebarFace m_face;
	GePlane3d m_plane;
	GeRotMatrix m_rot;   //所选面的rotMatrix
	PBPrSectionP m_ptrSection;
};

