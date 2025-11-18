#pragma once
#include "TreeSet.h"
#include "ReinDataFun.h"

// 钢筋组管理..
// 注意！！ 此类多线程不安全。如需多线程安全. 需说明，或自行修改。 By Huangmin


class RebarGroupManager
{
public:
	static RebarGroupManager* GetInstance();

	/**
	 * 创建配筋体节点（也是属于该配筋体 钢筋组 的根节点），必须和 界面的tree 操作同步。虽然 AddGroup 可自动创建，
	 * 但在没有该配筋体记录前 IsReinBodyRootId 等检测函数无效，界面上的配筋体模型树 可反复分配 同一配筋体的 mfc tree 节点。
	 * 当前 mfc tree 并没有 从 RebarGroupManager 数据恢复。会出现数据不对应的情况，后续可改进。  -- 2025年10月15日
	 * 
	 * @param bodyId 配筋体实体id节点( 注意！！！ 对于已经存在的 配筋体 实体id 将返回 错误 0 ).
	 * 
	 * @return 返回节点唯一 id， 失败返回 0；
	 */ 
	uint64_t CreateBodyNodeRoot(BPEntityId bodyId);

	/**
	 * 根据配筋体id 加入 钢筋组。(注意！！！！这里 bodyId 不存在的时候 会自动创建 bodyId 的 配筋体根节点，调用者需确保 bodyId 的正确性)
	 */
	uint64_t AddGroup(BPEntityId bodyId, ReinDataFun::ReinGroupData& data, uint64_t groupId = 0);
	
	/**
	 * 创建新的组。
	 * @param parent 父节点 id, 必须有效..
	 * @param data 钢筋组数据结构. 新建组 配筋体 参数 不能无效..
	 * @param groupId 指定 groupId, 为 0 将自动分配，注意 此 id 不可重复, 指定了已经存在的 groupId 将返回失败;
	 * 
	 * @return 唯一 id。
	 */
	uint64_t AddGroup(uint64_t parent, ReinDataFun::ReinGroupData& data, uint64_t groupId = 0);

	/**
	 * 检测是否是 配筋体 的节点。
	 * @param idx 待检测 组节点 id
	 * 
	 * @return 是则返回 true， 其他 false。
	 */
	bool IsReinBodyRootId(BPEntityId entityId);

	/**
	 * 移除组, 其子分组（目前是上移 至移除节点的父节点...), 如果组 包括 钢筋实体 。则变为为 单钢筋...
	 * @param idx 钢筋组 唯一id
	 * 
	 * @return 反回 是否操作成功。
	 */
	bool RemoveGroup(uint64_t idx);

	/**
	 * 获取组节点名称.
	 * @param idx 组唯一id
	 * 
	 * @return 组名称字符串指针.
	 */
	LPCTSTR GetGroupName(uint64_t idx);

	/**
	 * 设置钢筋组名称...
	 */
	bool SetGroupName(uint64_t idx, LPCTSTR lpName);

	/**
	 * 检测组是否具有子节点...
	 */
	bool HasGroupChildren(uint64_t idx);

	/**
	 * 获取子节点..
	 * @param groupIdx 钢筋组唯一id
	 * @param childs 输出 子节点 id
	 * 
	 * @return 操作是否成功。
	 */
	bool GetGroupChildrens(uint64_t groupIdx, vector<uint64_t>& childs);

	/**
	 * 移除 3D模型 组管理，移除后 将变成单钢筋.. 不属于任何组。
	 * @param entityId 需要移除的实体id
	 * 
	 * @return 操作是否成功.
	 */
	bool RemoveEntityFromGroup(BPEntityId entityId);

	/**
	* 设置钢筋组节点数据
	* 
	* @param groupIdx 钢筋组 唯一id
	* @param data 钢筋组节点 数据, 传入结构数值即可... 内部复制保存
	* 
	* @return 返回操作是否成功
	*/
	bool SetRebarGroupData(uint64_t groupIdx, ReinDataFun::ReinGroupData &data);

	/**
	 * 获取钢筋组 节点数据.....
	 * 安全隐患!!!! 调用者直接使用指针修改 vecRebar 会造成映射表错误, 应该调用 SetRebarGroupEntityList 修改组里面包含的 3D模型实体ID,
	 * 由于对代码结构较陌生，调用者需要自行保证不手动修改 vecRebar 等数据...
	 * @param groupIdx 钢筋组 唯一id
	 * 
	 * @return 返回 ReinDataFun::ReinGroupData 对应的指针数据；
	 */
	ReinDataFun::ReinGroupData* GetRebarGroupData(uint64_t groupIdx);

	/**
	 * 递归获取 钢筋组 包含的所有的实体模型..
	 * @param groupIdx 开始递归的钢筋组...
	 * @param entities 输出 当前组 以及子组的 3D模型实体 id 集合
	 * @param max_depth 最大递归层数。 默认20.
	 * 
	 * @return 操作是否成功.
	 */
	bool GetRebarGroupEntitiesRecursion(uint64_t groupIdx, OUT vector<BPEntityId> &entities, int32_t max_depth = 20);

	/**
	 * 根据实体id 查找对应的 组id
	 * @param rebarEntityId 3D 模型 实体 id
	 * 
	 * @return 所属分组 id, 失败返回 0。
	 */
	uint64_t FindRebarGroupId(BPEntityId rebarEntityId);

	/**
	 * 获取钢筋组的配筋体ID (合并分组后 都按顶层数据来)
	 * @param rebarEntityId 3D 模型 实体 id
	 * 
	 * @return 所属分组 id, 失败返回 0。
	 */
	uint64_t GetRebarGroupBodyId(BPEntityId rebarEntityId);

	// 和上面的函数一致, 传递参数 时 分组 id...
	uint64_t GetRebarGroupBodyId(uint64_t groupId);

	/**
	 * 设置 钢筋组的 钢筋实体id集合，并清除之前分组之前的信息...
	 * @param groupIdx 钢筋分组唯一 id。
	 * @param vecRebars 3D 模型中 实体id 的集合。
	 * 
	 * @return 返回操作是否成功
	 */
	bool SetRebarGroupEntityList(uint64_t groupIdx, vector<BPEntityId> & vecRebars);

	/**
	 * 获取 钢筋组的 钢筋实体id集合
	 * 
	 * @param groupIdx 钢筋分组唯一 id。
	 * @param vecRebars 成功后输出 3D 模型中 实体id 的集合。
	 *
	 * @return 返回操作是否成功
	 */
	bool GetRebarGroupEntityList(uint64_t groupIdx, OUT vector<BPEntityId>& vecRebars);

	/**
	 * 追加 钢筋组的 钢筋实体id集合，保留组里之前的 实体id，和 SetRebarGroupEntityList 类似。只是对原 实体id处理方式不一样
	 * @param groupIdx 钢筋分组唯一 id。
	 * @param vecRebars 3D 模型中 实体id 的集合。
	 *
	 * @return 返回操作是否成功
	 */
	bool AppendRebarGroupEntityList(uint64_t groupIdx, vector<BPEntityId>& vecRebars);

	/**
	 * 获取指定节点的父节点id
	 * @param groupIdx 组唯一id
	 * 
	 * @return 返回父节点。 0 表示失败.
	 */
	uint64_t GetRebarGroupParentId(uint64_t groupIdx);

	/**
	 * 合并树形分支... 注意!!!! 递归检查... 以免出现 设置自己的子节点 为 父节点的死循环,
	 * 目前只允许合并 同一分支下 的 分组...
	 * @param parent 合并组 新的 父节点(无效。保留参数，目前必须是相同的父节点才能合并)..
	 * @param groupName 合并后组的 名称.
	 * @param vecGroupIds 需要合并的组 id 集合...
	 * 
	 * @return 返回新合并组的 组id 失败 返回 0;
	 */
	uint64_t MergeRebarGroup(uint64_t parent, LPCTSTR groupName, vector<uint64_t> &vecGroupIds);

	/**
	 * 拆分组. 被拆分的组 的子节点 自动加入 当前拆分组的 父节点下面
	 * @param groupId 需要拆分的组。
	 * 
	 * @return 返回操作是否成功
	 */
	bool SplitRebarGroup(uint64_t groupId);

	/**
	 * 根据配筋体 实体id 获取所有钢筋.
	 * @param bodyId 配筋体 id
	 * @param vecRebarEntities [输出] 递归查找的 所有钢筋 实体id。
	 * 
	 * @return 返回操作是否成功
	 */
	bool GetRebarSetsByBodyId(BPEntityId bodyId, OUT vector<BPEntityId> &vecRebarEntities);

	/**
	 * 根据 某个配筋面 实体id 获取上面所有钢筋.
	 * @param faceId 配筋面 id
	 * @param vecRebarEntities [输出] 递归查找的 所有钢筋 实体id。
	 *
	 * @return 返回操作是否成功
	 */
	bool GetRebarSetsByBodyFaceId(BPEntityId faceId, OUT vector<BPEntityId> &vecRebarEntities);

	/**
	 * 根据配筋面id 获取 配筋体id
	 */
	BPEntityId GetReinBodyIdByFaceId(BPEntityId faceId);

	/**
	 * 
	 */
	vector<ReinDataFun::ReinGroupData*> GetAllRebarGroupData();

private:
	// 钢筋分组集合表.
	TreeSet<ReinDataFun::ReinGroupData> m_RebarGroupTreeSet;

	struct BPEntityIdHash {
		size_t operator()(const BPEntityId& x) const {
			// 将64位值拆分为高32位和低32位分别处理
			const uint32_t b_lo = static_cast<uint32_t>(x.m_entityId);
			const uint32_t b_hi = static_cast<uint32_t>(x.m_entityId >> 32);

			// 使用黄金比例常数混合
			constexpr uint32_t kGolden = 0x9e3779b9;
			size_t seed = 0;

			seed ^= std::hash<int32_t>()(x.m_modelId.m_id) + kGolden + (seed << 6) + (seed >> 2);
			seed ^= std::hash<uint32_t>()(b_lo) + kGolden + (seed << 6) + (seed >> 2);
			seed ^= std::hash<uint32_t>()(b_hi) + kGolden + (seed << 6) + (seed >> 2);

			return seed;
		}
	};

	// 实例 id 对应组 id....
	unordered_map<BPEntityId, uint64_t, BPEntityIdHash> m_EntityGroupIdMap;
private:
	// 移除 3D 模型实体id 关联到组 的数据表..
	void RemoveEntityGroupIdMapRelate(uint64_t rebarGroupIdx);

	// 根据配筋面 实体id 获取所属 配筋体 实体id
	BPEntityId CalcReinBodyIdByFaceId(BPEntityId faceId);

	// 修改指定 id 的 组状态。 是否再组中....
	void SetRebarGroupStatusByEntityIds(vector<BPEntityId> vecIds, RebarType type);

	// 查询钢筋的 面实体id
	BPEntityId CalcFaceIdByRebarId(BPEntityId reabrId);

private:
	RebarGroupManager();
	~RebarGroupManager();
};