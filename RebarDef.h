#pragma once
#define DefineSuper(B)  public: typedef B T_Super; 

//Schema
#define PBM_SCHEMA_Rebar_W                           L"TbdpRebar_wMElik"
#define PBM_SCHEMA_Rebar                              "TbdpRebar_wMElik"

#define PBM_CLASS_Rebar_W                            L"TbdpRebar"
#define PBM_CLASS_Rebar                               "TbdpRebar"

#define PBM_CLASS_LineRebar_W                        L"TbdpLineRebar"
#define PBM_CLASS_LineRebar                           "TbdpLineRebar"

#define PBM_CLASS_HoopRein_W                         L"TbdpHoopRebar"
#define PBM_CLASS_HoopRein                            "TbdpHoopRebar"

#define PBM_CLASS_PointRebar_W                       L"TbdpPointRebar"
#define PBM_CLASS_PointRebar                          "TbdpPointRebar"

#define PBM_CLASS_ReinforcementBody_W                L"ATDReinforcementBody"
#define PBM_CLASS_ReinforcementBody                   "ATDReinforcementBody"

#define PBM_CLASS_ReinforcementFace_W                L"TbdpRebarFace"
#define PBM_CLASS_ReinforcementFace                   "TbdpRebarFace"


//自定义构件
#define CREATE(_name_)\
    public:\
    static _name_##P create(){ return new _name_(); }\
    static _name_##P create(BIMBase::Core::BPDataCR data)\
{\
    _name_##P pElement = new _name_(); \
    if(SUCCESS==pElement->initFromData(data)) return pElement; \
    return NULL;\
};

#define EXTENSION(_name_)\
class _name_##Extension : public IBPObjectExtension\
{\
protected:\
    virtual IBPObjectPtr        _getBPObject() override\
			    {\
    return _name_::create(); \
			    } \
    virtual IBPObjectPtr        _getBPObject(BIMBase::Core::BPDataCR instance) override\
			    {\
    return _name_::create(instance); \
			    }\
};