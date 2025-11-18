#include "pch.h"
#include "HoopReinEditTool.h"
#include "ReinBodyTreeDlg.h"
#include "CreateReinFaceDlg.h"

using namespace ReinDataFun;

/*-------------------------------------------------移动-------------------------------------------------*/

//选中需要移动的构件后响应
void ToolHoopReinMove::ElementsSelected(vector<BPEntityPtr>& refps) {}

//动态移动物体时响应函数，需要CacheDynamic为false时函数启动
void ToolHoopReinMove::Dynamic(std::vector<BPEntityPtr> const& refps, GeTransformCR transform, BPRedrawEntitys& redrawElems) {}

//移动完构件点击布置时响应函数
void ToolHoopReinMove::Move(std::vector<BPEntityPtr> const& refps, GeTransformCR transform)
{
    for (BPEntityPtr refP : refps)
    {
        if (refP.isNull())
            continue;
        //根据传入的BPEntity信息获取对象实例
        BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*refP);
        if (!ptrData.isValid())
            continue;

        TbdpHoopRebar pbRebar;
        pbRebar.initFromData(*ptrData);

        //选中的箍筋的点集乘以移动的转换矩阵，移动到点击的位置
        for (int i = 0; i < pbRebar.m_vecPoints.size(); i++)
        {
            GePoint3d pointTemp = pbRebar.m_vecPoints[i];
            transform.multiply(pointTemp); //变换坐标（转换坐标）
            //替换矩阵转换后的值
            pbRebar.m_vecPoints[i] = pointTemp;
        }
        //新位置的替换旧位置的
        pbRebar.replaceInProject(*refP->getBPProject());
    }
}

//注册移动
class  HoopReinFactory :public IToolInterfaceFactory
{
public:
    virtual IToolInterface* CreateInterface() override
    {
        ToolHoopReinMove* p = new ToolHoopReinMove();
        p->AddRef();
        return p;
    }
};
static HoopReinFactory s_HoopReinFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_HoopRein, IToolNameMove, &s_HoopReinFactory);
AutoDoRegisterFunctionsEnd


/*-------------------------------------------------复制-------------------------------------------------*/
void ToolHoopReinCopy::ElementsSelected(std::vector<::BIMBase::Core::BPEntityPtr>& refps) {}

void ToolHoopReinCopy::Dynamic(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, ::BIMBase::Core::BPRedrawEntitys& redrawEntitys) {}

void ToolHoopReinCopy::Copy(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, unsigned int ncopy)
{
    for (BPEntityPtr ptrRef : refps)
    {
        if (ptrRef.isNull())
            continue;

        BPProjectP pProject = ptrRef->getBPProject();
        if (pProject == nullptr)
            continue;

        //根据传入的BPEntity信息获取对象实例
        BIMBase::Core::BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*ptrRef);
        if (!ptrData.isValid())
            continue;

        IBPObjectPtr ptrObjCopy = BPObjectExtensionManager::getInstance().getBPObject(*pProject, ptrData->getDataKey());
        if (ptrObjCopy.isNull())
            continue;

        BPGraphicElementPtr ptrLineCopy = dynamic_cast<BPGraphicElement*>(ptrObjCopy.get());
        if (ptrLineCopy.isNull())
            continue;

        ptrLineCopy->addToProject(*pProject, pProject->getActiveModel()->getModelId());

        BPDataPtr ptrCopyData = ptrLineCopy->getData(*pProject);
        if (!ptrCopyData.isValid())
            continue;

        TbdpHoopRebar pbRebar;
        pbRebar.initFromData(*ptrData);

        //选中的箍筋的点集乘以移动的转换矩阵，复制到鼠标的位置
        for (int i = 0; i < pbRebar.m_vecPoints.size(); i++)
        {
            GePoint3d pointTemp = pbRebar.m_vecPoints[i];
            transform.multiply(pointTemp); //变换坐标（转换坐标）
            //替换矩阵转换后的值
            pbRebar.m_vecPoints[i] = pointTemp;
        }
        BPEntityId entityID = BPEntityUtil::getPrimaryEntityWithData(*pProject, ptrCopyData->getDataKey(), pProject->getActiveModel()->getModelId());
        pbRebar.m_nID = entityID.getValue();
        //新位置的替换旧位置的
        pbRebar.replaceInProject(*pProject);

        ReinBodyTreeDlg* TempDlg = ReinBodyTreeDlg::getInstance();
        DWORD_PTR dwData = TempDlg->m_tree.GetItemData(TempDlg->m_tree.GetSelectedItem());
        ReinforcementBodyFaceData* pData = reinterpret_cast<ReinforcementBodyFaceData*>(dwData);
        if (pData == NULL)
        {
            pbRebar.deleteFromProject(*pProject);
            AfxMessageBox(L"请在钢筋管理树上选择配筋面类节点！");
            return;
        }
        ::p3d::PString className;
        pProject->getEntityById(pData->m_entityId)->getClassName(className);

        if (className != PBM_CLASS_ReinforcementFace_W)
        {
            pbRebar.deleteFromProject(*pProject);
            AfxMessageBox(L"请在钢筋管理树上选择配筋面再布置钢筋！");
            return;
        }
        pData->m_vecRebar.push_back(entityID);
    }
}

//注册复制
class HoopReinCopyFactory :public IToolInterfaceFactory
{
public:
    virtual IToolInterface* CreateInterface() override
    {
        ToolHoopReinCopy* p = new ToolHoopReinCopy();
        p->AddRef();
        return p;
    }
};
static HoopReinCopyFactory s_HoopReinCopyFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_HoopRein, IToolNameCopy, &s_HoopReinCopyFactory);
AutoDoRegisterFunctionsEnd


/*-------------------------------------------------旋转-------------------------------------------------*/
//选中需要旋转的构件后响应
void ToolHoopReinRotate::ElementsSelected(std::vector<::BIMBase::Core::BPEntityPtr>& refps){}

//如果返回false则会调用自定义Dynamic函数，调自定义函数时最好不要是计算密集型操作
void ToolHoopReinRotate::Dynamic(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, ::BIMBase::Core::BPRedrawEntitys& redrawEntitys)
{
    //获取项目文件
    BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
    if (pProject == nullptr)
        return;

    //获取模型空间id
    BPModelP pModel = BPViewManager::getInstance().getActivedViewport()->getTargetModel();
    if (pModel == nullptr)
        return;
    //视口
    BPViewportP viewport = BPViewManager::getInstance().getActivedViewport();
    //创建实体绘制
    BPGraphicsPtr ptrGraphic = pModel->createPhysicalGraphics();

    //循环获取信息
    for (BPEntityPtr it : refps)
    {
        //直筋
        TbdpHoopRebar rebarTemp;
        //操作
        //实例化数据
        //获取数据
        BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*it);
        if (!ptrData.isValid())
            return;
        //实例化通用图例
        rebarTemp.initFromData(*ptrData);
        //点集
        pvector<GePoint3d> points;
        //选中的箍筋的点集乘以移动的转换矩阵，复制到鼠标的位置
        for (int i = 0; i < rebarTemp.m_vecPoints.size(); i++)
        {
            GePoint3d pointTemp = rebarTemp.m_vecPoints[i];
            transform.multiply(pointTemp); //变换坐标（转换坐标）
            //替换矩阵转换后的值
            points.push_back(pointTemp);
        }
        //创建线
        IGeCurveBasePtr ptrLine = IGeCurveBase::createLineString(points);
        //添加线
        ptrGraphic->addGeCurve(*ptrLine);
    }

    if (SUCCESS != ptrGraphic->finish())
        return;

    BPRedrawEntitys redrawElems;
    redrawElems.setDrawMode(BPDrawMode::enTempDraw);
    redrawElems.setDrawPurpose(BPDrawPurpose::enDynamics);
    redrawElems.setDynamicsViews(viewport);
    redrawElems.doRedraw(ptrGraphic->getEntityR());
}

//动态旋转物体时响应函数，需要CacheDynamic为false时函数启动
void ToolHoopReinRotate::Rotate(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform)
{
    //判空操作
    //if (this->targetEntity.empty())
        //return;
    //获取项目文件
    BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
    if (pProject == nullptr)
        return;
    //循环获取信息
    for (BPEntityPtr it : refps)
    {
        //直筋
        TbdpHoopRebar rebarTemp;

        //操作
        //实例化数据
        //获取数据
        BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*it);
        if (!ptrData.isValid())
            return;
        //实例化通用图例
        rebarTemp.initFromData(*ptrData);
        //选中的箍筋的点集乘以移动的转换矩阵，复制到鼠标的位置
        for (int i = 0; i < rebarTemp.m_vecPoints.size(); i++)
        {
            GePoint3d pointTemp = rebarTemp.m_vecPoints[i];
            transform.multiply(pointTemp); //变换坐标（转换坐标）
            //替换矩阵转换后的值
            rebarTemp.m_vecPoints[i] = pointTemp;
        }
        //更新数据和模型
        rebarTemp.replaceInProject(*pProject);
    }
}

//注册旋转
class HoopReinRotateFactory :public IToolInterfaceFactory
{
public:
    virtual IToolInterface* CreateInterface() override
    {
        ToolHoopReinRotate* p = new ToolHoopReinRotate();
        p->AddRef();
        return p;
    }
};
static HoopReinRotateFactory s_HoopReinRotateFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_HoopRein, IToolNameRotate, &s_HoopReinRotateFactory);
AutoDoRegisterFunctionsEnd

