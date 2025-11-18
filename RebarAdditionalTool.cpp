#include "pch.h"
#include "afxdialogex.h"
#include "ReinBodyTreeDlg.h"
#include "ReinDataFun.h"
#include "adsarxfunc/ADSARXFUN.h"
#include "RebarAdditionalTool.h"
#include "RebarSystemExport.h"
#include "RebarGroupManager.h"

//使用命名空间
using namespace ReinDataFun; 
using namespace RebarSystemExport;

//赋值给单例
RebarAdditionalTool* RebarAdditionalTool::rebarAdditionalTool = nullptr;

//析构函数
RebarAdditionalTool::RebarAdditionalTool()
{
}

//析构函数
RebarAdditionalTool::~RebarAdditionalTool()
{
	//释放堆区内存
	delete rebarAdditionalTool;
	//赋空
	rebarAdditionalTool = nullptr;
}

//单例模式
RebarAdditionalTool* RebarAdditionalTool::getInstance()
{
	//判断是否为空指针
	if (rebarAdditionalTool == nullptr)
	{
		rebarAdditionalTool = new RebarAdditionalTool();
	}
	return rebarAdditionalTool;
}

//钢筋加密模块
void RebarAdditionalTool::RebarEncryption()
{
	//获取项目
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;
	BPModelBaseP modelP = pProject->getActiveModel();
	/*                点取实体                      */
	double point1[3];
	getPoint(nullptr, "拾取直筋实体", point1);
	GePoint3d ptPick = GePoint3d::create(point1[0], point1[1], point1[2]);

	int nStatus;
	PString psInfo;
	//获取当前视图
	BIMBase::Core::BPViewportP vp = BIMBase::Core::BPViewManager::getInstance().getActivedViewport();
	if (NULL == vp)
		return;
	//拾取几何类
	BPPickDataPtr PickDataPtr = BPEntityLocateManager::getInstance().
		doLocatePickData(nStatus, psInfo, true, &ptPick, vp, 0).get();
	if (!PickDataPtr)
		return;
	//获取被拾取的BPEntity
	BIMBase::Core::BPEntityP  pSelEnt = PickDataPtr->GetHeadElem();
	if (NULL == pSelEnt)
		return;
	PString pstrClassName;
	pSelEnt->getClassName(pstrClassName);
	//判断实体类型类名后实例化类（直筋类）
	if (pstrClassName != PBM_CLASS_LineRebar_W)
		return;
	TbdpLineRebar pbRebar;
	pbRebar.initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));

	//控件判断
	/*double dLength = 0;
	CString strLength;
	CEdit* pEdit = (CEdit*)CuttingOutDlg::getInstance()->GetDlgItem(IDC_EDIT_CUTTING_OUT_LENGTH);
	pEdit->GetWindowText(strLength);
	if (!strLength.IsEmpty())
		dLength = _ttof(strLength);*/

	GeVec3d vecRebarSE = GeVec3d::createByStartEndNormalize(pbRebar.m_ptStart, pbRebar.m_ptEnd);
	double dRebarLength = pbRebar.m_ptStart.distance(pbRebar.m_ptEnd);
	//根据直筋的类型去判断是 单根钢筋还是钢筋组，对其进行分别处理
	if (pbRebar.m_eRebarType == RebarType::Single) //单根钢筋（不形成钢筋组）
	{
		//存储选中的id

	}
	else if (pbRebar.m_eRebarType == RebarType::Group) //形成钢筋组
	{
		CString strNodeNum;
		strNodeNum.Format(_T("%d"), pbRebar.m_nReferRebar_entityId);
		CString strNode = L"直筋";
		strNode += strNodeNum;

		//获取树上的节点（item）
		HTREEITEM SelectItem = FindNodeAtDepth(ReinBodyTreeDlg::getInstance()->m_tree, strNode, 4);
		if (!SelectItem)
			return;
		//获取层级（再次验证是否为树的第四层）
		int nLevel = GetTreeNodeLevel(&ReinBodyTreeDlg::getInstance()->m_tree, SelectItem);
		if (nLevel != 4)
			return;
		SelectItem = ReinBodyTreeDlg::getInstance()->m_tree.GetParentItem(SelectItem);
		//获取树上挂载的实体数据
		DWORD_PTR dwData = ReinBodyTreeDlg::getInstance()->m_tree.GetItemData(SelectItem);
		//转换实体数据集
		ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
		if (!pData)
			return;

		//存储选中的id
		vector<BPEntityId> BPEntityIdGroup;
		//遍历实体id集
		for (auto iter_id : pData->m_vecRebar)
		{
			//根据实体id获取实体
			BPEntityPtr iterEnt = pProject->getEntityById(iter_id);
			TbdpLineRebar iterRebar;
			//实例化直筋
			iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
			dRebarLength = iterRebar.m_ptStart.distance(iterRebar.m_ptEnd);

			//塞入容器
			BPEntityIdGroup.push_back(iter_id);
		}
	}
}

//生成加密钢筋组(造型)
bool RebarAdditionalTool::createJMRebarGroup(vector<BPEntityId>& TbdpRebarEntityId_JM, TbdpLineRebar TbdpRebar_CW, double spacing, GePoint3d startPoint, GePoint3d endPoint)
{
	//获取项目
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	//获取活动模型空间id
	PModelId curModelId = pProject->getActiveModel()->getModelId();
	//根据参考直筋去绘制加密钢筋组
	//创建头部的钢筋组
	TbdpLineRebar startTbdpRebar = TbdpRebar_CW;
	//计算初始的直径长和向量
	double startDistance = startTbdpRebar.m_ptStart.distance(startTbdpRebar.m_ptEnd); //长度
	//计算开始的单位向量
	GeVec3d vec_start = GeVec3d::createByStartEndNormalize(startTbdpRebar.m_ptStart, startTbdpRebar.m_ptEnd);
	//修改起止点
	//起点
	startTbdpRebar.m_ptStart = startPoint;
	//止点
	startTbdpRebar.m_ptEnd = startPoint + vec_start * startDistance;
	//将直径添加到项目中
	P3DStatus status = startTbdpRebar.addToProject(*pProject, curModelId);
	if (status != SUCCESS)
		return false;
	//获取实体id
	BPDataKey datakey = startTbdpRebar.getDataKey();
	BPEntityId entityId_tbdpRebar = BPEntityUtil::getPrimaryEntityWithData(*pProject, datakey, curModelId);
	//塞入容器
	TbdpRebarEntityId_JM.push_back(entityId_tbdpRebar);

	//计算偏移向量
	GeVec3d offsetVec = GeVec3d::createByStartEndNormalize(startPoint, endPoint);
	double Alldistance = startPoint.distance(endPoint);
	double tempDistance = 0; //中止循环的长度
	//起点和终点
	GePoint3d TempstartPoint_JM = startTbdpRebar.m_ptStart;
	GePoint3d TempendPoint_JM = startTbdpRebar.m_ptEnd;
	//开始遍历生成直筋
	while (true)
	{
		TbdpLineRebar tempdpRebar = startTbdpRebar;
		tempDistance += TbdpRebar_CW.m_dDiameter + spacing;
		//判断临时长是否大于全长
		if (tempDistance + TbdpRebar_CW.m_dDiameter > Alldistance)
			break; //跳出循环
		//根据向量偏移起点和终点
		TempstartPoint_JM += offsetVec * (spacing + TbdpRebar_CW.m_dDiameter);
		TempendPoint_JM += offsetVec * (spacing + TbdpRebar_CW.m_dDiameter);
		//起止点重新赋值
		tempdpRebar.m_ptStart = TempstartPoint_JM;
		tempdpRebar.m_ptEnd = TempendPoint_JM;
		//将直筋添加到项目中
		P3DStatus status = tempdpRebar.addToProject(*pProject, curModelId);
		if (status != SUCCESS)
			return false;
		//获取实体id
		datakey = tempdpRebar.getDataKey();
		entityId_tbdpRebar = BPEntityUtil::getPrimaryEntityWithData(*pProject, datakey, curModelId);
		//塞入容器
		TbdpRebarEntityId_JM.push_back(entityId_tbdpRebar);
	}
	return true;
}

//修改树结构并更新（树管理）
bool RebarAdditionalTool::UpDateTreeStruct(ReinGroupData* reinGroupData, vector<BPEntityId> TbdpRebarEntityId_JM, BPEntityPtr chooseEntity)
{
	//获取项目
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	//获取活动模型空间id
	PModelId curModelId = pProject->getActiveModel()->getModelId();

	/*     获取树窗口     */
	ReinBodyTreeDlg* TreeDlg = ReinBodyTreeDlg::getInstance();
	//获取实体
	BPEntity pSelEnt = *chooseEntity;
	if (chooseEntity == nullptr)
	{
		pSelEnt = *BPSelectionSetManager::getInstance().getEntityByIndex(0);
	}

	if (!pSelEnt.isValid())
		return false;
	TbdpLineRebar pbRebar;
	pbRebar.initFromData(*BPDataUtil::getDataOnEntity(pSelEnt));

	uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pSelEnt.getEntityId());
	ReinGroupData* pData = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
	if (pData == nullptr)
	{
		return false;
	}
	//面偏移
	double dOffset =  pData->m_dGEOffsetRG;
 
	//CString strNodeName;
	//strNodeName.Format(_T("%d"), pbRebar.m_nReferRebar_entityId);
	//CString strNode = L"直筋";
	//strNode += strNodeName;
	////获取树节点
	//HTREEITEM selectItem = FindNodeAtDepth(TreeDlg->m_tree, strNode, 4);
	//HTREEITEM selectParantItem = TreeDlg->m_tree.GetParentItem(selectItem); //其父节点
	/*     获取树窗口     */

	//获取线段坐标及直径长
	//创建直筋
	TbdpLineRebar rebarTemp;
	//临时数据
	BPDataPtr tempPtrData;
	//起止点
	GePoint3d startPointJM, endPointJM;
	//直筋长
	double rebar_length;

	//起
	//创建实体
	BPEntity Rebar_entityTempStart(TbdpRebarEntityId_JM[0], *pProject);
	//获取实体数据
	tempPtrData = BPDataUtil::getDataOnEntity(Rebar_entityTempStart);
	//实例化数据
	rebarTemp.initFromData(*tempPtrData);
	//取起点
	startPointJM = rebarTemp.m_ptStart;
	//直筋长
	rebar_length = startPointJM.distance(rebarTemp.m_ptEnd);

	//止
	//创建实体
	BPEntity Rebar_entityTempEnd(TbdpRebarEntityId_JM.back(), *pProject);
	//获取实体数据
	tempPtrData = BPDataUtil::getDataOnEntity(Rebar_entityTempEnd);
	//实例化数据
	rebarTemp.initFromData(*tempPtrData);
	//取起点
	endPointJM = rebarTemp.m_ptStart;
	
	//int k = 0;
	//记录目标下标
	vector<int> resultIndexs;
	//更新树结构
	//实例化数据
	for (int i = 0; i < reinGroupData->m_vecRebar.size(); i++)
	{
		//创建实体
		BPEntity Rebar_entity(reinGroupData->m_vecRebar[i], *pProject);
		//获取实体数据
		BPDataPtr ptrData = BPDataUtil::getDataOnEntity(Rebar_entity);
		//实例化数据
		TbdpLineRebar rebar;
		rebar.initFromData(*ptrData);
		//分数位
		double fractionA, fractionB;
		//交点
		GePoint3d pointA, pointB;
		//判断所选线段是否与之相交
		if (GeSegment3d::getIntersectPointOfTwoSegments(fractionA, fractionB, pointA, pointB, GeSegment3d::create(startPointJM, endPointJM), GeSegment3d::create(rebar.m_ptStart, rebar.m_ptEnd)))
		{
			//判断分数位是否都在0到1之间
			//if ((fractionA >= -(1e-5) && fractionA <= 1+(1e-5)) || (fractionB >= -(1e-5) && fractionB <= 1 + (1e-5)))
			//{
				//记录下标
			resultIndexs.push_back(i);
			//k++;
			//}
		}
	}

	/*CString strKKK;
	strKKK.Format(L"要删除 %d 根实体！！", k);
	AfxMessageBox(strKKK);*/

	//临时实体集
	vector<BPEntityId> m_vecRebarTemp = reinGroupData->m_vecRebar;
	//根据获取到的下标存储
	for (auto it : resultIndexs)
	{
		//实例化直筋
		//创建实体
		BPEntity Rebar_entity(reinGroupData->m_vecRebar[it], *pProject);
		//获取实体数据
		BPDataPtr ptrData = BPDataUtil::getDataOnEntity(Rebar_entity);
		//实例化数据
		TbdpLineRebar rebar;
		rebar.initFromData(*ptrData);

		//起止点
		segLine startAndEndPoint;
		startAndEndPoint.ptStart = rebar.m_ptStart;
		startAndEndPoint.ptEnd = rebar.m_ptEnd;

		/*此处有问题需修改*/
		//分别在钢筋组数据中保存之前的实体id(钢筋组加密状态集集)
		reinGroupData->OrgDatamap.insert({ reinGroupData->m_vecRebar[it].m_entityId, startAndEndPoint });
		//先删除实体模型，再删除钢筋组中所存的实体id
		//先删除实体模型
		pProject->getEntityById(reinGroupData->m_vecRebar[it])->deleteFromModel();
		//删除钢筋组中所存的临时实体id
		m_vecRebarTemp.erase(std::remove(m_vecRebarTemp.begin(), m_vecRebarTemp.end(), reinGroupData->m_vecRebar[it]), m_vecRebarTemp.end());
	}
	//覆盖钢筋组里直径实体的数据
	reinGroupData->m_vecRebar = m_vecRebarTemp;
	//再塞入现在的实体id
	for (auto it : TbdpRebarEntityId_JM)
	{
		//插入钢筋组直筋实体id集
		reinGroupData->m_vecRebar.push_back(it);
		//创建实体
		BPEntity Rebar_entityTempJM(it, *pProject);
		//获取实体数据
		BPDataPtr tempPtrDataJM = BPDataUtil::getDataOnEntity(Rebar_entityTempJM);
		//实例化数据
		TbdpLineRebar rebarTempJM;
		rebarTempJM.initFromData(*tempPtrDataJM);
		//创建加密直筋数据
		segLine tempSegLine;
		tempSegLine.ptStart = rebarTempJM.m_ptStart;//起点
		tempSegLine.ptEnd = rebarTempJM.m_ptEnd;//终点
		tempSegLine.diameter = rebarTempJM.m_dDiameter; //直径（实际是半径）
		//塞入钢筋组加密状态集
		reinGroupData->ReinGroupJMDataMap.insert({ it.m_entityId, tempSegLine });
	}
	//修改名
	reinGroupData->m_strPrefix = L"加密"; //暂时不生效（树中）
	//reinGroupData->StateStack.push();


	//更新项目树数据

	/*    测试     */
	//塞入状态栈
	reinGroupData->StateStack.push(GeometryState::EncryptionChange);//此处为加密钢筋组标识
	/*    测试     */

	//更新数据
	//TreeDlg->m_tree.SetItemData(selectParantItem, DWORD_PTR(reinGroupData));
	//CString strNode2 = reinGroupData->m_strPrefix;
	//strNode2 += strNode;
	//TreeDlg->m_tree.SetItemText(selectItem, strNode2); //修改树节点名
	//在状态栈中存储当前操作
	//UpdataReinGroupState(reinGroupData, GeometryState::EncryptionChange);
	//显示右侧悬停界面
	BPNewDockContainer* componentDockSplit = ReinBodyTreeDlg::componentDockSplit;//初始化全局dock指针
	componentDockSplit->ShowDockContainer(true); //显示DockTab容器

	return true;
}





/*                        钢筋组加密的布置工具                                  */

//构造
RebarEncryptionGetPointsTool::RebarEncryptionGetPointsTool()
{

}

//析构
RebarEncryptionGetPointsTool::~RebarEncryptionGetPointsTool()
{
	//获取项目
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	//擦除辅助绘制的点
	for (auto it : this->DrawPointEntityId)
	{
		//删除实体模型
		pProject->getEntityById(it)->deleteFromModel();
	}
	this->DrawPointEntityId.clear(); //清除数据
}

//进行数据或状态初始化等操作
void RebarEncryptionGetPointsTool::_onPostInstall()
{
	//调用基类
	T_Super::_onPostInstall();
	BPTempUcsMngr::deactivate(); //关闭ucs（ucs为用户坐标系），使用世界坐标系

	//打开捕捉
	BPSnap::getInstance().enableLocate(false);
	BPSnap::getInstance().enableSnap(true);
	//获取项目
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	//直径实体
	BPEntityPtr pSelEnt = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	//获取类名
	Utf8String className = BPDataUtil::getDataOnEntity(*pSelEnt)->getClassName();
	//实例化直筋（参考）
	CKrein.initFromData(*BPDataUtil::getDataOnEntity(*pSelEnt));
	//判断直筋类型是否为钢筋组
	if (CKrein.m_eRebarType == RebarType::Single)
		return; //为单直筋，并未构成钢筋组

	uint64_t nRebarGroupId = RebarGroupManager::GetInstance()->FindRebarGroupId(pSelEnt->getEntityId());
	 pData_treeY = RebarGroupManager::GetInstance()->GetRebarGroupData(nRebarGroupId);
	if (pData_treeY == nullptr)
	{
		return;
	}
	//根据实体集获取配筋面实体id
	BPEntityId entityId_RebarFace = pData_treeY->FaceID;
	BPEntity RebarFace_entity(entityId_RebarFace, *pProject);
	//实例化配筋面实体
	rebarFace.initFromData(*BPDataUtil::getDataOnEntity(RebarFace_entity));

	//记录选择的实体
	this->entityChoose = pSelEnt;
}
//重启工具
void RebarEncryptionGetPointsTool::_onRestartTool()
{
}

//鼠标左键按下
bool RebarEncryptionGetPointsTool::_onDataButton(BPBaseButtonEventCP ev)
{
	//先判断容器是否为空
	if (Vec_isNull.empty()) //首点
	{
		//获取开始点
		startPoint = *ev->getPoint();
		Vec_isNull.push_back(startPoint);
	}
	else
	{
		//获取结束点
		endPoint = *ev->getPoint();
		Vec_isNull.push_back(endPoint);
	}
	//获取项目
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	//获取模型空间
	BPModelPtr ptrModel = pProject->getModelById(pProject->getActiveModel()->getModelId());
	//创建几何图形容器
	BPGraphicsPtr graphics = ptrModel->createPhysicalGraphics();
	//定义显示样式
	BIMBase::BPColorDef FontColorDef(0, 255, 255);
	UInt32 FontColor = BPColorUtil::getEntityColor(FontColorDef, *pProject, true);
	BPSymbology SymbLine;
	SymbLine.style = 0;  //线型
	SymbLine.weight = 1;  //线宽
	SymbLine.color = FontColor; //颜色
	//绘制夹点标记
	// //绘制线性轮廓
	GeCurveArrayPtr ptrCricle = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer); //曲线数组类（边界类型（外部））(GeCurveArrayPtr - 智能指针))
	// 创建圆形信息
	GeEllipse3d cricle = GeEllipse3d::createByCircle(*ev->getPoint(), GeVec3d::create(rebarFace.m_VecNormal.x, rebarFace.m_VecNormal.y, rebarFace.m_VecNormal.z), 0.05 * 1000); //根据配筋面的法向量绘制圆
	// 创建圆形几何对象
	IGeCurveBasePtr Cricle = IGeCurveBase::createEllipse(cricle);
	//将该曲线实体插入到曲线组中(归类)
	ptrCricle->push_back(Cricle);
	//将其点相连构成图形
	graphics->addGeCurveArray(*ptrCricle, SymbLine);
	//保存
	graphics->save();
	//保存点的实体id
	DrawPointEntityId.push_back(graphics->getEntityR().getEntityId());

	//修改参考直筋的数据
	//修改直径直径
	if (!pData_treeY->ReinGroupJMDatas.empty())
	{
		CKrein.m_dDiameter = pData_treeY->ReinGroupJMDatas[0].second[0]; //后续需要该下标（动态下标）;
		//生成加密钢筋组的间距
		double spcing_JM = pData_treeY->ReinGroupJMDatas[0].second[1];
		//修改前缀
		CKrein.m_strPrefix = L"加密";
		//判断容器大小是否等于2
		if (Vec_isNull.size() == 2)
		{
			//创建加密钢筋组(传入面线的投影)
			RebarAdditionalTool::getInstance()->createJMRebarGroup(rebarFaceVec, CKrein, spcing_JM, getPointOnLine(rebarFace.m_vecPtFaceOutLine[0], rebarFace.m_vecPtFaceOutLine[3], this->startPoint), getPointOnLine(rebarFace.m_vecPtFaceOutLine[0], rebarFace.m_vecPtFaceOutLine[3], this->endPoint));
			//更新树结构
			RebarAdditionalTool::getInstance()->UpDateTreeStruct(pData_treeY, rebarFaceVec, this->entityChoose);
			_exitTool(); //退出工具
		}
		return true;
	}
	return false;
}

//右键按下事件
bool RebarEncryptionGetPointsTool::_onResetButton(BPBaseButtonEventCP)
{
	_exitTool(); //退出工具
	return true;
}
//动态绘制(绘制线段)
void RebarEncryptionGetPointsTool::_onDynamicFrame(BPBaseButtonEventCP ev)
{
	//获取项目
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	//定义显示样式
	BIMBase::BPColorDef FontColorDef(255, 0, 255);
	UInt32 FontColor = BPColorUtil::getEntityColor(FontColorDef, *pProject, true);
	BPSymbology SymbLine;
	SymbLine.style = 2;  //线型
	SymbLine.weight = 1;  //线宽
	SymbLine.color = FontColor; //颜色

	pvector<GePoint3d> lines;
	lines.push_back(startPoint);
	lines.push_back(*ev->getPoint());
	IGeCurveBasePtr ptrLine = IGeCurveBase::createLineString(lines);
	if (ptrLine.isNull())
		return;

	BPModelP pModel = BPViewManager::getInstance().getActivedViewport()->getTargetModel();
	if (pModel == nullptr)
		return;

	BPGraphicsPtr ptrGraphic = pModel->createPhysicalGraphics();
	ptrGraphic->addGeCurve(*ptrLine.get(), SymbLine);
	if (SUCCESS != ptrGraphic->finish())
		return;

	BPRedrawEntitys redrawElems;
	redrawElems.setDrawMode(BPDrawMode::enTempDraw); //enTempDraw
	redrawElems.setDrawPurpose(BPDrawPurpose::enDynamics);
	redrawElems.setDynamicsViews(ev->getViewport());
	redrawElems.doRedraw(ptrGraphic->getEntityR());
}
//鼠标移动事件
bool RebarEncryptionGetPointsTool::_onModelMotion(BPBaseButtonEventCP ev)
{
	//先判断容器是否为空
	if (Vec_isNull.empty())
		return false;
	if (!getDynamicsStarted()) //判断是否已经开始动态绘制(与_onDynamicFrame有关)
		_beginDynamics(); //开始动态绘制(与_onDynamicFrame有关)
	return true;
}

//计算投影点（P在AB上的投影点
GePoint3d RebarEncryptionGetPointsTool::getPointOnLine(GePoint3d A, GePoint3d B, GePoint3d P)
{
	GePoint3d v = B - A;           // 方向向量
	GePoint3d AP = P - A;          // A→P 向量
	double t = Gepoint_dot(AP, v) / Gepoint_dot(v, v);
	return A + v * t;            // 投影点 Q
}

//计算点积
double RebarEncryptionGetPointsTool::Gepoint_dot(GePoint3d A, GePoint3d rhs)
{
	return A.x * rhs.x + A.y * rhs.y + A.z * rhs.z;
}

//对工具进行注册
BPTool* CreateRebarEncryptionGetPointsTool()
{
	BPEntityPtr pSelEnt = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	//获取类名
	Utf8String className = BPDataUtil::getDataOnEntity(*pSelEnt)->getClassName();
	//判断受否是直筋
	if (className != PBM_CLASS_LineRebar)
		return nullptr;

	RebarEncryptionGetPointsTool* tool = new RebarEncryptionGetPointsTool(); //创建Lineament对象
	return tool;
}
//注册命令
AutoDoRegisterFunctionsBegin
BPToolsManager::registerTool("CreateRebarEncryptionGetPointsTool", &CreateRebarEncryptionGetPointsTool);
AutoDoRegisterFunctionsEnd
