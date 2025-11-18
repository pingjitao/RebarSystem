#pragma once
/** @class
 *  @brief   直筋的移动、复制、旋转、夹点
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/8/20
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include"pch.h"
#include "TbdpLineRebar.h"
#include "PBBimTools/IToolMove.h" //移动
#include "PBBimTools/IToolCopy.h" //复制
#include "PBBimTools/IToolRotate.h" //旋转



// 直筋移动 api
void _apiMoveRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform);
// 复制api
void _apiCopyRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform);
// 旋转api
void _apiRotateRebar(std::vector<BPEntityPtr> const& refps, GeTransformCR transform);
// 删除api
void _apiDeleteRebar(std::vector<BPEntityPtr> const& refps);


// 获取变换后的点
inline GePoint3d transform_Point(GePoint3d point, GeTransform trans)
{
    double x = trans.array3d[0][0] * point.x + trans.array3d[0][1] * point.y + trans.array3d[0][2] * point.z + trans.array3d[0][3];
    double y = trans.array3d[1][0] * point.x + trans.array3d[1][1] * point.y + trans.array3d[1][2] * point.z + trans.array3d[1][3];
    double z = trans.array3d[2][0] * point.x + trans.array3d[2][1] * point.y + trans.array3d[2][2] * point.z + trans.array3d[2][3];

    //创建点
    GePoint3d tempPoint = GePoint3d::create(x, y, z);

    return tempPoint;
}


class ToolRebarMove :public IToolMove//移动
{
public:
    ToolRebarMove();
    ~ToolRebarMove();

    //选中需要移动的构件后响应
    virtual void ElementsSelected(vector<BPEntityPtr>& refps) override;
    //如果返回false则会调用自定义Dynamic函数，调自定义函数时最好不要是计算密集型操作
    virtual bool CacheDynamic() override { return true; }
    //动态移动物体时响应函数，需要CacheDynamic为false时函数启动
    virtual void Dynamic(std::vector<BPEntityPtr> const& refps, GeTransformCR transform, BPRedrawEntitys& redrawElems) override;
    //移动完构件点击布置时响应函数
    virtual void Move(std::vector<BPEntityPtr> const& refps, GeTransformCR transform) override;
};

class ToolRebarCopy :public IToolCopy//复制
{
    //选中需要复制的构件后响应
    virtual void ElementsSelected(std::vector<::BIMBase::Core::BPEntityPtr>& refps);
    //如果返回false则会调用自定义Dynamic函数，调自定义函数时最好不要是计算密集型操作
    virtual void Dynamic(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, ::BIMBase::Core::BPRedrawEntitys& redrawEntitys);
    //动态复制物体时响应函数，需要CacheDynamic为false时函数启动
    virtual void Copy(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, unsigned int ncopy);
    //复制完构件点击布置时响应函数
    virtual bool CacheDynamic() { return true; };
};

class RebarDragManipulator : public BPPointDragManipulator//夹点
{
	DefineSuper(BPPointDragManipulator)
public:
    static RebarDragManipulator* Create();

protected:
    //构造
    RebarDragManipulator();
    //析构
	~RebarDragManipulator();

protected:
	//增加夹点控制点
	virtual bool _onCreateControls(::BIMBase::Core::BPEntityCR) override;
	//实现拖拽夹点构件变化效果
	virtual StatusInt _doDragControls(BPEntityR elHandle, BPBaseButtonEventCR ev, bool isDynamics) override;
};

//旋转
class ToolRebarRotate : public IToolRotate
{
public:
    ToolRebarRotate();  
    ~ToolRebarRotate();

public:
    //选中需要旋转的构件后响应
    virtual void ElementsSelected(std::vector<::BIMBase::Core::BPEntityPtr>& refps) override;
    //如果返回false则会调用自定义Dynamic函数，调自定义函数时最好不要是计算密集型操作
    virtual void Dynamic(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, ::BIMBase::Core::BPRedrawEntitys& redrawEntitys) override;
    //动态旋转物体时响应函数，需要CacheDynamic为false时函数启动
    virtual void Rotate(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform) override;
    //旋转完构件点击布置时响应函数
    virtual bool CacheDynamic() { return false; };

private:
    //筛选后的目标实体
    vector<BPEntityPtr> targetEntity;

};

//注册夹点实现类
class RebarDragManipulatorExtension : public ::BIMBase::Data::IBPDragManipulatorExtension
{
protected:
	virtual BPIDragManipulatorP _getIDragManipulator(::BIMBase::Core::BPEntityCR elHandle, ::BIMBase::Core::BPPickDataCP path) override;
};