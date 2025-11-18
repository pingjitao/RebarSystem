#pragma once
#include "pch.h"
// 定义数据结构
/*      steelbarBasic.xml对应的结构体数据         */
//钢筋等级
struct SteelBarGrade {
    int num;
    std::string grade;
    int minDiameter;
    int maxDiameter;
    std::string application;
};
//混凝土强度等级
struct ConcreteStrength {                                                                                                                                                              
    int num;
    std::string grade;
    std::string remark;
    
};
//抗震等级
struct SeismicLevel {
    int num;
    std::string level;
};
//环境等级
struct EnvironmentLevel {
    int num;
    std::string level;
    std::string condition;
};
/*      steelbarBasic.xml对应的结构体数据         */


/*      steelBarStandards.xml对应的结构体数据         */
// 一、标准列表
struct Standard
{
    std::string  standardNum;   // 标准编号，例如 "22G101-1"
    std::string  standardName;  // 标准名称
    std::string  remark;        // 备注（建筑标准/公路行业标准等）
};

// 二、锚固/搭接长度表
struct AnchorRow
{
    int         num;                    // 行号
    std::string  seismicLevel;           // 抗震等级：一级/二级/三级/四级
    std::string  steelbargrade;          // 钢筋等级：HPB300、HRB400……
    std::string  concreteStrengthGrade;  // 混凝土强度等级：C25、C30……
    std::string  areaPercentage;         // 配筋率：0.25 / 0.5 / 1.0（搭接长度节点）
    std::string  LaLess25;               // d < 25 时的锚固/搭接长度
    std::string LaOver25;               // d ≥ 25 时的锚固/搭接长度（nan 表示无）
};

// 三、弯折半径表
struct RadiusRow
{
    std::string steelbargrade;   // 钢筋等级
    std::string minRadiusLess25; // d < 25 最小弯折半径
    std::string minRadiusOver25; // d ≥ 25 最小弯折半径
};

// 四、保护层厚度表
struct ProtectiveLayerRow
{
    std::string  environmentalLevel;      // 环境类别：一类/二a/二b/三a/三b/四/五
    std::string  concreteStrengthGrade;   // 混凝土强度等级（可多个）
    std::string  designLife;              // 设计使用年限：50年 / 100年
    int         minProtectiveLayer;      // 最小保护层厚度（mm）
};
/*      steelBarStandards.xml对应的结构体数据         */


// 主数据结构容器
struct SteelbarData 
{
    //steelBarStandards.xml数据部分
    Standard standards;// 标准列表
    std::vector<AnchorRow> anchorLength;// 锚固长度
    std::vector<AnchorRow> spliceLength;// 搭接长度（同结构体复用）
    std::vector<RadiusRow> radius;// 弯折半径
    std::vector<ProtectiveLayerRow> protectiveLayer;// 保护层厚度
};

//钢筋基础数据
struct RebarBasic
{
    //steelbarBasic.xml数据部分
    std::vector<SteelBarGrade> steelBars;
    std::vector<ConcreteStrength> concreteGrades;//混泥土强度等级
    std::vector<SeismicLevel> seismicLevels;//抗震等级
    std::vector<EnvironmentLevel> envLevels;//环境等级
};

//通过抗震等级筛选后的规则标数据
struct SteelbarData_FilterResult
{
    std::vector<AnchorRow> anchorLength;// 锚固长度
    std::vector<AnchorRow> spliceLength;// 搭接长度（同结构体复用）
};

//************************************************钢筋编号规则*****************************************
//编号格式项
struct NumberingFormat
{
    CString Type;//类型
    CString Substance;//内容
    CString EXample;//事例
};
//规则项结构体
struct RebarRuleItem
{
    CString RuleName;//规则名
    BOOL RuleBased = false;//规则策略
    CString PreviewNumberingFormat;//编号格式预览
    vector< NumberingFormat> vecNumberingFormat;//编号格式表
    vector<CString> vecNumSort;//数字排序优先级
    vector<CString> vecLetterSort;//字母排序优先级
    int NumeralOrder;//编号顺序
};

//自适应排序优先级结构
struct SortStrategy
{
    bool bEnableType = true;      // 是否启用类型排序
    bool bEnableDiameter = false;  // 是否启用直径排序
    bool bEnableGrade = false;     // 是否启用等级排序
    bool bEnableLength = false;    // 是否启用长度排序
    int priority1 = 1;            // 1=类型, 2=直径, 3=等级, 4=长度
    int priority2 = 2;
    int priority3 = 3;
    int priority4 = 4;
};


// 主钢筋信息结构体
struct SteelRebarInfo 
{
    CString is2D = L"2D";                  //是否二维
    CString projectNumber = L"j";      // 工程编号
    CString drawingNumber = L"";      // 图纸编号
    CString versionNumber = L"";       // 版本号
    CString rebarPositionCode;  // 钢筋位置编号
    // 尺寸信息
    double singleRebarLength;   // 单钢筋长度(m)
    int rebarQuantity;          // 钢筋数量(根)
    double singleRebarWeight;   // 单根钢筋重量(kg)
    double rebarDiameter;       // 钢筋直径(mm)
    CString rebarSpecification; // 钢筋规格
    double bendDiameter;    // 弯曲直径
    CString rebarLayer =  L"";         // 钢筋层
    CString geometryInfo = L"1950";   // 几何信息（-G 后面的内容）
    double bendAngle = 0;       // 弯折角度
    CString inspectionCode = L"70";  // 检验代码（-C 后面的内容）
};

/**
 * @brief 钢筋数据结构体（MFC CString版本）
 */
struct SteelBar 
{
    CString Order;          // 钢筋编号 ->序号
    BPEntityId entityID;               //ID
    double diameter;     // 直径 ->规格
    int length;       // 长度 ->单根长
    int num;            // 根数
    double totalLength; // 共长 ->总长
    double unitWeight;  // 单位重
    double totalWeight; // 共重 ->总重
    //double bendRadius;  // 弯折半径
    CString grade;      // 等级
    CString name;       // 名称
    //double startBendAngle;    // 起点弯折角度
    //double startBendRadius;   // 起点弯折半径
    //double startStraightLen;  // 起点平直段长度
    //double startEndAngle;     // 起点端头转角
    //double endBendAngle;      // 终点弯折角度
    //double endBendRadius;     // 终点弯折半径
    //double endStraightLen;    // 终点平直段长度
    //double endEndAngle;       // 终点端头转角
    //CString coordinates;      // 坐标

    SteelBar()
        : diameter(0.0), length(0.0), num(0), totalLength(0.0),
        unitWeight(0.0), totalWeight(0.0) {}
};


//****************************************查找钢筋****************************

    // 定义表格数据
struct SeekRebarData
{
    BPEntityId entityId;
    CString order;
    CString position;
    CString grade;
    CString diameter;
};