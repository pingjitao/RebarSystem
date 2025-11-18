#include "pch.h"
#include "ProjectTreeToDWG.h"
#include "TodwgFun.h"
#include "ModelUnit.h"
#include "ExportDwg.h"
#include "BPBlockEntityManager.h"
#include "ProjectEventToDwg.h"
#include "ToSixView.h"
#include "ToThreeView.h"
#include "TableUnit.h"
#include <BimLogger.h>
#include "CustomClip.h"
#include "ReinDataFun.h"
#include "RebarGroupManager.h"



using namespace BIMBase::ProjectTree;
using namespace ReinDataFun;
//项目树注册
REGISTERPJTCLASS(ProjectTreeToDWG)

//图纸
#define IDM_CREATE_PAGE_NODE 70001
#define IDM_RENAME_PAGE_NODE 70002
#define IDM_DELETE_PAGE_NODE 70003
#define IDM_OPEN_PAGE_NODE   70004
#define IDM_IMPORT_DWG_NODE   70005
#define IDM_EXPORT_DWG_NODE   70006

//图框

#define IDM_CREATE_FRAME_NODE 70081
#define IDM_RENAME_FRAME_NODE 70082
#define IDM_DELETE_FRAME_NODE 70083
#define IDM_IMPORT_FRAME_NODE 70084
#define IDM_INSERT_FRAME_NODE 70085
#define IDM_REFRESH_FRAME_NODE 70086
#define IDM_MANAGEMENT_FRAME_NODE 70087
#define IDM_PICKUP_FRAME_NODE 70088
#define IDM_EXPLODE_FRAME_NODE 70089

//九视图
#define IDM_NINEVIEW_ONE_NODE    70051  //选择钢筋体创建视图
#define IDM_NINEVIEW_GROUP_NODE  70052   //选择钢筋组创建视图
#define IDM_NINEVIEW_VIEW_NODE   70053   //选择全视口创建视图

#define IDM_NINEVIEW_VIEW_INSERT_NODE   70060   //插入到图纸


//默认绘制
#define IDM_TODWG_DEFAULT_CREATE_CLIP              70081   //新建剖切  剖切盒剖切
#define IDM_TODWG_SELECTPOINT_CREATE_CLIP          70080   //选择点剖切

#define IDM_TODWG_DEFAULT_CREAGE_CLIP_INSERT    70082   //置放
#define IDM_TODWG_DEFAULT_CREAGE_CLIP_REFRESH   70083   //重新生成
#define IDM_TODWG_DEFAULT_CREAGE_CLIP_DELETE    70084   //删除
#define IDM_TODWG_DEFAULT_CREAGE_CLIP_RENAME    70085   //重命名

// 数据表格
#define IDM_TODWG_TABLE_CREAGE_REBAR_TABLE   70010   //生成钢筋明细表
#define IDM_TODWG_TABLE_CREAGE_CLIP_INSERT   70011   //置 放
#define IDM_TODWG_TABLE_CREAGE_CLIP_DELETE   70012   //删 除
#define IDM_TODWG_TABLE_CREAGE_CLIP_RENAME   70013   //重命名



// 九视图子菜单
#define IDM_NINEVIEW_GROUP_SUB_NODE  70100   //钢筋组




static int g_nTreeNodeCount = 1;
void ProjectTreeToDWG::_preAdd(IN BIMBase::Data::BPTreeNodeP pNode)
{



}

void ProjectTreeToDWG::_posAdd(IN BIMBase::Data::BPTreeNodeP pNode, IN bool bSelect)
{
	int a = 0;
}

void ProjectTreeToDWG::_preDelete(IN BIMBase::Data::BPTreeNodeP pNode)
{

}

void ProjectTreeToDWG::_onDbClick(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 		return;
	BPProjectP project = pProjectManager->getMainProject();
	if (project == NULL)		return;
	if (pSelectNode == nullptr)	return;

	if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"默认图纸集"))
	{
		//std::vector<std::wstring> vctStr = pSelectNode->getResourceVec();
		//if (vctStr.size() == 0)		return;
		WPrintfString strFullPageName(L"%s%s", TXT_DEFAULT_PAGE_PREFIX, pSelectNode->getName().c_str());
		//WPrintfString strFullPageName(L"%s",pSelectNode->getName().c_str());
		ModelToView(strFullPageName);
		BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
		pViewPort->setBackgroundColor(0);
		BPTempUcsMngr::deactivate();//关闭动态UCS
	}
	else if (pSelectNode->getName() == L"默认三维")
	{
		PString strModelName = L"Taffic3DModel"; 
		ModelToView(strModelName);
	}
	else if (pSelectNode->getName() == L"默认绘制")
	{
		PString strModelName = L"ToDWG_Default";
		ModelToView(strModelName);
	}
	else if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"九视图"))
	{
		std::vector<std::wstring> vctStr = pSelectNode->getResourceVec();
		PString strModelName = L"";
		for (auto item : vctStr)
		{
			PString temp = item.c_str();
			if ( ((int)temp.find(L"NineView_")) >= 0 )   strModelName = item.c_str();			
		}
		if ( strModelName.length() > 0 ) ModelToView(strModelName);		
	}
	else if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"数据表格"))
	{
		PString strModelName(pSelectNode->getName().c_str());
		strModelName = TXT_DEFAULT_CLIP_PREFIX + strModelName;
		p3d::Utf8String utfModelName(strModelName);
		BPModelPtr pModel = TodwgFun::GetModelByName(project, utfModelName);
		if (pModel != nullptr) 
		{
			ModelToView(strModelName);
		}
	}
	else if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"默认绘制"))
	{
		PString strModelName(pSelectNode->getName().c_str());
		strModelName = TXT_DEFAULT_CLIP_PREFIX + strModelName;
		p3d::Utf8String utfModelName(strModelName);
		BPModelPtr pModel = TodwgFun::GetModelByName(project, utfModelName);
		if (pModel == nullptr)  //模型未创建、剖切图未生成
		{
			std::vector<std::wstring> vctStr = pSelectNode->getResourceVec();
			wstring m_sClipId = vctStr.at(4);
			pModel = project->getModelById(TodwgFun::CreateModel(strModelName)->GetModelId());

			BPModelPtr pModel3D = TodwgFun::GetModelByName(project, "Taffic3DModel");
			if (pModel3D == nullptr) return;
			pset<BPEntityId>psEntId;
			BPEntityUtil::getEntitiesOfModel(psEntId, *project, pModel3D->getModelId());
			vector<Int64>vctEntId;
			for (auto it = psEntId.begin(); it != psEntId.end(); it++)
			{
				vctEntId.push_back(it->getValue());
			}
			vector<GeCurveArrayPtr> vctCurve, vctBoxCurve;
			bool bRes = CustomCilpUtil::ProducePicture(m_sClipId, vctEntId, vctCurve, vctBoxCurve);
			BPGraphicsPtr ptrGra = pModel->createPhysicalGraphics();
			for (int i = 0; i < vctCurve.size(); i++)
			{
				ptrGra->addGeCurveArray(*vctCurve[i]);
			}
			for (int i = 0; i < vctBoxCurve.size(); i++)
			{
				ptrGra->addGeCurveArray(*vctBoxCurve[i]);
			}
			ptrGra->save();
		}
		if (strModelName.length() > 0) ModelToView(strModelName);
	}
	
}



void ProjectTreeToDWG::_onRightClick(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	if (pSelectNode == nullptr) return;

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 	return;
	BPProjectP project = pProjectManager->getMainProject();
	if (project == NULL) return;
	CPoint cp;
	GetCursorPos(&cp);
	if (pSelectNode->getName() == L"默认绘制")
	{
		vector<ReinGroupData*> vecReinGroupData = RebarGroupManager::GetInstance()->GetAllRebarGroupData();
		std::vector<CString> groupNames; //所有组
		std::vector <BPEntityId> FaceIDs; //所有面
		for (int i = 0; i < vecReinGroupData.size(); i++)
		{
			ReinGroupData* item = vecReinGroupData.at(i);
			if (item == nullptr) continue;
			if (item->FaceID.m_modelId == -1) continue;
			if (item->m_strGroupName.GetLength() == 0) continue;
			groupNames.push_back(item->m_strGroupName);
			FaceIDs.push_back(item->FaceID);
		}

		CMenu pSubMenu;
		VERIFY(pSubMenu.CreatePopupMenu());
		for (int i = 0; i < groupNames.size(); i++) {
			pSubMenu.AppendMenuW(MF_STRING, IDM_NINEVIEW_GROUP_SUB_NODE + (UINT_PTR)i, groupNames[i]);
		}

		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_DEFAULT_CREATE_CLIP, _T("新建剖切"));//  
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_SELECTPOINT_CREATE_CLIP, _T("四点剖切"));
		pMenu.AppendMenuW(MF_POPUP, (UINT_PTR)pSubMenu.GetSafeHmenu(), _T("钢筋组创建视图"));
		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);

		if (retID == IDM_TODWG_DEFAULT_CREATE_CLIP)
		{
			if (ModelUnit::CurrentActiveModeIs3D() == false)
			{
				AfxMessageBox(L"请打开默认三维模型！");
				return;
			}
			CreateCustomClip(pSelectNode);
		}
		else if (retID == IDM_TODWG_SELECTPOINT_CREATE_CLIP)  //四点剖切
		{
			if (ModelUnit::CurrentActiveModeIs3D() == false)
			{
				AfxMessageBox(L"请打开默认三维模型！");
				return;
			}
			ThreePointClipFace(pSelectNode);
		}
		else if (retID >= IDM_NINEVIEW_GROUP_SUB_NODE && retID < IDM_NINEVIEW_GROUP_SUB_NODE + groupNames.size())  //子菜单事件
		{
			UINT_PTR atIs = (UINT_PTR)retID - IDM_NINEVIEW_GROUP_SUB_NODE;
			BPEntityPtr pEntity = project->getEntityById(FaceIDs.at(atIs));
			if (pEntity == nullptr) return;
			BPDataPtr entdata = BPDataUtil::getDataOnEntity(*pEntity);
			TbdpRebarFace rebarFace;
			rebarFace.initFromData(*entdata);
			if (entdata == nullptr) return;
			vector<GePoint3d> pts;
			int iSize = rebarFace.m_vecPtFaceOutLine.size();
			if (rebarFace.m_vecPtFaceOutLine.size() > 4) iSize = 4;
			for (int i = 0; i < iSize; i++)
			{
				pts.push_back(rebarFace.m_vecPtFaceOutLine.at(i));
				//BIMLog::BIMLogger::OutputLogInfo("Index<%d>pt<%f,%f,%f>", i, rebarFace.m_vecPtFaceOutLine.at(i).x, rebarFace.m_vecPtFaceOutLine.at(i).y, rebarFace.m_vecPtFaceOutLine.at(i).z);
			}
			if (rebarFace.m_vecPtFaceOutLine.size() >= 3) CreateCustomClipByFace(pSelectNode, pts);
			

		}
	}
	else if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"默认绘制"))
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_DEFAULT_CREAGE_CLIP_INSERT, _T("置 放")); 
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_DEFAULT_CREAGE_CLIP_REFRESH, _T("重新生成"));
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_DEFAULT_CREAGE_CLIP_DELETE, _T("删 除"));
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_DEFAULT_CREAGE_CLIP_RENAME, _T("重命名"));
		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_TODWG_DEFAULT_CREAGE_CLIP_INSERT) //置 放
		{
			PString strModelName(pSelectNode->getName().c_str());
			strModelName = TXT_DEFAULT_CLIP_PREFIX + strModelName;
			if (strModelName.length() == 0) return;
			InsertNineView(strModelName);
		}
		else if (retID == IDM_TODWG_DEFAULT_CREAGE_CLIP_REFRESH) //重新生成
		{
			RefreshCustomClip(pSelectNode);
		}
		else if (retID == IDM_TODWG_DEFAULT_CREAGE_CLIP_DELETE) //删 除
		{
			if (pSelectNode == nullptr)	return;
			WPrintfString strFullPageName(L"%s%s", TXT_DEFAULT_CLIP_PREFIX, pSelectNode->getName().c_str());
			BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
			if (NULL == pViewPort) return;
			BPModelP pModel = pViewPort->getTargetModel();
			PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
			if (strModelName.compare(PString(strFullPageName)) == 0)
			{
				ModelToView(L"Taffic3DModel");
			}

			PBModelInfoPtr pModelInfo = ModelUnit::GetModelInfoByName(project, strFullPageName);
			deleteTreeNode(pSelectNode, false);
			if (pModelInfo == nullptr) return;
			pModelInfo->deleteFromProject(*project);
		}
		else if (retID == IDM_TODWG_DEFAULT_CREAGE_CLIP_RENAME)  //重命名
		{
			PString strDefaultPageName = TodwgFun::InputDialog(L"请输入图纸名称：", pSelectNode->getName().c_str(), L"输入框");
			if (strDefaultPageName.length() == 0) return;

			BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
			if (pProjectManager == nullptr) 		return;

			if (pSelectNode == nullptr)	return;
			WPrintfString strFullPageName(L"%s%s", TXT_DEFAULT_CLIP_PREFIX, pSelectNode->getName().c_str());
			PBModelInfoPtr pModelInfo = ModelUnit::GetModelInfoByName(project, strFullPageName);
			strFullPageName = WPrintfString(L"%s%s", TXT_DEFAULT_CLIP_PREFIX, strDefaultPageName.c_str());
			renameTreeNode(pSelectNode, strDefaultPageName.c_str());
	
			pModelInfo->SetDisplayedName(strFullPageName.c_str());
			BPModelPtr pModel = project->getModelById(pModelInfo->GetModelId());
			if (pModel == nullptr) return;
			pModel->setModelName(p3d::Utf8String(strFullPageName));
		}
	}
	else if (pSelectNode->getName() == L"数据表格")
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_TABLE_CREAGE_REBAR_TABLE, _T("生成钢筋明细表"));
		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_TODWG_TABLE_CREAGE_REBAR_TABLE)
		{
			CreateRebarTable(pSelectNode);
			BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"生成钢筋明细表生成完成！"));
		}
	}
	else if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"数据表格"))
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_TABLE_CREAGE_CLIP_INSERT, _T("置 放"));
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_TABLE_CREAGE_CLIP_DELETE, _T("删 除"));
		pMenu.AppendMenuW(MF_STRING, IDM_TODWG_TABLE_CREAGE_CLIP_RENAME, _T("重命名"));
		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_TODWG_TABLE_CREAGE_CLIP_INSERT) //置 放
		{
			PString strModelName(pSelectNode->getName().c_str());
			strModelName = TXT_DEFAULT_CLIP_PREFIX + strModelName;
			if (strModelName.length() == 0) return;
			InsertNineView(strModelName);
		}

	}
	else if (pSelectNode->getName() == L"九视图")
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());

		pMenu.AppendMenuW(MF_STRING, IDM_NINEVIEW_ONE_NODE, _T("选择钢筋体创建视图"));
		pMenu.AppendMenuW(MF_STRING, IDM_NINEVIEW_GROUP_NODE, _T("选择钢筋组创建视图"));
		//pMenu.AppendMenuW(MF_STRING, IDM_NINEVIEW_VIEW_NODE, _T("选择全视口创建视图"));

		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_NINEVIEW_ONE_NODE)
		{
			if (ModelUnit::CurrentActiveModeIs3D() == false)
			{
				AfxMessageBox(L"请打开默认三维模型！");
				return;
			}
			pset<BPEntityId> entitySet;
			if (BPSelectionSetManager::getInstance().getCount() > 0)
				entitySet.insert(BPSelectionSetManager::getInstance().getEntityByIndex(0)->getEntityId());
			else
			{
				/*   单选
				BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择钢筋体"));
				AdsEntity ent;
				double posPick[3] = { 0 };
				int nEntNum = getEntity("", ent, posPick);
				if (ent.modelId < 0 || ent.entityId <= 0)	return;
				BPEntityId pickID = BPEntityId(ent.modelId, ent.entityId);
				entitySet.insert(pickID);
				*/
				closeTracerPanel();
				BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"请选择钢筋体，右键确认......."));
				std::vector<AdsEntity> arrEnt;
				getEntity("请选择钢筋体", arrEnt);
				if (arrEnt.size() == 0) return;
				for (int i = 0; i < arrEnt.size(); i++)
					entitySet.insert(BPEntityId(PModelId(arrEnt[i].modelId), PEntityId(arrEnt[i].entityId)));
			}
			if (entitySet.size() > 0)
				ProjectTreeToDWG::CreateNineView(pSelectNode, entitySet);
			    BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"9视图重新生成完成！"));
		}
		else if (retID == IDM_NINEVIEW_GROUP_NODE)
		{
			BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
			if (NULL == pViewPort) return;
			BPModelP pModel = pViewPort->getTargetModel();
			PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
			if (strModelName.compare(L"Taffic3DModel") < 0)
			{
				AfxMessageBox(L"请打开默认三维模型！");
				return;
			}
			pset<BPEntityId> entitySet;
			BPEntityUtil::getEntitiesOfModel(entitySet, *project, pModel->getModelId());
			if (entitySet.size() > 0)
				ProjectTreeToDWG::CreateNineView(pSelectNode, entitySet);
			BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"9视图重新生成完成！"));
		}
		else if (retID == IDM_NINEVIEW_VIEW_NODE)
		{
			BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
			if (NULL == pViewPort) return;
			BPModelP pModel = pViewPort->getTargetModel();
			PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
			if (strModelName.compare(L"Taffic3DModel") < 0)
			{
				AfxMessageBox(L"请打开“默认三维”模型！");
				return;
			}
			BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"正在生成9视图正交剖面，请等候......"));
			pset<BPEntityId> entitySet;
			BPEntityUtil::getEntitiesOfModel(entitySet, *project, pModel->getModelId());
			if (entitySet.size() > 0)
				ProjectTreeToDWG::CreateNineView(pSelectNode, entitySet);
			BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"9视图重新生成完成！"));
		}

	}
	else if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"九视图"))
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_NINEVIEW_VIEW_INSERT_NODE, _T("置 放"));
		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_NINEVIEW_VIEW_INSERT_NODE)
		{
			std::vector<std::wstring> vctStr = pSelectNode->getResourceVec();
			PString strModelName = L"";
			for (auto item : vctStr)
			{
				PString temp = item.c_str();
				if (((int)temp.find(L"NineView_")) >= 0)   strModelName = item.c_str();
			}
			if (strModelName.length() == 0) return;
			InsertNineView(strModelName);
		}

	}
	else if (pSelectNode->getName() == L"默认图纸集")
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_CREATE_PAGE_NODE, _T("创建图纸"));
		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_CREATE_PAGE_NODE)
		{
			CreatePage(pSelectNode);
		}
	}
	else if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"默认图纸集"))
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_CREATE_PAGE_NODE, _T("创建图纸"));
		pMenu.AppendMenuW(MF_STRING, IDM_OPEN_PAGE_NODE, _T("打开图纸"));
		pMenu.AppendMenuW(MF_STRING, IDM_DELETE_PAGE_NODE, _T("删除图纸"));
		pMenu.AppendMenuW(MF_STRING, IDM_RENAME_PAGE_NODE, _T("重命名"));
		pMenu.AppendMenuW(MF_STRING, IDM_IMPORT_DWG_NODE, _T("导入DWG"));
		pMenu.AppendMenuW(MF_STRING, IDM_EXPORT_DWG_NODE, _T("导出DWG"));

		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_CREATE_PAGE_NODE)
		{
			CreatePage(pSelectNode->getParentNode());
		}
		else if (retID == IDM_DELETE_PAGE_NODE)
		{
			DeletePage(pSelectNode);
		}
		else if (retID == IDM_OPEN_PAGE_NODE)
		{
			OpenPage(pSelectNode);
		}
		else if (retID == IDM_RENAME_PAGE_NODE)
		{
			RenamePage(pSelectNode);
		}
		else if (retID == IDM_IMPORT_DWG_NODE)
		{
			ImportDwg(pSelectNode);
		}
		else if (retID == IDM_EXPORT_DWG_NODE)
		{
			OpenPage(pSelectNode);
			ExportDwg::SaveDwgFile();
		}
	}
	else if (pSelectNode->getName() == L"图框")
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_CREATE_FRAME_NODE, _T("创建图框"));
		pMenu.AppendMenuW(MF_STRING, IDM_IMPORT_FRAME_NODE, _T("导入图框"));
		pMenu.AppendMenuW(MF_STRING, IDM_REFRESH_FRAME_NODE, _T("刷新图框"));
		pMenu.AppendMenuW(MF_STRING, IDM_MANAGEMENT_FRAME_NODE, _T("图块管理"));
	//	pMenu.AppendMenuW(MF_STRING, IDM_EXPLODE_FRAME_NODE, _T("炸碎图框"));
	//	pMenu.AppendMenuW(MF_STRING, IDM_PICKUP_FRAME_NODE, _T("拾取创建图框"));


		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_CREATE_FRAME_NODE)
		{
			BPUserInputManager::exeCommand("enterblockdefeditenvironment");  //创建图框
			//ProjectEventToDwg::TreeRefresh();
		}
		else if (retID == IDM_IMPORT_FRAME_NODE)
		{
			LoadP3D();
			ProjectEventToDwg::TreeRefresh();
		}
		else if (retID == IDM_REFRESH_FRAME_NODE)
		{
			ProjectEventToDwg::TreeRefresh();
		}
		else if (retID == IDM_MANAGEMENT_FRAME_NODE)
		{
			BPUserInputManager::exeCommand("p3d.blockmanage"); //图块管理
		}
		else if (retID == IDM_PICKUP_FRAME_NODE)
		{
			BPUserInputManager::exeCommand("drawingcommon.sharedblockdefcreate"); //拾取创建图块
		}
	}
	else if ((pSelectNode->getParentNode() != nullptr) && (pSelectNode->getParentNode()->getName() == L"图框"))
	{
		CMenu pMenu;
		VERIFY(pMenu.CreatePopupMenu());
		pMenu.AppendMenuW(MF_STRING, IDM_INSERT_FRAME_NODE, _T("置 放"));
		pMenu.AppendMenuW(MF_STRING, IDM_CREATE_FRAME_NODE, _T("创建图框"));
		pMenu.AppendMenuW(MF_STRING, IDM_RENAME_FRAME_NODE, _T("重命名"));
		pMenu.AppendMenuW(MF_STRING, IDM_DELETE_FRAME_NODE, _T("删除图框"));


		CWnd* cwnd = AfxGetMainWnd();
		int retID = pMenu.TrackPopupMenu(TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, cp.x, cp.y, cwnd);
		if (retID == IDM_CREATE_FRAME_NODE)
		{
			BPUserInputManager::exeCommand("enterblockdefeditenvironment");  //创建图框		
		}
		if (retID == IDM_INSERT_FRAME_NODE)  //插入图框
		{
			PString strInput = TodwgFun::InputDialog(L"请输入缩放比例:", L"1.0", L"输入框");
			double scale = TodwgFun::stodConvert(strInput.c_str());
			if (scale == 0.0) scale = 0.1;

			BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择图框插入点....."));
			double pPoint[3];
			if (getPoint(nullptr, "选择图框插入点.....", pPoint) == 0)
			{
				GePoint3d origin = GePoint3d::create(pPoint[0], pPoint[1], pPoint[2]);
				InsertBlock(pSelectNode->getName().c_str(), origin, scale);
			}
		}

	}

}
void ProjectTreeToDWG::ThreePointClipFace(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	BPProjectP pPro = BPProject::getActiveProject();
	if (pPro == nullptr)return;
	BPModelP pActiveModel = pPro->getActiveModel()->toBPModel();
	if (pActiveModel == nullptr) return;
	BPSnap::getInstance().enableLocate(true);
	BPSnap::getInstance().enableSnap(true);
	PString strInput = TodwgFun::InputDialog(L"请输入剖切名称：", L"四点剖切图1", L"输入框");
	if (strInput.length() == 0) return;
	PString strNodeName = strInput;
	strInput = TXT_DEFAULT_CLIP_PREFIX + strInput;
	PBModelInfoPtr ptrModelInfo = ModelUnit::GetModelInfoByName(pPro, strInput);
	if (ptrModelInfo != nullptr)
	{
		AfxMessageBox(WPrintfString(L"剖切图【%s】已经创建！", strInput));
		return;
	}
	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择四个剖切点....."));
	vector<GePoint3d> threePoint;
	double pPoint[3];
	int iStatus = 0;
	for (int i = 0; i < 4; i++)
	{
		iStatus = getPoint(nullptr, "选择剖切点", pPoint);
		if (iStatus != 0) break;
		threePoint.push_back(GePoint3d::create(pPoint[0], pPoint[1], pPoint[2]));
	}
	if (iStatus != 0)
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"四点剖切失败！请重试....."));
		return;
	}
	wstring m_sClipId = L"";
	m_sClipId = CustomCilpUtil::GenerateClipByCurve(threePoint, 500, 1.5, 0);
	if (m_sClipId.length() == 0) 
	{
		BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"四点剖切失败！请重试....."));
		return;
	}
	BPTreeNodeParam nodeParam;
	nodeParam.nodeType = BPTreeNodeType::enScene;
	nodeParam.wsNodeName = strNodeName.c_str();
	nodeParam.bSelect = false;

	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(pPro, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if (projectTree == nullptr) return;
	BIMBase::Data::BPTreeNodeP pNode = projectTree->addTreeNode(pSelectNode, nodeParam);
	pNode->attachResource(strNodeName.c_str());
	pNode->attachResource(m_sClipId);
	pNode->updateInProject(*pPro);
	BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);

}

void ProjectTreeToDWG::CreateCustomClipByFace(IN BIMBase::Data::BPTreeNodeP pSelectNode, vector<GePoint3d> m_vecPtFaceOutLine)
{
	BPProjectP pPro = BPProject::getActiveProject();
	if (pPro == nullptr)return;
	BPModelP pActiveModel = pPro->getActiveModel()->toBPModel();
	if (pActiveModel == nullptr) return;

	PString strInput = TodwgFun::InputDialog(L"请输入剖切名称：", L"剖切图1", L"输入框");
	if (strInput.length() == 0) return;
	PString strNodeName = strInput;
	strInput = TXT_DEFAULT_CLIP_PREFIX + strInput;
	PBModelInfoPtr ptrModelInfo = ModelUnit::GetModelInfoByName(pPro, strInput);
	if (ptrModelInfo != nullptr)
	{
		AfxMessageBox(WPrintfString(L"剖切图【%s】已经创建！", strInput));
		return;
	}
	wstring m_sClipId = L"";
	m_sClipId = CustomCilpUtil::GenerateClipByCurve(m_vecPtFaceOutLine, 500, 1.5, 0);
	if (m_sClipId.length() == 0) return;
	BPTreeNodeParam nodeParam;
	nodeParam.nodeType = BPTreeNodeType::enScene;
	nodeParam.wsNodeName = strNodeName.c_str();
	nodeParam.bSelect = false;

	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(pPro, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if (projectTree == nullptr) return;
	BIMBase::Data::BPTreeNodeP pNode = projectTree->addTreeNode(pSelectNode, nodeParam);
	pNode->attachResource(strNodeName.c_str());
	pNode->attachResource(m_sClipId);
	pNode->updateInProject(*pPro);
	BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);

	
}


void ProjectTreeToDWG::CreateCustomClip(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	BPProjectP pPro = BPProject::getActiveProject();
	if (pPro == nullptr)return;
	BPModelP pActiveModel = pPro->getActiveModel()->toBPModel();
	if (pActiveModel == nullptr) return;

	PString strInput = TodwgFun::InputDialog(L"请输入剖切名称：",L"剖切图1",L"输入框");
	if (strInput.length() == 0) return;
	PString strNodeName = strInput;
	strInput = TXT_DEFAULT_CLIP_PREFIX + strInput;
	PBModelInfoPtr ptrModelInfo = ModelUnit::GetModelInfoByName(pPro, strInput);
	if (ptrModelInfo != nullptr)
	{
		AfxMessageBox(WPrintfString(L"剖切图【%s】已经创建！", strInput));
		return;
	}
	wstring m_sClipId = L"";
	BPEntityPtr ptrEnt = BPEntity::create();
	GeCurveArrayPtr ptrCurve = CustomClip::GetCurveArrayByPickEntity(ptrEnt);
	GeRange3d range;
	ptrEnt->getRange(range);
	// 1、根据指定的实体和指定的曲面创建剖面框
	m_sClipId = CustomCilpUtil::GenerateClipByCurve(ptrCurve, ptrEnt);
	if (m_sClipId.length() == 0) return;
	BPTreeNodeParam nodeParam;
	nodeParam.nodeType = BPTreeNodeType::enScene;
	nodeParam.wsNodeName = strNodeName.c_str();
	nodeParam.bSelect = false;

	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(pPro, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if (projectTree == nullptr) return;
	BIMBase::Data::BPTreeNodeP pNode = projectTree->addTreeNode(pSelectNode, nodeParam);
	pNode->attachResource(strNodeName.c_str());
	pNode->attachResource(m_sClipId);
	pNode->updateInProject(*pPro);
	BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);
}

void ProjectTreeToDWG::RefreshCustomClip(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	BPProjectP pPro = BPProject::getActiveProject();
	if (pPro == nullptr)return;
	PString strModelName = L"Taffic3DModel";
	ModelToView(strModelName);
	strModelName = PString(pSelectNode->getName().c_str());
	strModelName = TXT_DEFAULT_CLIP_PREFIX + strModelName;
	p3d::Utf8String utfModelName(strModelName);
	BPModelPtr pModel = TodwgFun::GetModelByName(pPro, utfModelName);
	if (pModel != nullptr)  
	{
		pModel->emptyContent();
		std::vector<std::wstring> vctStr = pSelectNode->getResourceVec();
		wstring m_sClipId = vctStr.at(4);

		BPModelPtr pModel3D = TodwgFun::GetModelByName(pPro, "Taffic3DModel");
		if (pModel3D == nullptr) return;
		pset<BPEntityId>psEntId;
		BPEntityUtil::getEntitiesOfModel(psEntId, *pPro, pModel3D->getModelId());
		vector<Int64>vctEntId;
		for (auto it = psEntId.begin(); it != psEntId.end(); it++)
		{
			vctEntId.push_back(it->getValue());
		}
		vector<GeCurveArrayPtr> vctCurve, vctBoxCurve;
		bool bRes = CustomCilpUtil::ProducePicture(m_sClipId, vctEntId, vctCurve, vctBoxCurve);
		BPGraphicsPtr ptrGra = pModel->createPhysicalGraphics();
		for (int i = 0; i < vctCurve.size(); i++)
		{
			ptrGra->addGeCurveArray(*vctCurve[i]);
		}
		for (int i = 0; i < vctBoxCurve.size(); i++)
		{
			ptrGra->addGeCurveArray(*vctBoxCurve[i]);
		}
		ptrGra->save();
	}
	/*
	vector<int> viewArray;
	BPViewManager::getInstance().getAllActiveViewports(viewArray);
	for (int i = 0; i < viewArray.size(); i++)
	{
		int viewIndex = viewArray[i];
		BPViewportP pViewPort = BPViewManager::getInstance().getViewport(viewIndex);
		if (pViewPort->getTargetModel()->getModelId().m_id == pModel->getModelId().m_id)
		{
			pViewPort->forceHealImmediate();//强制刷新视口
			break;
		}
	}
	*/

}

void ProjectTreeToDWG::InsertTable(IN BIMBase::Data::BPTreeNodeP pSelectNode)  //置放表格
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	PString strInput = TodwgFun::InputDialog(L"请输入缩放比例:", L"1.0", L"输入框");
	double scale = TodwgFun::stodConvert(strInput.c_str());
	if (scale == 0.0) scale = 0.1;
	PString strModelName(pSelectNode->getName().c_str());
	strModelName = TXT_DEFAULT_CLIP_PREFIX + strModelName;
	if (strModelName.length() == 0) return;

	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择插入点....."));
	double pPoint[3];
	if (getPoint(nullptr, "选择插入点.....", pPoint) != 0) return;
	GePoint3d pt = GePoint3d::create(pPoint[0], pPoint[1], pPoint[2]);

	BPModelPtr pModel = TodwgFun::GetModelByName(pProject, p3d::Utf8String(strModelName.c_str()));
	if (pModel == nullptr)	return;
	GePoint3d ptCenter = ModelUnit::CalculateModelCenter(pModel);
	GeTransform moveTransform = GeTransform::create(pt.x - ptCenter.x, pt.y - ptCenter.y, 0.0);  //平移矩阵
	GeTransform scaleTransform = GeTransform::createByFixedPointAndScale(pt, scale, scale, scale); //缩放矩阵

	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return;
	BPModelP pTargetModel = pViewPort->getTargetModel();

	pset<BPEntityId> entitySet;
	BPEntityUtil::getEntitiesOfModel(entitySet, *pProject, pModel->getModelId());
	for (auto entityId : entitySet)
	{
		BPEntityPtr EntPtr = pProject->getEntityById(entityId);
		BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*EntPtr);
		if ((!ptrGraphic.isValid()) || (ptrGraphic->isEmpty())) return;
		for (auto iter : *ptrGraphic)
		{
			auto eType = (iter)->getType();
			if (eType == BPGraphics::Entry::Type::GeCurveArray)
			{
				p3d::GeCurveArrayP curves = (iter)->getAsGeCurveArrayP();
				for (auto curve : *curves)
				{
					curve->setByTransform(moveTransform);
					curve->setByTransform(scaleTransform);
				}
			}
		}
		ptrGraphic->setModel(pTargetModel);
		ptrGraphic->save();
	}
}


//生成钢筋明细表
void ProjectTreeToDWG::CreateRebarTable(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;

	if (ModelUnit::CurrentActiveModeIs3D() == false)
	{
		AfxMessageBox(L"请打开默认三维模型！");
		return;
	}
	vector< SteelBar>arrSteelBar;
	vector<BPEntityId> ids = ReinDataFun::GetAllRebarID();
	arrSteelBar = ReinDataFun::GetAllRebarGroupDetailsData(ids);
	//BIMLog::BIMLogger::OutputLogInfo("SteelBar<%d>arrSteelBar<%d>", ids.size(), arrSteelBar.size());

	/*
	for (int i = 0; i < ids.size(); i++)
	{
		SteelBar steelBar;
		BPEntityPtr entityPtr = pProject->getEntityById(ids.at(i));
		if (entityPtr == nullptr) continue;
		TbdpLineRebar iterRebar;
		iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*entityPtr));
		steelBar.entityID = entityPtr->getEntityId();
		steelBar.Order.Format(_T("%d"), i);
		steelBar.diameter = iterRebar.m_dDiameter;
		steelBar.length = 970;
		steelBar.num = 1;
		steelBar.totalLength = 970;
		steelBar.unitWeight = 86.0;
		steelBar.totalWeight = 86.0;
		arrSteelBar.push_back(steelBar);
	}
	*/

	PString strInput = TodwgFun::InputDialog(L"请输入表格名称：", L"钢筋明细表", L"输入框");
	if (strInput.length() == 0) return;
	PString strNodeName = strInput;
	strInput = TXT_DEFAULT_CLIP_PREFIX + strInput;
	PBModelInfoPtr ptrModelInfo = ModelUnit::GetModelInfoByName(pProject, strInput);
	if (ptrModelInfo != nullptr)
	{
		AfxMessageBox(WPrintfString(L"表格【%s】已经创建！", strInput));
		return;
	}

	BPModelPtr ptrTargetModel = ModelUnit::GetModelByName(pProject, strInput);
	if (ptrTargetModel == nullptr)
	{
		ptrTargetModel = ModelUnit::CreateModel(strInput);
	}
	else  ptrTargetModel->emptyContent();
	TableStyle tStyle = TableStyle();
	{
		ColumnStyle item = ColumnStyle();
		item.varCaption = "部位";
		item.ColWidth = 120;
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "序号";
		item.ColWidth = 120;
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "型式";
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "规格";
		item.ColWidth = 140;
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "根数";
		item.ColWidth = 120;
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "单根长(mm)";
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "总长(m)";
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "总重(kg)";
		tStyle.Columns.push_back(item);
		item = ColumnStyle();
		item.varCaption = "备注";
		item.ColWidth = 120;
		tStyle.Columns.push_back(item);
	}
	TableUnit::CreateTableTemplate(ptrTargetModel->getModelId(), arrSteelBar, tStyle);
	BPTreeNodeParam nodeParam;
	nodeParam.nodeType = BPTreeNodeType::enScene;
	nodeParam.wsNodeName = strNodeName.c_str();
	nodeParam.bSelect = false;

	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(pProject, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if (projectTree == nullptr) return;
	BIMBase::Data::BPTreeNodeP pNode = projectTree->addTreeNode(pSelectNode, nodeParam);
	pNode->attachResource(strNodeName.c_str());

	pNode->updateInProject(*pProject);
	BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);
}

void ProjectTreeToDWG::InsertNineView(PString varModelName)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	PString strInput = TodwgFun::InputDialog(L"请输入缩放比例:", L"1.0", L"输入框");
	double scale = TodwgFun::stodConvert(strInput.c_str());
	if (scale == 0.0) scale = 0.1;

	BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择插入点....."));
	double pPoint[3];
	if (getPoint(nullptr, "选择插入点.....", pPoint) != 0) return;

	GePoint3d pt = GePoint3d::create(pPoint[0], pPoint[1], pPoint[2]);

	BPModelPtr pModel = TodwgFun::GetModelByName(pProject, p3d::Utf8String(varModelName.c_str()));
	if (pModel == nullptr)	return;
	GePoint3d ptCenter = ModelUnit::CalculateModelCenter(pModel);
	GeTransform moveTransform = GeTransform::create(pt.x - ptCenter.x, pt.y - ptCenter.y, 0.0);  //平移矩阵
	GeTransform scaleTransform = GeTransform::createByFixedPointAndScale(pt, scale,scale,scale); //缩放矩阵

	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return;
	BPModelPtr pTargetModel = pViewPort->getTargetModel();
	
	pset<BPEntityId> entitySet;
	BPEntityUtil::getEntitiesOfModel(entitySet, *pProject, pModel->getModelId());
	for (auto entityId : entitySet)
	{
		BPEntityPtr EntPtr = pProject->getEntityById(entityId);
		BIMBase::Core::BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*EntPtr);
		BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*EntPtr);	
		if ((!ptrGraphic.isValid()) || (ptrGraphic->isEmpty())) return ;
		std::vector<BPTextPtr> text_add;
		for (auto iter : *ptrGraphic)
		{
			auto eType = (iter)->getType();
			if (eType == BPGraphics::Entry::Type::GeCurveArray)  
			{
				p3d::GeCurveArrayP curves = (iter)->getAsGeCurveArrayP();
				for (auto curve : *curves)
				{
					curve->setByTransform(moveTransform);
					curve->setByTransform(scaleTransform);
				}
			}
			else if (eType == BPGraphics::Entry::Type::Text)
			{
				BPTextPtr curve = iter->getAsTextEntP();
				curve = curve->transformText(curve, moveTransform, pTargetModel, true);
				curve = curve->transformText(curve, scaleTransform, pTargetModel, true);
				text_add.push_back(curve);
			}
		}		
		auto iter = ptrGraphic->begin();
		while (iter != ptrGraphic->end()) //删除BPText
		{
			if ((*iter)->getType() == BPGraphics::Entry::Type::Text)  iter = ptrGraphic->erase(iter);
			else ++iter;
		}
		for (auto& text : text_add) ptrGraphic->addText(*text);

		ptrGraphic->setModel(pTargetModel);
		BPEntityId entID = ptrGraphic->save();
		if (ptrData.isValid())
		{
			BPDataUtil::bindEntityToData(entID, ptrData->getDataKey(), pProject);
		}
	
		/* 
		BIMBase::Core::BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*EntPtr);
		if (!ptrData.isValid())	return;
		IBPObjectPtr ptrObjCopy = BPObjectExtensionManager::getInstance().getBPObject(*pProject, ptrData->getDataKey());
		if (ptrObjCopy.isNull())	return;
		::p3d::P3DStatus sta = ptrObjCopy->addToProject(*pProject, pTargetModel->getModelId());
		*/
		
	}
}


void ProjectTreeToDWG::CreateFrame(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	BPUserInputManager::exeCommand("p3d.blockmanage");
}
/// <summary>
/// 创建9视图
/// </summary>
/// <param name="pSelectNode"></param>
/// <param name="entitySet"></param>
void ProjectTreeToDWG::CreateNineView(IN BIMBase::Data::BPTreeNodeP pSelectNode,const pset<BPEntityId> entitySet)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 	return;
	BPProjectP project = pProjectManager->getMainProject();
	if (project == NULL) return;
	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(project, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if (projectTree == nullptr) return;
	std::vector< BPTreeNodeP> childNodes = pSelectNode->getChildNodes();
	if (childNodes.size() != 9)
	{
		for (auto item : childNodes)
		{
			projectTree->deleteTreeNode(item);
		}
		for (int i = 0; i < 6; i++)
		{
			PString strName = ToSixView::GetViewTypeCaption(i);
			BPTreeNodeParam item;
			item.nodeType = BPTreeNodeType::enSimpleNode;
			item.wsNodeName = strName.c_str();
			BIMBase::Data::BPTreeNodeP itemNode = projectTree->addTreeNode(pSelectNode, item);
			itemNode->attachResource(strName.c_str());
			PString itemNodeCode = ToSixView::GetViewTypeName(i);
			itemNode->attachResource(itemNodeCode.c_str());
			itemNode->updateInProject(*project);
		}
		for (int i = 0; i < 3; i++)
		{
			PString strName = ToThreeView::GetAxisTypeCaption(i);
			BPTreeNodeParam item;
			item.nodeType = BPTreeNodeType::enSimpleNode;
			item.wsNodeName = strName.c_str();
			BIMBase::Data::BPTreeNodeP itemNode = projectTree->addTreeNode(pSelectNode, item);
			itemNode->attachResource(strName.c_str());
			PString itemNodeCode = ToThreeView::GetAxisTypeName(i);
			itemNode->attachResource(itemNodeCode.c_str());
			itemNode->updateInProject(*project);
		}
		BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);
	}


	/*
	vector<ReinGroupData*> vecReinGroupData = RebarGroupManager::GetInstance()->GetAllRebarGroupData();
	std::vector<CString> groupNames; //所有组
	std::vector <BPEntityId> FaceIDs; //所有面
	for (int i = 0; i < vecReinGroupData.size(); i++)
	{
		ReinGroupData* item = vecReinGroupData.at(i);
		if (item == nullptr) continue;
		if (item->FaceID.m_modelId == -1) continue;
		if (item->m_strGroupName.GetLength() == 0) continue;
		groupNames.push_back(item->m_strGroupName);
		FaceIDs.push_back(item->FaceID);
	}
	vector<GePoint3d> pts;
	if (FaceIDs.size() > 0)
	{
		BPEntityPtr pEntity = project->getEntityById(FaceIDs.at(0));
		if (pEntity == nullptr) return;
		BPDataPtr entdata = BPDataUtil::getDataOnEntity(*pEntity);
		TbdpRebarFace rebarFace;
		rebarFace.initFromData(*entdata);
		if (entdata == nullptr) return;

		int iSize = rebarFace.m_vecPtFaceOutLine.size();
		if (rebarFace.m_vecPtFaceOutLine.size() > 4) iSize = 4;
		for (int i = 0; i < iSize; i++) pts.push_back(rebarFace.m_vecPtFaceOutLine.at(i));
	}
	//BIMLog::BIMLogger::OutputLogInfo("Index<%d>pt<%f,%f,%f>", i, rebarFace.m_vecPtFaceOutLine.at(i).x, rebarFace.m_vecPtFaceOutLine.at(i).y, rebarFace.m_vecPtFaceOutLine.at(i).z);
	
	if (pts.size() == 4)
	{
		for (int i = 0; i < 6; i++) ToSixView::CreateSixView(i, entitySet, pts.at(0), pts.at(1), pts.at(2), pts.at(3), true);
	}
	else
	{
		for (int i = 0; i < 6; i++) ToSixView::CreateSixView(i, entitySet);
	}
	*/

	for (int i = 0; i < 6; i++) ToSixView::CreateSixView(i, entitySet);
	for (int i = 0; i < 3; i++) ToThreeView::CreateThreeView(i, entitySet);
}

//NINEVIEW

void ProjectTreeToDWG::ImportDwg(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	OpenPage(pSelectNode);
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 		return;
	BPProjectP project = pProjectManager->getMainProject();
	if (project == NULL)		return;
	WPrintfString strFullPageName(L"%s%s", TXT_DEFAULT_PAGE_PREFIX, pSelectNode->getName().c_str());
	PBModelInfoPtr pModelInfo = ModelUnit::GetModelInfoByName(project, strFullPageName);
	if (pModelInfo == nullptr) return;
	ExportDwg::LoadDwgFile(pModelInfo);
}


void ProjectTreeToDWG::RenamePage(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	PString strDefaultPageName = TodwgFun::InputDialog(L"请输入图纸名称：", pSelectNode->getName().c_str(), L"输入框");
	if (strDefaultPageName.length() == 0) return;

	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 		return;
	BPProjectP project = pProjectManager->getMainProject();
	if (project == NULL)		return;
	if (pSelectNode == nullptr)	return;
	WPrintfString strFullPageName(L"%s%s", TXT_DEFAULT_PAGE_PREFIX, pSelectNode->getName().c_str());
	PBModelInfoPtr pModelInfo = ModelUnit::GetModelInfoByName(project, strFullPageName);
	strFullPageName = WPrintfString(L"%s%s", TXT_DEFAULT_PAGE_PREFIX, strDefaultPageName.c_str());
	renameTreeNode(pSelectNode, strDefaultPageName.c_str());
	//pSelectNode->setName(strDefaultPageName.c_str());

	pModelInfo->SetDisplayedName(strFullPageName.c_str());
	BPModelPtr pModel = project->getModelById(pModelInfo->GetModelId());
	if (pModel == nullptr) return;
	pModel->setModelName(p3d::Utf8String(strFullPageName));
	

}

void ProjectTreeToDWG::DeletePage(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 		return;
	BPProjectP project = pProjectManager->getMainProject();
	if (project == NULL)		return;
	if (pSelectNode == nullptr)	return;
	WPrintfString strFullPageName(L"%s%s", TXT_DEFAULT_PAGE_PREFIX, pSelectNode->getName().c_str());
	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return ;
	BPModelP pModel = pViewPort->getTargetModel();
	PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);
	if (strModelName.compare(PString(strFullPageName)) == 0)
	{
		ModelToView(L"Taffic3DModel");
	}

	PBModelInfoPtr pModelInfo = ModelUnit::GetModelInfoByName(project, strFullPageName);
	deleteTreeNode(pSelectNode,false);
	if (pModelInfo == nullptr) return;	
	pModelInfo->deleteFromProject(*project);
   // p3d::P3DStatus es =	project->deleteModel(pModelInfo->GetModelId());
	

}

void ProjectTreeToDWG::OpenPage(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	if (pSelectNode == nullptr)	return;
	PString strModelName = pSelectNode->getName().c_str();
	WPrintfString strFullPageName(L"%s%s", TXT_DEFAULT_PAGE_PREFIX, strModelName);
	ModelToView(strFullPageName);
}

void ProjectTreeToDWG::ModelToView(PString strModelName)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 		return;
	BPProjectP project = pProjectManager->getMainProject();
	if (project == NULL)		return;
	PBModelInfoPtr pModelInfo = ModelUnit::GetModelInfoByName(project, strModelName);
	if (pModelInfo == nullptr) return;

	UInt32 nIndex = BPViewManager::getInstance().getActiveIndex();
	BPViewManager::getInstance().displayModelOnViewPort(pModelInfo->GetModelId(), nIndex);
	BPViewManager::getInstance().setAllow3DManipulations(nIndex, BPViewManager::BPRotateAxisOption::enRotateAny);
	BPViewManager::getInstance().fitView(); //当前视口视图充满显示
	BPViewManager::getInstance().forceHeal();  //刷新当前视口

	
	//GetModelViewInfoByViewportIndex
}



void ProjectTreeToDWG::CreatePage(IN BIMBase::Data::BPTreeNodeP pSelectNode)
{
	PString strDefaultPageName = TodwgFun::InputDialog(L"请输入图纸名称：", L"剖面图1-1", L"输入框");
	if (strDefaultPageName.length() == 0) return;
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr) 	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == NULL) return;
	WPrintfString strFullPageName(L"%s%s", TXT_DEFAULT_PAGE_PREFIX, strDefaultPageName);
	PBModelInfoPtr ptrModelInfo = ModelUnit::GetModelInfoByName(pProject, strFullPageName);
	if (ptrModelInfo != nullptr)
	{
		AfxMessageBox(WPrintfString(L"图纸【%s】已经创建！", strDefaultPageName));
		return;
	}

	BPTreeNodeParam nodeParam;
	nodeParam.nodeType = BPTreeNodeType::enScene;
	nodeParam.wsNodeName = strDefaultPageName.c_str();
	nodeParam.bSelect = false;

	BIMBase::ProjectTree::BPProjectTree* projectTree = BPProjectTreeManager::getInstance().getProjectTreeByName(pProject, TXT_DEFAULT_PAGE_TREENAME, L"ProjectTreeToDWG");
	if (projectTree == nullptr) return;
	BIMBase::Data::BPTreeNodeP pNode = projectTree->addTreeNode(pSelectNode, nodeParam);
	pNode->attachResource(strDefaultPageName.c_str());
	pNode->updateInProject(*pProject);
	strDefaultPageName = strFullPageName.c_str();
	TodwgFun::CreateModel(strDefaultPageName);
	BPProjectTreeManager::getInstance().setAvticeProjectTree(projectTree, false);
	//addTreeNode(pSelectNode, nodeParam);

}
void ProjectTreeToDWG::LoadP3D()
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;

	CString varP3dFileName = TodwgFun::OpenDwgFile(_T("请选择图框文件【.p3d】|*.p3d||"));
	if (varP3dFileName.GetLength() == 0) return;
	p3d::PString docPath = (LPCTSTR)varP3dFileName;
	p3d::P3DStatus status;

	BIMBase::Core::BPProjectP _project = BPApplication::getInstance().getProjectManager()->openProject(status, docPath, BIMBase::Core::BPProject::BPOpenMode::enReadonly);
	if (_project == nullptr) return;
	p3d::pvector<p3d::PString> blockList = BIMBase::Core::BPBlockEntityManager::getInstance().getAllBlockNames(_project);
	for (auto strName : blockList)
	{
		BIMBase::Core::BPEntityPtr sharedBlockDefEntity = BIMBase::Core::BPEntity::create();
		BIMBase::Core::BPBlockEntityManager::getInstance().getSharedBlockDefByName(*sharedBlockDefEntity, strName, _project);

		BIMBase::Core::BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*sharedBlockDefEntity);
		if (!ptrData.isValid()) continue;
		IBPObjectPtr ptrObjCopy = BPObjectExtensionManager::getInstance().getBPObject(*_project, ptrData->getDataKey());
		if (ptrObjCopy.isNull()) continue;
		PModelId modelId = pProject->findModelIdByName("SYSTEM_AXIS");
		::p3d::P3DStatus sta = ptrObjCopy->addToProject(*pProject, modelId);
		p3d::P3DStatus staSave = BPApplication::getInstance().getProjectManager()->saveProject(pProject->getProjectHandle());
		//BIMLog::BIMLogger::OutputLogInfo("BlockName<%s>sta<%d><%d>", p3d::Utf8String(strName.c_str()), sta, staSave);
	}
}

void ProjectTreeToDWG::InsertBlock(PString strBlockDefName, p3d::GePoint3d origin,double scale)
{
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return;
	BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
	if (NULL == pViewPort) return;
	BPModelP pModel = pViewPort->getTargetModel();
	PString strModelName = PString(pModel->getModelName().c_str(), P3DCharEncoding::Utf8);

	if (! strModelName.contains(TXT_DEFAULT_PAGE_PREFIX))
	{
		AfxMessageBox(L"请先打开图纸！");
		return;
	}
	if (!BIMBase::Core::BPBlockEntityManager::getInstance().isExistedBlockName(strBlockDefName, pProject)) return;
	BPEntityPtr blockRef = BPEntity::create();
	//p3d::GeRotMatrix rotMatrix = p3d::GeRotMatrix::createByDirectionScale(GeVector3d::create(0.0, 0.0, 1.0), scale);
	p3d::GeRotMatrix rotMatrix = p3d::GeRotMatrix::createByUniformScale(scale);
	p3d::StatusInt es = BIMBase::Core::BPBlockEntityManager::getInstance().createSharedBlock(*blockRef, origin, rotMatrix, strBlockDefName, *pModel);
	if (es == 0) blockRef->addToModel();

}

