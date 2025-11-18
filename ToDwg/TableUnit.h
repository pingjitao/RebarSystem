#pragma once
#include "JsonUnit.h"
#include <string>
#include <vector>

struct ColumnStyle
{
    int   iIndex = 0;
    double ColWidth = 200;
    std::string varCaption = "";
    std::string varProperty = "";
    ColumnStyle() = default;
};
struct TableStyle
{
    double headRowHeight = 50;
    double DataRowHeight = 50;
    double DefaultColWidth = 200;
    std::vector <ColumnStyle> Columns;
   TableStyle() = default;
};

/*
template <>
struct JsonSerializer<TableStyle> {
    static void toJson(const TableStyle& obj, p3d::Json::Value& json) {
        JSON_SERIALIZE_STRUCT_BEGIN(json, obj);
        JSON_SERIALIZE_FIELD(json, obj, headRowHeight);
        JSON_SERIALIZE_FIELD(json, obj, DataRowHeight);
        JSON_SERIALIZE_FIELD(json, obj, DefaultColWidth);
    }

    static void fromJson(const p3d::Json::Value& json, TableStyle& obj) {
        JSON_DESERIALIZE_STRUCT_BEGIN(json, obj);
        JSON_DESERIALIZE_FIELD(json, obj, headRowHeight);
        JSON_DESERIALIZE_FIELD(json, obj, DataRowHeight);
        JSON_DESERIALIZE_FIELD(json, obj, DefaultColWidth);
    }
};
*/


// Person结构体定义
struct Person {
    std::string name;
    int age;
    double height;
    std::vector<std::string> hobbies;
    TableStyle tableStyle;
};

/*
// Person结构体的JsonSerializer特化
template <>
struct JsonSerializer<Person> {
    static void toJson(const Person& obj, p3d::Json::Value& json) {
        JSON_SERIALIZE_STRUCT_BEGIN(json, obj);
        JSON_SERIALIZE_FIELD(json, obj, name);
        JSON_SERIALIZE_FIELD(json, obj, age);
        JSON_SERIALIZE_FIELD(json, obj, height);
        JSON_SERIALIZE_FIELD(json, obj, hobbies);
        JSON_SERIALIZE_FIELD(json, obj, tableStyle);
    }

    static void fromJson(const p3d::Json::Value& json, Person& obj) {
        JSON_DESERIALIZE_STRUCT_BEGIN(json, obj);
        JSON_DESERIALIZE_FIELD(json, obj, name);
        JSON_DESERIALIZE_FIELD(json, obj, age);
        JSON_DESERIALIZE_FIELD(json, obj, height);
        JSON_DESERIALIZE_FIELD(json, obj, hobbies);
        JSON_DESERIALIZE_FIELD(json, obj, tableStyle);
    }
};
*/





class TableUnit
{
protected:

	virtual ~TableUnit();

public:
	TableUnit();
    static TbdpSheet::TbdpSpreadSheetPtr CreateTableTemplate(BIMBase::PModelId modelID, vector<SteelBar>, TableStyle tStyle);

	static BPTableEntityP CreateTable(PBModelInfoPtr modelInfo, Utf8String varJson, Utf8String varCode);
	static TbdpSheet::TbdpSpreadSheetPtr CreateTable(BIMBase::PModelId modelID, std::string varJson, std::string strStyleJson, BPGraphicsPtr curveArrayPtr);
    static void jsontest();

    static BPGraphicsPtr GetThumbnailRebar(BPModelPtr ptrTargetModel, BPEntityId entityID, double xCellWidth, double yCellHeight, double dRebarDiameter,p3d::GePoint3d ptInsert = GePoint3d::create(0, 0, 0));

	static BPTableEntityP CopyTable(PBModelInfoPtr modelInfo, CString varJson, Utf8String varCode);

    static TbdpMTextEntityPtr CreateText(BPProjectP pProject, PString text);

};

