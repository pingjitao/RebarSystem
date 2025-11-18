// RebarSystem.cpp: 定义 DLL 的初始化例程。
//

#include "pch.h"
#include "framework.h"
#include "BPBase/BPToolsManager.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif

void HelloRebarSystem()
{
	AfxMessageBox(L"Hello,RebarSystem");
}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("HelloRebarSystem"), &HelloRebarSystem);
AutoDoRegisterFunctionsEnd


