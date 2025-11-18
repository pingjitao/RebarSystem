#pragma once
#include "pch.h"
#include "ProjectEventToDwg.h"
#include "TodwgFun.h"
#include "BPBlockEntityManager.h"
#include <BimLogger.h>
bool ProjectEventToDwg::_onPreOpen(const ProjectPreOpenArg& arg)
{
    return false;
}

bool ProjectEventToDwg::_onPostOpen(::BIMBase::Core::BPProjectR project)
{
    if (BPDomainEnvironment::getInstance()->getCurrentDomainKeyName().Compare(L"通用钢筋建模") == 0)
    {
		TreeInit();
    }
    return false;
}

bool ProjectEventToDwg::_onPreClose(::BIMBase::Core::BPProjectR project)
{
    return false;
}

bool ProjectEventToDwg::_onPostClose(::BIMBase::Core::BPProjectR project)
{
    return false;
}

bool ProjectEventToDwg::_onPreSave(::BIMBase::Core::BPProjectR project)
{
	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(&project, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if (projectTree != nullptr)
	{
		BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);
		return true;
	}
    return true;
}

void ProjectEventToDwg::TreeInit()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(pProject, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	
	if (projectTree != nullptr)
	{
		TreeRefresh();
		BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);
		return;
	}

	projectTree = BPProjectTreeManager::getInstance().createNewProjectTree(pProject, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	BIMBase::Data::BPTreeNodeP pParentNode = projectTree->getRootNode();
	pParentNode->attachResource(TXT_DEFAULT_PAGE_TREENAME);

	BPTreeNodeParam workview;
	workview.nodeType = BPTreeNodeType::enSimpleNode;
	workview.wsNodeName = L"工作视图";
	BIMBase::Data::BPTreeNodeP workviewNode = projectTree->addTreeNode(pParentNode, workview);
	workviewNode->attachResource(L"工作视图");

	BPTreeNodeParam nodeParam;
	nodeParam.nodeType = BPTreeNodeType::enSimpleNode;
	nodeParam.wsNodeName = L"三维视图";
	BIMBase::Data::BPTreeNodeP childNode = projectTree->addTreeNode(workviewNode, nodeParam);
	childNode->attachResource(L"三维视图");

	BPTreeNodeParam default3d;
	default3d.nodeType = BPTreeNodeType::enSimpleNode;
	default3d.wsNodeName = L"默认三维";
	BIMBase::Data::BPTreeNodeP default3dNode = projectTree->addTreeNode(childNode, default3d);
	childNode->attachResource(L"默认三维");

	BPTreeNodeParam drawview;
	drawview.nodeType = BPTreeNodeType::enSimpleNode;
	drawview.wsNodeName = L"绘制视图";
	BIMBase::Data::BPTreeNodeP drawviewNode = projectTree->addTreeNode(workviewNode, drawview);
	drawviewNode->attachResource(L"绘制视图");

	BPTreeNodeParam DefDrawView;
	DefDrawView.nodeType = BPTreeNodeType::enSimpleNode;
	DefDrawView.wsNodeName = L"默认绘制";
	BIMBase::Data::BPTreeNodeP DefDrawViewNode = projectTree->addTreeNode(drawviewNode, DefDrawView);
	DefDrawViewNode->attachResource(L"默认绘制");

	BPTreeNodeParam NineView;
	NineView.nodeType = BPTreeNodeType::enSimpleNode;
	NineView.wsNodeName = L"九视图";
	BIMBase::Data::BPTreeNodeP NineViewNode = projectTree->addTreeNode(drawviewNode, NineView);
	NineViewNode->attachResource(L"九视图");

	BPTreeNodeParam TableView;
	TableView.nodeType = BPTreeNodeType::enSimpleNode;
	TableView.wsNodeName = L"数据表格";
	BIMBase::Data::BPTreeNodeP TableViewNode = projectTree->addTreeNode(drawviewNode, TableView);
	TableViewNode->attachResource(L"数据表格");
	
	BPTreeNodeParam frame;
	frame.nodeType = BPTreeNodeType::enSimpleNode;
	frame.wsNodeName = L"图框";
	BIMBase::Data::BPTreeNodeP frameNode = projectTree->addTreeNode(pParentNode, frame);


	BPTreeNodeParam drawpage;
	drawpage.nodeType = BPTreeNodeType::enSimpleNode;
	drawpage.wsNodeName = L"图纸";
	BIMBase::Data::BPTreeNodeP drawpageNode = projectTree->addTreeNode(pParentNode, drawpage);
	drawpageNode->attachResource(L"图纸");

	BPTreeNodeParam defaultdrawpages;
	defaultdrawpages.nodeType = BPTreeNodeType::enSimpleNode;
	defaultdrawpages.wsNodeName = L"默认图纸集";
	BIMBase::Data::BPTreeNodeP defaultdrawpagesNode = projectTree->addTreeNode(drawpageNode, defaultdrawpages);
	defaultdrawpagesNode->attachResource(L"默认图纸集");

	//图纸
	T_PBModelInfoPtrArrayCR modelInfoArray = PBModelInfoManager::Get().GetAllModels();
	for (PBModelInfoPtr modelInfoPtr : modelInfoArray)
	{
		if (modelInfoPtr == nullptr) continue;
		PString strModelName = modelInfoPtr->GetDisplayedName();
		if (((int)strModelName.find(TXT_DEFAULT_PAGE_PREFIX)) < 0) continue;
		strModelName.replaceAll(TXT_DEFAULT_PAGE_PREFIX, L"");
		BPTreeNodeParam page;
		page.nodeType = BPTreeNodeType::enSimpleNode;
		page.wsNodeName = strModelName.c_str();
		BIMBase::Data::BPTreeNodeP pageNode = projectTree->addTreeNode(defaultdrawpagesNode, page);
		pageNode->attachResource(strModelName.c_str());
	}
	//图框
	p3d::pvector<p3d::PString> blockList = BIMBase::Core::BPBlockEntityManager::getInstance().getAllBlockNames(pProject);
	for (auto strName : blockList)
	{		
		if ((((int)strName.find(L"A0")) >= 0) || (((int)strName.find(L"A1")) >= 0) || (((int)strName.find(L"A2")) >= 0) || (((int)strName.find(L"A3")) >= 0)|| (((int)strName.find(L"A4")) >= 0))
		{
			BPTreeNodeParam page;
			page.nodeType = BPTreeNodeType::enSimpleNode;
			page.wsNodeName = strName.c_str();
			BIMBase::Data::BPTreeNodeP pageNode = projectTree->addTreeNode(frameNode, page);
			pageNode->attachResource(strName.c_str());
		}
	}

	BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);

}

void ProjectEventToDwg::TreeRefresh()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(pProject, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if (projectTree == nullptr) return;
	BIMBase::Data::BPTreeNodeP pRootNode = projectTree->getRootNode();
	std::vector< BPTreeNodeP> nodes = pRootNode->getChildNodes();
	for (auto root : nodes)
	{
		if (root->getName().compare(L"图框") == 0)
		{
			std::vector< BPTreeNodeP> frameNodes = root->getChildNodes();
			for (auto item : frameNodes)
			{
				projectTree->deleteTreeNode(item);
			}

			p3d::pvector<p3d::PString> blockList = BIMBase::Core::BPBlockEntityManager::getInstance().getAllBlockNames(pProject);
			for (auto strName : blockList)
			{
				if ((((int)strName.find(L"A0")) >= 0) || (((int)strName.find(L"A1")) >= 0) || (((int)strName.find(L"A2")) >= 0) || (((int)strName.find(L"A3")) >= 0) || (((int)strName.find(L"A4")) >= 0))
				{
					BPTreeNodeParam page;
					page.nodeType = BPTreeNodeType::enSimpleNode;
					page.wsNodeName = strName.c_str();
					BIMBase::Data::BPTreeNodeP pageNode = projectTree->addTreeNode(root, page);
					pageNode->attachResource(strName.c_str());
				}
			}
		}


		//后期删除

	   else if (root->getName().compare(L"工作视图") == 0)
		{
			bool isExist = false;
			BIMBase::Data::BPTreeNodeP pageNode = nullptr;
			std::vector< BPTreeNodeP> frameNodes = root->getChildNodes();
			for (auto item : frameNodes)
			{
				if (item->getName().compare(L"绘制视图") == 0)
				{
					isExist = true;
					pageNode = item;
					break;
				}
			}
			if (isExist)
			{
				isExist = false;
				frameNodes.clear();
				frameNodes = pageNode->getChildNodes();
				for (auto item : frameNodes)
				{
					if (item->getName().compare(L"数据表格") == 0)
					{
						isExist = true;
						break;
					}
				}
			}
			if (!isExist)
			{
				BPTreeNodeParam TableView;
				TableView.nodeType = BPTreeNodeType::enSimpleNode;
				TableView.wsNodeName = L"数据表格";
				BIMBase::Data::BPTreeNodeP TableViewNode = projectTree->addTreeNode(pageNode, TableView);
				TableViewNode->attachResource(L"数据表格");
			}
		}
	}

}