#include "pch.h"
#include "DomainChangeEventToDWG.h"
#include "TodwgFun.h"
using namespace BIMBase::ProjectTree;

bool DomainChangeEventToDWG::closedDomainNotify(::BIMBase::Core::BPProjectP pPrj)
{
	return true;
}
bool DomainChangeEventToDWG::initalDomainData(::BIMBase::Core::BPProjectP pPrj)
{
	CString str = BPDomainEnvironment::getInstance()->getCurrentDomainKeyName();
	//CString text = L"现在专业是" + str;
	//AfxMessageBox(text);

	return true;

	str = _T("切换专业测试");
	if (BIMBase::FrameWork::BPRibbonUtil::ribbonIsExistCategory(str)) 		return false;
	BIMBase::FrameWork::BPRibbonUtil::ribbonAddCategory(str, NULL, NULL, CSize(16, 16), CSize(32, 32), 0, NULL);
	BIMBase::FrameWork::BPRibbonUtil::ribbonAddPanel(str, _T("测试"), 0, NULL, TRUE, 0);
	return true;
}
bool DomainChangeEventToDWG::refreshDomainUi(::BIMBase::Core::BPProjectP pPrj)
{
	
	CString str = BPDomainEnvironment::getInstance()->getCurrentDomainKeyName();
	BPProjectP pProject = BIMBase::Core::BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == NULL) 	return false;
	//使用新项目树体系创建
	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(pProject, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if ((str == L"通用钢筋建模") && (projectTree != nullptr)) 	BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, true);

	return true;
}

bool DomainChangeEventToDWG::refreshDomainState(::BIMBase::Core::BPProjectP pPrj)
{

	return true;
}
