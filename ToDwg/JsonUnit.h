#pragma once
#include "P3DCore/JsonCpp/json/value.h"
#include "AutoReflection.h"
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <regex>

// ??????????????JSON???л?/?????л?
namespace JsonUnit {

    // 通用结构体转JSON函数（使用自动反射）
    template <typename T>
    void structToJson(const T& obj, p3d::Json::Value& json) {
        auto classInfo = Reflection::getClassInfo<typename std::remove_cv<typename std::remove_reference<T>::type>::type>();
        if (!classInfo) {
            throw std::runtime_error("Class not registered for reflection");
        }

        json = p3d::Json::Value(p3d::Json::objectValue);
        for (const auto& prop : classInfo->getProperties()) {
            p3d::Json::Value propValue;

            // ??????????????????л?
            if (prop.type == typeid(int).name()) {
                propValue = *static_cast<const int*>(prop.getValue(&obj));
            }
            else if (prop.type == typeid(double).name()) {
                propValue = *static_cast<const double*>(prop.getValue(&obj));
            }
            else if (prop.type == typeid(bool).name()) {
                propValue = *static_cast<const bool*>(prop.getValue(&obj));
            }
            else if (prop.type == typeid(std::string).name()) {
                std::string str = *static_cast<const std::string*>(prop.getValue(&obj));
                propValue = p3d::Json::Value(str.c_str(), str.c_str() + str.length());
            }
            else {
                // ??????????????鴦??
                p3d::Json::Value nestedJson;
                structToJson(*static_cast<const T*>(prop.getValue(&obj)), nestedJson);
                propValue = nestedJson;
            }

            json[prop.name] = propValue;
        }
    }

    // ???JSON????庯??????????????
    template <typename T>
    void jsonToStruct(const p3d::Json::Value& json, T& obj) {
        auto classInfo = Reflection::getClassInfo<T>();
        if (!classInfo) {
            throw std::runtime_error("Class not registered for reflection");
        }

        if (!json.isObject()) return;

        for (const auto& prop : classInfo->getProperties()) {
            if (json.isMember(prop.name)) {
                const p3d::Json::Value& propJson = json[prop.name];

                // ??????????????з????л?
                if (prop.type == typeid(int).name() && propJson.isInt()) {
                    int value = propJson.asInt();
                    prop.setValue(&obj, &value);
                }
                else if (prop.type == typeid(double).name() && propJson.isDouble()) {
                    double value = propJson.asDouble();
                    prop.setValue(&obj, &value);
                }
                else if (prop.type == typeid(bool).name() && propJson.isBool()) {
                    bool value = propJson.asBool();
                    prop.setValue(&obj, &value);
                }
                else if (prop.type == typeid(std::string).name() && propJson.isString()) {
                    std::string value = propJson.asString().c_str();
                    prop.setValue(&obj, &value);
                }
            }
        }
    }

    // ???????б??JSON????
    template <typename T>
    void structListToJson(const std::vector<T>& objList, p3d::Json::Value& json) {
        json = p3d::Json::Value(p3d::Json::arrayValue);
        for (const auto& item : objList) {
            p3d::Json::Value itemJson;
            structToJson(item, itemJson);
            json.append(itemJson);
        }
    }

    // ???JSON??????б?????
    template <typename T>
    void jsonToStructList(const p3d::Json::Value& json, std::vector<T>& objList) {
        objList.clear();
        if (!json.isArray()) return;

        for (const auto& itemJson : json) {
            T item;
            jsonToStruct(itemJson, item);
            objList.push_back(item);
        }
    }

    // JSON?????????
    std::string jsonToString(const p3d::Json::Value& json);

} // namespace JsonUnit

// ??????
#include "P3DCore/JsonCpp/json/writer.h"
#include <memory>

inline std::string JsonUnit::jsonToString(const p3d::Json::Value& json) {
    p3d::Json::StreamWriterBuilder builder;
    builder["indentation"] = "";
    std::unique_ptr<p3d::Json::StreamWriter> writer(builder.newStreamWriter());
    std::ostringstream oss;
    writer->write(json, &oss);
    return oss.str();
}

// ??JSON??????а????????????????????棩
inline std::vector<std::string> ExtractMemberNamesFromJsonString(const std::string& jsonStr)
{
    std::vector<std::string> memberNames;

    // ???????????????λ??
    size_t objStart = jsonStr.find('{');
    if (objStart == std::string::npos) {
        return memberNames;
    }

    // ??????????λ??
    size_t objEnd = objStart + 1;
    int braceCount = 1;
    bool inString = false;
    bool escapeNext = false;

    while (objEnd < jsonStr.length() && braceCount > 0) {
        char c = jsonStr[objEnd];

        if (escapeNext) {
            escapeNext = false;
            objEnd++;
            continue;
        }

        if (c == '\\') {
            escapeNext = true;
        }
        else if (c == '"' && !escapeNext) {
            inString = !inString;
        }
        else if (!inString) {
            if (c == '{') {
                braceCount++;
            }
            else if (c == '}') {
                braceCount--;
            }
        }

        objEnd++;
    }

    if (braceCount != 0) {
        return memberNames; // ??Ч??JSON
    }

    // ???????????
    std::string objContent = jsonStr.substr(objStart + 1, objEnd - objStart - 2);

    // ?????????????????е??
    std::regex keyRegex("\"([^\"]+)\"\\s*:");
    std::sregex_iterator iter(objContent.begin(), objContent.end(), keyRegex);
    std::sregex_iterator end;

    for (; iter != end; ++iter) {
        std::smatch match = *iter;
        if (match.size() > 1) {
            memberNames.push_back(match[1].str());
        }
    }

    return memberNames;
}

/**
 * @brief ????????JSON????????????????????????????????????汾?????
 * @param jsonStr JSON?????????
 * @return ??????????е??????б????????????????????
 */
inline std::vector<std::string> GetOrderedMemberNamesFromArrayString(const std::string& jsonStr)
{
    // ????????е?????????????????
    size_t firstObjStart = jsonStr.find('{');
    if (firstObjStart == std::string::npos) {
        return std::vector<std::string>();
    }

    // ????????????????λ??
    size_t objEnd = firstObjStart + 1;
    int braceCount = 1;
    bool inString = false;
    bool escapeNext = false;

    while (objEnd < jsonStr.length() && braceCount > 0) {
        char c = jsonStr[objEnd];

        if (escapeNext) {
            escapeNext = false;
            objEnd++;
            continue;
        }

        if (c == '\\') {
            escapeNext = true;
        }
        else if (c == '"' && !escapeNext) {
            inString = !inString;
        }
        else if (!inString) {
            if (c == '{') {
                braceCount++;
            }
            else if (c == '}') {
                braceCount--;
            }
        }

        objEnd++;
    }

    if (braceCount != 0) {
        return std::vector<std::string>(); // ??Ч??JSON
    }

    // ?????????????????
    std::string firstObjContent = jsonStr.substr(firstObjStart + 1, objEnd - firstObjStart - 2);

    // ????????
    return ExtractMemberNamesFromJsonString("{" + firstObjContent + "}");
}

/**
 * @brief ????????JSON???????????????????????汾?????
 * @param jsonStr JSON?????
 * @return ??????????е??????б?
 */
inline std::vector<std::string> GetOrderedMemberNamesString(const std::string& jsonStr)
{
    return ExtractMemberNamesFromJsonString(jsonStr);
}

// ????????壨??????н???
#define JSON_SERIALIZE_FIELD(json, obj, field) \
    JsonSerializer<decltype(obj.field)>::toJson(obj.field, json[#field]);

#define JSON_DESERIALIZE_FIELD(json, obj, field) \
    if (json.isMember(#field)) { \
        JsonSerializer<decltype(obj.field)>::fromJson(json[#field], obj.field); \
    }

#define JSON_SERIALIZE_STRUCT_BEGIN(json, obj) \
    json = p3d::Json::Value(p3d::Json::objectValue);

#define JSON_DESERIALIZE_STRUCT_BEGIN(json, obj) \
    if (!json.isObject()) return;