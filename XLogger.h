#pragma once
#include <mutex>
#include <cstdarg>
#include <afxstr.h>
#include <afxwin.h>
#include <iostream>
#include <string>
#include <io.h>        // 包含_open_osfhandle声明
#include <fcntl.h>     // 包含_O_TEXT等文件模式定义

class XLogger
{
private:
    struct ConsoleContext {
        HWND hWnd = nullptr;
        HANDLE hOutput = nullptr;
        bool initialized = false;
    };

    ConsoleContext m_WinConsole;  // 全局唯一实例

    std::mutex m_consoleMutex;

    std::vector<CString> m_pendingLogs;

    std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> m_converter;

    void WriteToConsole(const CString& msg) 
    {
        if (!m_WinConsole.initialized)
        {
            return;
        } 

        DWORD written = 0;
        WriteConsole(m_WinConsole.hOutput,msg,(DWORD)msg.GetLength(),&written,NULL);
    }

public:
	static XLogger* GetInstance()
	{
		static std::mutex s_mutex;
		static XLogger* lpInstance = nullptr;

		std::lock_guard<std::mutex> lock(s_mutex);
		if (lpInstance == nullptr)
		{
			lpInstance = new XLogger();
		}
		return lpInstance;
	}

	void Log(LPCTSTR lpszFormat, ...)
	{
        std::lock_guard<std::mutex> lock(m_consoleMutex);

		va_list args;
		va_start(args, lpszFormat);

		CString message;
        message.FormatV(lpszFormat, args);
        message.Append(_T("\r\n"));

        if (!m_WinConsole.initialized)
        {
            m_pendingLogs.push_back(message);
            va_end(args);
            return;
        }

        WriteToConsole(message);

		va_end(args);
	}
private:
	XLogger() 
	{
        InitConsole();
	};
	~XLogger() 
	{
	}

    BOOL InitConsole()
    {
        if (m_WinConsole.initialized)
        {
            return true;
        }
        std::lock_guard<std::mutex> lock(m_consoleMutex);
        if (!m_WinConsole.initialized)
        {
            // 保存当前代码页设置
            if (AllocConsole()) 
            {
                // 获取控制台窗口句柄
                m_WinConsole.hWnd = GetConsoleWindow();

                // 禁用关闭按钮
                if (m_WinConsole.hWnd)
                {
                    HMENU hMenu = GetSystemMenu(m_WinConsole.hWnd, FALSE);
                    if (hMenu)
                    {
                        // 移除关闭菜单项
                        DeleteMenu(hMenu, SC_CLOSE, MF_BYCOMMAND);
                        // 禁用右上角关闭按钮
                        EnableMenuItem(hMenu, SC_CLOSE, MF_GRAYED);
                        // 重绘菜单栏
                        DrawMenuBar(m_WinConsole.hWnd);
                    }

                    // 可选：拦截WM_CLOSE消息（更彻底）
                    // SetWindowLongPtr(m_WinConsole.hWnd, GWLP_WNDPROC, (LONG_PTR)ConsoleWndProc);
                }

                SetConsoleTitle(_T("调试控制台"));
                m_WinConsole.hOutput = GetStdHandle(STD_OUTPUT_HANDLE);

                m_WinConsole.initialized = true;

                // 输出缓存的日志
                for (auto& msg : m_pendingLogs) {
                    Log(msg);
                }
                m_pendingLogs.clear();
            }
        }
    }
};


#if 0

#define xlog(format, ...)   \
    XLogger::GetInstance()->Log(_T("[%s:%d][%s]: ") _T(format), \
    _T(__FILE__), __LINE__, _T(__FUNCTION__), ##__VA_ARGS__)

#else

#define xlog(format, ...)

#endif