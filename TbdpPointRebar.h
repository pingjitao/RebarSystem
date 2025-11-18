#pragma once
/** @class
 *  @brief   点筋
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/6/15
 *  ------------------------------------------------------------
 *  @note:  -
 */

namespace Tbdp
{
	//定义智能指针、引用等
	class TbdpPointRebar;
	typedef TbdpPointRebar const& TbdpPointRebarCR;
	typedef TbdpPointRebar& TbdpPointRebarR;
	typedef TbdpPointRebar* TbdpPointRebarP;
	typedef RefCountedPtr<TbdpPointRebar> TbdpPointRebarPtr;

	class __declspec(dllexport)TbdpPointRebar : public Tbdp::TbdpRebar
	{
		DefineSuper(TbdpRebar)
	public:
		TbdpPointRebar();
		~TbdpPointRebar();
		virtual Utf8String	 _getSchemaName() const override { return PBM_SCHEMA_Rebar; };
		virtual Utf8String	 _getClassName() const override { return PBM_CLASS_PointRebar; };

		//写数据
		virtual ::p3d::P3DStatus _copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const override;
		//读数据
		virtual ::p3d::P3DStatus _initFromData(BIMBase::Core::BPDataCR	instance) override;
		//创建几何造型
		virtual BIMBase::Core::BPGraphicsPtr _createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics) override;

	public:
		int m_eForceType;//钢筋类型

		double m_dStartOffset = 0.0;//起点保护层
		double m_dEndOffset = 0.0;//终点保护层
		double m_dFaceOffset = 0.0;//平面内偏移
		double m_dFaceOutOffset = 0.0;//平面外偏移

		int m_nFaceID;
		vector<GePoint3d> m_vecPoints;
		int m_nReferRebar_modelId;//BPEntityId(modelId,entityId)复制母本的ID,entityId)复制母本的ID
		int m_nReferRebar_entityId;
	private:
		CREATE(TbdpPointRebar);
	};
	EXTENSION(TbdpPointRebar);
}