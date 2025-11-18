#include "pch.h"

#include <string>
#include <stringapiset.h>

//钢筋等级转换
inline string OnGradeConversion(int nReinGrade)
{
	string listValue;
	if (0 == nReinGrade)
		listValue = "HPB300";
	else if (1 == nReinGrade)
		listValue = "HRB400";
	else if (2 == nReinGrade)
		listValue = "HRB500";
	return listValue;
}




// UTF-8 转 std::wstring
inline std::wstring utf8_to_wstring(const char* utf8_str) {
    if (utf8_str == nullptr || strlen(utf8_str) <= 0) {
        return std::wstring();
    }

    // 计算需要的宽字符数
    int wchar_count = MultiByteToWideChar(
        CP_UTF8,            // 源字符串是 UTF-8
        0,                  // 无特殊标志
        utf8_str,           // 源字符串
        -1,                 // 自动计算长度（包括 null 终止符）
        nullptr,            // 不接收输出，仅计算长度
        0                   // 询问需要的缓冲区大小
    );

    if (wchar_count == 0) {
        return std::wstring();
    }

    // 分配缓冲区
    std::wstring wstr;
    wstr.resize(wchar_count);

    // 实际转换
    if (MultiByteToWideChar(CP_UTF8, 0, utf8_str, -1, &wstr[0], wchar_count) == 0) {
        return std::wstring();
    }

    return wstr;
}

// std::wstring 转 UTF-8
inline  std::string wstring_to_utf8(const wchar_t* wstr) {
    if (wstr == nullptr || wcslen(wstr) <= 0) {
        return std::string();
    }

    // 计算需要的字节数
    int utf8_count = WideCharToMultiByte(
        CP_UTF8,            // 目标编码是 UTF-8
        0,                  // 无特殊标志
        wstr,               // 源宽字符串
        -1,                 // 自动计算长度（包括 null 终止符）
        nullptr,            // 不接收输出，仅计算长度
        0,                  // 询问需要的缓冲区大小
        nullptr,            // 使用默认字符替换非法字符
        nullptr             // 不关心是否使用了默认字符
    );

    if (utf8_count == 0) {
        return std::string();
    }

    // 分配缓冲区
    std::string utf8_str;
    utf8_str.resize(utf8_count);

    // 实际转换
    if (WideCharToMultiByte(CP_UTF8, 0, wstr, -1, &utf8_str[0], utf8_count, nullptr, nullptr) == 0) {
        return std::string();
    }

    return utf8_str;
}
