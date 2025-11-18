#pragma once
/** @class
 *  @brief   钢筋父类
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/9/11
 *  ------------------------------------------------------------
 *  @note:  -
 */

#define Property_RebarName				   "RebarName"			// 名称
#define Property_Prefix					   "Prefix"				// 前缀
#define Property_RebarType				   "RebarType"			// 钢筋类型
#define Property_RebarBody				   "RebarBody"			// 钢筋部位
#define Property_RebarGrade				   "RebarGrade"			// 钢筋等级
#define Property_Diameter				   "Diameter"			// 直径
#define Property_RebarBucking			   "RebarBucking"		// 弯折半径
#define Property_Color					   "Color"				// 颜色
#define Property_UnitWeight				   "UnitWeight"			// 单位重

#define Property_ConnectionType			   "ConnectionType"		// 连接方式
#define Property_SegmentLength			   "SegmentLength"		// 分段长度
#define Property_AcrossCuttingLength	   "AcrossCuttingLength"// 分段打断长度
#define Property_RebarID				   "ID"					// id
#define Property_Order					   "Order"				// 钢筋编号
#define Property_ShowType				   "ShowType"			// 二三维显示

namespace Tbdp
{

	enum RebarType
	{
		Single = 0,
		Group,
	};

	//定义智能指针、引用等
	class TbdpRebar;
	typedef TbdpRebar const& TbdpRebarCR;
	typedef TbdpRebar& TbdpRebarR;
	typedef TbdpRebar* TbdpRebarP;
	typedef RefCountedPtr<TbdpRebar> TbdpRebarPtr;

	class __declspec(dllexport)TbdpRebar : public  TbdpSchemaDefinition::TbdpBaseObject
	{
		DefineSuper(BPGraphicElement)
	public:
		TbdpRebar();
		~TbdpRebar();

		virtual Utf8String	 _getSchemaName() const override { return PBM_SCHEMA_Rebar; };
		virtual Utf8String	 _getClassName() const override { return PBM_CLASS_Rebar; };

		
		//写数据
		virtual ::p3d::P3DStatus _copyToData(BIMBase::Core::BPDataR instance, BIMBase::Core::BPProject& project) const override;
		//读数据
		virtual ::p3d::P3DStatus _initFromData(BIMBase::Core::BPDataCR	instance) override;
		//创建几何造型
		//virtual BIMBase::Core::BPGraphicsPtr _createPhysicalGraphics(BIMBase::Core::BPProjectR project, BIMBase::PModelIdCR modelId, bool bIsDynamics) override;
		

	public:
		// 基础属性
		wstring m_strRebarName;			// 名称
		wstring m_strPrefix;			// 前缀
		int m_eRebarType;				// 钢筋类型
		wstring m_strRebarBody;			// 钢筋部位
		int m_eRebarGrade;				// 钢筋等级
		double m_dDiameter = 20;		// 直径
		double m_dRebarBucking = 12;	// 弯折半径
		BIMBase::BPColorDef m_nColor;	// 颜色
		double m_dUnitWeight;			// 单位重

		// 钢筋连接
		int m_eConnectionType;			// 连接方式
		double m_dSegmentLength;		// 分段长度
		double m_dAcrossCuttingLength;	// 分段打断长度

		int m_nID = 0;					// id
		wstring m_strOrder = L"";       // 钢筋编号
		int m_eShowType = 0;			// 二三维显示
	//private:
		//CREATE(TbdpRebar);
	};
	//EXTENSION(TbdpRebar);


	// 颜色转换-点转颜色
	BIMBase::BPColorDef Color_PointToColor(GePoint3d ptColor);

	// 颜色转换-颜色转点
	GePoint3d Color_ColorToPoint(BIMBase::BPColorDef Color);
}