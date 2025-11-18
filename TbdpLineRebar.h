#pragma once
/** @class
 *  @brief   直筋
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2024/11/15
 *  ------------------------------------------------------------
 *  @note:  -
 */
namespace Tbdp
{
	//定义智能指针、引用等
	class TbdpLineRebar;
	typedef TbdpLineRebar const& TbdpLineRebarCR;
	typedef TbdpLineRebar& TbdpLineRebarR;
	typedef TbdpLineRebar* TbdpLineRebarP;
	typedef RefCountedPtr<TbdpLineRebar> TbdpLineRebarPtr;

	class __declspec(dllexport)TbdpLineRebar : public Tbdp::TbdpRebar
	{
		DefineSuper(TbdpRebar)
	public:
		TbdpLineRebar();
		~TbdpLineRebar();

		virtual Utf8String	 _getSchemaName() const override { return PBM_SCHEMA_Rebar; };
		virtual Utf8String	 _getClassName() const override { return PBM_CLASS_LineRebar; };

		//写数据
		virtual ::p3d::P3DStatus _copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const override;
		//读数据
		virtual ::p3d::P3DStatus _initFromData(BIMBase::Core::BPDataCR	instance) override;
		//创建几何造型
		virtual BIMBase::Core::BPGraphicsPtr _createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics) override;

	public:
		GePoint3d m_ptStart;
		GePoint3d m_ptEnd;

		double m_dStartOffset;
		double m_dEndOffset;
		double m_dFaceOutOffset;

		int  m_nFaceID;

		//Start
		int m_nSAngleType = 0;
		double m_dSAngle = 0.0;				// 弯折角度
		double m_dSBuckRadius = 0.0;		// 弯折半径
		double m_dSBuckLength = 0.0;		// 弯折长度
		double m_dSBendRoatAngle = 0.0;		// 端头转角

		//End
		int m_nEAngleType = 0;
		double m_dEAngle = 0.0;
		double m_dEBuckRadius = 0.0;
		double m_dEBuckLength = 0.0;
		double m_dEBendRoatAngle = 0.0;

		int m_nReferRebar_modelId;			// BPEntityId(modelId,entityId)复制母本的ID,entityId)
		int m_nReferRebar_entityId;
	private:
		CREATE(TbdpLineRebar);

	};
	EXTENSION(TbdpLineRebar);
}
