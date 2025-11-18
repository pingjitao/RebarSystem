#pragma once
/** @class
 *  @brief   直筋附加工具
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/8/1
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include "resource.h"
#include "afxdialogex.h"
#include "ReinDataFun.h"
using namespace ReinDataFun;

//直筋附加工具类
class RebarAdditionalTool
{
public:
	//构造函数
	RebarAdditionalTool();
	//析构函数
	~RebarAdditionalTool();

public:
	//单例模式
	static RebarAdditionalTool* getInstance();

	//直筋加密
	void RebarEncryption();

	/**
	@brief 生成加密钢筋组(造型)
	@param[out] TbdpRebarEntityId_JM： 加密钢筋组内的直筋实体id
	@param[in] TbdpRebar_CW： 作为偏移基准的参考钢筋（直筋）
	@param[in] spacing： 等间距
	@param[in] startPoint：起点（布置工具的起点）
	@param[in] endPoint：终点（布置工具的终点）
	*/
	bool createJMRebarGroup(vector<BPEntityId>& TbdpRebarEntityId_JM, TbdpLineRebar TbdpRebar_CW, double spacing, GePoint3d startPoint, GePoint3d endPoint);

	/**
	@brief 修改树结构并更新（树管理）
	@param[out] reinGroupData： 钢筋树结构体（数据）
	@param[in] TbdpRebarEntityId_JM： 加密钢筋组内的直筋实体id
	@param[in] chooseEntity：选择的实体指针
	*/
	bool UpDateTreeStruct(ReinGroupData* reinGroupData, vector<BPEntityId> TbdpRebarEntityId_JM, BPEntityPtr chooseEntity = nullptr);

public:
	//单例
	static RebarAdditionalTool* rebarAdditionalTool;
};


//直筋加密选取布置工具
class RebarEncryptionGetPointsTool : public BIMBase::Core::BPPrimitiveTool
{
	DefineSuper(BIMBase::Core::BPPrimitiveTool)
public:
	//构造
	RebarEncryptionGetPointsTool();

	//析构
	~RebarEncryptionGetPointsTool();

protected:
	virtual Utf8CP _getToolName() const { return "RebarEncryptionGetPointsTool"; } //获取工具的唯一Id("LayoutLinerDemo")

	//进行数据或状态初始化等操作
	virtual void _onPostInstall() override; //启动工具之后调用
	//重启工具
	virtual void _onRestartTool() override;
	//鼠标左键按下事件
	virtual bool _onDataButton(BPBaseButtonEventCP) override; // BPBaseButtonEventCP —— 按钮事件的上下文参数
	//鼠标右键按下事件
	virtual bool _onResetButton(BPBaseButtonEventCP) override;
	//动态绘制(绘制线段)
	virtual void _onDynamicFrame(BPBaseButtonEventCP) override;
	//鼠标移动事件
	virtual bool _onModelMotion(BPBaseButtonEventCP ev) override;

public:
	//计算投影点（P在AB上的投影点）
	GePoint3d getPointOnLine(GePoint3d A, GePoint3d B, GePoint3d P);
	//计算点积
	double Gepoint_dot(GePoint3d A, GePoint3d rhs);
	

private:
	//开始点
	GePoint3d startPoint;
	//结束点
	GePoint3d endPoint;
	//点集(用于检查是否为空)
	vector<GePoint3d> Vec_isNull;
	//配筋面数据
	TbdpRebarFace rebarFace;
	//加密钢筋组中的直筋id集合
	vector<BPEntityId> rebarFaceVec;
	//直筋参考
	TbdpLineRebar CKrein;
	//钢筋组数据
	ReinGroupData* pData_treeY;
	//选中的实体
	BPEntityPtr entityChoose;
	//存点的实体id
	vector<BPEntityId> DrawPointEntityId;
public:
	//修改的参数值
	//间隔
	double spacing;
	//钢筋直径
	double RebarDiameter;
};

