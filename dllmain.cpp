// dllmain.cpp : 定义 DLL 的初始化例程。
//
#define DLL_PROCESS_ATTACHNUMEUI   1000000 
#include "pch.h"
#include "framework.h"
#include <afxwin.h>
#include <afxdllx.h>
#include "ToDwg\DomainChangeEventToDWG.h"
#include "ToDwg\ProjectEventToDwg.h"
#include "BPUIFrameWork/BPToolBarUtil.h"
#include "BPPluginManager/BPPluginManagerApi.h"

//实体
#include "TbdpRebar.h"
#include "ReinforcementFace.h"
#include "TbdpLineRebar.h"
#include "TbdpHoopRebar.h"
#include "TbdpPointRebar.h"

//夹点
#include "RebarEditTool.h"

//事件
#include "EntityChangeEvent.h"
#include "ProjectEvent.h"
#include "RButtonClickEvent.h"

class RebarSystemPluginEntry :public BIMBase::Plugin::BPPluginFactory
{
public:
	RebarSystemPluginEntry() {};
	virtual ~RebarSystemPluginEntry() {};
protected:
	//提供加载响应时机，重载但不⽤实现
	virtual void _onLoadPlugin(CWnd* curMainFrame) override
	{
		std::vector<wstring> vecAssembly = BIMBase::Plugin::BPPluginManager::getInstance().getCurPluginAssmebly();
		for (auto it : vecAssembly)
		{//模块加载
			loadPluginAssembly(it);
		}
	}
	//提供卸载响应时机，重载但不⽤实现
	virtual void _onUnLoadPlugin(::BIMBase::Core::BPProjectR curProject)
		override
	{
	}
	//返回插件的信息，重载但不⽤实现
	virtual void _initPluginInformation(::BIMBase::Plugin::PluginInformation& pluginInformation) override
	{
		pluginInformation.m_wsPluginDescribe = L"⼆次开发";
	}
};

static DomainChangeEventToDWG s_DomainChangeEventToDWG;
static ProjectEventToDwg s_ProjectEventToDwg;
static RebarSystemPluginEntry _pluginRebarSystem;
static EntityChangeEvent s_EntityChangeEvent;
static ProjectEvent s_ProjectEvent;
static RButtonClickEvent s_RButtonClickEvent;

PBBIM_IMPLEMENT_EXTENSION_MODULE(RebarSystem);

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

static AFX_EXTENSION_MODULE RebarSystemDLL = { false, nullptr };

extern "C" int APIENTRY
DllMain(HINSTANCE hInstance, DWORD dwReason, LPVOID lpReserved)
{
	// 如果使用 lpReserved，请将此移除
	UNREFERENCED_PARAMETER(lpReserved);

	if (dwReason == DLL_PROCESS_ATTACH)
	{
		//XIEHUIFUN(DLL_PROCESS_ATTACHNUMEUI);
		if (!RebarSystem.AttachInstance(hInstance))
			return 0;
		//插件注册
		BIMBase::Plugin::BPPluginManager::getInstance().registerPlugin(&
			_pluginRebarSystem);

		//事件注册
		BPDomainEventHandleManager::getInstance()->registerDomainEventHandler(BPDomainEnvironment::getInstance()->getDomainCodeByKeyName(L"通用钢筋建模"), &s_DomainChangeEventToDWG);  //出图事件注册
		BPProjectEventListenerCenter::getInstance().addListener(&s_ProjectEventToDwg);  //出图事件注册

		BPEntityChangeEventListenerCenter::getInstance().addHandler(&s_EntityChangeEvent);
		BPProjectEventListenerCenter::getInstance().addListener(&s_ProjectEvent);
		BPViewRButtonClickListenerCenter::getInstance().addListener(
			//BPDomainEnvironment::getInstance()->getDomainCodeByKeyName(L"通用钢筋建模"),
			BPDomainEnvironment::getInstance()->getCurrentDomainCode(),
			&s_RButtonClickEvent);

		//注册运行时类型判断
		//BPObjectExtensionManager::getInstance().registerBPObjectExtension(PBM_SCHEMA_Rebar, PBM_CLASS_Rebar, new TbdpRebarExtension());
		BPObjectExtensionManager::getInstance().registerBPObjectExtension(PBM_SCHEMA_Rebar, PBM_CLASS_LineRebar, new TbdpLineRebarExtension());
		BPObjectExtensionManager::getInstance().registerBPObjectExtension(PBM_SCHEMA_Rebar, PBM_CLASS_HoopRein, new TbdpHoopRebarExtension());
		BPObjectExtensionManager::getInstance().registerBPObjectExtension(PBM_SCHEMA_Rebar, PBM_CLASS_PointRebar, new TbdpPointRebarExtension());
		BPObjectExtensionManager::getInstance().registerBPObjectExtension(PBM_SCHEMA_Rebar, PBM_CLASS_ReinforcementFace, new TbdpRebarFaceExtension());


		//夹点
		std::wstring classname = std::wstring(PBM_SCHEMA_Rebar_W).append(L":").append(PBM_CLASS_Rebar_W);
		BPManipulatorExtensionManager::registerDragManipulatorExtension(classname.c_str(), new RebarDragManipulatorExtension());

		new CDynLinkLibrary(RebarSystemDLL);

	}
	else if (dwReason == DLL_PROCESS_DETACH)
	{
		//插件反注册
		BIMBase::Plugin::BPPluginManager::getInstance().unRegisterPlugin();
		RebarSystem.DetachInstance();
	}
	return 1;   // 确定
}