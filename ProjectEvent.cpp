#pragma once
#include "pch.h"
#include "json.hpp"
#include "ProjectEvent.h"
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"

#include "RebarGroupManager.h"
#include "ThumbnailManager.h"

#include <rapidjson/document.h>
#include <rapidjson/encodedstream.h>
#include <rapidjson/reader.h>

#include <rapidjson/prettywriter.h>
#include <rapidjson/stringbuffer.h>

using namespace rapidjson;

using namespace ReinDataFun;
void LoadTreeFromJson(CTreeCtrlEx& treeCtrl, CString strGuid, ::BIMBase::Core::BPProjectR project);
void SaveTreeToJson(CTreeCtrlEx& treeCtrl, CString strGuid, ::BIMBase::Core::BPProjectR project);
// 写入json 文件 ... 调试使用.
void SaveJsonToFile(const rapidjson::Value& nodeJson, const char* path);
// 另一种加载配置的模式... 方便处理 钢筋组树结构.
void RestoreTreeFromJson(CTreeCtrlEx& treeCtrl, CString strGuid, ::BIMBase::Core::BPProjectR project);

constexpr int32_t __atd_thumbnail_resource_index = 10;

// 节点名称比较重要,必须保持一致。
constexpr LPCTSTR SAVE_TREE_NAME = L"钢筋系统树";

bool g_CreateTree = false;
BPProjectTree* g_RebarSystemTree = NULL;
bool ProjectEvent::_onPreOpen(const ProjectPreOpenArg& arg)
{
	return false;
}

bool ProjectEvent::_onPostOpen(::BIMBase::Core::BPProjectR project)
{
    ReinBodyTreeDlg* dlg = ReinBodyTreeDlg::getInstance();

    bool bIsATDPlugin = false;
    BPPluginInfoList pluginInfoList;
    bool isSuccess = project.getPluginInfo(pluginInfoList);
    if (!isSuccess)
        return false;
    for (auto iter_plugin : pluginInfoList)
        if (iter_plugin->name == L"通用钢筋建模")
            bIsATDPlugin = true;

    if (!bIsATDPlugin)
    {
        BPNewDockContainer* componentDockSplit = ReinBodyTreeDlg::componentDockSplit;//初始化全局dock指针
        componentDockSplit->ShowDockContainer(false); //隐藏DockTab容器
        //dlg->ShowWindow(SW_HIDE);
        return false;
    }

    int nEntitySize = 0;
    for (auto iter : project.getAllModelsCollection())
        nEntitySize += iter->getGraphicEntitys()->size();
    if (nEntitySize == 0)
        return false;

    auto str = project.getGuid().c_str();
    CString strGuid;
    strGuid = str;
    strGuid = L"RebarSyatemJson_" + strGuid;
	
    // LoadTreeFromJson(dlg->m_tree, strGuid, project);
    RestoreTreeFromJson(dlg->m_tree, strGuid, project);
    return false;
}

bool ProjectEvent::_onPreClose(::BIMBase::Core::BPProjectR project)
{
    return false;
}

bool ProjectEvent::_onPostClose(::BIMBase::Core::BPProjectR project)
{
	return false;
}

bool ProjectEvent::_onPreSave(::BIMBase::Core::BPProjectR project)
{
    //存储
    int nEntitySize = 0;
    for (auto iter : project.getAllModelsCollection())
        nEntitySize += iter->getGraphicEntitys()->size();
    if (nEntitySize == 0)
        return false;

    p3d::Json::Value treeDataJson;
    ReinBodyTreeDlg* dlg = ReinBodyTreeDlg::getInstance();
    //dlg->ShowWindow(SW_HIDE);
    HTREEITEM hRootItem = dlg->m_tree.GetRootItem();
    if (hRootItem == NULL)
        return false; // 如果树为空，直接返回

    // 将 JSON 数据写入文件
    const char* str = project.getGuid().c_str();
    CString strGuid;
    strGuid = str;
    strGuid = L"RebarSyatemJson_" + strGuid;

    SaveTreeToJson(dlg->m_tree, strGuid, project);

    return true;
}

// 序列化 BPEntityId
p3d::Json::Value SerializeBPEntityId(const BPEntityId& entityId) 
{
    p3d::Json::Value json;
    json["ModelSpace"] = p3d::Json::Value(entityId.m_modelId.getValue()).asInt();
    json["GraphicId"] = p3d::Json::Value(entityId.m_entityId).asInt();
    return json;
}

// 反序列化 BPEntityId
BPEntityId DeserializeBPEntityId(const Value& json) 
{
    BPEntityId entityId;
    entityId.m_modelId = json["ModelSpace"].GetInt();
    entityId.m_entityId = json["GraphicId"].GetInt();
    return entityId;
}

// 序列化 ReinData
p3d::Json::Value SerializeReinData(const ReinData& data) 
{
    p3d::Json::Value json;
    json["Name"] = p3d::Json::Value(data.m_strName); // 直接使用 CString
    json["BindReinId"] = SerializeBPEntityId(data.m_bindReinId);
    return json;
}

// 反序列化 ReinData
ReinData* DeserializeReinData(const Value& json) 
{
    ReinData* data = new ReinData();
    data->m_strName = CString(json["Name"].GetString());
    data->m_bindReinId = DeserializeBPEntityId(json["BindReinId"]);
    return data;
}

// 序列化 ReinGroupData
p3d::Json::Value SerializeReinGroupData(const ReinGroupData& data) 
{
    p3d::Json::Value json;

    string strClassName = CT2A(data.m_strClassName);
    json["ClassName"] = strClassName.c_str();

    string strGroupName = CT2A(data.m_strGroupName);
    json["GroupName"] = strGroupName.c_str();

    string strPrefix = CT2A(data.m_strPrefix);
    json["Prefix"] = strPrefix.c_str();

    json["ReinType"] = p3d::Json::Value(data.m_eRebarType);
    json["ReinBody"] = p3d::Json::Value(data.m_strRebarBody);
    json["ReinGrade"] = p3d::Json::Value(data.m_eRebarGrade);
    json["Radius"] = p3d::Json::Value(data.m_dReinRadiusRG);
    json["ReinBucking"] = p3d::Json::Value(data.m_dReinBuckingRG);
    json["Color_R"] = p3d::Json::Value(data.m_ColorRG.x);
    json["Color_G"] = p3d::Json::Value(data.m_ColorRG.y);
    json["Color_B"] = p3d::Json::Value(data.m_ColorRG.z);
    string strOrderG = CT2A(data.m_strOrderG);
    json["OrderG"] = strOrderG.c_str();
    json["UnitWeightG"] = p3d::Json::Value(data.m_dUnitWeightG);
    json["StartOffset"] = p3d::Json::Value(data.m_dStartOffsetRG);
    json["EndOffset"] = p3d::Json::Value(data.m_dEndOffsetRG);  
    json["FaceOffset"] = p3d::Json::Value(data.m_dFaceOffsetRG);
    json["FaceOutOffset"] = p3d::Json::Value(data.m_dFaceOutOffsetRG);

    json["CreateType"] = p3d::Json::Value(data.m_eCreateTypeRG);
    json["ReinNum"] = p3d::Json::Value(data.m_nReinNumRG);
    json["GEOffset"] = p3d::Json::Value(data.m_dGEOffsetRG);
    json["GroupOffset"] = p3d::Json::Value(data.m_strGroupOffsetRG);
    
    json["LayerAngle"] = p3d::Json::Value(data.m_dLayerAngle);
    json["LayerNum"] = p3d::Json::Value(data.m_nLayerNum);
    json["LayerOffset"] = p3d::Json::Value(data.m_dLayerOffset);
    json["LayerGroupOffset"] = p3d::Json::Value(data.m_strLayerGroupOffset);
    json["LayerType"] = p3d::Json::Value(data.m_nLayerType);

    json["SAngleType"] = p3d::Json::Value(data.m_nSAngleType);
    json["SAngle"] = p3d::Json::Value(data.m_dSAngle);
    json["SBuckRadius"] = p3d::Json::Value(data.m_dSBuckRadius);
    json["SBuckLength"] = p3d::Json::Value(data.m_dSBuckLength);
    json["ELineLength"] = p3d::Json::Value(data.m_dSLineLength);
    json["SBendRoatAngle"] = p3d::Json::Value(data.m_dSBendRoatAngle);

    json["EAngleType"] = p3d::Json::Value(data.m_nEAngleType);
    json["EAngle"] = p3d::Json::Value(data.m_dEAngle);
    json["EBuckRadius"] = p3d::Json::Value(data.m_dEBuckRadius);
    json["EBuckLength"] = p3d::Json::Value(data.m_dEBuckLength);
    json["ELineLength"] = p3d::Json::Value(data.m_dELineLength);
    json["EBendRoatAngle"] = p3d::Json::Value(data.m_dEBendRoatAngle);

    json["BendMissType"] = p3d::Json::Value(data.m_eBendMissType);

    json["BodyID"] = p3d::Json::Value(SerializeBPEntityId(data.BodyID));
    json["FaceID"] = p3d::Json::Value(SerializeBPEntityId(data.FaceID));
    json["ReferReinID"] = p3d::Json::Value(SerializeBPEntityId(data.ReferReinID));

    p3d::Json::Value rebarJson; // 序列化 m_vecRebar
    for (const auto& entityId : data.m_vecRebar) 
    {
        rebarJson.append(SerializeBPEntityId(entityId));
    }
    json["vecRebar"] = rebarJson;

    rebarJson.clear();
    vector<BPEntityId> m_vecLayerRebar;
    for (const auto& entityId : data.m_vecLayerRebar) 
    {
        rebarJson.append(SerializeBPEntityId(entityId));
    }
    json["vecLayerRebar"] = rebarJson;

    json["bHaveRefer"] = p3d::Json::Value(data.bHaveRefer);
    json["bIsGradual"] = p3d::Json::Value(data.bIsGradual);

    // add by huangmin 2025年9月10日;
    json["nRebarGroupId"] = data.nRebarGroupId;
    
    return json;
}

// 反序列化 ReinGroupData
void DeserializeReinGroupData(const Value& json, ReinGroupData& data)
{
    data.m_strClassName = CA2W(json["ClassName"].GetString());
    data.m_strGroupName = CA2W(json["GroupName"].GetString());
    data.m_strPrefix = CA2W(json["Prefix"].GetString());

    data.m_eRebarType = json["ReinType"].GetInt();
    data.m_strRebarBody = CString(json["ReinBody"].GetString());
    data.m_eRebarGrade = json["ReinGrade"].GetInt();
    data.m_dReinRadiusRG = json["Radius"].GetDouble();
    data.m_dReinBuckingRG = json["ReinBucking"].GetDouble();
    data.m_ColorRG = GePoint3d::create(json["Color_R"].GetInt(), json["Color_G"].GetInt(), json["Color_B"].GetInt());
    data.m_strOrderG = CA2W(json["OrderG"].GetString());
    data.m_dUnitWeightG = json["UnitWeightG"].GetDouble();
    data.m_dStartOffsetRG = json["StartOffset"].GetDouble();
    data.m_dEndOffsetRG = json["EndOffset"].GetDouble();
    data.m_dFaceOffsetRG = json["FaceOffset"].GetDouble();
    data.m_dFaceOutOffsetRG = json["FaceOutOffset"].GetDouble();

    data.m_eCreateTypeRG = json["CreateType"].GetInt();
    data.m_nReinNumRG = json["ReinNum"].GetInt();
    data.m_dGEOffsetRG = json["GEOffset"].GetDouble();
    data.m_strGroupOffsetRG = CString(json["GroupOffset"].GetString());

    data.m_dLayerAngle = json["LayerAngle"].GetDouble();
    data.m_nLayerNum = json["LayerNum"].GetInt();
    data.m_dLayerOffset = json["LayerOffset"].GetDouble();
    data.m_strLayerGroupOffset = CString(json["LayerGroupOffset"].GetString());
    data.m_nLayerType = json["LayerType"].GetInt();

    data.m_nSAngleType = json["SAngleType"].GetInt();
    data.m_dSAngle = json["SAngle"].GetDouble();
    data.m_dSBuckRadius = json["SBuckRadius"].GetDouble();
    data.m_dSBuckLength = json["SBuckLength"].GetDouble();
    data.m_dSLineLength = json["SLineLength"].GetDouble();
    data.m_dSBendRoatAngle = json["SBendRoatAngle"].GetDouble();

    data.m_nEAngleType = json["EAngleType"].GetInt();
    data.m_dEAngle = json["EAngle"].GetDouble();
    data.m_dEBuckRadius = json["EBuckRadius"].GetDouble();
    data.m_dEBuckLength = json["EBuckLength"].GetDouble();
    data.m_dELineLength = json["ELineLength"].GetDouble();
    data.m_dEBendRoatAngle = json["EBendRoatAngle"].GetDouble();

    data.m_eBendMissType = json["BendMissType"].GetInt();

    const Value& Json_BodyID = json["BodyID"];
    data.BodyID = DeserializeBPEntityId(Json_BodyID);

    const Value& Json_FaceID = json["FaceID"];
    data.FaceID = DeserializeBPEntityId(Json_FaceID);

    const Value& Json_ReferReinID = json["ReferReinID"];
    data.ReferReinID = DeserializeBPEntityId(Json_ReferReinID);

    vector<BPEntityId> m_vecRebar;

    // 反序列化 m_vecRebar
    const Value& Json_EntityID = json["vecRebar"];
    const int count = Json_EntityID.Size();  // 获取数组大小
    data.m_vecRebar.reserve(count);         // 预分配内存
    for (int i = 0; i < count; i++)
    {
        data.m_vecRebar.push_back(DeserializeBPEntityId(Json_EntityID[i]));
    }

    // 反序列化 m_vecLayerRebar
    const Value& Json_LayerID = json["vecLayerRebar"];
    if (Json_LayerID.IsArray())
    {
        const int LayerCount = Json_LayerID.Size();  // 获取数组大小
        xlog("%s, Json_EntityID szie: %d", data.m_strGroupName.GetString(), LayerCount);
        data.m_vecLayerRebar.reserve(LayerCount);     // 预分配内存
        for (int i = 0; i < LayerCount; i++)
        {
            data.m_vecLayerRebar.push_back(DeserializeBPEntityId(Json_LayerID[i]));
        }
    }
    

    data.bHaveRefer = json["bHaveRefer"].GetBool();
    data.bIsGradual = json["bIsGradual"].GetBool();

    // add by huangmin 2025年9月10日
    if (json.HasMember("nRebarGroupId"))
    {
        data.nRebarGroupId = json["nRebarGroupId"].GetInt64();
    }
}
/*
ReinGroupData* DeserializeReinGroupData(const Value& json)
{
    ReinGroupData* data = new ReinGroupData();
    data->m_strClassName = CString(json["ClassName"].GetString());
    data->m_strGroupName = CString(json["GroupName"].GetString());
    data->m_strPrefix = CString(json["Prefix"].GetString());
    data->m_eRebarType = json["ReinType"].GetInt();
    data->m_strRebarBody = CString(json["ReinBody"].GetString());
    data->m_eRebarGrade = json["ReinGrade"].GetInt();
    data->m_dReinRadiusRG = json["Radius"].GetDouble();
    data->m_dReinBuckingRG = json["ReinBucking"].GetDouble();
    data->m_ColorRG = GePoint3d::create(json["Color_R"].GetInt(), json["Color_G"].GetInt(), json["Color_B"].GetInt());
    data->m_dStartOffsetRG = json["StartOffset"].GetDouble();
    data->m_dEndOffsetRG = json["EndOffset"].GetDouble();
    data->m_dFaceOffsetRG = json["FaceOffset"].GetDouble();
    data->m_dFaceOutOffsetRG = json["FaceOutOffset"].GetDouble();

    data->m_eCreateTypeRG = json["CreateType"].GetInt();
    data->m_nReinNumRG = json["ReinNum"].GetInt();
    data->m_dGEOffsetRG = json["GEOffset"].GetDouble();
    data->m_strGroupOffsetRG = CString(json["GroupOffset"].GetString());

    data->m_dLayerAngle = json["LayerAngle"].GetDouble();
    data->m_nLayerNum = json["LayerNum"].GetInt();
    data->m_dLayerOffset = json["LayerOffset"].GetDouble();
    data->m_strLayerGroupOffset = CString(json["LayerGroupOffset"].GetString());
    data->m_nLayerType = json["LayerType"].GetInt();

    data->m_nSAngleType = json["SAngleType"].GetInt();
    data->m_dSAngle = json["SAngle"].GetDouble();
    data->m_dSBuckRadius = json["SBuckRadius"].GetDouble();
    data->m_dSBuckLength = json["SBuckLength"].GetDouble();
    data->m_dSLineLength = json["SLineLength"].GetDouble();
    data->m_dSBendRoatAngle = json["SBendRoatAngle"].GetDouble();
    
    data->m_nEAngleType = json["EAngleType"].GetInt();
    data->m_dEAngle = json["EAngle"].GetDouble();
    data->m_dEBuckRadius = json["EBuckRadius"].GetDouble();
    data->m_dEBuckLength = json["EBuckLength"].GetDouble();
    data->m_dELineLength = json["ELineLength"].GetDouble();
    data->m_dEBendRoatAngle = json["EBendRoatAngle"].GetDouble();

    data->m_eBendMissType = json["BendMissType"].GetInt();

    const Value& Json_BodyID = json["BodyID"];
    data->BodyID = DeserializeBPEntityId(Json_BodyID);

    const Value& Json_FaceID = json["FaceID"];
    data->FaceID = DeserializeBPEntityId(Json_FaceID);

    const Value& Json_ReferReinID = json["ReferReinID"];
    data->ReferReinID = DeserializeBPEntityId(Json_ReferReinID);

    vector<BPEntityId> m_vecRebar;
   
    
    // 反序列化 m_vecRebar
    const Value& Json_EntityID = json["vecRebar"];
    const int count = Json_EntityID.Size();  // 获取数组大小
    data->m_vecRebar.reserve(count);         // 预分配内存
    for (int i = 0; i < count; i++)
        data->m_vecRebar.push_back(DeserializeBPEntityId(Json_EntityID[i]));

    // 反序列化 m_vecLayerRebar
    const Value& Json_LayerRebarID = json["vecLayerRebar"];
    const int Layercount = Json_EntityID.Size();  // 获取数组大小
    data->m_vecLayerRebar.reserve(Layercount);         // 预分配内存
    for (int i = 0; i < Layercount; i++)
        data->m_vecLayerRebar.push_back(DeserializeBPEntityId(Json_LayerRebarID[i]));


    data->bHaveRefer = json["bHaveRefer"].GetBool();
    data->bIsGradual = json["bIsGradual"].GetBool();

    // add by huangmin 2025年9月10日
    if (json.HasMember("nRebarGroupId"))
    {
        data->nRebarGroupId = json["nRebarGroupId"].GetInt64();
    }

    return data;
}
*/

// 序列化 ReinforcementBodyFaceData
p3d::Json::Value SerializeReinforcementBodyFaceData(const ReinforcementBodyFaceData& data) {
    p3d::Json::Value json;

    string strFaceName = CT2A(data.m_strFaceName);
    json["FaceName"] = strFaceName.c_str();

    string strGroupName = CT2A(data.m_strGroupName);
    json["GroupName"] = strGroupName.c_str();

    json["CreateType"] = data.m_eCreateType;
    json["Offset"] = data.m_dOffset;
    json["FaceModelID"] = data.m_entityId.m_modelId.getValue();
    json["FaceGraphicId"] = data.m_entityId.m_entityId;

    // 序列化 m_vecRebar
    p3d::Json::Value rebarJson;
    for (const auto& entityId : data.m_vecRebar) {
        rebarJson.append(SerializeBPEntityId(entityId));
    }
    json["TbdpLineRebar"] = rebarJson;

    return json;
}

// 反序列化 ReinforcementBodyFaceData
ReinforcementBodyFaceData* DeserializeReinforcementBodyFaceData(const Value& json) {
    ReinforcementBodyFaceData* data = new ReinforcementBodyFaceData();
    data->m_strFaceName = CString(json["FaceName"].GetString());
    data->m_strGroupName = CString(json["GroupName"].GetString());
    data->m_eCreateType = json["CreateType"].GetInt();
    data->m_dOffset = json["Offset"].GetDouble();
    data->m_entityId = BPEntityId(PModelId(json["FaceModelID"].GetInt()), json["FaceGraphicId"].GetInt());

    return data;

    // 反序列化 m_vecRebar(暂时不用)
   /* const p3d::Json::Value& rebarJson = json["TbdpLineRebar"];
    for (const auto& item : rebarJson) {
        data->m_vecRebar.push_back(DeserializeBPEntityId(item));
    }*/

    return data;
}

// 序列化 ReinforcementBodyData
p3d::Json::Value SerializeReinforcementBodyData(const ReinforcementBodyData& data) {
    p3d::Json::Value json;

    json["BodyModelId"] = data.m_bindEntityId.m_modelId.getValue();
    json["BodyGraphicId"] = data.m_bindEntityId.m_entityId;

    string strName = CT2A(data.m_strName);
    json["Name"] = strName.c_str();

    string strBodyType = CT2A(data.m_strBodyType);
    json["BodyType"] = strBodyType.c_str();

    string strBodyGrade = CT2A(data.m_strConcreteGrade);
    json["ConcreteGrade"] = strBodyGrade.c_str();

    string strStandardNumber = CT2A(data.m_strStandardNumber);
    json["StandardNumber"] = strStandardNumber.c_str();

    string strSeismicLevel = CT2A(data.m_strSeismicLevel);
    json["SeismicLevel"] = strSeismicLevel.c_str();

    string strEnvLevel = CT2A(data.m_strEnvLevel);
    json["EnvLevel"] = strEnvLevel.c_str();

    string strProtectiveLayer = CT2A(data.m_strProtectiveLayer);
    json["ProtectiveLayer"] = strProtectiveLayer.c_str();
#if 0
    p3d::Json::Value rebarJson; // 序列化 vecReinGroups
    for (const auto& groupData : data.vecReinGroups) {
        rebarJson.append(SerializeReinGroupData(*groupData));
    }
    json["vecReinGroups"] = rebarJson;

    p3d::Json::Value rebarJsonData; // 序列化 vecRebars
    for (const auto& entityId : data.vecRebars) {
        rebarJsonData.append(SerializeBPEntityId(entityId));
    }
    json["vecRebars"] = rebarJson;
#endif

    json["FaceGroupInfo"] = p3d::Json::Value(); // 忽略 mapFaceGropInfo
    return json;
}

// 反序列化 ReinforcementBodyData
ReinforcementBodyData* DeserializeReinforcementBodyData(const Value& json) {
    ReinforcementBodyData* data = new ReinforcementBodyData();
    data->m_bindEntityId = BPEntityId(PModelId(json["BodyModelId"].GetInt()), json["BodyGraphicId"].GetInt());

    data->m_strName = CString(json["Name"].GetString());
    data->m_strBodyType = CString(json["BodyType"].GetString());
    data->m_strConcreteGrade = CString(json["ConcreteGrade"].GetString());
    data->m_strStandardNumber = CString(json["StandardNumber"].GetString());
    data->m_strSeismicLevel = CString(json["SeismicLevel"].GetString());
    data->m_strEnvLevel = CString(json["EnvLevel"].GetString());
    data->m_strProtectiveLayer = CString(json["ProtectiveLayer"].GetString());
#if 0
    // 经确认暂时无用.
    // 反序列化 vecReinGroups
    const Value& Json_EntityID = json["vecReinGroups"];
    const int count = Json_EntityID.Size();     // 获取数组大小
    data->vecReinGroups.reserve(count);         // 预分配内存
    
    for (int i = 0; i < count; i++)
        data->vecReinGroups.push_back(DeserializeReinGroupData(Json_EntityID[i]));
#endif 

#if 0
    // 反序列化 vecRebars
    const Value& Json_RebarID = json["vecRebars"];
    const int IDcount = Json_RebarID.Size();  // 获取数组大小
    data->vecRebars.reserve(IDcount);         // 预分配内存

    for (int i = 0; i < IDcount; i++)
        data->vecRebars.push_back(DeserializeBPEntityId(Json_RebarID[i]));
#endif
    return data;
}

// 序列化 ReinforcementBodyFaceGroupData
p3d::Json::Value SerializeReinforcementBodyFaceGroupData(const ReinforcementBodyFaceGroupData& data)
{
    p3d::Json::Value json;
    // 忽略 mapFaceGropInfo，因为 PBPrSectionPtr 暂时不处理
    return json;
}

// 反序列化 ReinforcementBodyFaceGroupData
ReinforcementBodyFaceGroupData DeserializeReinforcementBodyFaceGroupData(const p3d::Json::Value& json)
{
    ReinforcementBodyFaceGroupData data;
    return data;
}

// 序列化树形控件到 JSON 文件
void SaveTreeNode(CTreeCtrlEx& treeCtrl, HTREEITEM hItem, p3d::Json::Value& parentJson)
{
    p3d::Json::Value nodeJson;
#if 1
    DWORD_PTR itemData = treeCtrl.GetItemData(hItem);
    ATDTreeDataBase* lpNodeData = reinterpret_cast<ATDTreeDataBase*>(itemData);
    if (lpNodeData != nullptr)
    {
        switch (lpNodeData->NodeType)
        {
        case ATD_MODEL_REIN_BODY:
            {
                // 配筋体
                const ReinforcementBodyData* lpReinBodyData = dynamic_cast<ReinforcementBodyData*>(lpNodeData);
                if (lpReinBodyData == nullptr)
                {
                    AfxMessageBox(L"配筋体节点数据错误.");
                    break;
                }
                nodeJson = SerializeReinforcementBodyData(*lpReinBodyData);
            }
            break;
        case ATD_MODEL_GROUP_IDX_NODE:
            {
                // reinGroupIdx 配筋组 id
                const ReinGroupIdx* lpReinGroupIdxData = dynamic_cast<ReinGroupIdx*>(lpNodeData);
                const uint64_t currentGroupId = lpReinGroupIdxData->nRebarGroupId;
                const ReinDataFun::ReinGroupData* lpReinGroupData = RebarGroupManager::GetInstance()->GetRebarGroupData(currentGroupId);
                if (lpReinGroupData == nullptr)
                {
                    break;
                }
                nodeJson = SerializeReinGroupData(*lpReinGroupData);
            }
            break;
        case ATD_MODEL_GROUP_NODE:
            // 废弃节点
            AfxMessageBox(L"SaveTreeNode 错误检查.");
            break;
        case ATD_MODEL_FACE_NODE:
            {
                // 配筋面.
                const ReinforcementBodyFaceData* lpReinFaceData = dynamic_cast<ReinforcementBodyFaceData*>(lpNodeData);
                nodeJson = SerializeReinforcementBodyFaceData(*lpReinFaceData);
            }
            break;
        default:
            break;
        }
    }
    
#else
    // 获取节点的附加数据
    int nLevel = GetTreeNodeLevel(&treeCtrl, hItem);
    DWORD_PTR itemData = treeCtrl.GetItemData(hItem);
    switch (nLevel)
    {
    case 0:
        break;
    case 1:
    {
        ReinforcementBodyData* pData = reinterpret_cast<ReinforcementBodyData*>(itemData);
        nodeJson = SerializeReinforcementBodyData(*pData);
        break;
    }
    case 2:
    {
        break;
    }
    case 3:
    {
        if (treeCtrl.GetItemText(treeCtrl.GetParentItem(hItem)) == L"配筋组")
        {           
            ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(itemData);
            nodeJson = SerializeReinGroupData(*pData);
        }
        break;
    }
    case 4:
    {
        if (treeCtrl.GetItemText(treeCtrl.GetParentItem(treeCtrl.GetParentItem(hItem))) == L"配筋面")
        {
            ReinforcementBodyFaceData* pData = reinterpret_cast<ReinforcementBodyFaceData*>(itemData);
            nodeJson = SerializeReinforcementBodyFaceData(*pData);
        }
        else if (treeCtrl.GetItemText(treeCtrl.GetParentItem(treeCtrl.GetParentItem(hItem))) == L"配筋组")
        {          
            ReinData* pData = reinterpret_cast<ReinData*>(itemData);
            nodeJson = SerializeReinData(*pData);
        }
        break;
    }
    }
#endif
    // 保存节点的文本
    CString itemText = treeCtrl.GetItemText(hItem);
    std::string strItemText = CT2A(itemText); // 将 CString 转换为 std::string
    nodeJson["Text"] = strItemText.c_str();

    // 递归保存子节点
    HTREEITEM hChildItem = treeCtrl.GetChildItem(hItem);
    if (hChildItem != NULL) 
    {
        p3d::Json::Value childrenJson;
        while (hChildItem != NULL) 
        {
            SaveTreeNode(treeCtrl, hChildItem, childrenJson);
            hChildItem = treeCtrl.GetNextSiblingItem(hChildItem);
        }
        nodeJson["Children"] = childrenJson;
    }

    // 将当前节点添加到父节点
    parentJson.append(nodeJson);
}

void SaveTreeToJson(CTreeCtrlEx& treeCtrl, CString strGuid, ::BIMBase::Core::BPProjectR project)
{
    p3d::Json::Value rootJson;

    // 从根节点开始递归保存
    HTREEITEM hRootItem = treeCtrl.GetRootItem();
    if (hRootItem == NULL)
    {
        AfxMessageBox(L"hRootItem == NULL");
        return;
    }

    SaveTreeNode(treeCtrl, hRootItem, rootJson);

    if (g_RebarSystemTree == NULL)
    {
        g_RebarSystemTree = BPProjectTreeManager::getInstance().createNewProjectTree(&project, SAVE_TREE_NAME, L"RebarSystemTree");
    }

    if (g_RebarSystemTree != NULL)
    {
        g_RebarSystemTree->setNodeVisibility(g_RebarSystemTree->getRootNode()->getNodeId(), false);
    }
#if 0
    p3d::Json::FastWriter jfw;
    Utf8StringAlias strUtf8Json = jfw.write(rootJson);
    wstring strWJson = utf8_to_wstring(strUtf8Json.c_str());

    g_RebarSystemTree->getRootNode()->clearResourceVec();
    if (g_RebarSystemTree->getRootNode()->setResourceByIndex(strWJson, 0) != BIMBase::Data::BPTreeOperateStatus::enBBTSuccess)
    {
        AfxMessageBox(L"数据存储失败");
        return;
    }
#else
    //
    Json::FastWriter jfw;
    CString strJson = (LPCTSTR)(_bstr_t)jfw.write(rootJson).c_str();
    wstring strWJson = std::wstring(CT2W(strJson));

    // 删除之前存在的。。
    const std::vector< BPTreeNodeP> vec = g_RebarSystemTree->getRootNode()->getChildNodes();
    for (auto& x : vec)
    {
        if (x->getNodeDataType() == BPTreeNodeType::enCustom && x->getName() == _T("钢筋树数据"))
        {
            //g_RebarSystemTree->getRootNode()->
            g_RebarSystemTree->deleteTreeNode(x);
        }
    }

    BPTreeNodeParam nodeParam;
    nodeParam.nodeType = BPTreeNodeType::enCustom;
    nodeParam.wsNodeName = _T("钢筋树数据");
    nodeParam.bSelect = false;
    nodeParam.bFold = false;
    BIMBase::Data::BPTreeNodeP DX_node = g_RebarSystemTree->addTreeNode(g_RebarSystemTree->getRootNode(), nodeParam);
    g_RebarSystemTree->setNodeVisibility(DX_node->getNodeId(), false);
    DX_node->setResourceByIndex(strWJson, 1);

    // 写入简图库..
    CString strJsonThumbnailLibs;
    ThumbnailManager::GetInstance()->SerializeThumbnail(strJsonThumbnailLibs);
    DX_node->setResourceByIndex(std::wstring(strJsonThumbnailLibs.GetString()), __atd_thumbnail_resource_index);

    DX_node->updateInProject(project);
 
    // std::wstring strTreeData = DX_node->getResourceByIndex(2);
#endif

   // BPProjectTreeManager::getInstance().setAvticeProjectTree(g_RebarSystemTree, true);
}


void SaveJsonToFile(const rapidjson::Value& nodeJson, const char *path)
{
#include <fstream>
#include <string>
#include <iostream>
    rapidjson::StringBuffer buffer;
    rapidjson::PrettyWriter<rapidjson::StringBuffer> writer(buffer);

    // 2. 将 Value 写入 buffer
    nodeJson.Accept(writer);

    // 3. 获取 JSON 字符串
    std::string json_str = buffer.GetString();

    string strPath = path;
    ofstream file(path);
    if (file.is_open())
    {
        file << json_str;
        file.close();
    }
}

// 生成组... 这里可能是树结构.
void LoadRebarGroupByJson(CTreeCtrlEx& treeCtrl, HTREEITEM hParentItem, const rapidjson::Value& json, uint64_t parentGroupId)
{
    ReinGroupData data;
    DeserializeReinGroupData(json, data);

    // 创建分组...
    uint64_t nReinGroupId = RebarGroupManager::GetInstance()->AddGroup(parentGroupId, data);
    
    // 设置 mfc tree 关联信息...
    ReinGroupIdx* lpNodeData = new ReinGroupIdx();
    lpNodeData->nRebarGroupId = nReinGroupId;
    treeCtrl.SetItemData(hParentItem, DWORD_PTR(lpNodeData));

    // 有子节点.. 递归创建..
    if (!json.HasMember("Children"))
    {
        return;
    }

    const auto& childs = json["Children"];
    if (!childs.IsArray())
    {
        return;
    }
    auto iter = childs.Begin();
    while (iter != childs.End())
    {
        const rapidjson::Value& childJsonData = *iter++;

        if (!childJsonData.IsObject())
        {
            continue;
        }

        // 创建节点...
        CString itemText(childJsonData["Text"].GetString());
        HTREEITEM hChildItem = treeCtrl.InsertItem(itemText, hParentItem);

        // 递归...
        LoadRebarGroupByJson(treeCtrl, hChildItem, childJsonData, nReinGroupId);
    }
}

// 从 JSON 文件加载到树形控件
HTREEITEM LoadTreeNode(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem)
{
    // 1. 插入当前节点
    if (!nodeJson.HasMember("Text") || !nodeJson["Text"].IsString())
    {
        AfxMessageBox(L"从Json文件加载钢筋树节点失败！");
        return NULL;
    }

    // 创建节点
    CString itemText(nodeJson["Text"].GetString());
    HTREEITEM hItem = treeCtrl.InsertItem(itemText, hParentItem);

    xlog("Load Tree Node: %s", itemText.GetString());

    // 反序列化附加数据
    // 获取节点的附加数据
    int nLevel = GetTreeNodeLevel(&treeCtrl, hItem);
    switch (nLevel)
    {
    case 0: // 复杂配筋体节点..
        break;
    case 1: // 配筋体1#....
    {
        ReinforcementBodyData* pData = DeserializeReinforcementBodyData(nodeJson);
        treeCtrl.SetItemData(hItem, DWORD_PTR(pData));
        break;
    }
    case 2: // 配筋面/配筋组 
        break;
    case 3: // 具体的面 或者 组..
    {
        if (treeCtrl.GetItemText(treeCtrl.GetParentItem(hItem)) == L"配筋组")
        {
            LoadRebarGroupByJson(treeCtrl, hItem, nodeJson, 0);
        }
        break;
    }
    case 4:
    {
        if (treeCtrl.GetItemText(treeCtrl.GetParentItem(treeCtrl.GetParentItem(hItem))) == L"配筋面")
        {
            ReinforcementBodyFaceData* pData = DeserializeReinforcementBodyFaceData(nodeJson);
            treeCtrl.SetItemData(hItem, DWORD_PTR(pData));
        }
        // 之前组下的节点(参考筋 id)。。现在无用了。 大于这个级别直接跳过就行。只能是钢筋组下面的子组。
        else if (treeCtrl.GetItemText(treeCtrl.GetParentItem(treeCtrl.GetParentItem(hItem))) == L"配筋组")
        {
            // 这里暂时这样处理下。这里遇到 合适的 仅仅是 第二层的 钢筋组...
            treeCtrl.DeleteItem(hItem);
            return nullptr;
            //ReinData* pData = DeserializeReinData(nodeJson);
            //treeCtrl.SetItemData(hItem, DWORD_PTR(pData));
        }
        break;
    }
    }
    /*
    if (nodeJson.isMember("Name")) 
    {
        ReinData data = DeserializeReinData(nodeJson);
        treeCtrl.SetItemData(hItem, reinterpret_cast<DWORD_PTR>(new ReinData(data)));
    }
    else if (nodeJson.isMember("GroupName")) 
    {
        ReinGroupData data = DeserializeReinGroupData(nodeJson);
        treeCtrl.SetItemData(hItem, reinterpret_cast<DWORD_PTR>(new ReinGroupData(data)));
    }
    else if (nodeJson.isMember("FaceName")) 
    {
        ReinforcementBodyFaceData data = DeserializeReinforcementBodyFaceData(nodeJson);

        //测试
        CString strModelID, strEntityID;
        strModelID.Format(_T("%d"), data.m_entityId.m_modelId.getValue());
        strEntityID.Format(_T("%d"), data.m_entityId.m_entityId);
        strModelID = strModelID + "+" + strEntityID;
        AfxMessageBox(strModelID);

        treeCtrl.SetItemData(hItem, DWORD_PTR(&data));
    }
    else if (nodeJson.isMember("BodyType")) 
    {
        ReinforcementBodyData data = DeserializeReinforcementBodyData(nodeJson);

        //测试
        CString strModelID, strEntityID;
        strModelID.Format(_T("%d"), data.m_bindEntityId.m_modelId.getValue());
        strEntityID.Format(_T("%d"), data.m_bindEntityId.m_entityId);
        strModelID = strModelID + "+" + strEntityID;
        AfxMessageBox(strModelID);

        treeCtrl.SetItemData(hItem, DWORD_PTR(&data));
    }*/

    // 递归加载子节点
    if (nodeJson.HasMember("Children") && nodeJson["Children"].IsArray()) {
        const rapidjson::Value& children = nodeJson["Children"];
        for (rapidjson::SizeType i = 0; i < children.Size(); i++) {
            LoadTreeNode(treeCtrl, children[i], hItem); // 递归调用
        }
    }

    return hItem;
}

void LoadTreeFromJson(CTreeCtrlEx& treeCtrl, CString strGuid, ::BIMBase::Core::BPProjectR project)
{
    g_RebarSystemTree = BPProjectTreeManager::getInstance().getProjectTreeByName(&project, SAVE_TREE_NAME, L"RebarSystemTree");
   // BPProjectTreeManager::getInstance().setAvticeProjectTree(g_RebarSystemTree, true);
    if (g_RebarSystemTree == NULL)
    {
        //AfxMessageBox(L"tree == NULL");
        return;
    }
    static int fileIndex = 1;

#if 0
    Utf8StringAlias strUtf8Json(wstring_to_utf8(strWJson.c_str()).c_str());
    
    Document doc;
    doc.Parse(strUtf8Json.c_str());

    // 写下josn文件...
    char buffer[128] = { 0 };
    sprintf_s(buffer, sizeof(buffer), "./json/init_config_%d.json", fileIndex++);
    SaveJsonToFile(doc, buffer);

    // 清空树形控件（从判断外移动进来...）
    treeCtrl.DeleteAllItems();

    // 遍历根数组
    if (doc.IsArray()) {
        for (SizeType i = 0; i < doc.Size(); i++)
        {
            const Value& rootNode = doc[i];
            HTREEITEM hItem = LoadTreeNode(treeCtrl, rootNode, NULL);
        }
    }
#else
    const std::vector<BPTreeNodeP> nodePV = g_RebarSystemTree->getRootNode()->getChildNodes();
    for (auto ni : nodePV)
    {
        if (ni->getName() == _T("钢筋树数据"))
        {
            std::wstring strTreeData = ni->getResourceByIndex(1);
            if (strTreeData.length() > 0)
            {
                CString strCS;
                strCS.Format(L"%s", strTreeData.c_str());

                CStringA stra((TCHAR*)(LPCTSTR)(strCS));
                string str((char*)(LPCSTR)(stra));
             
                // 解析 JSON
                Document doc;
                doc.Parse(str.c_str());

                // 写下josn文件...
                char buffer[128] = { 0 };
                sprintf_s(buffer, sizeof(buffer), "./json/rebar_system_config_%d.json", fileIndex++);
                SaveJsonToFile(doc, buffer);

                // 遍历根数组
                if (doc.IsArray()) {
                    // 清空树形控件（从判断外移动进来...）
                    treeCtrl.DeleteAllItems();

                    for (SizeType i = 0; i < doc.Size(); i++) 
                    {
                        const Value& rootNode = doc[i];                       
                        HTREEITEM hItem = LoadTreeNode(treeCtrl, rootNode, NULL);
                    }
                }
            }
        }
    }
#endif
}
    






//--------------------------------------------------------------------------------------------------------------
// 另外一种加载模式.. 恢复 钢筋模型树... 

#define SORT_EXPAND_TREE_NODE(tree, item)   \
    tree.SortChildren(item);                \
    tree.EnsureVisible(item);               \
    tree.Expand(item, TVE_EXPAND);          \
    tree.Invalidate()

// 加载根节点..(复杂配筋体那个节点)
HTREEITEM RestoreTreeRoot(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem);
// 加载 配筋体 节点...
void RestoreTreeReinforcementBodyNode(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem);
// 加载 钢筋组 节点及其子节点.
void RestoreTreeReinforcementBodyReinGroup(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem, uint64_t parentGroupId);
// 加载配 筋面组 节点
void RestoreTreeReinforcementBodyFaceGroup(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem);
// 加载具体 配筋面 节点...
void RestoreTreeReinforcementBodyFaceNode(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem);

BPGraphicsPtr lpDemoGraphics = nullptr;
// 恢复树的入口函数...
void RestoreTreeFromJson(CTreeCtrlEx& treeCtrl, CString strGuid, ::BIMBase::Core::BPProjectR project)
{
    g_RebarSystemTree = BPProjectTreeManager::getInstance().getProjectTreeByName(&project, SAVE_TREE_NAME, L"RebarSystemTree");
   // BPProjectTreeManager::getInstance().setAvticeProjectTree(g_RebarSystemTree, true);
    if (g_RebarSystemTree == NULL)
    {
        xlog("error, g_RebarSystemTree is null.");
        return;
    }
    static int fileIndex = 1;

    const std::vector<BPTreeNodeP> nodePV = g_RebarSystemTree->getRootNode()->getChildNodes();
    for (auto ni : nodePV)
    {
        if (ni->getName() != _T("钢筋树数据"))
        {
            continue;
        }

        //
        std::wstring strTreeData = ni->getResourceByIndex(1);
        if (strTreeData.length() <= 0)
        {
            continue;
        }

        CString strCS;
        strCS.Format(L"%s", strTreeData.c_str());

        CStringA stra((TCHAR*)(LPCTSTR)(strCS));
        string str((char*)(LPCSTR)(stra));

        // 解析 JSON
        Document doc;
        doc.Parse(str.c_str());

        // 写下josn文件...
        char buffer[128] = { 0 };
        sprintf_s(buffer, sizeof(buffer), "./json/rebar_system_config_%d.json", fileIndex++);
        SaveJsonToFile(doc, buffer);

        // 遍历根数组,这里理论上就只有一个.
        if (doc.IsArray()) {
            // 目前看来多了一层...
            treeCtrl.DeleteAllItems();
            // 复杂配筋体节点 对象。。理论上只有一个.
            for (SizeType i = 0; i < doc.Size(); i++)
            {
                const Value& rootNode = doc[i];
                RestoreTreeRoot(treeCtrl, rootNode, nullptr);
            }
        }

        //
        std::wstring strThumbJson = ni->getResourceByIndex(__atd_thumbnail_resource_index);
        CString strJsonThumbnailLibs(strThumbJson.c_str());
        xlog("DeserializeThumbnail: %s", strJsonThumbnailLibs.GetString());
        ThumbnailManager::GetInstance()->DeserializeThumbnail(strJsonThumbnailLibs);
    }
}

HTREEITEM RestoreTreeRoot(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem)
{
    // 1. 插入当前节点
    if (!nodeJson.HasMember("Text") || !nodeJson["Text"].IsString())
    {
        AfxMessageBox(L"从Json文件加载钢筋树节点失败！");
        return nullptr;
    }

    // 创建节点（这里只能是复杂配筋体这个节点， 根节点..）
    CString itemText(nodeJson["Text"].GetString());
    HTREEITEM hItem = treeCtrl.InsertItem(itemText, hParentItem);

    xlog("Load Tree Node: %s", itemText.GetString());

    // 下面是 具体配筋体的 Json
    if (!nodeJson.HasMember("Children"))
    {
        return hItem;
    }

    const auto& childs = nodeJson["Children"];
    if (!childs.IsArray())
    {
        return nullptr;
    }

    // 开始循环加载 配筋体 设置
    auto iter = childs.Begin();
    while (iter != childs.End())
    {
        const rapidjson::Value& childJsonData = *iter++;

        if (!childJsonData.IsObject())
        {
            continue;
        }

        RestoreTreeReinforcementBodyNode(treeCtrl, childJsonData, hItem);
    }

    SORT_EXPAND_TREE_NODE(treeCtrl, hItem);

    return hItem;
}


// 恢复配筋体...
void RestoreTreeReinforcementBodyNode(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem)
{
    // 配筋体名称.
    CString itemText(nodeJson["Text"].GetString());
    HTREEITEM hItem = treeCtrl.InsertItem(itemText, hParentItem);
    // 写入配筋体节点数据..
    ReinforcementBodyData* pData = DeserializeReinforcementBodyData(nodeJson);
    treeCtrl.SetItemData(hItem, DWORD_PTR(pData));

    // 写入两个固定节点(无论如何都先写入)..
    HTREEITEM hFaceRoot = treeCtrl.InsertItem(_T("配筋面"), hItem);
    HTREEITEM hGroupRoot = treeCtrl.InsertItem(_T("配筋组"), hItem);

    // 下面是 具体配筋体的 Json
    if (!nodeJson.HasMember("Children"))
    {
        xlog("配筋体没有Children节点");
        return;
    }

    const auto& childs = nodeJson["Children"];
    if (!childs.IsArray())
    {
        xlog("配筋体Children节点 类型错误, 应该是一个数组");
        return;
    }
    //循环处理..
    auto iter = childs.Begin();
    while (iter != childs.End())
    {
        const rapidjson::Value& childJsonData = *iter++;

        if (!childJsonData.IsObject())
        {
            continue;
        }

        CString nodeText(CA2W(childJsonData["Text"].GetString()));
        if (nodeText == _T("配筋面"))
        {
            RestoreTreeReinforcementBodyFaceGroup(treeCtrl, childJsonData, hFaceRoot);
        }
        else if (nodeText == _T("配筋组"))
        {
            // 写入该配筋体根节点..
            ReinDataFun::ReinGroupData data;
            data.BodyID = pData->m_bindEntityId;
            data.FaceID.invalidate();
            data.ReferReinID.invalidate();

            uint64_t nParentId = RebarGroupManager::GetInstance()->AddGroup(pData->m_bindEntityId, data);

            RestoreTreeReinforcementBodyReinGroup(treeCtrl, childJsonData, hGroupRoot, nParentId);
        }
        else
        {
            xlog("遇到未知的 配筋体子节点：%s", nodeText.GetString());
        }
    }

    SORT_EXPAND_TREE_NODE(treeCtrl, hFaceRoot);
    SORT_EXPAND_TREE_NODE(treeCtrl, hGroupRoot);
}


// 恢复配筋面.(nodeJson 是配筋面 节点....)
void RestoreTreeReinforcementBodyFaceGroup(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem)
{
    // 首先是 配筋面组...
    if (!nodeJson.HasMember("Children"))
    {
        xlog("Json数据 没有Children节点");
        return;
    }
    const auto& childs = nodeJson["Children"];
    if (!childs.IsArray())
    {
        xlog("Json数据 Children节点 类型错误, 应该是一个数组");
        return;
    }
    auto iter = childs.Begin();
    while (iter != childs.End())
    {
        const rapidjson::Value& childJsonData = *iter++;

        if (!childJsonData.IsObject())
        {
            continue;
        }

        // 面组名称...(面组没有数据...只有具体的面才有)
        CString nodeText(childJsonData["Text"].GetString());
        HTREEITEM hFaceGroup = treeCtrl.InsertItem(nodeText, hParentItem);

        RestoreTreeReinforcementBodyFaceNode(treeCtrl, childJsonData, hFaceGroup);
    }

    SORT_EXPAND_TREE_NODE(treeCtrl, hParentItem);
}

// 恢复配筋面组 具体的面节点
void RestoreTreeReinforcementBodyFaceNode(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem)
{
    if (!nodeJson.HasMember("Children"))
    {
        xlog("Json 数据 没有Children节点");
        return;
    }
    const auto& childs = nodeJson["Children"];
    if (!childs.IsArray())
    {
        xlog("Json 数据 Children节点 类型错误, 应该是一个数组");
        return;
    }

    auto iter = childs.Begin();
    while (iter != childs.End())
    {
        const rapidjson::Value& childJsonData = *iter++;

        // 配筋面 名称
        CString nodeText(childJsonData["Text"].GetString());
        HTREEITEM hFaceNode = treeCtrl.InsertItem(nodeText, hParentItem);
        // 配筋面数据...
        ReinforcementBodyFaceData* pData = DeserializeReinforcementBodyFaceData(childJsonData);
        treeCtrl.SetItemData(hFaceNode, DWORD_PTR(pData));
    }

    SORT_EXPAND_TREE_NODE(treeCtrl, hParentItem);
}

// 恢复钢筋组.
void RestoreTreeReinforcementBodyReinGroup(CTreeCtrlEx& treeCtrl, const rapidjson::Value& nodeJson, HTREEITEM hParentItem, uint64_t parentGroupId)
{
    // 有子节点.. 递归创建..
    if (!nodeJson.HasMember("Children"))
    {
        xlog("Json 数据 没有Children节点");
        return;
    }
    const auto& childs = nodeJson["Children"];
    if (!childs.IsArray())
    {
        xlog("Json 数据 Children节点 类型错误, 应该是一个数组");
        return;
    }

    auto iter = childs.Begin();
    while (iter != childs.End())
    {
        const rapidjson::Value& childJsonData = *iter++;

        if (!childJsonData.IsObject())
        {
            continue;
        }

        CString itemText(childJsonData["Text"].GetString());

        ReinGroupData data;
        DeserializeReinGroupData(childJsonData, data);
        // 组名为空。这里用节点名。这两名称应该一致....
        if (data.m_strGroupName.IsEmpty())
        {
            data.m_strGroupName = itemText;
        }
        // 加入组.. 并设置和 tree 的关联..
        uint64_t nReinGroupId = RebarGroupManager::GetInstance()->AddGroup(parentGroupId, data);
        if (nReinGroupId == 0)
        {
            xlog("add rein group from json error..");
            continue;
        }

        HTREEITEM hChildItem = treeCtrl.InsertItem(itemText, hParentItem);

        // 写入节点数据..
        ReinGroupIdx* lpNodeData = new ReinGroupIdx();
        lpNodeData->nRebarGroupId = nReinGroupId;
        treeCtrl.SetItemData(hChildItem, DWORD_PTR(lpNodeData));

        // 递归恢复下面的子节点...
        RestoreTreeReinforcementBodyReinGroup(treeCtrl, childJsonData, hChildItem, nReinGroupId);
    }

    SORT_EXPAND_TREE_NODE(treeCtrl, hParentItem);
}