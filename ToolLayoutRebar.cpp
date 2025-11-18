#pragma once
#include "pch.h"
#include "TbdpLineRebar.h"
#include "ToolLayoutRebar.h"
#include "ReinBodyTreeDlg.h"
#include "CreateReinFaceDlg.h"
#include "ReinforcementFace.h"
#include "adsarxfunc/ADSARXFUN.h"
using namespace ReinDataFun;

ToolLayoutRebar::ToolLayoutRebar()
{
	m_nStep = 0;
    rebar.m_eRebarType = RebarType::Single;
}

ToolLayoutRebar::~ToolLayoutRebar()
{
}

void ToolLayoutRebar::_onPostInstall()
{
	//调用基类
	T_Super::_onPostInstall();
   
	//打开捕捉
	BPSnap::getInstance().enableLocate(false);
	BPSnap::getInstance().enableSnap(true);
}

void ToolLayoutRebar::_onRestartTool()
{
	//重启工具
	ToolLayoutRebar* newTool = new ToolLayoutRebar();
	newTool->installTool();
    rebar.m_eRebarType = RebarType::Single;
}

bool ToolLayoutRebar::_onDataButton(BIMBase::Core::BPBaseButtonEventCP ev)
{
    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (!pProjectManager)
        return false;
    BPProjectP pProject = pProjectManager->getMainProject();
    if (!pProject)
        return false;

    //获取鼠标屏幕点击的点
    GePoint3d ptCur = *ev->getPoint();

    //获取点击点所在的工程和模型ID
    ::BIMBase::PModelId curModelId = ev->getViewport()->getTargetModel()->getModelId();

    //屏幕点击点Z向高度设置为楼层标高
    ptCur.z = 0;
    int nSize = 0;

    if (m_nStep == 0)
    {
        rebar.m_ptStart = *ev->getPoint();
        m_nStep = 1;
        return false;
    }
    else if (m_nStep == 1)
    {
        if (!rebar.m_ptStart.isValidNum())
            return false;
        rebar.m_ptEnd = *ev->getPoint();
        m_nStep = 0;
    }
    rebar.m_eShowType = 0;
    if (SUCCESS != rebar.addToProject(*pProject, curModelId))
    {
        AfxMessageBox(L"Can not add to project!");
        return false;
    }

    ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
    DWORD_PTR dwData = TempDlg->m_tree.GetItemData(TempDlg->m_tree.GetSelectedItem());
   
    ReinforcementBodyFaceData* pData = reinterpret_cast<ReinforcementBodyFaceData*>(dwData);
    if (pData == NULL)
    {
        rebar.deleteFromProject(*pProject);
        AfxMessageBox(L"请在钢筋管理树上选择配筋面类节点！");
        return false;
    }

    ::p3d::PString className;
    pProject->getEntityById(pData->m_entityId)->getClassName(className);
    
    if (className != PBM_CLASS_ReinforcementFace_W)
    {
        rebar.deleteFromProject(*pProject);
        AfxMessageBox(L"请在钢筋管理树上选择配筋面再布置钢筋！");
        return false;
    }
    BPEntityId ReinID = BPEntityUtil::getPrimaryEntityWithData(*pProject, rebar.getDataKey(), curModelId);
    pData->m_vecRebar.push_back(ReinID);
    BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*pProject->getEntityById(pData->m_entityId));
    TbdpRebarFace pbFace;
    pbFace.initFromData(*BPDataUtil::getDataOnEntity(*pProject->getEntityById(pData->m_entityId)));
    BPEntityId rebarID = BPEntityUtil::getPrimaryEntityWithData(*pProject, rebar.getDataKey(), curModelId);
    pbFace.m_vecRebarID.push_back(rebarID.getValue());
    pbFace.replaceInProject(*pProject);
    rebar.m_nFaceID = pData->m_entityId.getValue();
    rebar.m_nID = ReinID.getValue();
    rebar.m_nReferRebar_modelId = ReinID.m_modelId.getValue();
    rebar.m_nReferRebar_entityId = ReinID.m_entityId;
    //起止点保护层厚度
    //HTREEITEM hSeItem = TempDlg->m_tree.GetSelectedItem();
    //HTREEITEM hRootItem = OnGetRootNode(TempDlg->m_tree, hSeItem);
    //DWORD_PTR RootData = TempDlg->m_tree.GetItemData(hRootItem);
    //ReinforcementBodyData* TempData = reinterpret_cast<ReinDataFun::ReinforcementBodyData*>(RootData);
    //if (TempData)
    //{
    //    rebar.m_dStartOffset = _ttof(TempData->m_strProtectiveLayer);
    //    rebar.m_dEndOffset = _ttof(TempData->m_strProtectiveLayer);
    //}
    rebar.replaceInProject(*pProject);
    ReinDataFun::AddRebarIDToReinforcement(rebarID);
    //获取当前视图，强制刷新界面
    BPViewportP pViewPort = BPViewManager::getInstance().getActivedViewport();
    if (NULL == pViewPort) return false;
    if (pViewPort)
    {
        pViewPort->updateView();
    }
    return true;
}

bool ToolLayoutRebar::_onResetButton(BIMBase::Core::BPBaseButtonEventCP)
{
    //点击右键退出工具
    _exitTool();
    return false;
}

void ToolLayoutRebar::_onDynamicFrame(BIMBase::Core::BPBaseButtonEventCP ev)
{
    if (NULL == ev)
        return;
    if (m_nStep == 0)
        return;
    BPViewportP pViewport = ev->getViewport();
    if (NULL == pViewport)
        return;
    BPModelP pModel = pViewport->getTargetModel();
    if (pModel == nullptr)
        return;

    IGeCurveBasePtr Line = IGeCurveBase::createSegment(GeSegment3d::create(rebar.m_ptStart, *ev->getPoint()));
    BPGraphicsPtr ptrGraphics;
    ptrGraphics = pModel->createPhysicalGraphics();
    if (!ptrGraphics.isValid())
        return;
    ptrGraphics->addGeCurve(*Line.get());

    BPGraphicsUtils::transformPhysicalGraphics(*ptrGraphics, rebar.getPlacement().toTransform());
    ptrGraphics->finish();

    BPRedrawEntitys redrawElems;
    redrawElems.setDrawMode(BPDrawMode::enTempDraw);
    redrawElems.setDrawPurpose(BPDrawPurpose::enDynamics);
    redrawElems.setDynamicsViews(pViewport);
    redrawElems.doRedraw(ptrGraphics->getEntityR());
}

bool ToolLayoutRebar::_onModelMotion(BIMBase::Core::BPBaseButtonEventCP ev)
{
    //如果动态没有开启则开启动态，这样才可以进入_OnDynamicFrame函数
    if (!getDynamicsStarted())
        _beginDynamics();
    return true;
}

//对工具进行注册
BPTool* CreatelayoutRebarTool()
{
    if (!ReinDataFun::getCCLicense(L"布置直筋"))
        return NULL;

    ToolLayoutRebar* tool = new ToolLayoutRebar();
    return tool;
}

void instantLayoutRebarToFace()
{
    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)
        return;
    BPProjectP pProject = pProjectManager->getMainProject();
    if (pProject == nullptr)
        return;

    TbdpRebarFace reinFace;
    TbdpLineRebar rein;
    BPEntityPtr tempEnt;
    std::vector<AdsEntity> arrEnt;
    BPUserInputManager::outPutPromptToCommandBar(Utf8String(L"选择对应的配筋面和作为偏移基准的钢筋："));
    getEntity("选择对应的配筋面和作为偏移基准的钢筋", arrEnt);
    if (arrEnt.size() != 2)
        return;
    for (int i = 0; i < arrEnt.size(); i++)
    {
        tempEnt = pProject->getEntityById(BPEntityId(PModelId(arrEnt[i].modelId), PEntityId(arrEnt[i].entityId)));
        PString pstrClassName;
        tempEnt->getClassName(pstrClassName);
        if (pstrClassName == PBM_CLASS_ReinforcementFace_W)
            reinFace.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));

        else if (pstrClassName == PBM_CLASS_LineRebar_W)
            rein.initFromData(*BPDataUtil::getDataOnEntity(*tempEnt));
    }

    vector<GePoint3d> vecRectPts;
    vecRectPts.clear();
    int nEntityID = getFaceRange3d(reinFace, vecRectPts);
    double  dDiagonallineLength = 0.0;
    for (auto iter_pt : vecRectPts)
    {
        if (vecRectPts[0].distance(iter_pt) > dDiagonallineLength)
        {
            dDiagonallineLength = vecRectPts[0].distance(iter_pt);
        }
    }
        
    GePoint3d ptReinMid = GePoint3d::create(
        (rein.m_ptStart.x + rein.m_ptEnd.x) / 2,
        (rein.m_ptStart.y + rein.m_ptEnd.y) / 2,
        (rein.m_ptStart.z + rein.m_ptEnd.z) / 2);
    GeVec3d vecMS = GeVec3d::createByStartEndNormalize(ptReinMid, rein.m_ptStart);
    rein.m_ptStart = GePoint3d::create(
        ptReinMid.x + vecMS.x * 0.5 * dDiagonallineLength,
        ptReinMid.y + vecMS.y * 0.5 * dDiagonallineLength,
        ptReinMid.z + vecMS.z * 0.5 * dDiagonallineLength);
    GeVec3d vecME = GeVec3d::createByStartEndNormalize(ptReinMid, rein.m_ptEnd);
    rein.m_ptEnd = GePoint3d::create(
        ptReinMid.x + vecME.x * 0.5 * dDiagonallineLength,
        ptReinMid.y + vecME.y * 0.5 * dDiagonallineLength,
        ptReinMid.z + vecME.z * 0.5 * dDiagonallineLength);

    GeSegment3d seg;
    //选择点
    double point1[3];
    getPoint(nullptr, "选择起点", point1);
    seg.setStartPoint(GePoint3d::create(point1[0], point1[1], point1[2]));
    double point2[3];
    getPoint(nullptr, "选择终点", point2);
    seg.setEndPoint(GePoint3d::create(point2[0], point2[1], point2[2]));

    PModelId modelId = tempEnt->getBPModel()->getModelId();
    vector<BPEntityId> vecRebar;
    //ReinDataFun::layoutReinToPlane(vecRebar, reinFace, rein, seg, 100, 200, 100,200, modelId);
    BPEntityId ReferenceLineID = BPEntityId(reinFace.getProject()->getActiveModel()->getModelId(), nEntityID);
    reinFace.getProject()->getEntityById(ReferenceLineID)->deleteFromModel();
}

void getFacebox()
{

}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerTool("layoutRebar", &CreatelayoutRebarTool);
BPToolsManager::registerFun("instantLayoutRebar", &instantLayoutRebarToFace);
AutoDoRegisterFunctionsEnd