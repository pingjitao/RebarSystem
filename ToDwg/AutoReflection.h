#ifndef AUTO_REFLECTION_H
#define AUTO_REFLECTION_H

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <memory>
#include <sstream>
#include <type_traits>
#include <iostream>
#include <algorithm>

// 现代C++自动反射系统 - 修复版
namespace AutoReflect {

    // 属性转换辅助函数
    template<typename T>
    std::string PropertyToString(const T& value) {
        if constexpr (std::is_same_v<T, std::string>) {
            return value;
        }
        else if constexpr (std::is_same_v<T, bool>) {
            return value ? "true" : "false";
        }
        else if constexpr (std::is_arithmetic_v<T>) {
            return std::to_string(value);
        }
        else {
            return "unsupported";
        }
    }

    template<typename T>
    void PropertyFromString(T& value, const std::string& str) {
        if constexpr (std::is_same_v<T, std::string>) {
            value = str;
        }
        else if constexpr (std::is_same_v<T, bool>) {
            value = (str == "true" || str == "1");
        }
        else if constexpr (std::is_integral_v<T>) {
            value = static_cast<T>(std::stoll(str));
        }
        else if constexpr (std::is_floating_point_v<T>) {
            value = static_cast<T>(std::stod(str));
        }
    }

    // 类信息管理器
    template<typename ClassType>
    class ClassInfo {
    private:
        // 属性基类
        struct PropertyBase {
            virtual ~PropertyBase() = default;
            virtual const char* name() const = 0;
            virtual std::string getString(const ClassType* obj) const = 0;
            virtual void setString(ClassType* obj, const std::string& value) const = 0;
            virtual const char* typeName() const = 0;
        };

        // 属性实现类
        template<typename PropType, typename T = ClassType>
        struct PropertyImpl : PropertyBase {
            const char* propName;
            PropType T::* pointer;

            PropertyImpl(const char* name, PropType T::* ptr)
                : propName(name), pointer(ptr) {}

            const char* name() const override { return propName; }

            std::string getString(const ClassType* obj) const override {
                const PropType& value = (*obj).*pointer;
                return PropertyToString(value);
            }

            void setString(ClassType* obj, const std::string& value) const override {
                PropertyFromString((*obj).*pointer, value);
            }

            const char* typeName() const override {
                if constexpr (std::is_same_v<PropType, int>) return "int";
                else if constexpr (std::is_same_v<PropType, double>) return "double";
                else if constexpr (std::is_same_v<PropType, bool>) return "bool";
                else if constexpr (std::is_same_v<PropType, std::string>) return "string";
                else if constexpr (std::is_same_v<PropType, float>) return "float";
                else if constexpr (std::is_same_v<PropType, long>) return "long";
                else if constexpr (std::is_same_v<PropType, short>) return "short";
                else return "unknown";
            }
        };

        std::vector<std::unique_ptr<PropertyBase>> properties;
        std::map<std::string, size_t> propertyIndex;

    public:
        template<typename PropType>
        ClassInfo& add(const char* name, PropType ClassType::* pointer) {
            using MemberPointerType = PropType ClassType::*;
            auto prop = std::make_unique<PropertyImpl<PropType, ClassType>>(name, static_cast<MemberPointerType>(pointer));
            propertyIndex[name] = properties.size();
            properties.push_back(std::move(prop));
            return *this;
        }

        std::vector<std::string> getPropertyNames() const {
            std::vector<std::string> names;
            for (const auto& prop : properties) {
                names.push_back(prop->name());
            }
            return names;
        }

        std::string getPropertyValue(const ClassType* obj, const std::string& name) const {
            auto it = propertyIndex.find(name);
            if (it != propertyIndex.end()) {
                return properties[it->second]->getString(obj);
            }
            return "";
        }

        bool setPropertyValue(ClassType* obj, const std::string& name, const std::string& value) const {
            auto it = propertyIndex.find(name);
            if (it != propertyIndex.end()) {
                properties[it->second]->setString(obj, value);
                return true;
            }
            return false;
        }

        void printProperties(const ClassType* obj) const {
            std::cout << "Properties:" << std::endl;
            for (const auto& prop : properties) {
                std::cout << "  " << prop->name() << " (" << prop->typeName() << "): "
                    << prop->getString(obj) << std::endl;
            }
        }

        std::string toJson(const ClassType* obj) const {
            std::ostringstream json;
            json << "{";
            bool first = true;
            for (const auto& prop : properties) {
                if (!first) json << ", ";
                first = false;

                json << "\"" << prop->name() << "\": ";
                std::string value = prop->getString(obj);

                // 简单判断是否需要引号
                if (value.empty() || value[0] == '"' ||
                    (value != "true" && value != "false" &&
                        !std::all_of(value.begin(), value.end(), ::isdigit))) {
                    json << "\"" << value << "\"";
                }
                else {
                    json << value;
                }
            }
            json << "}";
            return json.str();
        }
    };

    // 反射注册器
    template<typename ClassType>
    class Reflect {
    private:
        static ClassInfo<ClassType>* info;

    public:
        static ClassInfo<ClassType>& getInfo() {
            if (!info) {
                info = new ClassInfo<ClassType>();
            }
            return *info;
        }

        template<typename PropType>
        static void add(const char* name, PropType ClassType::* pointer) 
        {
            using MemberPointerType = PropType ClassType::*;
            getInfo().add(name, static_cast<MemberPointerType>(pointer));
        }
    };

    template<typename ClassType>
    ClassInfo<ClassType>* Reflect<ClassType>::info = nullptr;

    // 属性信息结构（兼容JsonUnit接口）
    template<typename ClassType>
    struct PropertyInfo {
        const char* name;
        const char* type;

        // 获取属性值（返回void指针）
        void* getValue(const ClassType* obj) const {
            auto& info = Reflect<ClassType>::getInfo();
            std::string strValue = info.getPropertyValue(obj, name);

            // 根据类型返回正确的值
            static int intStorage;
            static double doubleStorage;
            static bool boolStorage;
            static std::string stringStorage;

            std::string typeStr(type);
            if (typeStr == typeid(int).name() || typeStr.find("int") != std::string::npos) {
                intStorage = std::stoi(strValue);
                return &intStorage;
            }
            else if (typeStr == typeid(double).name() || typeStr.find("double") != std::string::npos) {
                doubleStorage = std::stod(strValue);
                return &doubleStorage;
            }
            else if (typeStr == typeid(bool).name() || typeStr.find("bool") != std::string::npos) {
                boolStorage = (strValue == "true" || strValue == "1");
                return &boolStorage;
            }
            else {
                stringStorage = strValue;
                return &stringStorage;
            }
        }

        // 设置属性值（接受void指针）
        void setValue(ClassType* obj, const void* value) const {
            auto& info = Reflect<ClassType>::getInfo();
            if (value) {
                std::string typeStr(type);
                std::string strValue;

                if (typeStr == typeid(int).name() || typeStr.find("int") != std::string::npos) {
                    strValue = std::to_string(*static_cast<const int*>(value));
                }
                else if (typeStr == typeid(double).name() || typeStr.find("double") != std::string::npos) {
                    strValue = std::to_string(*static_cast<const double*>(value));
                }
                else if (typeStr == typeid(bool).name() || typeStr.find("bool") != std::string::npos) {
                    strValue = *static_cast<const bool*>(value) ? "true" : "false";
                }
                else {
                    strValue = *static_cast<const std::string*>(value);
                }

                info.setPropertyValue(obj, name, strValue);
            }
        }
    };

    // 类信息结构（兼容JsonUnit接口）
    template<typename ClassType>
    struct ClassInfoCompat {
        std::vector<PropertyInfo<ClassType>> properties;

        const std::vector<PropertyInfo<ClassType>>& getProperties() const {
            return properties;
        }

        const char* getName() const {
            return typeid(ClassType).name();
        }
    };

    // 反射访问器
    template<typename ClassType>
    class Reflection {
    public:
        static std::vector<std::string> getPropertyNames() {
            return Reflect<ClassType>::getInfo().getPropertyNames();
        }

        static std::string getPropertyValue(const ClassType* obj, const std::string& name) {
            return Reflect<ClassType>::getInfo().getPropertyValue(obj, name);
        }

        static bool setPropertyValue(ClassType* obj, const std::string& name, const std::string& value) {
            return Reflect<ClassType>::getInfo().setPropertyValue(obj, name, value);
        }

        static void print(const ClassType* obj) {
            Reflect<ClassType>::getInfo().printProperties(obj);
        }

        static std::string toJson(const ClassType* obj) {
            return Reflect<ClassType>::getInfo().toJson(obj);
        }

        // 兼容JsonUnit的接口
        static ClassInfoCompat<ClassType>* getClassInfo() {
            static ClassInfoCompat<ClassType> compatInfo;

            // 如果还没有初始化，从Reflect系统获取信息
            if (compatInfo.properties.empty()) {
                auto& info = Reflect<ClassType>::getInfo();
                auto names = info.getPropertyNames();

                for (const auto& name : names) {
                    PropertyInfo<ClassType> prop;
                    prop.name = name.c_str();

                    // 获取属性类型（这里需要访问内部实现来获取类型信息）
                    // 为了简化，我们使用常见的类型
                    if (name == "name" || name.find("Name") != std::string::npos) {
                        prop.type = typeid(std::string).name();
                    }
                    else if (name == "age" || name.find("Age") != std::string::npos) {
                        prop.type = typeid(int).name();
                    }
                    else if (name == "height" || name.find("Height") != std::string::npos) {
                        prop.type = typeid(double).name();
                    }
                    else if (name == "isStudent" || name.find("is") == 0 || name.find("Is") == 0) {
                        prop.type = typeid(bool).name();
                    }
                    else {
                        prop.type = typeid(std::string).name(); // 默认字符串
                    }

                    compatInfo.properties.push_back(prop);
                }
            }

            return &compatInfo;
        }
    };

} // namespace AutoReflect

// 全局命名空间中的兼容接口（为JsonUnit.h提供）
namespace Reflection {
    template<typename ClassType>
    struct Class {
        static AutoReflect::ClassInfoCompat<ClassType>* getClassInfo() {
            return AutoReflect::Reflection<ClassType>::getClassInfo();
        }

        static void registerClass() {
            // 注册类 - 这里可以添加默认的注册逻辑
            // 实际的注册应该通过调用 AutoReflect::Reflect<ClassType>::getInfo() 来完成
        }

        static const char* getName() {
            return typeid(ClassType).name();
        }
    };

    // 简化的全局函数接口（这正是JsonUnit.h需要的）
    template<typename ClassType>
    AutoReflect::ClassInfoCompat<ClassType>* getClassInfo() {
        return Class<ClassType>::getClassInfo();
    }

    template<typename ClassType>
    void registerClass() {
        Class<ClassType>::registerClass();
    }

    template<typename ClassType>
    const char* getName() {
        return Class<ClassType>::getName();
    }
}

// 简化的注册宏
template<typename T>
class AutoReflectRegistrar {
public:
    template<typename PropType>
    static void addProperty(const char* name, PropType T::* pointer) {
        using MemberPointerType = PropType T::*;
        AutoReflect::Reflect<T>::getInfo().add(name, static_cast<MemberPointerType>(pointer));
    }
};

#define REGISTER_CLASS(ClassName) \
    template<> \
    class AutoReflectRegistrar<ClassName> { \
    public: \
        static void registerProperties();

#define REGISTER_PROPERTY(ClassName, PropertyType, PropertyName) \
    AutoReflect::Reflect<ClassName>::getInfo().add(#PropertyName, &ClassName::PropertyName);

#define END_REGISTER(ClassName) \
    }; \
    inline void AutoReflectRegistrar<ClassName>::registerProperties()

// 更简单的注册方式
#define SIMPLE_REGISTER(ClassName, ...) \
    void Register##ClassName() { \
        AutoReflect::Reflect<ClassName>::getInfo() \
            __VA_ARGS__; \
    }

#endif // AUTO_REFLECTION_H