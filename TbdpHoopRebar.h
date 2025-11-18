#pragma once
/** @class
 *  @brief   箍筋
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
	class TbdpHoopRebar;
	typedef TbdpHoopRebar const& TbdpHoopRebarCR;
	typedef TbdpHoopRebar& TbdpHoopRebarR;
	typedef TbdpHoopRebar* TbdpHoopRebarP;
	typedef RefCountedPtr<TbdpHoopRebar> TbdpHoopRebarPtr;

	class __declspec(dllexport)TbdpHoopRebar : public Tbdp::TbdpRebar
	{
		DefineSuper(TbdpRebar)
	public:
		TbdpHoopRebar();
		~TbdpHoopRebar();

		virtual Utf8String	 _getSchemaName() const override { return PBM_SCHEMA_Rebar; };
		virtual Utf8String	 _getClassName() const override { return PBM_CLASS_HoopRein; };

		//写数据
		virtual ::p3d::P3DStatus _copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const override;
		//读数据
		virtual ::p3d::P3DStatus _initFromData(BIMBase::Core::BPDataCR	instance) override;
		//创建几何造型
		virtual BIMBase::Core::BPGraphicsPtr _createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics) override;

	public:
		int m_eForceType;			// 钢筋类型

		double m_dFaceOffset = 10;	// 平面内偏移
		double m_dFaceOutOffset;	// 平面外偏移
		int  m_nFaceID;
		
		bool m_bIsGradual = false;	// 是否渐变
		vector<GePoint3d> m_vecPoints;

		//起点弯头数据
		int m_nSAngleType = 0;
		double m_dSAngle = 0.0;
		double m_dSBuckRadius = 0.0;
		double m_dSBuckLength = 0.0;

		//终点弯头数据
		int m_nEAngleType = 0;
		double m_dEAngle = 0.0;
		double m_dEBuckRadius = 0.0;
		double m_dEBuckLength = 0.0;

		int m_nReferRebar_modelId;//BPEntityId(modelId,entityId)复制母本的ID,entityId)
		int m_nReferRebar_entityId;

		//端头错位
		int m_eBendMissType = 0;
	private:
		CREATE(TbdpHoopRebar);

	};
	EXTENSION(TbdpHoopRebar);
}