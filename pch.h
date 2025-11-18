// pch.h: 这是预编译标头文件。
// 下方列出的文件仅编译一次，提高了将来生成的生成性能。
// 这还将影响 IntelliSense 性能，包括代码完成和许多代码浏览功能。
// 但是，如果此处列出的文件中的任何一个在生成之间有更新，它们全部都将被重新编译。
// 请勿在此处添加要频繁更新的文件，这将使得性能优势无效。

#ifndef PCH_H
#define PCH_H

// 添加要在此处预编译的标头
#include "framework.h"

#endif //PCH_H
#include <array>
#include <stack>
#include <vector>
#include <map>
#include <algorithm>
//平台相关
#include "BPExportMacros.h"
#include "PKPMExportMacros.h"
#include "P3DDC/P3DDCAPI.h"
#include "P3DGeomBase/P3DGeomBasePublicAPI.h"
#include "P3DGeomObject/P3DGeomObjectPublicAPI.h"
#include "JsonCpp/JsonCppAPI.h"
#include "BPBase/BPBaseAPI.h"
#include "BPData/BPDataAPI.h"
#include "BPDisplay/BPDisplayAPI.h"
#include "BPDataCore/BPDataCoreDef.h"
#include "BPDataCore/BPDataCoreAPI.h"
#include "BPDataCore/BPPlacement.h"
#include "BPDataCore/BPDomainDataInitManager.h"
#include "BPDataCore/BPGraphicElement.h"
#include "BPDataCore/BPManipulatorManager.h"
#include "BPInteraction/BPInteractionAPI.h"
#include "BPFrame/BPFrameAPI.h"
#include "BPSolidCore/BPSolidCoreAPI.h"
#include "BPBase/BPPlatformAPI.h"
#include "BPUIFrameWork/BPUIFrameWorkAPI.h"
#include "BPUIFrameWork/BPUIFrameWorkUtil.h"
#include "BPUIFrameWork/RButtonClickItem.h"
#include "BPUIFrameWork/BPViewRButtonClickListener.h"
#include "BPUIFrameWork/BPViewRButtonClickListenerCenter.h"

#include "BPPrimaryElement/BPPrimaryGeomAPI.h"
#include "Share/TgGe/TgGe.h"
#include "PBBimTools/IToolProperty.h"

#include "BPProjectTreeDef.h"
#include "BPProjectTree.h"
#include "BPProjectTreeManager.h"

//资源切换头文件
#include "PBBimCore/PBBimExtensionModule.h"
#include "PBBimCore/PBBimCoreAPI.h"
#include "BPUIFrameWork/BPNewDockManager.h"
#include "BPUIFrameWork/BPNewDockContainer.h"
#include "cereal/archives/binary.hpp"
#include <cereal/types/unordered_map.hpp>
#include <cereal/types/memory.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/string.hpp>
#include <cereal/archives/binary.hpp>
#include <cereal/archives/json.hpp>
#include <cereal/cereal.hpp>
#include <cereal/types/polymorphic.hpp>

//资源相关
#include "Resource.h"
#include "RebarDef.h"



#include "ParametricDesign/ParametricDesignModel/ParametricDesignModelAPI.h"
#include "ParametricDesign/ParametricDesignTool/PBUserToolBase.h"
#include "ParametricDesign/ParametricDesignModel/PBPrSection.h"

#include "XLogger.h"

#include "TBDP/Core/TbdpSchemaDefinition/TbdpBaseObject.h"

//表格相关
#include "CustomCilpUtil.h"
#include "TBDP\Core\TbdpSheet\TbdpSpreadSheet.h"
#include "TBDP\Core\TbdpSheet\TbdpSpreadSheetUtil.h"
#pragma comment(lib, "TbdpStableModule.lib")
#pragma comment(lib, "TbdpSheet.lib")
#pragma comment(lib, "BPPropertyManager.lib")
#pragma comment(lib, "TbdpMText.lib")
#pragma comment(lib, "TbdpOnBIMBase.lib")
#pragma comment(lib, "TbdpAlign.lib")


#define DefineSuper(B)  public: typedef B T_Super; 
using namespace PBBim;
using namespace PBBim::PBBimCore;
using namespace BIMBase;
using namespace P3DApi::P3DApplication;
using namespace BIMBase::Data;
using namespace BIMBase::Core;
using namespace BIMBase::SolidCore;
using namespace BIMBase::ProjectTree;
using namespace BIMBase::FrameWork;
using namespace p3d;
using namespace TbdpSchemaDefinition;

#pragma comment (lib, "P3DCore/P3DDC.lib")
#pragma comment (lib, "P3DCore/P3DGeomBase.lib")
#pragma comment (lib, "P3DCore/P3DGeomObject.lib")
#pragma comment (lib, "P3DCore/P3DMeshSolid.lib")
#pragma comment (lib, "BPDataCore.lib")
#pragma comment (lib, "Share/TgGe.lib")
#pragma comment (lib, "BPPlatform.lib")
#pragma comment (lib, "BPSolidCore.lib")
#pragma comment (lib, "BPDataExt.lib")
#pragma comment (lib, "P3DCore/JsonCpp.lib")
#pragma comment (lib, "BPDrawingCommon.lib")
#pragma comment (lib, "BPUIFrameWork.lib")
#pragma comment (lib, "BPApp.lib")
#pragma comment (lib, "BPMaterialConfig.lib")
#pragma comment (lib, "BPDataCore.lib")
#pragma comment (lib, "BPParametricBase.lib")
#pragma comment (lib, "BPPrimaryElement.lib")
#pragma comment (lib, "BPPluginManager.lib")
#pragma comment (lib, "BPDataExchange.lib")
#pragma comment (lib, "BPParametricCore.lib")
#pragma comment (lib, "adsarxfunc.lib")
#pragma comment (lib, "TbdpFoundation.lib")
#pragma comment (lib, "TbdpAlgorithm.lib")
#pragma comment (lib, "TbdpGeoAlignment.lib")
#pragma comment (lib, "TbdpSchemaDefinition.lib")
#pragma comment (lib, "TbdpOnBIMBase.lib")
#pragma comment (lib, "TbdpMText.lib")


//钢筋系统
#include "TbdpRebar.h"
#include "TbdpLineRebar.h"
#include "TbdpHoopRebar.h"
#include "TbdpPointRebar.h"
#include "ReinforcementFace.h"
#include "ReinDataFun.h"
#include "afxdialogex.h"
#include "Data.h"
#include "ReinDataFun.h"
#include "TBDP/CCLicenseCLR.h"
#pragma comment (lib, "CCLicenseCLR.lib")
#pragma comment (lib, "xlsxwriter.lib")
#pragma comment (lib, "zlib.lib")

//表格相关
//#include "CustomCilpUtil.h"
#include "TBDP\Core\TbdpSheet\TbdpSpreadSheet.h"
#include "TBDP\Core\TbdpSheet\TbdpSpreadSheetUtil.h"
#pragma comment(lib, "TbdpStableModule.lib")
#pragma comment(lib, "TbdpSheet.lib")
#pragma comment(lib, "BPPropertyManager.lib")
#pragma comment(lib, "TbdpMText.lib")

using namespace Tbdp;
