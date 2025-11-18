#pragma once

#include "Data.h"
using namespace PBBim::ParametricDesignModel;
__declspec(selectany)int g_eStart_Up = 0;//dlg 1;tool 2 ;
using namespace Tbdp;
struct segLine
{
	int nModelID;
	int nEntityID;
	GePoint3d ptStart; //起点
	GePoint3d ptEnd; //终点
	double diameter; //直径
};

struct RebarGroupData
{
	int ID; 
	CString GroupName;
};


//钢筋组状态枚举
enum GeometryState
{
	ParameterChange = 0,//源数据
	CuttingChange,//裁剪完的状态
	LinkChange,//搭接完的状态
	EncryptionChange, //加密完的状态
};
namespace ReinDataFun
{
	// 钢筋模型管理器 树 节点类型
	enum ATD_MODEL_NODE_TYPE {
		ATD_MODEL_ROOT = 1,		// 总的根节点(复杂配筋体)
		// 配筋体
		ATD_MODEL_REIN_BODY,		// 配筋体节点
		// 配筋面
		ATD_MODEL_FACE_ROOT,		// 配筋面根节点
		ATD_MODEL_FACE_GROUP_NODE,	// 配筋面组节点.
		ATD_MODEL_FACE_NODE,		// 配筋面(具体的配筋面)
		// 配筋组
		ATD_MODEL_GROUP_ROOT,		// 钢筋组根节点
		ATD_MODEL_GROUP_NODE,		// 配筋组(兼容模式，配筋组具体数据)
		ATD_MODEL_GROUP_REF_NODE,	// 配筋组(兼容模式，具体配筋组下面的一个节点，记录了参考筋？？？);
		// 配筋组 id
		ATD_MODEL_GROUP_IDX_NODE,	// 配筋组(新模式, 组id)
	};

	// BIMBase 框架 钢筋模型树 节点携带数据基类
	struct ATDTreeDataBase
	{
		ATDTreeDataBase(ATD_MODEL_NODE_TYPE t) :NodeType(t) {}
		virtual ~ATDTreeDataBase() {}

		ATD_MODEL_NODE_TYPE NodeType;
	};

	struct ReinforcementBodyFaceGroupData : ATDTreeDataBase
	{
		ReinforcementBodyFaceGroupData() : ATDTreeDataBase(ATD_MODEL_FACE_GROUP_NODE) {}

		map<CString, PBPrSectionPtr> mapFaceGropInfo;//剖切面组
	};

	struct ReinforcementBodyFaceData : ATDTreeDataBase
	{
		ReinforcementBodyFaceData() : ATDTreeDataBase(ATD_MODEL_FACE_NODE) {}

		CString m_strFaceName;
		CString m_strGroupName;
		int m_eCreateType;
		double m_dOffset;
		BPEntityId m_entityId;
		vector<BPEntityId>  m_vecRebar;
	};

	// 新模式(钢筋组id)..
	struct ReinGroupIdx : ATDTreeDataBase
	{
		ReinGroupIdx() : ATDTreeDataBase(ATD_MODEL_GROUP_IDX_NODE) {}

		uint64_t nRebarGroupId = 0;
	};


	// 钢筋组 数据
	struct ReinGroupData : ATDTreeDataBase
	{
		ReinGroupData() : ATDTreeDataBase(ATD_MODEL_GROUP_NODE) {}

		//基础属性
		CString m_strClassName = L"";
		CString m_strGroupName = L"";
		CString m_strPrefix = L"";
		CString m_strOrderG = L"";//组编号
		int m_eRebarType = RebarType::Single;
		CString m_strRebarBody = L"";
		int m_eRebarGrade = 0;
		double m_dReinRadiusRG = 0.0;
		double m_dReinBuckingRG = 0.0;
		GePoint3d m_ColorRG = GePoint3d::create(0, 0, 0);
		double m_dUnitWeightG = 0.0;
		

		double m_dStartOffsetRG = 0.0;
		double m_dEndOffsetRG = 0.0;
		double m_dFaceOffsetRG = 0.0;
		double m_dFaceOutOffsetRG = 0.0;

		//排列参数
		int m_eCreateTypeRG = 0;
		int m_nReinNumRG = 0;//钢筋数量
		double  m_dGEOffsetRG = 0.0;
		CString m_strGroupOffsetRG = L""; // 固定间距* 数量

		//排层参数
		double m_dLayerAngle = 90;
		int	m_nLayerNum = 1;
		double m_dLayerOffset = 100;
		CString m_strLayerGroupOffset;
		int	m_nLayerType;

		//端头参数 Start
		int m_nSAngleType = 0;
		double m_dSAngle = 0.0;
		double m_dSBuckRadius = 0.0;
		double  m_dSBuckLength = 0.0;
		double  m_dSLineLength = 0.0;
		double m_dSBendRoatAngle = 0.0;

		//End
		int m_nEAngleType = 0;
		double m_dEAngle = 0.0;
		double m_dEBuckRadius = 0.0;
		double  m_dEBuckLength = 0.0;
		double  m_dELineLength = 0.0;
		double m_dEBendRoatAngle = 0.0;

		int m_eBendMissType = 0;//端头错位

		int m_eShowType = 0;

		//Link
		int m_nLinkType;
		double m_dLinkLength;


		BPEntityId BodyID;							// 布筋体
		BPEntityId FaceID;							// 布筋面.
		BPEntityId ReferReinID;						// 参考钢筋
		vector<BPEntityId> m_vecRebar;				// 所有的钢筋 id
		vector<BPEntityId> m_vecLayerRebar;			// 暂时无用。 2025年9月24日：记录排层 产生的钢筋实体id
		vector<ReinGroupData*> m_vecReinGroupData;	// 合并拆分使用.
		bool bHaveRefer = false;
		bool bIsGradual = false;

		std::stack<int> StateStack;//状态栈
		map<int, segLine> OrgDatamap;//源数据
		map<int, segLine> CuttingDatamap;
		map<int, segLine> LinkDatamap;

		//钢筋组加密状态集
		map<int, segLine> ReinGroupJMDataMap;
		//钢筋组加密实体数据集
		vector<pair<wstring, vector<int>>> ReinGroupJMDatas;

		vector<segLine> vecOrgData;//源数据
		vector<segLine> vecCuttingData;
		vector<segLine> vecLinkData;

		uint64_t nRebarGroupId;
	};
	//重复数据检测
	static   std::unordered_map<uint64_t, ReinGroupData*> m_mapTbdpRebarGroup;
	struct ReinData : ATDTreeDataBase
	{
		ReinData() : ATDTreeDataBase(ATD_MODEL_GROUP_REF_NODE) {}

		CString m_strName;
		BPEntityId  m_bindReinId;	// 参考筋 3D 模型 实体id.
	};

	struct ReinforcementBodyData : ATDTreeDataBase//配筋体
	{
		ReinforcementBodyData() : ATDTreeDataBase(ATD_MODEL_REIN_BODY) {}

		BPEntityId m_bindEntityId;
		CString m_strName;
		CString m_strBodyType;
		CString m_strStandardNumber;//标准编号
		CString m_strConcreteGrade;//混泥土强度等级
		CString m_strSeismicLevel;//抗震等级
		CString m_strEnvLevel;//环境等级
		CString m_strProtectiveLayer;//保护层厚度

		map<CString, PBPrSectionPtr> mapFaceGropInfo;//剖切面组

#if 1
		// 理论上不需要.
		vector<ReinGroupData*> vecReinGroups;
		vector<BPEntityId> vecRebars;
#endif
	};

	// 通用配筋数据
	struct RebarTemplate
	{
		CString m_strTemplateName;		// 模板名
		int m_nRebarType = 0;			// 钢筋类型 0：直筋  1：箍筋 2：点筋
		int m_nCreateType = 0;			// 创建方式 0：固定间距  1：数量 2：固定间距*数量	
		double m_dGEOffset = 0.0;		// 间距
		int m_nReinNum = 0;				// 数量
		CString m_strGroupOffset;		// 固定间距*数量
		int m_nArrangeType = 0;			// 排列方式 0：长边  1：短边
		int m_nOrderType = 0;			// 排列方式 0：降序  1：升序
		int m_Rgb_Red = 0;				// 颜色的红绿蓝
		int m_Rgb_Green = 0;
		int m_Rgb_Blue = 0;
	};

	bool getCCLicense(wstring strName);

	/**
	*@brief 钢筋组状态更新（前进状态）
	*/
	bool UpdataReinGroupState(ReinGroupData* pOldData, int nState);

	CString getStrPrefixByStack_Top(int nState);
	/**
	@brief 把钢筋实体的数据赋值给钢筋组(主要用于初始化钢筋组数据，然后添加到树节点上)
	@param[in] inRebarEntPtr: 钢筋实体指针
	@param[out] outDataPtr: 钢筋组指针
	*/
	bool initReinGroupData(BPEntityPtr inRebarEntPtr, ReinGroupData* outDataPtr);

	/**
	 * 初始化 钢筋数据; 使用钢筋组数据初始指定的钢筋.
	 * @param lpEntity 需要赋值的 钢筋实体指针.
	 * @param lpGroupData 输入参数，不可改动，钢筋组参数.
	 *
	 * @return 操作是否成功.
	 */
	bool initRebarDataFromGroup(BPEntityPtr lpEntity, const ReinGroupData* lpGroupData);

	/**
	*@brief 通过BPDataKey获取实体ID
	*/
	BPEntityId getEntityIdbyData(BPProjectP pProject, BPDataKey dataKey);

	//通过BPEntityId::entityId获取ReinGroupData*
	ReinGroupData* getGroupDataByEntityId(CString strClassName, int nReferRebar_entityId);

	bool findSolidFace(GePlane3d& plane, GeRotMatrix& rot, BPBaseButtonEventCP ev, vector<IBPObjectPtr>& vecObject, BPEntity& entity, GeCurveArrayPtr ptrCurveArray);

	/**
	*@brief 从曲线组里获取点集
	*/
	void TransViewByRotMatrixAndEntity(const GeRotMatrix& rot, BPEntity entity, GePoint3d ptCenter);

	/**
	*@brief 从曲线组里获取点集
	*/
	void getPointFromCurveArray(GeCurveArrayR path, GeCurveArrayCR loop, pvector<GePoint3d>& vecLineStringPoints);

	/**
	*@brief 从曲线组里获取点集
	*/
	void hideModelAllEntity(BPEntityPtr ptrEntity, int viewIndex, int eHideType = 0);

	/**
	*@brief 得到配筋面的二维矩形包围盒
	*/
	__declspec(dllexport)int getFaceRange3d(TbdpRebarFace& face, vector<GePoint3d>& vecRectPts);

	/**
	*@brief
	*/
	bool findIntersection(GeSegment3d& seg1, GeSegment3d& seg2, GePoint3d& intersection);

	/**
	*@brief 布直筋1
	*/
	bool layoutReinToPlane(ReinGroupData* pData, vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein, GeSegment3d& seg, double dFaceOffset, double dOffsetDis, double dStartOffset, double dEndtOffset, PModelId modelId);

	/**
	*@brief 布直筋2
	*/
	bool layoutReinToPlane(ReinGroupData* pData, vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein, GeSegment3d& seg, double dFaceOffset, int nReinNum, double dStartOffset, double dEndtOffset, PModelId modelId);

	/**
	*@brief 布直筋3
	*/
	bool layoutReinToPlane(ReinGroupData* pData, vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein, GeSegment3d& seg, double dFaceOffset, CString strGroupOffsetRG, double dStartOffset, double dEndtOffset, PModelId modelId);

	/**
	*@brief 配筋面布筋(直筋)
	*/
	bool ReinGroupPermute(vector<BPEntityId>& vecRebar, ReinGroupData* pData);

	/**
	*@brief 布箍筋1
	*/
	bool layoutHoopReinToPlaneByOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& hoopRein, segLine seg, ReinGroupData* pData, PModelId modelId);

	/**
	*@brief 布箍筋2
	*/
	bool layoutHoopReinToPlaneByReinNum(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& hoopRein, segLine seg, ReinGroupData* pData, PModelId modelId);

	/**
	*@brief 布箍筋3
	*/
	bool layoutHoopReinToPlaneByGroupOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& hoopRein, segLine seg, ReinGroupData* pData, PModelId modelId);

	/**
	*@brief 配筋面布筋(箍筋)
	*/
	bool HoopReinGroupPermute(vector<BPEntityId>& vecRebar, ReinGroupData* pData);

	/**
	*@brief 配筋面布筋(渐变箍筋)
	*/
	bool GradualHoopReinGroupPermute(vector<BPEntityId>& vecRebar, ReinGroupData* pData);

	bool isRecalculate(ReinGroupData* pData);

	GePoint3d getPointByVecAndDistance(GePoint3d ptOrg, GeVec3d VecDir, double dDistance);

	/**
	*@brief  创建钢筋弯头
	* 在终点处创建弯头，根据传入的起止点去构造弯头(弯头为传入直线的顺时针旋转)
	*/
	GeCurveArrayPtr  CreateReinBend(GePoint3d ptStart, GePoint3d ptEnd, GeVec3d vecFace, double dAngle, double dRadius, double dSBuckLength, GeVec3d& vecECir, GePoint3d& ptLast, double dBendRoatAngle = 0.0);

	/**
	 * 刚劲排层...
	 */
	void  LayerRein(ReinGroupData* pData, int nType);

	/**
	*@brief  绕轴旋转
	* 目前用于环形布置点筋
	*/
	GePoint3d rotatePoint(const GePoint3d& point, const GePoint3d& center, const GeVec3d& axis, double angle);

	/**
	*@brief  旋转点到平行于XOY的平面
	* 目前用于渐变箍筋
	*/
	GePoint3d rotatePointToXOYPlane(GePoint3d& ptOrg, GeVec3d vecFace, GeVec3d vecNow, GePoint3d ptIn);

	/**
	*@brief 钢筋组状态撤销
	*@param[in] pData: 选中钢筋组数据
	*@param[out] RebarData: 选中直筋数据
	*/
	bool RevokeReinGroupState(ReinGroupData* pData, BPDataPtr RebarData);

	/**
	*@brief 添加钢筋到配筋体(仅实体ID)
	*@param[in] rebarID: 钢筋实体ID
	*@param[out] ReinforcementID: 配筋体ID
	*/
	bool AddRebarIDToReinforcement(BPEntityId rebarID);

	/**
	*@brief 删除钢筋到配筋体(仅实体ID)
	*@param[in] rebarID: 钢筋实体ID
	*@param[out] ReinforcementID: 配筋体ID
	*/
	bool DeleteRebarIDFromReinforcement(BPEntityId rebarID, HTREEITEM Item);

	bool GetReinforcementRebarGroupItems(vector<HTREEITEM>& RebarGroupItems, HTREEITEM ReinforcementItem);

	/**
	*@brief 通用模板名字初始化模板数据
	* */
	bool GetTemplateDataByName(CString strName, CString strIniPath, RebarTemplate* pbTemp);

	/**
	*@brief 通用模板数据初始化钢筋组数据
	* */
	bool initReinGroupDataFromTemplateData(ReinGroupData* pData, RebarTemplate* pbTemp);

	/**
	*@brief 通用模板配筋-直筋
	*@param[in] FaceEntPtr: 配筋面实体指针
	*@param[in] pbTemp: 通用模板数据
	* */
	bool GenericLineRebarToPlane(BPEntityPtr FaceEntPtr, RebarTemplate* pbTemp);

	/**
	*@brief 获取时间
	* */
	CString GetTime();

	/**
	*@brief 从.ini文件获取CString
	* */
	CString GetinifileString(LPCTSTR lpszSection, LPCTSTR lpszKey, LPCTSTR lpszDefault, LPCTSTR lpszFileName);

	/**
	*@brief 从.ini文件获取double
	* */
	double GetPrivateProfileDouble(LPCTSTR lpszSection, LPCTSTR lpszKey, double fDefault, LPCTSTR lpszIniPath);

	/**
	*@brief 从钢筋组节点导出模板到.ini文件
	* */
	bool ExportTemplataToinifile(const ReinGroupData* pData);

	/**
	*@brief 获取所有的钢筋ID
	*/
	vector<BPEntityId>  GetAllRebarID();

	/**
	*@brief 获取所有的钢筋组数据
	*/
	vector<RebarGroupData> GetAllRebarGroupName();

	/**
	*@brief 获取所有的钢筋组详细数据
	*/
	vector<SteelBar> GetAllRebarGroupDetailsData(vector<BPEntityId>& vecEntityId);
	/**
	*@brief 更新保护层厚度
	*/
	void UpdateRebarOffset(ReinGroupData* pData, vector<BPEntityId>& vecRebar, BPProjectP project);
	/**
	*@brief 获取编号原始值
	*/
	CString GetTextAfterLastDash(const CString& input);
}