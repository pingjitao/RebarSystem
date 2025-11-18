#pragma once
/*
* c#调用接口；钢筋类
* 所有工程(默认为当前工程)
*
*/
#pragma pack(push, 1) // 1字节对齐，避免内存填充差异


struct  BPEntityID
{
    int ModelSpace;
    int GraphicId;
};

struct ReinGroup_Data
{
    // 基本信息
    CString ClassName = L"";
    CString GroupName = L"";
    CString Prefix = L"";
    int ReinType = 0;
    CString ReinBody = L"";
    int ReinGrade = 0;
    double Radius = 0;
    double ReinBucking = 0;

    // 颜色字段单独定义
    int Color_R = 0;
    int Color_G = 0;
    int Color_B = 0;

    double StartOffset = 0;
    double EndOffset = 0;
    double FaceOffset = 0;
    double FaceOutOffset = 0;

    int CreateType = 0;
    int ReinNum = 0;
    double GEOffset = 0;
    CString GroupOffset = L"";

    double LayerAngle = 0;
    int LayerNum = 0;
    double LayerOffset = 0;
    CString LayerGroupOffset = L"";
    int LayerType = 0;

    int SAngleType = 0;
    double SAngle = 0;
    double SBuckRadius = 0;
    double SBuckLength = 0;
    double SLineLength = 0;
    double SBendRoatAngle = 0;

    int EAngleType = 0;
    double EAngle = 0;
    double EBuckRadius = 0;
    double EBuckLength = 0;
    double ELineLength = 0;
    double EBendRoatAngle = 0;

    int BendMissType = 0;

    // 实体ID字段
    BPEntityID BodyID;
    BPEntityID FaceID;
    BPEntityID ReferReinID;

    // 钢筋数组
    std::vector<BPEntityID> vecRebar;

    // 标志位
    bool bHaveRefer;
    bool bIsGradual;
};


struct Point3D
{
    double x;
    double y;
    double z;
};

struct bpEntityId
{
    int modelId;
    int entityId;
};
#pragma pack(pop)
/**
@brief 面偏移剖切创建,有缺陷，待查
@param[in] ptrEntity：拾取的曲线框
*/
extern "C" __declspec(dllexport) bool _API_ToCnet_FaceOffsetCuttingCreation(double dOffset);

/**
@brief 三点剖切创建
@param[in] ReinBody：需要三点剖切的实体
@param[in] vecPts： 三点剖切的三个点
@param[in] cpunt： 点的数量
@param[in] modelId： 模型Id
@param[out]:const char* json字符串

*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateFaceBy3Pt( int ReinBodyId, Point3D point1, Point3D point2, Point3D point3, int ModelId);
/**
@brief 创建单根直筋
@param[in] reinFaceId 配筋面ID
@param[in] ptStart,ptEnd： 钢筋起点和终点
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateRein(int reinFaceId, Point3D ptStart, Point3D  ptEnd, int modelId);

/**
@brief 创建线排布钢筋组（固定间距）
@param[in] reinFace： 承载钢筋的配筋面Id
@param[in] rein： 作为偏移基准的参考钢筋Id
@param[in] ptStart,ptEnd： 钢筋排布的起点和终点
@param[in] dFaceOffset： 平面内偏移
@param[in] dOffsetDis： 偏移间距
@param[in] dStartOffset： 起点保护层
@param[in] dEndtOffset： 终点保护层
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateLayoutRebarGroup2PlaneByFixOffset(int reinFaceId, int reinId,
    Point3D Start, Point3D End, double dFaceOffset, double dOffsetDis, double dStartOffset, double dEndtOffset, int modelId);

/**
@brief 创建线排布钢筋组（钢筋数量）
@param[in] reinFaceId： 承载钢筋的配筋面Id
@param[in] reinId： 作为偏移基准的参考钢筋Id
@param[in] ptStart,ptEnd： 钢筋排布的起点和终点
@param[in] dFaceOffset： 平面内偏移
@param[in] nReinNum： 钢筋数量
@param[in] dStartOffset： 起点保护层
@param[in] dEndtOffset： 终点保护层
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateLayoutRebarGroup2PlaneByReinNum(int reinFaceId, int reinId,
    Point3D Start, Point3D End, double dFaceOffset, int nReinNum, double dStartOffset, double dEndtOffset, int modelId);

/**
@brief 创建线排布钢筋组（精确间距）
@param[in] reinFace： 承载钢筋的配筋面Id
@param[in] rein： 作为偏移基准的参考钢筋Id
@param[in] ptStart,ptEnd： 钢筋排布的起点和终点
@param[in] dFaceOffset： 平面内偏移
@param[in] dOffsetDis： 偏移间距
@param[in] nReinNum： 钢筋数量
@param[in] dStartOffset： 起点保护层
@param[in] dEndtOffset： 终点保护层
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateLayoutRebarGroup2PlaneByPreciseOffset(int reinFaceId, int reinId,Point3D Start, Point3D End,
	double dFaceOffset,double dOffsetDis,int  nReinNum, double dStartOffset, double dEndtOffset, int modelId);

/**
@brief 创建单根箍筋
@param[in] reinFaceId 配筋面ID
@param[in] modelId 模型空间Id
@param[in] pointvec 箍筋点集
@param[in] count 箍筋点集数量
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateHoopRebar(int reinFaceId,Point3D * pointvec, int count, int modelId);

/**
@brief 创建线排布箍筋筋组（固定间距）
@param[in] reinFace： 承载钢筋的配筋面Id
@param[in] rein： 作为偏移基准的参考钢筋Id
@param[in] ptStart,ptEnd： 箍筋排布的起点和终点
@param[in] dFaceOffset： 平面内偏移
@param[in] dOffsetDis： 偏移间距
@param[in] dStartOffset： 起点保护层
@param[in] dEndtOffset： 终点保护层
@param[in] modelId： 模型空间Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreatreHoopGroupByOffset(int reinFaceId, int reinId, Point3D ptStart, Point3D ptEnd,
    double dFaceOffset, double dOffsetDis, double dStartOffset, int modelId);

/**
@brief 创建线排布箍筋筋组（确定钢筋数量）
@param[in] reinFace： 承载钢筋的配筋面Id
@param[in] rein： 作为偏移基准的参考钢筋Id
@param[in] ptStart,ptEnd： 箍筋排布的起点和终点
@param[in] dFaceOffset： 平面内偏移
@param[in] nReinNum： 钢筋数量
@param[in] dStartOffset： 起点保护层
@param[in] dEndtOffset： 终点保护层
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreatreHoopGroupByReinNum( int reinFaceId, int reinId,
    Point3D ptStart, Point3D ptEnd, double dFaceOffset, int nReinNum, int modelId);

/**
@brief 创建线排布箍筋筋组（精确间距）
@param[in] reinFace： 承载钢筋的配筋面Id
@param[in] rein： 作为偏移基准的参考钢筋Id
@param[in] ptStart,ptEnd： 箍筋排布的起点和终点
@param[in] dFaceOffset： 平面内偏移
@param[in] dOffsetDis： 偏移距离
@param[in] nReinNum： 钢筋数量
@param[in] dStartOffset： 起点保护层
@param[in] dEndtOffset： 终点保护层
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreatreHoopGroupByGroupOffset(int reinFaceId, int reinId,Point3D Start, Point3D End,
    double dFaceOffset, double dOffsetDis, int nReinNum, int modelId);

/**
@brief 创建线排布箍筋筋组（渐变箍筋组）
@param[in] reinFaceId： 承载钢筋的配筋面Id
@param[in] EntBodyPtrId： 实体Id
@param[in] rein： 作为偏移基准的参考钢筋
@param[in] dFaceOffset： 平面内偏移
@param[in] dOffsetDis： 偏移距离
@param[in] dStartOffset： 起点保护层
@param[in] dEndtOffset： 终点保护层
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreatreGradualHoopGroup(int EntBodyPtrId, int reinFaceId,
    double dFaceOffset, double dStartOffset, double dOffsetDis, int modelId);

/**
@brief 创建单钢筋
@param[in] pointvec 箍筋点集
@param[in] count 点集数量
@param[out]:const char* json字符串

*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreatePointRebar(Point3D * pointvec, int count, int ModelId);

/**
@brief 创建点筋点排布（自由绘制点）
@param[in] pointvec： 自由点集
@param[in] EntBodyPtrId： 参考钢筋Id
@param[in] count 点集数量
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateFreePoint(int  EntBodyPtrId, Point3D * pointvec, int count, int modelId);
/**
@brief 创建点筋排布（线性阵列）
@param[in] EntBodyPtrId： 参考钢筋Id
@param[in] Start：排列起点
@param[in] End： 排列终点
@param[in] eCreateType： 创建方式（0:固定间距；1:固定数量；2:间距*数量；当为前两种布置方式时，对应参数置为0）
@param[in] dOffset： 偏移距离
@param[in] nReinNum： 钢筋数量
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateLineArray(Point3D Start, Point3D End, int  EntBodyPtrId,
    int eCreateType, double dOffset, int nReinNum, int modelId);
/**
@brief 创建点筋点排布（环形阵列）
@param[in] circenter： 环形圆心
@param[in] normal： 法向
@param[in] rad： 半径
@param[in] EntBodyPtr： 参考钢筋
@param[in] nReinNum： 钢筋数量
@param[in] modelId： 模型Id
@param[out]:const char* json字符串
*/
extern "C" __declspec(dllexport)const char* _API_ToCnet_CreateLoopArray(Point3D circenter, Point3D normal,double rad, int cirId, int EntBodyPtrId, int nReinNum, int modelId);
/**
@brief 	钢筋二三维切换查看
@param[in] EntPtr： 钢筋实体
*/
extern "C" __declspec(dllexport)bool _API_ToCnet_Show2D_or_3D();
// 释放堆空间
extern "C" __declspec(dllexport) void FreeJsonBuffer(const char* ptr);
