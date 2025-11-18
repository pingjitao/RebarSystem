// ReinRorcementSetDialog.cpp: 实现文件
//

#include "pch.h"
#include "ReinRorcementSetDialog.h"
#include <atlconv.h>



ReinRorcementSetDialog* ReinRorcementSetDialog::ReinRorcement = nullptr;

//  对话框
IMPLEMENT_DYNAMIC(ReinRorcementSetDialog, CDialogEx)

ReinRorcementSetDialog::ReinRorcementSetDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_REIN_FOR_SET, pParent)
{

}

ReinRorcementSetDialog::~ReinRorcementSetDialog()
{
}

void ReinRorcementSetDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(ReinRorcementSetDialog, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON1_REIN_FOR_SET, &ReinRorcementSetDialog::OnBnClickedButton1ReinForSet)
	ON_BN_CLICKED(IDC_BUTTON2_REIN_FOR_SET, &ReinRorcementSetDialog::OnBnClickedButton2ReinForSet)
    ON_BN_CLICKED(IDC_BUTTON3_REIN_FOR_SET, &ReinRorcementSetDialog::OnBnClickedButton3ReinForSet)
END_MESSAGE_MAP()




BOOL ReinRorcementSetDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    //初始化子界面
// 初始化容器
    m_wndContainer.SubclassDlgItem(IDC_STATIC_REIN_FOR_SET, this);
    m_setAll = new ReinForcementSetAll();
    m_setAll->Create(REIN_FOR_SET_ALL, &m_wndContainer);
    m_setAll->CenterWindow();
    m_setAll->ShowWindow(SW_SHOW);
    m_setCombody = new ReinForcementSetComBody();
    m_setCombody->Create(REIN_FOR_SET_COM_BODY, &m_wndContainer);
    m_setCombody->CenterWindow();
    m_setCombody->ShowWindow(SW_HIDE);
    return TRUE;
}


void ReinRorcementSetDialog::OnBnClickedButton1ReinForSet()
{
	m_setAll->ShowWindow(SW_SHOW);
	m_setCombody->ShowWindow(SW_HIDE);
}


void ReinRorcementSetDialog::OnBnClickedButton2ReinForSet()
{
	m_setAll->ShowWindow(SW_HIDE);
	m_setCombody->ShowWindow(SW_SHOW);
}
// 辅助函数：获取节点文本内容（宽字符串版本）
std::wstring GetNodeTextW(IXMLDOMNode* pParentNode, const wchar_t* childNodeName)
{
    std::wstring result;
    IXMLDOMNode* pChildNode = NULL;

    BSTR bstrNodeName = SysAllocString(childNodeName);
    if (SUCCEEDED(pParentNode->selectSingleNode(bstrNodeName, &pChildNode)) && pChildNode)
    {
        BSTR bstrText = NULL;
        if (SUCCEEDED(pChildNode->get_text(&bstrText)) && bstrText)
        {
            result = bstrText; // 直接赋值，避免编码问题
            SysFreeString(bstrText);
        }
        pChildNode->Release();
    }
    SysFreeString(bstrNodeName);

    return result;
}
// 辅助函数：获取节点文本内容（UTF-8编码）
std::string GetNodeText(IXMLDOMNode* pParentNode, const wchar_t* childNodeName)
{
    // 先获取宽字符串
    std::wstring wideResult = GetNodeTextW(pParentNode, childNodeName);

    if (wideResult.empty()) 
    {
        return "";
    }

    return CW2A(wideResult.c_str());
}

// 解析标准信息
void ParseStandardInfo(IXMLDOMDocument* pXMLDoc, const std::wstring& standardCode, Standard&standard)
{
    // 清空standard对象
    standard.standardNum = "";
    standard.standardName = "";
    standard.remark = "";

    wchar_t query[256];
    swprintf(query, 256, L"//SteelBarStandard/standardList[standardCode='%s']", standardCode.c_str());

    IXMLDOMNodeList* pNodeList = NULL;
    BSTR bstrQuery = SysAllocString(query);
    pXMLDoc->selectNodes(bstrQuery, &pNodeList);
    SysFreeString(bstrQuery);

    if (pNodeList) 
    {
        long length;
        pNodeList->get_length(&length);

        // 只取第一个匹配的标准信息
        if (length > 0) 
        {
            IXMLDOMNode* pNode = NULL;
            pNodeList->get_item(0, &pNode);

            if (pNode) 
            {
                standard.standardNum = GetNodeText(pNode, L"standardCode");
                standard.standardName = GetNodeText(pNode, L"standardName");
                standard.remark = GetNodeText(pNode, L"remark");
                pNode->Release();
            }
        }
        pNodeList->Release();
    }
}
// 解析锚固/搭接行数据（通用函数）
void ParseAnchorRows(IXMLDOMNodeList* pNodeList, std::vector<AnchorRow>& anchorRows, bool isSplice, bool isJtg)
{
    long length;
    pNodeList->get_length(&length);

    for (long i = 0; i < length; i++)
    {
        IXMLDOMNode* pNode = NULL;
        pNodeList->get_item(i, &pNode);

        if (pNode)
        {
            AnchorRow row;

            // 获取num属性
            IXMLDOMElement* pElem = NULL;
            if (SUCCEEDED(pNode->QueryInterface(IID_IXMLDOMElement, (void**)&pElem)))
            {
                VARIANT varValue;
                VariantInit(&varValue);

                if (SUCCEEDED(pElem->getAttribute(L"num", &varValue)))
                {
                    if (varValue.vt == VT_BSTR)
                    {
                        row.num = _wtoi(varValue.bstrVal);
                    }
                    VariantClear(&varValue);
                }
                pElem->Release();
            }

            // 获取子节点值
            if (!isJtg)
            {
                row.seismicLevel = GetNodeText(pNode, L"seismicLevel");
            }
            else
            {
                row.seismicLevel = "";
            }
            row.steelbargrade = GetNodeText(pNode, L"steelbargrade");
            row.concreteStrengthGrade = GetNodeText(pNode, L"concreteStrengthGrade");

            if (isSplice)
            {
                row.areaPercentage = GetNodeText(pNode, L"areaPercentage");
            }
            else
            {
                row.areaPercentage = ""; // 锚固长度没有配筋率
            }

            // 根据不同的字段名获取长度值

            row.LaLess25 = GetNodeText(pNode, L"anchorageLengthLaLess");
            row.LaOver25 = GetNodeText(pNode, L"anchorageLengthLaOver");


            // 处理nan值

            // 处理nan值
            if (row.LaLess25 == "nan")
            {
                row.LaLess25 = "nan";
            }
            if (row.LaOver25 == "nan")
            {
                row.LaOver25 = "nan";
            }

            anchorRows.push_back(row);
            pNode->Release();
        }
    }
}

// 解析锚固长度（根据标准类型）
void ParseAnchorageLengthByStandard(IXMLDOMDocument* pXMLDoc, const std::wstring& standardType, std::vector<AnchorRow>& anchorLength,bool isJtg)
{
    anchorLength.clear();

    wchar_t query[256];
    swprintf(query, 256, L"//anchorageLength[@steelBarStandards='%s']/anchorageLengthList", standardType.c_str());

    IXMLDOMNodeList* pNodeList = NULL;
    BSTR bstrQuery = SysAllocString(query);
    pXMLDoc->selectNodes(bstrQuery, &pNodeList);
    SysFreeString(bstrQuery);

    if (pNodeList) 
    {
        ParseAnchorRows(pNodeList, anchorLength, false, isJtg); // false表示不是搭接长度
        pNodeList->Release();
    }
}

// 解析搭接长度（根据标准类型）
void ParseSpliceLengthByStandard(IXMLDOMDocument* pXMLDoc, const std::wstring& standardType, std::vector<AnchorRow>& spliceLength)
{
    spliceLength.clear();

    wchar_t query[256];
    swprintf(query, 256, L"//anchorageLengthLa[@steelBarStandards='%s']/anchorageLengthLaList", standardType.c_str());

    IXMLDOMNodeList* pNodeList = NULL;
    BSTR bstrQuery = SysAllocString(query);
    pXMLDoc->selectNodes(bstrQuery, &pNodeList);
    SysFreeString(bstrQuery);

    if (pNodeList) 
    {
        ParseAnchorRows(pNodeList, spliceLength, true ,false); // true表示是搭接长度
        pNodeList->Release();
    }
}
// 解析保护层厚度行数据
void ParseProtectiveLayerRows(IXMLDOMNodeList* pNodeList, std::vector<ProtectiveLayerRow>& protectiveLayer)
{
    long length;
    pNodeList->get_length(&length);

    for (long i = 0; i < length; i++) {
        IXMLDOMNode* pNode = NULL;
        pNodeList->get_item(i, &pNode);

        if (pNode) 
        {
            ProtectiveLayerRow row;

            row.environmentalLevel = GetNodeText(pNode, L"environmentalLevel");
            row.concreteStrengthGrade = GetNodeText(pNode, L"concreteStrengthGrade");
            row.designLife = GetNodeText(pNode, L"designLife");

            std::string minLayerStr = GetNodeText(pNode, L"minProtectiveLayer");
            row.minProtectiveLayer = atoi(minLayerStr.c_str());

            protectiveLayer.push_back(row);
            pNode->Release();
        }
    }
}
// 解析弯折半径行数据
void ParseRadiusRows(IXMLDOMNodeList* pNodeList, std::vector<RadiusRow>& radius)
{
    long length;
    pNodeList->get_length(&length);

    for (long i = 0; i < length; i++) {
        IXMLDOMNode* pNode = NULL;
        pNodeList->get_item(i, &pNode);

        if (pNode) {
            RadiusRow row;

            row.steelbargrade = GetNodeText(pNode, L"steelbargrade");
            row.minRadiusLess25 = GetNodeText(pNode, L"minRadiusLess");
            row.minRadiusOver25 = GetNodeText(pNode, L"minRadiusOver");

            radius.push_back(row);
            pNode->Release();
        }
    }
}
// 解析弯折半径（根据标准类型）
void ParseRadiusByStandard(IXMLDOMDocument* pXMLDoc, const std::wstring& standardType, std::vector<RadiusRow>& radius)
{
    radius.clear();

    wchar_t query[256];
    swprintf(query, 256, L"//radius[@steelBarStandards='%s']/radiusList", standardType.c_str());

    IXMLDOMNodeList* pNodeList = NULL;
    BSTR bstrQuery = SysAllocString(query);
    pXMLDoc->selectNodes(bstrQuery, &pNodeList);
    SysFreeString(bstrQuery);

    if (pNodeList) {
        ParseRadiusRows(pNodeList, radius);
        pNodeList->Release();
    }
}

// 解析保护层厚度（根据标准类型）
void ParseProtectiveLayerByStandard(IXMLDOMDocument* pXMLDoc, const std::wstring& standardType, std::vector<ProtectiveLayerRow>& protectiveLayer)
{
    protectiveLayer.clear();

    wchar_t query[256];
    swprintf(query, 256, L"//protectiveLayer[@steelBarStandards='%s']/protectiveLayerList", standardType.c_str());

    IXMLDOMNodeList* pNodeList = NULL;
    BSTR bstrQuery = SysAllocString(query);
    pXMLDoc->selectNodes(bstrQuery, &pNodeList);
    SysFreeString(bstrQuery);

    if (pNodeList) 
    {
        ParseProtectiveLayerRows(pNodeList, protectiveLayer);
        pNodeList->Release();
    }
}


// 解析22G101-1标准
bool ParseStandard22G101_1(IXMLDOMDocument* pXMLDoc, SteelbarData& steelbarData)
{
    // 1. 解析标准信息
    ParseStandardInfo(pXMLDoc, L"22G101-1", steelbarData.standards);

    // 2. 解析锚固长度（22G101-1标准）
    ParseAnchorageLengthByStandard(pXMLDoc, L"22G101-1_锚固段长度标准", steelbarData.anchorLength,false);

    // 3. 解析搭接长度（22G101-1标准）
    ParseSpliceLengthByStandard(pXMLDoc, L"22G101-1_搭接长度", steelbarData.spliceLength);

    // 4. 解析弯折半径（22G101-1标准）
    ParseRadiusByStandard(pXMLDoc, L"22G101-1_弯折半径", steelbarData.radius);

    // 5. 解析保护层厚度（22G101-1标准）
    ParseProtectiveLayerByStandard(pXMLDoc, L"22G101-1_保护层厚度", steelbarData.protectiveLayer);

    return true;
}

// 解析JTG 3362-2018标准
bool ParseStandardJTG3362_2018(IXMLDOMDocument* pXMLDoc, SteelbarData& steelbarData)
{
    // 1. 解析标准信息
    ParseStandardInfo(pXMLDoc, L"JTG 3362-2018", steelbarData.standards);

    // 2. 解析锚固长度（JTG 3362-2018标准）
    ParseAnchorageLengthByStandard(pXMLDoc, L"JTG 3362-2018_锚固段长度", steelbarData.anchorLength ,true);

    // 3. 解析搭接长度（JTG 3362-2018标准）
    ParseSpliceLengthByStandard(pXMLDoc, L"JTG 3362-2018_搭接长度", steelbarData.spliceLength);

    // 4. 解析弯折半径（JTG 3362-2018标准）
    ParseRadiusByStandard(pXMLDoc, L"JTG 3362-2018_弯折半径", steelbarData.radius);

    // 5. 解析保护层厚度（JTG 3362-2018标准）
    ParseProtectiveLayerByStandard(pXMLDoc, L"JTG 3362-2018_保护层厚度", steelbarData.protectiveLayer);

    return true;
}


// 解析steelBarStandards.xml文件
void ReinRorcementSetDialog::ParseSteelbarXML_standard(const std::wstring& filePath)
{
    CoInitialize(NULL);

    IXMLDOMDocument* pXMLDoc = NULL;
    HRESULT hr = CoCreateInstance(CLSID_DOMDocument60, NULL, CLSCTX_INPROC_SERVER, IID_IXMLDOMDocument, (void**)&pXMLDoc);
    if (FAILED(hr)) {
        std::cerr << "创建XML文档对象失败" << std::endl;
        CoUninitialize();
        return;
    }

    pXMLDoc->put_async(VARIANT_FALSE);

    VARIANT_BOOL isSuccessful;
    VARIANT fileVar;
    VariantInit(&fileVar);
    V_VT(&fileVar) = VT_BSTR;
    V_BSTR(&fileVar) = SysAllocString(filePath.c_str());

    hr = pXMLDoc->load(fileVar, &isSuccessful);
    VariantClear(&fileVar);

    if (FAILED(hr) || isSuccessful != VARIANT_TRUE) {
        std::cerr << "XML文件加载失败" << std::endl;
        pXMLDoc->Release();
        CoUninitialize();
        return;
    }

    IXMLDOMElement* pRootElem = NULL;
    pXMLDoc->get_documentElement(&pRootElem);
    if (!pRootElem) {
        std::cerr << "获取根节点失败" << std::endl;
        pXMLDoc->Release();
        CoUninitialize();
        return;
    }

    // 清空现有数据
    m_vecSteelbarData.clear();

    // 解析22G101-1标准
    SteelbarData data22G101_1;
    if (ParseStandard22G101_1(pXMLDoc, data22G101_1)) {
        m_vecSteelbarData.push_back(data22G101_1);
    }

    // 解析JTG 3362-2018标准
    SteelbarData dataJTG3362_2018;
    if (ParseStandardJTG3362_2018(pXMLDoc, dataJTG3362_2018)) {
        m_vecSteelbarData.push_back(dataJTG3362_2018);
    }

    pRootElem->Release();
    pXMLDoc->Release();
    CoUninitialize();
}


//根据抗震等级筛选标准数据
SteelbarData_FilterResult ReinRorcementSetDialog::ParseSteelbarToKZ_FilterResult(CString FilterText)
{
    //创建结构体
    SteelbarData_FilterResult result;
    //先判断容器值是否为空
    if (this->m_vecSteelbarData[0].anchorLength.empty())
    {
        AfxMessageBox(L"请先赋值后再筛选！");
        return {};
    }
    //根据FilterText词去筛选（遍历锚固长度和搭接长度）
    //锚固长度
    for (auto it : this->m_vecSteelbarData[0].anchorLength)
    {
        //判断抗震等级
        if (it.seismicLevel.c_str() == FilterText)
        {
            //判断范围是否为空
            if (it.LaLess25 == "nan")
            {
                //修改值
                it.LaLess25 = "-";
            }
            else if(it.LaOver25 == "nan")
            {
                //修改值
                it.LaOver25 = "-";
            }
            //塞值
            result.anchorLength.push_back(it);
        }
        else if(it.seismicLevel.find(CT2A(FilterText)) != std::string::npos) //抗震等级：第一、第二时
        {
            //修改抗震等级
            it.seismicLevel = CT2A(FilterText);
            //判断范围是否为空
            if (it.LaLess25 == "nan")
            {
                //修改值
                it.LaLess25 = "-";
            }
            else if (it.LaOver25 == "nan")
            {
                //修改值
                it.LaOver25 = "-";
            }
            //塞值
            result.anchorLength.push_back(it);
        }
    }
    //搭接长度
    for (auto it : this->m_vecSteelbarData[0].spliceLength)
    {
        //判断抗震等级
        if (it.seismicLevel.c_str() == FilterText)
        {
            //判断范围是否为空
            if (it.LaLess25 == "nan")
            {
                //修改值
                it.LaLess25 = "-";
            }
            else if (it.LaOver25 == "nan")
            {
                //修改值
                it.LaOver25 = "-";
            }
            //塞值
            result.spliceLength.push_back(it);
        }
        else if (it.seismicLevel.find(CT2A(FilterText)) != std::string::npos) //抗震等级：第一、第二时
        {
            //修改抗震等级
            it.seismicLevel = CT2A(FilterText);
            //判断范围是否为空
            if (it.LaLess25 == "nan")
            {
                //修改值
                it.LaLess25 = "-";
            }
            else if (it.LaOver25 == "nan")
            {
                //修改值
                it.LaOver25 = "-";
            }
            //塞值
            result.spliceLength.push_back(it);
        }
    }

    return result;
}

// XML生成函数
bool ReinRorcementSetDialog::GenerateSteelbarXML(const RebarBasic& data, const std::wstring& filePath) 
{
    CoInitialize(NULL);  // 初始化COM库

    // 创建XML文档对象
    IXMLDOMDocument* pXMLDoc = NULL;
    HRESULT hr = CoCreateInstance(CLSID_DOMDocument60, NULL, CLSCTX_INPROC_SERVER, IID_IXMLDOMDocument, (void**)&pXMLDoc);
    if (FAILED(hr)) {
        std::cerr << "创建XML文档对象失败" << std::endl;
        CoUninitialize();
        return false;
    }

    // 设置异步加载为false
    pXMLDoc->put_async(VARIANT_FALSE);

    // 创建声明节点
    IXMLDOMProcessingInstruction* pi = NULL;
    pXMLDoc->createProcessingInstruction(L"xml", L"version='1.0' encoding='UTF-8'", &pi);
    pXMLDoc->appendChild(pi, NULL);
    pi->Release();

    // 创建根节点
    IXMLDOMElement* pRootElem = NULL;
    pXMLDoc->createElement(L"steelbarBasic", &pRootElem);
    pXMLDoc->appendChild(pRootElem, NULL);

    // =========== 生成钢筋等级数据 ===========
    IXMLDOMElement* pSteelGradesElem = NULL;
    pXMLDoc->createElement(L"steelbarBasic", &pSteelGradesElem);
    pSteelGradesElem->setAttribute(L"steelbarBasic", _variant_t(L"钢筋等级"));
    pRootElem->appendChild(pSteelGradesElem, NULL);

    for (const auto& bar : data.steelBars) 
    {
        IXMLDOMElement* pGradeElem = NULL;
        pXMLDoc->createElement(L"steelbargrade", &pGradeElem);
        pGradeElem->setAttribute(L"num", _variant_t(bar.num));

        // 添加子节点
        IXMLDOMElement* pChild = NULL;

        pXMLDoc->createElement(L"steelbargrade", &pChild);
        pChild->put_text(_bstr_t(bar.grade.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"minDiameter", &pChild);
        pChild->put_text(_bstr_t(std::to_string(bar.minDiameter).c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"maxDiameter", &pChild);
        pChild->put_text(_bstr_t(std::to_string(bar.maxDiameter).c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"application", &pChild);
        pChild->put_text(_bstr_t(bar.application.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pSteelGradesElem->appendChild(pGradeElem, NULL);
        pGradeElem->Release();
    }

    // =========== 生成混凝土强度等级数据 ===========
    IXMLDOMElement* pConcreteElem = NULL;
    pXMLDoc->createElement(L"steelbarBasic", &pConcreteElem);
    pConcreteElem->setAttribute(L"steelbarBasic", _variant_t(L"混凝土强度等级"));
    pRootElem->appendChild(pConcreteElem, NULL);

    for (const auto& concrete : data.concreteGrades) 
    {
        IXMLDOMElement* pGradeElem = NULL;
        pXMLDoc->createElement(L"concreteStrengthGrade", &pGradeElem);
        pGradeElem->setAttribute(L"num", _variant_t(concrete.num));

        IXMLDOMElement* pChild = NULL;
        pXMLDoc->createElement(L"concreteStrengthGrade", &pChild);
        pChild->put_text(_bstr_t(concrete.grade.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"remark", &pChild);
        pChild->put_text(_bstr_t(concrete.remark.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pConcreteElem->appendChild(pGradeElem, NULL);
        pGradeElem->Release();
    }

    // =========== 生成抗震等级数据 ===========
    IXMLDOMElement* pSeismicElem = NULL;
    pXMLDoc->createElement(L"steelbarBasic", &pSeismicElem);
    pSeismicElem->setAttribute(L"steelbarBasic", _variant_t(L"抗震等级"));
    pRootElem->appendChild(pSeismicElem, NULL);

    for (const auto& seismic : data.seismicLevels) 
    {
        IXMLDOMElement* pLevelElem = NULL;
        pXMLDoc->createElement(L"seismicLevel", &pLevelElem);
        pLevelElem->setAttribute(L"num", _variant_t(seismic.num));

        IXMLDOMElement* pChild = NULL;
        pXMLDoc->createElement(L"seismicLevel", &pChild);
        pChild->put_text(_bstr_t(seismic.level.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pSeismicElem->appendChild(pLevelElem, NULL);
        pLevelElem->Release();
    }

    // =========== 生成环境等级数据 ===========
    IXMLDOMElement* pEnvElem = NULL;
    pXMLDoc->createElement(L"steelbarBasic", &pEnvElem);
    pEnvElem->setAttribute(L"steelbarBasic", _variant_t(L"环境等级"));
    pRootElem->appendChild(pEnvElem, NULL);

    for (const auto& env : data.envLevels) 
    {
        IXMLDOMElement* pLevelElem = NULL;
        pXMLDoc->createElement(L"seismicLevel", &pLevelElem);
        pLevelElem->setAttribute(L"num", _variant_t(env.num));

        IXMLDOMElement* pChild = NULL;
        pXMLDoc->createElement(L"environmentalLevel", &pChild);
        pChild->put_text(_bstr_t(env.level.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"condition", &pChild);
        pChild->put_text(_bstr_t(env.condition.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pEnvElem->appendChild(pLevelElem, NULL);
        pLevelElem->Release();
    }

    // 保存XML文件
    VARIANT filePathVar;
    VariantInit(&filePathVar);
    V_VT(&filePathVar) = VT_BSTR;
    V_BSTR(&filePathVar) = SysAllocString(filePath.c_str());

    hr = pXMLDoc->save(filePathVar);
    VariantClear(&filePathVar);

    // 清理资源
    pRootElem->Release();
    pXMLDoc->Release();
    CoUninitialize();

    return SUCCEEDED(hr);
}


void ReinRorcementSetDialog::LoadData()
{
    m_setAll->InitializationData(m_SteelbarData, m_vecSteelbarData);
    m_setCombody->InitializationData(m_SteelbarData);
}

//创建/(生成)xml表
bool ReinRorcementSetDialog::createXMLTable(const SteelbarData xmlData, const std::wstring& filePath)
{
    CoInitialize(NULL);  // 初始化COM库

   // 创建XML文档对象
    IXMLDOMDocument* pXMLDoc = NULL;
    HRESULT hr = CoCreateInstance(CLSID_DOMDocument60, NULL, CLSCTX_INPROC_SERVER, IID_IXMLDOMDocument, (void**)&pXMLDoc);
    if (FAILED(hr)) {
        std::cerr << "创建XML文档对象失败" << std::endl;
        CoUninitialize();
        return false;
    }

    // 设置异步加载为false
    pXMLDoc->put_async(VARIANT_FALSE);

    // 创建声明节点
    IXMLDOMProcessingInstruction* pi = NULL;
    pXMLDoc->createProcessingInstruction(L"xml", L"version='1.0' encoding='UTF-8'", &pi);
    pXMLDoc->appendChild(pi, NULL);
    pi->Release();

    // 创建根节点
    IXMLDOMElement* pRootElem = NULL;
    pXMLDoc->createElement(L"standards", &pRootElem);
    pXMLDoc->appendChild(pRootElem, NULL);

    // =========== 生成标准列表数据 ===========
    IXMLDOMElement* pSteelGradesElem = NULL;
    pXMLDoc->createElement(L"SteelBarStandard", &pSteelGradesElem);
    pSteelGradesElem->setAttribute(L"steelBarStandards", _variant_t(L"标准列表"));
    pRootElem->appendChild(pSteelGradesElem, NULL);


    IXMLDOMElement* pGradeElem = NULL;
    pXMLDoc->createElement(L"standardList", &pGradeElem);
    pGradeElem->setAttribute(L"standard", _variant_t(xmlData.standards.standardNum.c_str()));

    // 添加子节点
    IXMLDOMElement* pChild = NULL;

    pXMLDoc->createElement(L"standardNum", &pChild);
    pChild->put_text(_bstr_t(xmlData.standards.standardNum.c_str()));
    pGradeElem->appendChild(pChild, NULL);
    pChild->Release();

    pXMLDoc->createElement(L"standardName", &pChild);
    pChild->put_text(_bstr_t(xmlData.standards.standardName.c_str()));
    pGradeElem->appendChild(pChild, NULL);
    pChild->Release();

    pXMLDoc->createElement(L"remark", &pChild);
    pChild->put_text(_bstr_t(xmlData.standards.remark.c_str()));
    pGradeElem->appendChild(pChild, NULL);
    pChild->Release();

    pSteelGradesElem->appendChild(pGradeElem, NULL);
    pGradeElem->Release();


    // =========== 生成22G101-1_锚固段长度标准数据 ===========
    IXMLDOMElement* pConcreteElem = NULL;
    pXMLDoc->createElement(L"anchorageLength", &pConcreteElem);
    pConcreteElem->setAttribute(L"steelBarStandards", _variant_t(L"22G101-1_锚固段长度标准"));
    pRootElem->appendChild(pConcreteElem, NULL);

    for (const auto& concrete : xmlData.anchorLength) {
        IXMLDOMElement* pGradeElem = NULL;
        pXMLDoc->createElement(L"anchorageLengthList", &pGradeElem);
        pGradeElem->setAttribute(L"num", _variant_t(concrete.num));

        IXMLDOMElement* pChild = NULL;
        pXMLDoc->createElement(L"seismicLevel", &pChild);
        pChild->put_text(_bstr_t(concrete.seismicLevel.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"steelbargrade", &pChild);
        pChild->put_text(_bstr_t(concrete.steelbargrade.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"concreteStrengthGrade", &pChild);
        pChild->put_text(_bstr_t(concrete.concreteStrengthGrade.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"AnchorageLengthLaLess25", &pChild);
        pChild->put_text(_bstr_t(concrete.LaLess25.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"AnchorageLengthLaOver25", &pChild);
        pChild->put_text(_bstr_t(concrete.LaOver25.c_str()));
        pGradeElem->appendChild(pChild, NULL);
        pChild->Release();

        pConcreteElem->appendChild(pGradeElem, NULL);
        pGradeElem->Release();
    }

    // =========== 生成22G101-1_搭接长度数据 ===========
    IXMLDOMElement* pSeismicElem = NULL;
    pXMLDoc->createElement(L"anchorageLengthLa", &pSeismicElem);
    pSeismicElem->setAttribute(L"steelBarStandards", _variant_t(L"22G101-1_搭接长度"));
    pRootElem->appendChild(pSeismicElem, NULL);

    for (const auto& seismic : xmlData.spliceLength) {
        IXMLDOMElement* pLevelElem = NULL;
        pXMLDoc->createElement(L"anchorageLengthLaList", &pLevelElem);
        pLevelElem->setAttribute(L"num", _variant_t(seismic.num));

        IXMLDOMElement* pChild = NULL;
        pXMLDoc->createElement(L"seismicLevel", &pChild);
        pChild->put_text(_bstr_t(seismic.seismicLevel.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"steelbargrade", &pChild);
        pChild->put_text(_bstr_t(seismic.steelbargrade.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"concreteStrengthGrade", &pChild);
        pChild->put_text(_bstr_t(seismic.concreteStrengthGrade.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"areaPercentage", &pChild);
        pChild->put_text(_bstr_t(seismic.areaPercentage.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"anchorageLengthLaLess25", &pChild);
        pChild->put_text(_bstr_t(seismic.LaLess25.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"anchorageLengthLaOver25", &pChild);
        pChild->put_text(_bstr_t(seismic.LaOver25.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pSeismicElem->appendChild(pLevelElem, NULL);
        pLevelElem->Release();
    }

    // =========== 生成22G101-1_弯折半径数据 ===========
    IXMLDOMElement* pEnvElem = NULL;
    pXMLDoc->createElement(L"radius", &pEnvElem);
    pEnvElem->setAttribute(L"steelBarStandards", _variant_t(L"22G101-1_弯折半径"));
    pRootElem->appendChild(pEnvElem, NULL);
    int env_num = 1; //弯折半径标识数
    for (const auto& env : xmlData.radius) {
        IXMLDOMElement* pLevelElem = NULL;
        pXMLDoc->createElement(L"radiusList", &pLevelElem);
        pLevelElem->setAttribute(L"num", _variant_t(env_num));

        IXMLDOMElement* pChild = NULL;
        pXMLDoc->createElement(L"steelbargrade", &pChild);
        pChild->put_text(_bstr_t(env.steelbargrade.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"minRadiusLess25", &pChild);
        pChild->put_text(_bstr_t(env.minRadiusLess25.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"minRadiusOver25", &pChild);
        pChild->put_text(_bstr_t(env.minRadiusOver25.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pEnvElem->appendChild(pLevelElem, NULL);
        pLevelElem->Release();

        env_num++;
    }

    // =========== 生成22G101-1_保护层厚度数据 ===========
    IXMLDOMElement* pEnvElemP = NULL;
    pXMLDoc->createElement(L"protectiveLayer", &pEnvElemP);
    pEnvElemP->setAttribute(L"steelBarStandards", _variant_t(L"22G101-1_保护层厚度"));
    pRootElem->appendChild(pEnvElemP, NULL);
    int envp_num = 1; //弯折半径标识数
    for (const auto& envp : xmlData.protectiveLayer) {
        IXMLDOMElement* pLevelElem = NULL;
        pXMLDoc->createElement(L"protectiveLayerList", &pLevelElem);
        pLevelElem->setAttribute(L"num", _variant_t(envp_num));

        IXMLDOMElement* pChild = NULL;
        pXMLDoc->createElement(L"environmentalLevel", &pChild);
        pChild->put_text(_bstr_t(envp.environmentalLevel.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"concreteStrengthGrade", &pChild);
        pChild->put_text(_bstr_t(envp.concreteStrengthGrade.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"designLife", &pChild);
        pChild->put_text(_bstr_t(envp.designLife.c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pXMLDoc->createElement(L"minProtectiveLayer", &pChild);
        pChild->put_text(_bstr_t(std::to_string(envp.minProtectiveLayer).c_str()));
        pLevelElem->appendChild(pChild, NULL);
        pChild->Release();

        pEnvElemP->appendChild(pLevelElem, NULL);
        pLevelElem->Release();

        envp_num++;
    }

    // 保存XML文件
    VARIANT filePathVar;
    VariantInit(&filePathVar);
    V_VT(&filePathVar) = VT_BSTR;
    V_BSTR(&filePathVar) = SysAllocString(filePath.c_str());

    hr = pXMLDoc->save(filePathVar);
    VariantClear(&filePathVar);

    // 清理资源
    pRootElem->Release();
    pXMLDoc->Release();
    CoUninitialize();

    return SUCCEEDED(hr);
}
// 核心解析函数（基础结构体数据XML文件读取）
void ReinRorcementSetDialog::ParseSteelbarXML(const std::wstring& filePath) 
{
    //SteelbarData result;
    CoInitialize(NULL);  // 初始化COM库

    // 创建XML文档对象
    IXMLDOMDocument* pXMLDoc = NULL;
    HRESULT hr = CoCreateInstance(CLSID_DOMDocument60, NULL, CLSCTX_INPROC_SERVER, IID_IXMLDOMDocument, (void**)&pXMLDoc);
    if (FAILED(hr)) 
    {
        std::cerr << "创建XML文档对象失败" << std::endl;
        CoUninitialize();
        return;
    }

    // 设置同步加载
    pXMLDoc->put_async(VARIANT_FALSE);

    // 从文件加载XML
    VARIANT_BOOL isSuccessful;
    VARIANT fileVar;
    VariantInit(&fileVar);
    V_VT(&fileVar) = VT_BSTR;
    V_BSTR(&fileVar) = SysAllocString(filePath.c_str());

    hr = pXMLDoc->load(fileVar, &isSuccessful);
    VariantClear(&fileVar);

    if (FAILED(hr) || isSuccessful != VARIANT_TRUE) 
    {
        pXMLDoc->Release();
        CoUninitialize();
        return;
    }

    // 获取根节点
    IXMLDOMElement* pRootElem = NULL;
    pXMLDoc->get_documentElement(&pRootElem);
    if (!pRootElem)
    {
        pXMLDoc->Release();
        CoUninitialize();
        return;
    }

    /*      解析steelbarBasic.xml文件          */
    // ==================== 解析钢筋等级数据 ====================
    CoInitialize(NULL);  // 初始化COM库
    IXMLDOMNodeList* pNodeList = NULL;
    pRootElem->selectNodes(L"./steelbarBasic[@steelbarBasic='钢筋等级']/steelbargrade", &pNodeList);
    if (pNodeList) 
    {
        long listLength;
        pNodeList->get_length(&listLength);

        for (long i = 0; i < listLength; i++) 
        {
            IXMLDOMNode* pNode = NULL;
            pNodeList->get_item(i, &pNode);
            if (pNode) {
                SteelBarGrade bar;

                // 获取num属性
                IXMLDOMElement* pElem = NULL;
                pNode->QueryInterface(IID_IXMLDOMElement, (void**)&pElem);
                if (pElem) 
                {
                    _bstr_t numAttr(L"num");
                    _variant_t numVal;
                    pElem->getAttribute(numAttr, &numVal);
                    bar.num = atoi(_bstr_t(numVal));
                    pElem->Release();
                }

                // 解析子节点
                IXMLDOMNode* pChild = NULL;
                pNode->get_firstChild(&pChild);
                while (pChild != NULL) {
                    BSTR nodeName;
                    pChild->get_nodeName(&nodeName);
                    _bstr_t bstrName(nodeName, false);  // 不自动释放BSTR

                    // 获取节点文本
                    BSTR bstrText = NULL;
                    pChild->get_text(&bstrText);
                    if (bstrText) {
                        _bstr_t wrappedText(bstrText, false);  // 不自动释放

                        if (wcscmp(bstrName, L"steelbargrade") == 0) 
                        {
                            bar.grade = (const char*)wrappedText;
                        }
                        else if (wcscmp(bstrName, L"minDiameter") == 0) 
                        {
                            bar.minDiameter = atoi((const char*)wrappedText);
                        }
                        else if (wcscmp(bstrName, L"maxDiameter") == 0) 
                        {
                            bar.maxDiameter = atoi((const char*)wrappedText);
                        }
                        else if (wcscmp(bstrName, L"application") == 0) 
                        {
                            bar.application = (const char*)wrappedText;
                        }

                        SysFreeString(bstrText);  // 释放原始BSTR
                    }

                    IXMLDOMNode* pNext = NULL;
                    pChild->get_nextSibling(&pNext);
                    pChild->Release();
                    pChild = pNext;
                }

                this->m_SteelbarData.steelBars.push_back(bar);
                pNode->Release();
            }
        }
        pNodeList->Release();
    }

    // ==================== 解析混凝土强度等级 ====================
    pRootElem->selectNodes(L"./steelbarBasic[@steelbarBasic='混凝土强度等级']/concreteStrengthGrade", &pNodeList);
    if (pNodeList) 
    {
        long listLength;
        pNodeList->get_length(&listLength);

        for (long i = 0; i < listLength; i++) 
        {
            IXMLDOMNode* pNode = NULL;
            pNodeList->get_item(i, &pNode);
            if (pNode) 
            {
                ConcreteStrength cs;

                // 获取num属性
                IXMLDOMElement* pElem = NULL;
                pNode->QueryInterface(IID_IXMLDOMElement, (void**)&pElem);
                if (pElem) 
                {
                    _bstr_t numAttr(L"num");
                    _variant_t numVal;
                    pElem->getAttribute(numAttr, &numVal);
                    cs.num = atoi(_bstr_t(numVal));
                    pElem->Release();
                }

                // 解析子节点
                IXMLDOMNode* pChild = NULL;
                pNode->get_firstChild(&pChild);
                while (pChild != NULL) 
                {
                    BSTR nodeName;
                    pChild->get_nodeName(&nodeName);
                    _bstr_t bstrName(nodeName, false);  // 不自动释放BSTR

                    // 获取节点文本
                    BSTR bstrText = NULL;
                    pChild->get_text(&bstrText);
                    if (bstrText) 
                    {
                        _bstr_t wrappedText(bstrText, false);  // 不自动释放

                        if (wcscmp(bstrName, L"concreteStrengthGrade") == 0) 
                        {
                            cs.grade = (const char*)wrappedText;
                        }
                        else if (wcscmp(bstrName, L"remark") == 0) 
                        {
                            cs.remark = (const char*)wrappedText;
                        }

                        SysFreeString(bstrText);  // 释放原始BSTR
                    }
                    IXMLDOMNode* pNext = NULL;
                    pChild->get_nextSibling(&pNext);
                    pChild->Release();
                    pChild = pNext;
                }

                this->m_SteelbarData.concreteGrades.push_back(cs);
                pNode->Release();
            }
        }
        pNodeList->Release();
    }

    // ==================== 解析抗震等级 ====================
    pRootElem->selectNodes(L"./steelbarBasic[@steelbarBasic='抗震等级']/seismicLevel", &pNodeList);
    if (pNodeList)
    {
        long listLength;
        pNodeList->get_length(&listLength);

        for (long i = 0; i < listLength; i++)
        {
            IXMLDOMNode* pNode = NULL;
            pNodeList->get_item(i, &pNode);
            if (pNode) 
            {
                SeismicLevel sl;

                // 获取num属性
                IXMLDOMElement* pElem = NULL;
                pNode->QueryInterface(IID_IXMLDOMElement, (void**)&pElem);
                if (pElem) 
                {
                    _bstr_t numAttr(L"num");
                    _variant_t numVal;
                    pElem->getAttribute(numAttr, &numVal);
                    sl.num = atoi(_bstr_t(numVal));
                    pElem->Release();
                }

                // 获取抗震等级
                IXMLDOMNode* pChild = NULL;
                pNode->selectSingleNode(L"seismicLevel", &pChild);
                if (pChild) 
                {
                    BSTR bstrText = NULL;
                    pChild->get_text(&bstrText);
                    if (bstrText) {
                        sl.level = (const char*)_bstr_t(bstrText, false);
                        SysFreeString(bstrText);
                    }
                    pChild->Release();
                }

                this->m_SteelbarData.seismicLevels.push_back(sl);
                pNode->Release();
            }
        }
        pNodeList->Release();
    }
    
    // ==================== 解析环境等级 ====================
    pRootElem->selectNodes(L"./steelbarBasic[@steelbarBasic='环境等级']/seismicLevel", &pNodeList);
    if (pNodeList) 
    {
        long listLength;
        pNodeList->get_length(&listLength);

        for (long i = 0; i < listLength; i++) 
        {
            IXMLDOMNode* pNode = NULL;
            pNodeList->get_item(i, &pNode);
            if (pNode) 
            {
                EnvironmentLevel el;

                // 获取num属性
                IXMLDOMElement* pElem = NULL;
                pNode->QueryInterface(IID_IXMLDOMElement, (void**)&pElem);
                if (pElem) 
                {
                    _bstr_t numAttr(L"num");
                    _variant_t numVal;
                    pElem->getAttribute(numAttr, &numVal);
                    el.num = atoi(_bstr_t(numVal));
                    pElem->Release();
                }

                // 获取环境等级
                IXMLDOMNode* pLevel = NULL;
                pNode->selectSingleNode(L"environmentalLevel", &pLevel);
                if (pLevel) 
                {
                    BSTR bstrText = NULL;
                    pLevel->get_text(&bstrText);
                    if (bstrText) 
                    {
                        el.level = (const char*)_bstr_t(bstrText, false);
                        SysFreeString(bstrText);
                    }
                    pLevel->Release();
                }

                // 获取条件描述
                IXMLDOMNode* pCondition = NULL;
                pNode->selectSingleNode(L"condition", &pCondition);
                if (pCondition) 
                {
                    BSTR bstrText = NULL;
                    pCondition->get_text(&bstrText);
                    if (bstrText) 
                    {
                        el.condition = (const char*)_bstr_t(bstrText, false);
                        SysFreeString(bstrText);
                    }
                    pCondition->Release();
                }

                this->m_SteelbarData.envLevels.push_back(el);
                pNode->Release();
            }
        }
        pNodeList->Release();
    }

    // 清理资源
    pRootElem->Release();
    pXMLDoc->Release();
    CoUninitialize();
}
//根据其他数据获取保护层最小厚度
int ReinRorcementSetDialog::getMinProtectiveLayerToOtherData(CString EnvironmentalLevel, CString qdLevel, CString designLife)
{
    int result = -1;
    //遍历循环得到数据
    for (auto it : this->m_vecSteelbarData[0].protectiveLayer)
    {
        //根据环境等级得到
        if (it.environmentalLevel.c_str() == EnvironmentalLevel)
        {
            //根据强度等级得到
            if (it.concreteStrengthGrade.find(CT2A(qdLevel)) != std::string::npos)
            {
                //根据设计年限得到
                if (it.designLife.c_str() == designLife)
                {
                    result = it.minProtectiveLayer;
                    break;
                }
            }
        }
    }
    return result;
}

CString ReinRorcementSetDialog::GetProtectiveLayer()
{
    CString  str_Obtain;
    m_setCombody->GetDlgItem(IDC_EDIT1REIN_FOR_SET_COM_BODY)->GetWindowTextW(str_Obtain);
    return str_Obtain;
}

CString ReinRorcementSetDialog::GetStandardNumber()
{
    CString  str_StandardNumber;
    m_setAll->GetDlgItem(IDC_COMBO1REIN_FOR_SET_ALL)->GetWindowTextW(str_StandardNumber);
    return str_StandardNumber;
}

CString ReinRorcementSetDialog::GetEnvLevels()
{
    CString  str_EnvLevel;
    m_setCombody->GetDlgItem(IDC_COMBO1REIN_FOR_SET_COM_BODY)->GetWindowTextW(str_EnvLevel);
    return str_EnvLevel;
}

CString ReinRorcementSetDialog::GetSeismicLevels()
{
    CString  str_SeismicLevel;
    m_setAll->GetDlgItem(IDC_COMBO2REIN_FOR_SET_ALL)->GetWindowTextW(str_SeismicLevel);
    return str_SeismicLevel;
}

CString ReinRorcementSetDialog::GetConcreteGrades()
{
    CString  str_ConcreteGrade;
    m_setCombody->GetDlgItem(IDC_COMBO2REIN_FOR_SET_COM_BODY)->GetWindowTextW(str_ConcreteGrade);
    return str_ConcreteGrade;
}

string ReinRorcementSetDialog::GetAnchorLength(const std::string seismicLevel, const std::string steelBarGrade, const std::string concreteStrength, double diameterD)
{
    for (const auto& row : m_vecSteelbarData[0].anchorLength) 
    {
        if (row.seismicLevel == seismicLevel &&
            row.steelbargrade == steelBarGrade &&
            row.concreteStrengthGrade == concreteStrength)
        {
            const std::string& la = (diameterD < 25.0) ? row.LaLess25 : row.LaOver25;
            //if (la != "nan") 
            //{
            //    return la; // 找到有效值
            //}
        }
    }
    return NULL; // 未找到
}

string ReinRorcementSetDialog::GetSpliceLength(const std::string seismicLevel, const std::string steelBarGrade, const std::string concreteStrength, const std::string areaPercentage, double diameterD)
{
    for (const auto& row : m_vecSteelbarData[0].spliceLength)
    {
        if (row.seismicLevel == seismicLevel &&
            row.steelbargrade == steelBarGrade &&
            row.concreteStrengthGrade == concreteStrength &&
            row.areaPercentage == areaPercentage)
        {
            const std::string& la = (diameterD < 25.0) ? row.LaLess25 : row.LaOver25;
            //if (la != "nan") 
            //{
            //    return la; // 找到有效值
            //}
        }
    }
    return NULL; // 未找到
}

double ReinRorcementSetDialog::GetRadius(const std::string steelbargrade, double diameterD)
{
    for (const auto& row : m_vecSteelbarData[0].radius)
    {
        if (row.steelbargrade == steelbargrade)
        {
            const std::string& la = (diameterD < 25.0) ? row.minRadiusLess25 : row.minRadiusOver25;
            return SafeConvertStringToDouble(la); // 找到有效值
        }
    }
    return NULL; // 未找到
}

double ReinRorcementSetDialog::SafeConvertStringToDouble(const std::string& str)
{
    if (str.empty())
    {
        return NULL;  // 空字符串，无法处理
    }

    if (str.back() != 'd')
    {
        return NULL;  // 最后一个字符不是 'd'
    }

    std::string numStr = str.substr(0, str.length() - 1);

    try
    {
        double value = std::strtod(numStr.c_str(), nullptr);
        return value;  // 自动转为 double
    }
    catch (...)
    {
        return NULL;  // 转换失败
    }
}
vector<SteelbarData> ReinRorcementSetDialog::GetVecSteelbarData()
{
   return m_vecSteelbarData;
}

void ReinRorcementSetDialog::SetActiveSteelbarData(string activeSteelbarDataName)
{
    for (const auto& it : m_vecSteelbarData)
    {
        if (it.standards.standardNum == activeSteelbarDataName)
        {
            m_ActiveSteelbarData = it;
        }
    }
}
//单例模式
ReinRorcementSetDialog* ReinRorcementSetDialog::getInstance()
{
    //判空
    if (ReinRorcement == nullptr)
    {
        ReinRorcement = new ReinRorcementSetDialog;
        ReinRorcement->Create(IDD_DIALOG_REIN_FOR_SET);
        ReinRorcement->CenterWindow();
        //外部使用


        TCHAR path[MAX_PATH];
        if (GetModuleFileName(NULL, path, MAX_PATH) < 0)
            return false;
        // 提取目录部分（去掉可执行文件名）
        CString strFullPath(path);
        int nLastSlash = strFullPath.ReverseFind(_T('\\'));
        if (nLastSlash != -1)
        {
            CString steelbarBasicPath;
            CString steelBarStandardsPath;
            CString strAppDir = strFullPath.Left(nLastSlash + 1);
            steelbarBasicPath.Format(_T("%sTBDP//Rebar//res//XML//steelbarBasic.xml"), strAppDir);
            steelBarStandardsPath.Format(_T("%sTBDP//Rebar//res//XML//steelBarStandards.xml"), strAppDir);
            ReinRorcement->ParseSteelbarXML((LPCWSTR)steelbarBasicPath); //读取steelbarBasic.xml
            ReinRorcement->ParseSteelbarXML_standard((LPCWSTR)steelBarStandardsPath); //steelBarStandards.xml
        }

        //本地调试
        //ReinRorcement->ParseSteelbarXML(L"res//XML//steelbarBasic.xml"); //读取steelbarBasic.xml
        //ReinRorcement->ParseSteelbarXML_standard(L"res//XML//steelBarStandards.xml"); //steelBarStandards.xml
        ReinRorcement->LoadData();
        // ReinRorcement->ShowWindow();     
    }

    return ReinRorcement;
}

// ReinRorcementSetDialog 消息处理程序
void ShowReinRorcementSetDialog()
{
    if (!ReinDataFun::getCCLicense(L"钢筋设置"))
        return;

    //单例模式
    ReinRorcementSetDialog::getInstance()->ShowWindow(SW_SHOW);
}
void ComplexRebarBodySetting()
{
    ReinRorcementSetDialog::getInstance()->ShowWindow(SW_SHOW);
    ReinRorcementSetDialog::getInstance()->OnBnClickedButton2ReinForSet();
}

void ReinRorcementSetDialog::OnBnClickedButton3ReinForSet()
{
    AfxMessageBox(_T("配筋设置已应用到工程!"), MB_ICONINFORMATION);
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("ShowReinRorcementSetDialog"), &ShowReinRorcementSetDialog);
BPToolsManager::registerFun(_T("ComplexRebarBodySetting"), &ComplexRebarBodySetting);
AutoDoRegisterFunctionsEnd


