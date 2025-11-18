#pragma once
/** @class
 *  @brief   点筋的移动、复制、旋转
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/8/20
 *  ------------------------------------------------------------
 *  @note:  -
 */

#include"pch.h"
#include "TbdpPointRebar.h"
#include "PBBimTools/PBBimToolsAPI.h" //工具类的所有头文件


class ToolPointRebarMove :public IToolMove//移动
{
public:
    //选中需要移动的构件后响应
    virtual void ElementsSelected(vector<BPEntityPtr>& refps) override;
    //如果返回false则会调用自定义Dynamic函数，调自定义函数时最好不要是计算密集型操作
    virtual bool CacheDynamic() override { return false; }
    //动态移动物体时响应函数，需要CacheDynamic为false时函数启动
    virtual void Dynamic(std::vector<BPEntityPtr> const& refps, GeTransformCR transform, BPRedrawEntitys& redrawElems) override;
    //移动完构件点击布置时响应函数
    virtual void Move(std::vector<BPEntityPtr> const& refps, GeTransformCR transform) override;
};

class ToolPointRebarCopy :public IToolCopy//复制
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

//旋转
class ToolPointRebarRotate : public IToolRotate
{
public:
    //选中需要旋转的构件后响应
    virtual void ElementsSelected(std::vector<::BIMBase::Core::BPEntityPtr>& refps) override;
    //如果返回false则会调用自定义Dynamic函数，调自定义函数时最好不要是计算密集型操作
    virtual void Dynamic(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform, ::BIMBase::Core::BPRedrawEntitys& redrawEntitys) override;
    //动态旋转物体时响应函数，需要CacheDynamic为false时函数启动
    virtual void Rotate(std::vector<::BIMBase::Core::BPEntityPtr> const& refps, p3d::GeTransformCR transform) override;
    //旋转完构件点击布置时响应函数
    virtual bool CacheDynamic() { return false; };
};