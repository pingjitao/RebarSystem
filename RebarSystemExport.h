#pragma once
#ifndef APP_RebarSystemExport_H
#define APP_RebarSystemExport_H

#include "pch.h"

namespace RebarSystemExport
{
	/**
	@brief 创建配筋体
	@param[in] ptrEntity：要创建成为配筋体的三维实体
	*/
	__declspec(dllexport)void CreateReinforcementBody(BPEntityPtr ptrEntity);

	/**
	@brief 面偏移剖切创建
	@param[in] ptrEntity：拾取的曲线框
	*/
	__declspec(dllexport)BPEntityPtr FaceOffsetCuttingCreation(BPProjectP pProject, BPGeomDetail datai, double dOffset);

	/**
	@brief 三点剖切创建	
	@param[in] ReinBody：需要三点剖切的实体
	@param[in] vecPts： 三点剖切的三个点
	*/
	__declspec(dllexport)BPEntityPtr CreateFaceBy3Pt(BPProjectP pProject, BIMBase::PModelId ModelId, BPEntityPtr ReinBody, vector<GePoint3d>& vecPts);

	/**
	@brief 创建单根直筋
	@param[in] entFace： 钢筋依附的配筋面实体指针
	@param[in] ptStart,ptEnd： 钢筋起点和终点	
	*/
	__declspec(dllexport)BPEntityPtr CreateRein(BPProjectP pProject, BIMBase::PModelId ModelId, BPEntityPtr entFace, GePoint3d& ptStart, GePoint3d& ptEnd);

	/**
	@brief 创建线排布钢筋组（固定间距）
	@param[in] reinFace： 承载钢筋的配筋面
	@param[in] rein： 作为偏移基准的参考钢筋
	@param[in] ptStart,ptEnd： 钢筋排布的起点和终点
	@param[in] dFaceOffset： 平面内偏移
	@param[in] dOffsetDis： 偏移间距
	@param[in] dStartOffset： 起点保护层
	@param[in] dEndtOffset： 终点保护层
	*/
	__declspec(dllexport)bool CreateLayoutRebarGroup2PlaneByFixOffset(vector<BPEntityId>& vecRebar,TbdpRebarFace& reinFace, TbdpLineRebar& rein,
		GePoint3d& ptStart, GePoint3d& ptEnd,
		double dFaceOffset, double dOffsetDis, double dStartOffset, double dEndtOffset, PModelId modelId);

	/**
	@brief 创建线排布钢筋组（钢筋数量）
	@param[in] reinFace： 承载钢筋的配筋面
	@param[in] rein： 作为偏移基准的参考钢筋
	@param[in] ptStart,ptEnd： 钢筋排布的起点和终点
	@param[in] dFaceOffset： 平面内偏移
	@param[in] nReinNum： 钢筋数量
	@param[in] dStartOffset： 起点保护层
	@param[in] dEndtOffset： 终点保护层
	*/
	__declspec(dllexport)bool CreateLayoutRebarGroup2PlaneByReinNum(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpLineRebar& rein,
		GePoint3d& ptStart, GePoint3d& ptEnd,
		double dFaceOffset, int nReinNum, double dStartOffset, double dEndtOffset, PModelId modelId);

	/**
	@brief 创建线排布钢筋组（精确间距）
	@param[in] reinFace： 承载钢筋的配筋面
	@param[in] rein： 作为偏移基准的参考钢筋
	@param[in] ptStart,ptEnd： 钢筋排布的起点和终点
	@param[in] dFaceOffset： 平面内偏移
	@param[in] strGroupOffsetRG： 精确间距(double类型的偏移距离 * int类型的钢筋数量，不能有空格，例如：200.5*8)
	@param[in] dStartOffset： 起点保护层
	@param[in] dEndtOffset： 终点保护层
	*/
	__declspec(dllexport)bool CreateLayoutRebarGroup2PlaneByPreciseOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace,
		TbdpLineRebar& rein, GePoint3d& ptStart, GePoint3d& ptEnd,
		double dFaceOffset, CString strGroupOffsetRG, double dStartOffset, double dEndtOffset, PModelId modelId);

	/**
	@brief 创建单根箍筋
	@param[in] entFace： 箍筋依附的配筋面实体指针
	@param[in] vecPts 箍筋点集
	*/
	__declspec(dllexport)BPEntityPtr CreateHoopRebar(BPProjectP pProject, BIMBase::PModelId ModelId, BPEntityPtr entFace, vector<GePoint3d>& vecPts);

	/**
	@brief 创建线排布箍筋筋组（固定间距）
	@param[in] reinFace： 承载钢筋的配筋面
	@param[in] rein： 作为偏移基准的参考钢筋
	@param[in] ptStart,ptEnd： 箍筋排布的起点和终点
	@param[in] dFaceOffset： 平面内偏移
	@param[in] dOffsetDis： 偏移间距
	@param[in] dStartOffset： 起点保护层
	@param[in] dEndtOffset： 终点保护层
	*/
	__declspec(dllexport)bool 	CreatreHoopGroupByOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& rein, GePoint3d& ptStart, GePoint3d& ptEnd, 
		double dFaceOffset, double dOffsetDis,  double dStartOffset, PModelId modelId);

	/**
	@brief 创建线排布箍筋筋组（确定钢筋数量）
	@param[in] reinFace： 承载钢筋的配筋面
	@param[in] rein： 作为偏移基准的参考钢筋
	@param[in] ptStart,ptEnd： 箍筋排布的起点和终点
	@param[in] dFaceOffset： 平面内偏移
	@param[in] nReinNum： 钢筋数量
	@param[in] dStartOffset： 起点保护层
	@param[in] dEndtOffset： 终点保护层
	*/
	__declspec(dllexport)bool CreatreHoopGroupByReinNum(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& rein, 
		GePoint3d& ptStart, GePoint3d& ptEnd, double dFaceOffset, int nReinNum, PModelId modelId);

	/**
	@brief 创建线排布箍筋筋组（精确间距）
	@param[in] reinFace： 承载钢筋的配筋面
	@param[in] rein： 作为偏移基准的参考钢筋
	@param[in] ptStart,ptEnd： 箍筋排布的起点和终点
	@param[in] dFaceOffset： 平面内偏移
	@param[in] dOffsetDis： 偏移距离
	@param[in] nReinNum： 钢筋数量
	@param[in] dStartOffset： 起点保护层
	@param[in] dEndtOffset： 终点保护层
	*/
	__declspec(dllexport)bool CreatreHoopGroupByGroupOffset(vector<BPEntityId>& vecRebar, TbdpRebarFace& reinFace, TbdpHoopRebar& rein, 
		GePoint3d& ptStart, GePoint3d& ptEnd, 
		double dFaceOffset, double dOffsetDis, int nReinNum, PModelId modelId);

	/**
	@brief 创建线排布箍筋筋组（渐变箍筋组）
	@param[in] reinFace： 承载钢筋的配筋面  
	@param[in] EntBodyPtr： 实体
	@param[in] rein： 作为偏移基准的参考钢筋
	@param[in] ptStart,ptEnd： 箍筋排布的起点和终点
	@param[in] dFaceOffset： 平面内偏移
	@param[in] dOffsetDis： 偏移距离
	@param[in] dStartOffset： 起点保护层
	@param[in] dEndtOffset： 终点保护层
	*/
	__declspec(dllexport)bool CreatreGradualHoopGroup(vector<BPEntityId>& vecRebar, BPEntityPtr EntBodyPtr, TbdpRebarFace& reinFace,
		double dFaceOffset, double dStartOffset, double dOffsetDis, PModelId modelId);

	/**
	@brief 创建单钢筋
	@param[in] vecPts 箍筋点集
	*/
	__declspec(dllexport)BPEntityPtr CreatePointRebar(BPProjectP pProject, BIMBase::PModelId ModelId, vector<GePoint3d>& vecPts);

	/**
	@brief 创建点筋点排布（自由绘制点）
	@param[in] vecPts： 自由点集
	@param[in] EntBodyPtr： 参考钢筋
	*/
	__declspec(dllexport)bool CreateFreePoint(vector<BPEntityId>& vecRebar, vector<GePoint3d> vecPts, BPEntityPtr  EntBodyPtr, PModelId modelId);

	/**
	@brief 创建点筋点排布（自由绘制点）
	@param[in] vecPts： 自由点集
	@param[in] EntBodyPtr： 参考钢筋
	*/
	__declspec(dllexport)bool CreateFreePoint(vector<BPEntityId>& vecRebar, vector<GePoint3d> vecPts, BPEntityPtr EntBodyPtr, PModelId modelId);
	 
	/**
	@brief 创建点筋排布（线性阵列）
	@param[in] EntBodyPtr： 参考钢筋
	@param[in] ptStart：排列起点
	@param[in] ptEnd： 排列终点
	@param[in] eCreateType： 创建方式（0:固定间距；1:固定数量；2:间距*数量；当为前两种布置方式时，对应参数置为0）
	@param[in] dOffset： 偏移距离
	@param[in] nReinNum： 钢筋数量
	*/
	__declspec(dllexport)bool CreateLineArray(vector<BPEntityId>& vecRebar, GePoint3d ptStart, GePoint3d ptEnd, BPEntityPtr  EntBodyPtr, int eCreateType, double dOffset, int nReinNum);

	/**
	@brief 创建点筋点排布（环形阵列）
	@param[in] arc： 环形
	@param[in] EntBodyPtr： 参考钢筋
	@param[in] nReinNum： 钢筋数量
	*/
	__declspec(dllexport)bool CreateLoopArray(vector<BPEntityId>& vecRebar, GeEllipse3d cir, GeMatrix4d TransForm, BPEntityPtr EntBodyPtr, int nReinNum);

	/**
	@brief 	钢筋二三维切换查看
	@param[in] EntPtr： 钢筋实体
	*/
	__declspec(dllexport)bool Show2D_or_3D();



	/**
	@brief 	直筋右键移动
	@param[in] refps： 钢筋实体
	@param[in] transform： 移动坐标变换
	*/
	__declspec(dllexport)void MoveRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform);


	/**
	@brief 	直筋右键复制
	@param[in] refps： 钢筋实体
	@param[in] transform： 复制坐标变换
	*/
	__declspec(dllexport)void CopyRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform);

	/**
	@brief 	直筋旋转
	@param[in] refps： 钢筋实体
	@param[in] transform： 复制坐标变换
	*/
	__declspec(dllexport)void RotateRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform);


	/**
	@brief 	删除
	@param[in] refps： 钢筋实体
	*/
	__declspec(dllexport)void DeleteRebar(std::vector<BPEntityPtr> const& refps);


	// 钢筋组操作... add 2025年9月24日
	// --------------------------------------------------------------------------------------------------------------
	/**
	 * 再某个配筋体下创建组.
	 * @param bodyId 配筋体实体id。
	 * @param data 组数据...
	 * @param groupId 指定组id， 如果此id 已存在的 将返回失败.
	 * 
	 * @return 返回创建的 组唯一id。
	 */
	// 根节点加入调用此函数..bodyId 为 配筋体实体id
	__declspec(dllexport) uint64_t AddGroup(BPEntityId bodyId, ReinDataFun::ReinGroupData& data, uint64_t groupId = 0);

	/**
	 * 创建新的组。
	 * @param parent 父节点 id, 必须有效..
	 * @param data 钢筋组数据结构. 新建组 配筋体 参数 不能无效..
	 * @param groupId 指定 groupId, 为 0 将自动分配，注意 此 id 不可重复, 指定了已经存在的 groupId 将返回失败;
	 *
	 * @return 唯一 id。
	 */
	__declspec(dllexport) uint64_t AddGroup(uint64_t parent, ReinDataFun::ReinGroupData& data, uint64_t groupId = 0);

	/**
	 * 移除组, 其子分组（目前是上移 至移除节点的父节点...), 如果组 包括 钢筋实体 。则变为为 单钢筋...
	 * @param idx 钢筋组 唯一id
	 *
	 * @return 反回 是否操作成功。
	 */
	__declspec(dllexport) bool RemoveGroup(uint64_t idx);

	/**
	 * 获取组节点名称.
	 * @param idx 组唯一id
	 *
	 * @return 组名称字符串指针.
	 */
	__declspec(dllexport) LPCTSTR GetGroupName(uint64_t idx);

	/**
	 * 设置钢筋组名称...
	 */
	__declspec(dllexport) bool SetGroupName(uint64_t idx, LPCTSTR lpName);

	/**
	 * 检测组是否具有子节点...
	 */
	__declspec(dllexport) bool HasGroupChildren(uint64_t idx);

	/**
	 * 获取子节点..
	 * @param groupIdx 钢筋组唯一id
	 * @param childs 输出 子节点 id
	 *
	 * @return 操作是否成功。
	 */
	__declspec(dllexport) bool GetGroupChildrens(uint64_t groupIdx, vector<uint64_t>& childs);

	/**
	 * 移除 3D模型 组管理，移除后 将变成单钢筋.. 不属于任何组。
	 * @param entityId 需要移除的实体id
	 *
	 * @return 操作是否成功.
	 */
	__declspec(dllexport) bool RemoveEntityFromGroup(BPEntityId entityId);

	/**
	* 设置钢筋组节点数据
	*
	* @param groupIdx 钢筋组 唯一id
	* @param data 钢筋组节点 数据, 传入结构数值即可... 内部复制保存
	*
	* @return 返回操作是否成功
	*/
	__declspec(dllexport) bool SetRebarGroupData(uint64_t groupIdx, ReinDataFun::ReinGroupData& data);

	/**
	 * 获取钢筋组 节点数据.....
	 * 安全隐患!!!! 调用者直接使用指针修改 vecRebar 会造成映射表错误, 应该调用 SetRebarGroupEntityList 修改组里面包含的 3D模型实体ID,
	 * 由于对代码结构较陌生，调用者需要自行保证不手动修改 vecRebar 等数据...
	 * @param groupIdx 钢筋组 唯一id
	 *
	 * @return 返回 ReinDataFun::ReinGroupData 对应的指针数据；
	 */
	__declspec(dllexport) ReinDataFun::ReinGroupData* GetRebarGroupData(uint64_t groupIdx);

	/**
	 * 递归获取 钢筋组 包含的所有的实体模型..
	 * @param groupIdx 开始递归的钢筋组...
	 * @param entities 输出 当前组 以及子组的 3D模型实体 id 集合
	 * @param max_depth 最大递归层数。 默认20.
	 *
	 * @return 操作是否成功.
	 */
	__declspec(dllexport) bool GetRebarGroupEntitiesRecursion(uint64_t groupIdx, OUT vector<BPEntityId>& entities, int32_t max_depth = 20);

	/**
	 * 根据实体id 查找对应的 组id
	 * @param rebarEntityId 3D 模型 实体 id
	 *
	 * @return 所属分组 id, 失败返回 0。
	 */
	__declspec(dllexport) uint64_t FindRebarGroupId(BPEntityId rebarEntityId);

	/**
	 * 获取钢筋组的配筋体ID (合并分组后 都按顶层数据来)
	 * @param rebarEntityId 3D 模型 实体 id
	 *
	 * @return 所属分组 id, 失败返回 0。
	 */
	__declspec(dllexport) uint64_t GetRebarGroupBodyId(BPEntityId rebarEntityId);

	/**
	 * 设置 钢筋组的 钢筋实体id集合，并清除之前分组之前的信息...
	 * @param groupIdx 钢筋分组唯一 id。
	 * @param vecRebars 3D 模型中 实体id 的集合。
	 *
	 * @return 返回操作是否成功
	 */
	__declspec(dllexport) bool SetRebarGroupEntityList(uint64_t groupIdx, vector<BPEntityId>& vecRebars);

	/**
	 * 获取 钢筋组的 钢筋实体id集合
	 *
	 * @param groupIdx 钢筋分组唯一 id。
	 * @param vecRebars 成功后输出 3D 模型中 实体id 的集合。
	 *
	 * @return 返回操作是否成功
	 */
	__declspec(dllexport) bool GetRebarGroupEntityList(uint64_t groupIdx, OUT vector<BPEntityId>& vecRebars);

	/**
	 * 追加 钢筋组的 钢筋实体id集合，保留组里之前的 实体id，和 SetRebarGroupEntityList 类似。只是对原 实体id处理方式不一样
	 * @param groupIdx 钢筋分组唯一 id。
	 * @param vecRebars 3D 模型中 实体id 的集合。
	 *
	 * @return 返回操作是否成功
	 */
	__declspec(dllexport) bool AppendRebarGroupEntityList(uint64_t groupIdx, vector<BPEntityId>& vecRebars);

	/**
	 * 获取指定节点的父节点id
	 * @param groupIdx 组唯一id
	 *
	 * @return 返回父节点。 0 表示失败.
	 */
	__declspec(dllexport) uint64_t GetRebarGroupParentId(uint64_t groupIdx);

	/**
	 * 合并树形分支... 注意!!!! 递归检查... 以免出现 设置自己的子节点 为 父节点的死循环,
	 * 目前只允许合并 同一分支下 的 分组...
	 * @param parent 合并组 新的 父节点(无效。保留参数，目前必须是相同的父节点才能合并)..
	 * @param groupName 合并后组的 名称.
	 * @param vecGroupIds 需要合并的组 id 集合...
	 *
	 * @return 返回新合并组的 组id 失败 返回 0;
	 */
	__declspec(dllexport) uint64_t MergeRebarGroup(uint64_t parent, LPCTSTR groupName, vector<uint64_t>& vecGroupIds);

	/**
	 * 拆分组. 被拆分的组 的子节点 自动加入 当前拆分组的 父节点下面
	 * @param groupId 需要拆分的组。
	 *
	 * @return 返回操作是否成功
	 */
	__declspec(dllexport) bool SplitRebarGroup(uint64_t groupId);

	/**
	 * 根据配筋体 实体id 获取所有钢筋.
	 * @param bodyId 配筋体 id
	 * @param vecRebarEntities [输出] 递归查找的 所有钢筋 实体id。
	 *
	 * @return 返回操作是否成功
	 */
	__declspec(dllexport) bool GetRebarSetsByBodyId(BPEntityId bodyId, OUT vector<BPEntityId> vecRebarEntities);


	/**
	 * 根据 某个配筋面 实体id 获取上面所有钢筋.
	 * @param faceId 配筋面 id
	 * @param vecRebarEntities [输出] 递归查找的 所有钢筋 实体id。
	 *
	 * @return 返回操作是否成功
	 */
	__declspec(dllexport) bool GetRebarSetsByBodyFaceId(BPEntityId faceId, OUT vector<BPEntityId> vecRebarEntities);

	/**
	 * 根据配筋面id 获取 配筋体id
	 * @param faceId 剖面的 id
	 * 
	 * @return 剖面所属配筋体 id
	 */
	__declspec(dllexport) BPEntityId GetReinBodyIdByFaceId(BPEntityId faceId);

	/**
	@brief 	获取配筋体下的所有钢筋实体(单钢筋，未加入分组的)
	@param[out] vecRebars： 配筋体含有的所有单钢筋
	@param[in] ReinforcementBody： 配筋体ID
	*/
	__declspec(dllexport) bool GetAllRebarFromReinforcementBody(vector<BPEntityId>& vecRebars,BPEntityId ReinforcementBody);

	/**
	@brief 	获取配筋体下的所有钢筋组
	@param[out] vecRebars： 钢筋组
	@param[in] ReinforcementBody： 配筋体ID
	*/
	__declspec(dllexport)bool GetAllRebarGroupFromReinforcementBody(vector<ReinDataFun::ReinGroupData*>& vecRebars, BPEntityId ReinforcementBodyID);
}

#endif // APP_RebarSystemExport_H