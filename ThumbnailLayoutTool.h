#pragma once
#include "pch.h"

#include "XThumbnailDefine.h"

#if 0
#include "WDUi//WDUiInc.h"
#include "WDUi/ITracerEvent.h"

#pragma comment(lib, "WDUi.lib")
class ThumbnailLayoutTool : public BIMBase::Core::BPPrimitiveTool,
	public Tracer::ITracerEvent
#else
class ThumbnailLayoutTool : public BIMBase::Core::BPPrimitiveTool
#endif 
{
	DefineSuper(BIMBase::Core::BPPrimitiveTool)
public:
	ThumbnailLayoutTool(const XTHUMBNAIL::XThumbnail *thumbnail, BPEntityId faceId);
	virtual ~ThumbnailLayoutTool();

protected:
	virtual Utf8CP _getToolName() const { return "ThumbnailLayoutTool"; } //获取工具的唯一Id("LayoutLinerDemo")

	//进行数据或状态初始化等操作
	virtual void _onPostInstall() override; //启动工具之后调用
	//重启工具
	virtual void _onRestartTool() override;
	//鼠标左键按下事件
	virtual bool _onDataButton(BPBaseButtonEventCP) override; // BPBaseButtonEventCP —— 按钮事件的上下文参数
	//鼠标右键按下事件
	virtual bool _onResetButton(BPBaseButtonEventCP) override;
	//动态绘制(绘制线段)
	virtual void _onDynamicFrame(BPBaseButtonEventCP) override;
	//鼠标移动事件
	virtual bool _onModelMotion(BPBaseButtonEventCP) override;
private:
	// 布筋面 使用的 原点的 序号。
	int32_t m_nOriginPointIdx = -1;

	// 布筋面 的点...
	const BPEntityId m_FaceEntityId;
	vector<GePoint3d> m_vecFacePoints;

	// 简图
	const XTHUMBNAIL::XThumbnail* m_lpThumbnail;

protected:
	//追踪器事件范例
	/*
	virtual void _onTracerTabEvent(const Tracer::TracerInfo& info) override;
	virtual void _onTracerEditedChanged(const Tracer::TracerInfo& info, int nSelId) override;
	virtual void _onTracerSureBtnClick(const Tracer::TracerInfo& info) override;
	virtual void _onTracerCancelBtnClick() override;
	virtual void _onTracerCoordBtnClick(const Tracer::TracerInfo& info) override;
	virtual void _onTracerEnterEdit() override;
	virtual void _onTracerExitEdit()override;
	*/
};