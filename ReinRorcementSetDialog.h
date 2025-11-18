#pragma once

/** @class
 *  @brief   配筋设置
 *  @author  安泰得
 *  ------------------------------------------------------------
 *  版本历史       注释                       日期
 *  ------------------------------------------------------------
 *  @version v1.0  初始版本              2025/8/1
 *  ------------------------------------------------------------
 *  @note:  -
 */

 // ReinRorcementSetDialog 对话框（配筋设置）
#include "resource.h"
#include "afxdialogex.h"
#include "Data.h"
#include <msxml6.h>
#include <comutil.h>
#pragma comment(lib, "msxml6.lib")
#pragma comment(lib, "comsuppw.lib")
#include "ReinForcementSetAll.h"
#include "ReinForcementSetComBody.h"

class ReinForcementSetAll;
class ReinForcementSetComBody;

class ReinRorcementSetDialog : public CDialogEx
{
    DECLARE_DYNAMIC(ReinRorcementSetDialog)

public:
    ReinRorcementSetDialog(CWnd* pParent = nullptr);   // 标准构造函数
    virtual ~ReinRorcementSetDialog();
    //CReinListCtrl m_listCtrl;
    ReinForcementSetAll* m_setAll;
    ReinForcementSetComBody* m_setCombody;
    //配筋设置标准集
    vector<SteelbarData> m_vecSteelbarData;
    //钢筋基础数据
    RebarBasic m_SteelbarData;
    //活动规则
    SteelbarData m_ActiveSteelbarData;
    //基础结构体数据XML文件读取
    void ParseSteelbarXML(const std::wstring& filePath);
    //标准列表结构体数据XML文件读取
    void ParseSteelbarXML_standard(const std::wstring& filePath);
    //根据抗震等级筛选标准数据(参数 FilterText - 筛选的抗震等级)
    SteelbarData_FilterResult ParseSteelbarToKZ_FilterResult(CString FilterText);
    //基础结构体数据XML文件生成
    bool GenerateSteelbarXML(const RebarBasic& data, const std::wstring& filePath);
    //初始化数据
    void LoadData();
    //创建/(生成)xml表
    bool createXMLTable(const SteelbarData xmlData, const std::wstring& filePath = L"");
    //根据其他数据获取保护层最小厚度(参数1：环境等级，参数2：强度等级，参数三：设计年限）
    int getMinProtectiveLayerToOtherData(CString EnvironmentalLevel, CString qdLevel, CString designLife);
    //返回标准编号
    CString GetProtectiveLayer();

    //返回锚固段长度
    CString GetStandardNumber();
    //返回环境等级
    CString GetEnvLevels();
    //返回抗震等级
    CString GetSeismicLevels();
    //返回混泥土强度
    CString GetConcreteGrades();

    string GetAnchorLength(
        const std::string seismicLevel,
        const std::string steelBarGrade,
        const std::string concreteStrength,
        double diameterD);
    //返回搭接长度
    string GetSpliceLength(
        const std::string seismicLevel,
        const std::string steelBarGrade,
        const std::string concreteStrength,
        const std::string areaPercentage,
        double diameterD);
    //返回弯折半径
    double GetRadius(const std::string steelbargrade, double diameterD);

    double SafeConvertStringToDouble(const std::string& str);
    //返回标准集
    vector<SteelbarData> GetVecSteelbarData();
    //设置活动规则
    void SetActiveSteelbarData(string activeSteelbarDataName);

public:
    static ReinRorcementSetDialog* ReinRorcement;
    //单例模式
    static ReinRorcementSetDialog* getInstance();


    // 对话框数据
#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_DIALOG_REIN_FOR_SET };
#endif

protected:

    CStatic m_wndContainer;  // 容器Static控件
    virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

    DECLARE_MESSAGE_MAP()
public:
    virtual BOOL OnInitDialog();
    afx_msg void OnBnClickedButton1ReinForSet();
    afx_msg void OnBnClickedButton2ReinForSet();

    afx_msg void OnBnClickedButton3ReinForSet();
};
