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

class  ToolCreateReinFaceBy3pt :public BPPrimitiveTool
{
	DEFINE_P_SUPER(BPPrimitiveTool)
public:
	ToolCreateReinFaceBy3pt();
	virtual ~ToolCreateReinFaceBy3pt();

	vector<IBPObjectPtr> m_vctOtherObjects;

	PBPrSection face;

protected:
	virtual Utf8CP	_getToolName() const override { return "layoutReinFaceBy3pt"; }
	virtual void _onPostInstall() override;
	virtual void _onRestartTool() override;
	virtual bool _onDataButton(BPBaseButtonEventCP ev) override;
	virtual bool _onResetButton(BPBaseButtonEventCP ev) override;
	virtual void _exitTool()override;

protected:
	GeCurveArrayPtr m_curveArray;

protected:
	BPViewportP m_pViewport; //所选平面所在视口

private:
	TbdpRebarFace m_face;
	vector<GePoint3d> m_vecPts;
	GePlane3d m_plane;
	GeRotMatrix m_rot;   //所选面的rotMatrix
	PBPrSectionP m_ptrSection;
	BPGraphicsPtr m_ReinBodyGraphic;
	BPEntityPtr m_ptrReinBody;
	p3d::pvector<p3d::PolyfaceHandlePtr> m_meshData;
	int m_nStep = 0;
};
