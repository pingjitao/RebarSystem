#pragma once
#include "pch.h"
#include"TbdpPointRebar.h"
#include "ReinDataFun.h"

class ToolLayoutPointRebar :public BPPrimitiveTool
{
	DefineSuper(BPPrimitiveTool)
public:
	ToolLayoutPointRebar();
	~ToolLayoutPointRebar();

	//工具ID
	virtual Utf8CP _getToolName() const override { return "layoutPointRebar"; }
	//工具启动后响应函数
	virtual void _onPostInstall() override;
	//重启工具响应函数
	virtual void _onRestartTool() override;
	//点击鼠标左键响应函数
	virtual bool _onDataButton(BIMBase::Core::BPBaseButtonEventCP) override;
	//点击鼠标右键响应函数
	virtual bool _onResetButton(BIMBase::Core::BPBaseButtonEventCP) override;
	//动态函数
	virtual void _onDynamicFrame(BIMBase::Core::BPBaseButtonEventCP) override;
	//鼠标移动响应函数，决定是否开启动态函数
	virtual bool _onModelMotion(BIMBase::Core::BPBaseButtonEventCP ev) override;

private:
	TbdpPointRebar pointRein;
	int m_nStep = 0;
};
