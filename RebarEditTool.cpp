#pragma once
#include "pch.h"
#include "RebarEditTool.h"
#include "ReinBodyTreeDlg.h"
#include "CreateReinFaceDlg.h"

#include "RebarGroupManager.h"

using namespace ReinDataFun;

/*---------------------------------- 和导出接口共用 API --------------------------------------------*/
void _apiMoveRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform)
{
    for (BPEntityPtr refP : refps)
    {
        if (refP.isNull())
            continue;
        //根据传入的BPEntity信息获取对象实例
        BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*refP);
        if (!ptrData.isValid())
            continue;

        TbdpLineRebar pbRebar;
        pbRebar.initFromData(*ptrData);

        //选中的Line的起始点乘以移动的转换矩阵，移动到点击的位置
        GePoint3d ptStart = pbRebar.m_ptStart;
        GePoint3d ptEnd = pbRebar.m_ptEnd;
        transform.multiply(ptStart);
        transform.multiply(ptEnd);
        pbRebar.m_ptStart = ptStart;
        pbRebar.m_ptEnd = ptEnd;

        //新位置的替换旧位置的
        pbRebar.replaceInProject(*refP->getBPProject());
    }
}

void _apiCopyRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform)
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

        TbdpLineRebar pbRebar;
        pbRebar.initFromData(*ptrData);

        //选中的x线乘以移动的转换矩阵，移动到点击的位置
        GePoint3d ptStart = pbRebar.m_ptStart;
        GePoint3d ptEnd = pbRebar.m_ptEnd;
        transform.multiply(ptStart);
        transform.multiply(ptEnd);
        pbRebar.m_ptStart = ptStart;
        pbRebar.m_ptEnd = ptEnd;
        BPEntityId entityID = BPEntityUtil::getPrimaryEntityWithData(*pProject, ptrCopyData->getDataKey(), pProject->getActiveModel()->getModelId());
        pbRebar.m_nID = entityID.getValue();
        //新位置的替换旧位置的
        pbRebar.replaceInProject(*pProject);

        // 感觉加入 配筋面 数据暂时也没用..直接加入组(如果复制的来源是组钢筋的话).
        uint64_t groupIdx = RebarGroupManager::GetInstance()->FindRebarGroupId(ptrRef->getEntityId());
        if (groupIdx != 0)
        {
            RebarGroupManager::GetInstance()->AppendRebarGroupEntityList(groupIdx, vector<BPEntityId>(1, entityID));
        }

#if 0
        // 看起来是 加入配筋面 的 向量中. 配筋面的向量 并不可靠。暂时不启用.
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
#endif        
    }
}

void _apiRotateRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform)
{
    BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
    if (pProject == nullptr)
        return;
    //循环获取信息
    for (BPEntityPtr it : refps)
    {
        //直筋
        TbdpLineRebar rebarTemp;

        //操作
        //实例化数据
        //获取数据
        BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*it);
        if (!ptrData.isValid())
            return;
        //实例化通用图例
        rebarTemp.initFromData(*ptrData);
        //获取直径的起止点
        //起
        GePoint3d startPoint = rebarTemp.m_ptStart;
        //止
        GePoint3d endPoint = rebarTemp.m_ptEnd;
        //通过旋转矩阵后变化得
        //起
        startPoint = transform_Point(startPoint, transform);
        //止
        endPoint = transform_Point(endPoint, transform);
        //重新赋值
        //起
        rebarTemp.m_ptStart = startPoint;
        //止
        rebarTemp.m_ptEnd = endPoint;
        //更新数据和模型
        rebarTemp.replaceInProject(*pProject);
    }
}

void _apiDeleteRebar(std::vector<BPEntityPtr> const& refps)
{
    for (BPEntityPtr it : refps)
    {
        if (!it)
        {
            continue;
        }
        it->deleteFromModel();
    }
}

/*-------------------------------------------------移动-------------------------------------------------*/

//构造函数
ToolRebarMove::ToolRebarMove(){}

//析构函数
ToolRebarMove::~ToolRebarMove(){}

//选中需要移动的构件后响应
void ToolRebarMove::ElementsSelected(vector<BPEntityPtr>& refps){}

//动态移动物体时响应函数，需要CacheDynamic为false时函数启动
void ToolRebarMove::Dynamic(std::vector<BPEntityPtr> const& refps, GeTransformCR transform, BPRedrawEntitys& redrawElems){}

//移动完构件点击布置时响应函数
void ToolRebarMove::Move(std::vector<BPEntityPtr> const& refps, GeTransformCR transform)
{
    _apiMoveRebar(refps, transform);
#if 0
    for (BPEntityPtr refP : refps)
    {
        if (refP.isNull())
            continue;
        //根据传入的BPEntity信息获取对象实例
        BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*refP);
        if (!ptrData.isValid())
            continue;

        TbdpLineRebar pbRebar;
        pbRebar.initFromData(*ptrData);

        //选中的Line的起始点乘以移动的转换矩阵，移动到点击的位置
        GePoint3d ptStart = pbRebar.m_ptStart;
        GePoint3d ptEnd = pbRebar.m_ptEnd;
        transform.multiply(ptStart);
        transform.multiply(ptEnd);
        pbRebar.m_ptStart = ptStart;
        pbRebar.m_ptEnd = ptEnd;

        //新位置的替换旧位置的
        pbRebar.replaceInProject(*refP->getBPProject());
    }
#endif
}

//注册移动
class RebarMoveFactory :public IToolInterfaceFactory
{
public:
    virtual IToolInterface* CreateInterface() override
    {
        ToolRebarMove* p = new ToolRebarMove();
        p->AddRef();
        return p;
    }
};
static RebarMoveFactory s_RebarMoveFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_LineRebar, IToolNameMove, &s_RebarMoveFactory);
AutoDoRegisterFunctionsEnd


/*-------------------------------------------------复制-------------------------------------------------*/
void ToolRebarCopy::ElementsSelected(std::vector<::BIMBase::Core::BPEntityPtr>& refps){}

void ToolRebarCopy::Dynamic(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, ::BIMBase::Core::BPRedrawEntitys& redrawEntitys){}

void ToolRebarCopy::Copy(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, unsigned int ncopy)
{
    _apiCopyRebar(refps, transform);

#if 0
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

        TbdpLineRebar pbRebar;
        pbRebar.initFromData(*ptrData);

        //选中的x线乘以移动的转换矩阵，移动到点击的位置
        GePoint3d ptStart = pbRebar.m_ptStart;
        GePoint3d ptEnd = pbRebar.m_ptEnd;
        transform.multiply(ptStart);
        transform.multiply(ptEnd);
        pbRebar.m_ptStart = ptStart;
        pbRebar.m_ptEnd = ptEnd;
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
#endif 
}

//注册复制
class RebarCopyFactory :public IToolInterfaceFactory
{
public:
    virtual IToolInterface* CreateInterface() override
    {
        ToolRebarCopy* p = new ToolRebarCopy();
        p->AddRef();
        return p;
    }
};
static RebarCopyFactory s_RebarCopyFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_LineRebar, IToolNameCopy, &s_RebarCopyFactory);
AutoDoRegisterFunctionsEnd

/*-------------------------------------------------夹点-------------------------------------------------*/
RebarDragManipulator::RebarDragManipulator()
{
}

RebarDragManipulator::~RebarDragManipulator()
{
}

//增加夹点控制点
bool RebarDragManipulator::_onCreateControls(::BIMBase::Core::BPEntityCR eh)
{
    //根据传⼊的BPEntity信息获取对象实例
 	BPDataPtr ptrData = BPDataUtil::getDataOnEntity(eh);
 	if (!ptrData.isValid())
 		return false;
 
 	//根据根据实例初始化
 	TbdpLineRebar pbRebar;
    pbRebar.initFromData(*ptrData);

 	//原默认夹点
 	addControlPoint(pbRebar.m_ptStart);
 	addControlPoint(pbRebar.m_ptEnd);
    addControlPoint(GePoint3d::create((pbRebar.m_ptStart.x + pbRebar.m_ptEnd.x) / 2, (pbRebar.m_ptStart.y + pbRebar.m_ptEnd.y) / 2, (pbRebar.m_ptStart.z + pbRebar.m_ptEnd.z) / 2));
 	return true;
}

//实现拖拽夹点构件变化效果
StatusInt RebarDragManipulator::_doDragControls(BPEntityR elHandle, BPBaseButtonEventCR ev, bool isDynamics)
{
	//根据传⼊的BPEntity信息获取对象实例
	BPDataPtr ptrData = BPDataUtil::getDataOnEntity(elHandle);
	if (!ptrData.isValid())
		return false;
	//根据实例初始化
	TbdpLineRebar pbRebar;
	pbRebar.initFromData(*ptrData);
	//获取点击夹点后⿏标点
	GePoint3d cursorPt = GePoint3d::create(0, 0, 0);
	_getAdjustedPoint(cursorPt, ev);
	//获取点击夹点的编号，编号根据加⼊夹点的顺序确定
	GePoint3d m_orginPt;
	SIZE_T index = -1;
	for (SIZE_T i = 0; i < m_controls.m_locations.size(); i++)
	{
		if (CONTROL_STATE_Flashed == m_controls.m_locations[i]->m_state)
		{
			m_orginPt = m_controls.m_locations[i]->m_point;
			index = i;
			break;
		}
	}
	if (index < 0)
		return P3DStatus::ERROR;
	//cursorPt.z = m_orginPt.z;
    GePoint3d offset = { cursorPt.x - m_orginPt.x, cursorPt.y - m_orginPt.y, cursorPt.z - m_orginPt.z };
    GeTransform tm = GeTransform::create(offset);
	if (index == 0)
        pbRebar.m_ptStart = cursorPt;
    else if (index == 1)
        pbRebar.m_ptEnd = cursorPt;
    else
    {
        GeVec3d vecTemp = GeVec3d::createByStartEnd(m_orginPt, cursorPt);
        pbRebar.m_ptStart = GePoint3d::create(pbRebar.m_ptStart.x + vecTemp.x, pbRebar.m_ptStart.y + vecTemp.y, pbRebar.m_ptStart.z + vecTemp.z);
        pbRebar.m_ptEnd = GePoint3d::create(pbRebar.m_ptEnd.x + vecTemp.x, pbRebar.m_ptEnd.y + vecTemp.y, pbRebar.m_ptEnd.z + vecTemp.z);
    }
 
	::BIMBase::PModelId curModelId = ev.getViewport()->getTargetModel()->getModelId();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return P3DStatus::ERROR;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return P3DStatus::ERROR;
	if (isDynamics)
	{//动态显⽰
		BPGraphicsPtr ptrGraphics = pbRebar.createPhysicalGraphics(*pProject, curModelId, true);
		GeTransform trans = pbRebar.getPlacement().toTransform();
		BPGraphicsUtils::transformPhysicalGraphics(*ptrGraphics, trans);
		if (ptrGraphics.isValid())
		{
			elHandle = ptrGraphics->getEntityR();
		}
	}
	else//最终点击后Replacex
		return pbRebar.replaceInProject(*pProject);
	
	return SUCCESS;
}

RebarDragManipulator* RebarDragManipulator::Create()
{
	return new RebarDragManipulator();
}

BPIDragManipulatorP RebarDragManipulatorExtension::_getIDragManipulator(::BIMBase::Core::BPEntityCR elHandle, ::BIMBase::Core::BPPickDataCP path)
{
    return RebarDragManipulator::Create();
}

//旋转构造
ToolRebarRotate::ToolRebarRotate()
{
}

//旋转析构
ToolRebarRotate::~ToolRebarRotate()
{
}

//选中需要旋转的构件后响应
void ToolRebarRotate::ElementsSelected(std::vector<::BIMBase::Core::BPEntityPtr>& refps)
{
    PString className, schemaName;
    PString matchSchemaName, matchClassName;

    matchSchemaName.assignA(PBM_SCHEMA_Rebar);
    matchClassName.assignA(PBM_CLASS_LineRebar);
    for (BPEntityPtr it : refps)
    {
        //判断是否是目标模型
        //schemaname
        if (SUCCESS == it->getSchemaName(schemaName))
        {
            if (schemaName == matchSchemaName)
            {
                //classname
                if (SUCCESS == it->getClassName(className))
                {
                    if (className == matchClassName)
                    {
                        //塞值
                        this->targetEntity.push_back(it);
                    }
                }
            }
        }
    }
}

//如果返回false则会调用自定义Dynamic函数，调自定义函数时最好不要是计算密集型操作
void ToolRebarRotate::Dynamic(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, ::BIMBase::Core::BPRedrawEntitys& redrawEntitys)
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
        TbdpLineRebar rebarTemp;

        //操作
        //实例化数据
        //获取数据
        BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*it);
        if (!ptrData.isValid())
            return;
        //实例化通用图例
        rebarTemp.initFromData(*ptrData);
        //获取直径的起止点
        //起
        GePoint3d startPoint = rebarTemp.m_ptStart;
        //止
        GePoint3d endPoint = rebarTemp.m_ptEnd;
        //通过旋转矩阵后变化得
        //起
        startPoint = transform_Point(startPoint, transform);
        //止
        endPoint = transform_Point(endPoint, transform);

        //起止点集
        pvector<GePoint3d> points;
        points.push_back(startPoint);
        points.push_back(endPoint);
        //创建线
        IGeCurveBasePtr ptrLine = IGeCurveBase::createLineString(points);
        //添加线
        ptrGraphic->addGeCurve(*ptrLine);

    }
   
    if (SUCCESS != ptrGraphic->finish())
        return;

    redrawEntitys.setDrawMode(BPDrawMode::enTempDraw);
    redrawEntitys.setDrawPurpose(BPDrawPurpose::enDynamics);
    redrawEntitys.setDynamicsViews(viewport);
    redrawEntitys.doRedraw(ptrGraphic->getEntityR());
}

//动态旋转物体时响应函数，需要CacheDynamic为false时函数启动
void ToolRebarRotate::Rotate(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform)
{
    _apiRotateRebar(refps, transform);
#if 0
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
        TbdpLineRebar rebarTemp;

        //操作
        //实例化数据
        //获取数据
        BPDataPtr ptrData = BPDataUtil::getDataOnEntity(*it);
        if (!ptrData.isValid())
            return;
        //实例化通用图例
        rebarTemp.initFromData(*ptrData);
        //获取直径的起止点
        //起
        GePoint3d startPoint = rebarTemp.m_ptStart;
        //止
        GePoint3d endPoint = rebarTemp.m_ptEnd;
        //通过旋转矩阵后变化得
        //起
        startPoint = transform_Point(startPoint,transform);
        //止
        endPoint = transform_Point(endPoint, transform);
        //重新赋值
        //起
        rebarTemp.m_ptStart = startPoint;
        //止
        rebarTemp.m_ptEnd = endPoint;
        //更新数据和模型
        rebarTemp.replaceInProject(*pProject);
    }
#endif
}

//注册旋转
class RebarRotateFactory :public IToolInterfaceFactory
{
public:
    virtual IToolInterface* CreateInterface() override
    {
        ToolRebarRotate* p = new ToolRebarRotate();
        p->AddRef();
        return p;
    }
};
static RebarRotateFactory s_RebarRotateFactory;
AutoDoRegisterFunctionsBegin
PBBimToolsInterfaceManager::RegisterFactory(PBM_CLASS_LineRebar, IToolNameRotate, &s_RebarRotateFactory);
AutoDoRegisterFunctionsEnd

