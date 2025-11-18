// RebarDetailsDialog.cpp: 实现文件
//

#include "pch.h"
#include "RebarDetailsDialog.h"
#include "RebarGroupManager.h"
#include "xlsxwriter.h"

// RebarDetailsDialog 对话框

IMPLEMENT_DYNAMIC(RebarDetailsDialog, CDialogEx)

RebarDetailsDialog::RebarDetailsDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_REBAR_DETAILS, pParent)
{

}

RebarDetailsDialog::~RebarDetailsDialog()
{
}

void RebarDetailsDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX); 
    DDX_Control(pDX, IDC_LIST_REBAR_DETAILS, m_lstReberDetails);

}

BEGIN_MESSAGE_MAP(RebarDetailsDialog, CDialogEx)
	ON_BN_CLICKED(IDC_BUTTON_EXPORT_EXCEL, &RebarDetailsDialog::OnBnClickedButtonExportExcel)
	ON_BN_CLICKED(IDC_BUTTON_EXPORT_BVBS, &RebarDetailsDialog::OnBnClickedButtonExportBvbs)
	ON_BN_CLICKED(IDCANCEL, &RebarDetailsDialog::OnBnClickedCancel)
    ON_NOTIFY(LVN_ITEMCHANGED, IDC_LIST_REBAR_DETAILS, &RebarDetailsDialog::OnLvnItemchangedListRebarDetails)
END_MESSAGE_MAP()

void RebarDetailsDialog::InitBVBSListHeader()
{
    // 确保List控件已关联
    if (!m_lstReberDetails.GetSafeHwnd())
        return;
    m_lstReberDetails.ModifyStyle(0, LVS_REPORT);
    // 设置列表控件为报表模式
    m_lstReberDetails.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    int nCol = 0;
    m_lstReberDetails.InsertColumn(nCol++, _T("编号"), LVCFMT_LEFT, 100);
    m_lstReberDetails.InsertColumn(nCol++, _T("直径(mm)"), LVCFMT_RIGHT, 100);
    m_lstReberDetails.InsertColumn(nCol++, _T("长度(mm)"), LVCFMT_RIGHT, 120);
    m_lstReberDetails.InsertColumn(nCol++, _T("根数"), LVCFMT_RIGHT, 100);
    m_lstReberDetails.InsertColumn(nCol++, _T("共长(m)"), LVCFMT_RIGHT, 100);
    m_lstReberDetails.InsertColumn(nCol++, _T("单位重(kg/m)"), LVCFMT_RIGHT, 100);
    m_lstReberDetails.InsertColumn(nCol++, _T("共重(kg)"), LVCFMT_RIGHT, 100);
    // 设置字体（可选）
    CFont font;
    font.CreatePointFont(90, _T("宋体"));  // 9号宋体
    m_lstReberDetails.SetFont(&font);
    font.Detach();  // 分离字体对象，避免析构时被删除
}

void RebarDetailsDialog::LoadBVBSDataToList()
{
    // 清空现有数据
    m_lstReberDetails.DeleteAllItems();
    // 模拟数据 - 根据图片中的实际数据
    // 在实际应用中，这些数据可能来自文件、数据库或BIMBase项目
    std::vector<std::vector<CString>> tableData = {
        {_T("1"),    _T("40"), _T("1773.5"),           _T("85"),  _T("1507.5"), _T("9.87"), _T("14878.9")},
        {_T("1a"),   _T("40"), _T("1648.9"),           _T("255"), _T("4204.7"), _T("9.87"), _T("41500.3")},
        {_T("1b"),   _T("40"), _T("1628.2~1770.5"),    _T("12"),  _T("203.9"),  _T("9.87"), _T("2012.7")},
        {_T("1c"),   _T("40"), _T("1503.6~1645.9"),    _T("36"),  _T("566.9"),  _T("9.87"), _T("5595.4")},
        {_T("2"),    _T("40"), _T("2073.5"),           _T("71"),  _T("1472.2"), _T("9.87"), _T("14530.6")},
        {_T("2a"),   _T(""),   _T("1948.9"),           _T("213"), _T("4151.2"), _T("9.87"), _T("40971.9")}
    };

    // 遍历数据并添加到列表控件
    for (int i = 0; i < tableData.size(); ++i) 
    {
        const auto& rowData = tableData[i];

        // 插入主项（第一列）
        int nItem = m_lstReberDetails.InsertItem(i, rowData[0]);

        // 设置其他列的数据
        for (int j = 1; j < rowData.size(); ++j) 
        {
            m_lstReberDetails.SetItemText(nItem, j, rowData[j]);
        }
    }
}

void RebarDetailsDialog::AddRebarItemToList(ReinDataFun::ReinGroupData reinGroupData, BPProjectP pProject, int nIndex)
{
    BPEntityPtr iterEnt = pProject->getEntityById(reinGroupData.m_vecRebar[0]);
    BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*iterEnt);
    if (ReinBodyGraphic == NULL)
    {
        return;
    }
    double dLength = 0.0;
    double dUnitWeight = 0.0;
    int iRebarGrade = -1;
    for (auto& iter : *ReinBodyGraphic)
    {
        GeCurveArrayP curvearry = iter->getAsGeCurveArrayP();
        if (curvearry)
        {
            dLength += curvearry->getLength();//长度
        }
    }

    if (reinGroupData.m_strClassName == PBM_CLASS_LineRebar_W)
    {
        TbdpLineRebar iterRebar;
        iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
        if (iterRebar.m_eShowType == 1)
        {
            iterRebar.m_eShowType = 0;
        }
        iterRebar.replaceInProject(*pProject);
        dUnitWeight = iterRebar.m_dUnitWeight;//单位重
        iRebarGrade = iterRebar.m_eRebarGrade;
    }

    else if (reinGroupData.m_strClassName == PBM_CLASS_HoopRein_W)
    {
        TbdpHoopRebar iterRebar;
        iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
        if (iterRebar.m_eShowType == 1)
        {
            iterRebar.m_eShowType = 0;
        }
        iterRebar.replaceInProject(*pProject);
        dUnitWeight = iterRebar.m_dUnitWeight;//单位重
        iRebarGrade = iterRebar.m_eRebarGrade;
    }

    else if (reinGroupData.m_strClassName == PBM_CLASS_PointRebar_W)
    {
        TbdpPointRebar iterRebar;
        iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
        if (iterRebar.m_eShowType == 1)
        {
            iterRebar.m_eShowType = 0;
        }
        iterRebar.replaceInProject(*pProject);
        dUnitWeight = iterRebar.m_dUnitWeight;//单位重
        iRebarGrade = iterRebar.m_eRebarGrade;
    }

    int iReberNum = reinGroupData.m_nReinNumRG;//数量
    CString strReberOrder = ReinDataFun::GetTextAfterLastDash(reinGroupData.m_strOrderG);//编号
    double dReberRadius = reinGroupData.m_dReinRadiusRG;//半径
    double totalLengthM = dLength * iReberNum / 1000;//总长
    double totalWeight = dUnitWeight * totalLengthM;//总重

    SteelRebarInfo steelRebarInfoItem;
    steelRebarInfoItem.is2D = L"2D";
    steelRebarInfoItem.rebarPositionCode = strReberOrder;//钢筋位置编号
    steelRebarInfoItem.rebarQuantity = iReberNum;//钢筋数量
    steelRebarInfoItem.singleRebarWeight = dUnitWeight;//单位重
    steelRebarInfoItem.rebarDiameter = dReberRadius;//直径
    steelRebarInfoItem.bendDiameter = reinGroupData.m_dSBuckRadius;//弯曲直径
    steelRebarInfoItem.bendAngle = reinGroupData.m_dSBendRoatAngle;//弯曲角度
    steelRebarInfoItem.singleRebarLength = dLength;

    if (iRebarGrade == 0)
    {
        steelRebarInfoItem.rebarSpecification = L"HPB300";
    }
    else if (iRebarGrade == 1)
    {
        steelRebarInfoItem.rebarSpecification = L"HRB400";
    }
    else
    {
        steelRebarInfoItem.rebarSpecification = L"HRB500";
    }

    vecRebarList.push_back(steelRebarInfoItem);

    // 插入数据到列表
    CString strIndex;
    strIndex.Format(_T("%d"), nIndex + 1);

    int nItem = m_lstReberDetails.InsertItem(nIndex, strReberOrder);
    m_lstReberDetails.SetItemText(nItem, 1, std::to_wstring(dReberRadius).c_str());
    m_lstReberDetails.SetItemText(nItem, 2, std::to_wstring(dLength).c_str());
    m_lstReberDetails.SetItemText(nItem, 3, std::to_wstring(iReberNum).c_str()); // 根数
    m_lstReberDetails.SetItemText(nItem, 4, std::to_wstring(totalLengthM).c_str());
    m_lstReberDetails.SetItemText(nItem, 5, std::to_wstring(dUnitWeight).c_str());
    m_lstReberDetails.SetItemText(nItem, 6, std::to_wstring(totalWeight).c_str());
}

void RebarDetailsDialog::AddUnitRebarToList(BPEntityId id, BPProjectP pProject, int nIndex)
{
    BPEntityPtr iterEnt = pProject->getEntityById(id);
    BPGraphicsPtr ReinBodyGraphic = BPGraphics::getGraphicsFromEntity(*iterEnt);
    if (ReinBodyGraphic == NULL)
    {
        return;
    }
    double dLength = 0.0;
    double dUnitWeight = 0.0;
    int iRebarGrade = -1;
    CString strReberOrder = L"";//编号
    double dReberRadius = 0;//半径
    double dSBuckRadius = 0;//弯曲直径
    double dSBendRoatAngle = 0;//弯曲角度
    for (auto& iter : *ReinBodyGraphic)
    {
        GeCurveArrayP curvearry = iter->getAsGeCurveArrayP();
        if (curvearry)
        {
            dLength += curvearry->getLength();//长度
        }
    }
    PString pstrClassName;
    iterEnt->getClassName(pstrClassName);
    if (pstrClassName == PBM_CLASS_LineRebar_W)
    {
        TbdpLineRebar iterRebar;
        iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
        if (iterRebar.m_eShowType == 1)
        {
            iterRebar.m_eShowType = 0;
        }
        iterRebar.replaceInProject(*pProject);
        dUnitWeight = iterRebar.m_dUnitWeight;//单位重
        iRebarGrade = iterRebar.m_eRebarGrade;
        strReberOrder = iterRebar.m_strOrder.c_str();
        dReberRadius = iterRebar.m_dDiameter;
        dSBuckRadius = iterRebar.m_dSBuckRadius;
        dSBendRoatAngle = iterRebar.m_dSAngle;
    }

    else if (pstrClassName == PBM_CLASS_HoopRein_W)
    {
        TbdpHoopRebar iterRebar;
        iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
        if (iterRebar.m_eShowType == 1)
        {
            iterRebar.m_eShowType = 0;
        }
        iterRebar.replaceInProject(*pProject);
        dUnitWeight = iterRebar.m_dUnitWeight;//单位重
        iRebarGrade = iterRebar.m_eRebarGrade;
        strReberOrder = iterRebar.m_strOrder.c_str();
        dReberRadius = iterRebar.m_dDiameter;
        dSBuckRadius = iterRebar.m_dSBuckRadius;
        dSBendRoatAngle = iterRebar.m_dSAngle;
    }

    else if (pstrClassName == PBM_CLASS_PointRebar_W)
    {
        TbdpPointRebar iterRebar;
        iterRebar.initFromData(*BPDataUtil::getDataOnEntity(*iterEnt));
        if (iterRebar.m_eShowType == 1)
        {
            iterRebar.m_eShowType = 0;
        }
        iterRebar.replaceInProject(*pProject);
        dUnitWeight = iterRebar.m_dUnitWeight;//单位重
        iRebarGrade = iterRebar.m_eRebarGrade;
        strReberOrder = iterRebar.m_strOrder.c_str();
        dReberRadius = iterRebar.m_dDiameter;
    }

    int iReberNum = 1;//数量
    double totalLengthM = dLength * iReberNum / 1000;//总长
    double totalWeight = dUnitWeight * totalLengthM;//总重

    SteelRebarInfo steelRebarInfoItem;
    steelRebarInfoItem.is2D = L"2D";
    steelRebarInfoItem.rebarPositionCode = strReberOrder;//钢筋位置编号
    steelRebarInfoItem.rebarQuantity = iReberNum;//钢筋数量
    steelRebarInfoItem.singleRebarWeight = dUnitWeight;//单位重
    steelRebarInfoItem.rebarDiameter = dReberRadius;//直径
    steelRebarInfoItem.bendDiameter = dSBuckRadius;//弯曲直径
    steelRebarInfoItem.bendAngle = dSBendRoatAngle;//弯曲角度
    steelRebarInfoItem.singleRebarLength = dLength;

    if (iRebarGrade == 0)
    {
        steelRebarInfoItem.rebarSpecification = L"HPB300";
    }
    else if (iRebarGrade == 1)
    {
        steelRebarInfoItem.rebarSpecification = L"HRB400";
    }
    else
    {
        steelRebarInfoItem.rebarSpecification = L"HRB500";
    }

    vecRebarList.push_back(steelRebarInfoItem);

    // 插入数据到列表
    CString strIndex;
    strIndex.Format(_T("%d"), nIndex + 1);

    int nItem = m_lstReberDetails.InsertItem(nIndex, strReberOrder);
    m_lstReberDetails.SetItemText(nItem, 1, std::to_wstring(dReberRadius).c_str());
    m_lstReberDetails.SetItemText(nItem, 2, std::to_wstring(dLength).c_str());
    m_lstReberDetails.SetItemText(nItem, 3, std::to_wstring(iReberNum).c_str()); // 根数
    m_lstReberDetails.SetItemText(nItem, 4, std::to_wstring(totalLengthM).c_str());
    m_lstReberDetails.SetItemText(nItem, 5, std::to_wstring(dUnitWeight).c_str());
    m_lstReberDetails.SetItemText(nItem, 6, std::to_wstring(totalWeight).c_str());
}

void RebarDetailsDialog::ObtainGroupData()
{
    for (int i = 0; i < BPSelectionSetManager::getInstance().getCount(); i++)
    {
        BPEntityPtr EntPtr = BPSelectionSetManager::getInstance().getEntityByIndex(i);

        if (!EntPtr)
            return;
        BPEntityId EntityId = EntPtr->getEntityId();
        RebarGroupManager* pop = RebarGroupManager::GetInstance();
        uint64_t ReberGroupID = pop->FindRebarGroupId(EntityId);
        if (ReberGroupID == 0)
        {
            PString pstrClassName;
            EntPtr->getClassName(pstrClassName);
            if (pstrClassName == PBM_CLASS_LineRebar_W || pstrClassName == PBM_CLASS_HoopRein_W || pstrClassName == PBM_CLASS_PointRebar_W)
            {
                vecBPEntityId.push_back(EntityId);
            }
        }
        else
        {
            // 如果不存在，则插入
            if (mapTbdpRebarGroup.find(ReberGroupID) == mapTbdpRebarGroup.end())
            {
                ReinDataFun::ReinGroupData* ReinGroupdata = pop->GetRebarGroupData(ReberGroupID);
                if (ReinGroupdata)
                {
                    mapTbdpRebarGroup[ReberGroupID] = ReinGroupdata;
                    vecTbdpRebarGroup.push_back(ReinGroupdata);
                }
            }
        }
    }
}

void RebarDetailsDialog::ExtractGroupData()
{
    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)
        return;
    BPProjectP pProject = pProjectManager->getMainProject();
    int i = 0;
    for (auto item : vecTbdpRebarGroup)
    { 
        AddRebarItemToList(*item, pProject,i);
        i++;
    }
    for (auto item : vecBPEntityId)
    {
        AddUnitRebarToList(item, pProject,i);
        i++;
    }
}

bool RebarDetailsDialog::ExportListToExcel(CListCtrl& listCtrl, const CString& filePath)
{
    // 转换路径为 UTF-8
    CT2A utf8Path(filePath, CP_UTF8);

    // 创建工作簿
    lxw_workbook* workbook = workbook_new(utf8Path.m_psz);
    if (!workbook) {
        std::cerr << "无法创建工作簿！" << std::endl;
        return false;
    }

    // 添加工作表
    lxw_worksheet* sheet = workbook_add_worksheet(workbook, "Sheet1");

    // 设置表头格式
    lxw_format* header_format = workbook_add_format(workbook);
    format_set_bold(header_format);
    format_set_bg_color(header_format, LXW_COLOR_GRAY);
    format_set_align(header_format, LXW_ALIGN_CENTER);

    // 写入表头
    const char* headers[] = { u8"编号", u8"直径(mm)",u8"长度(m)" ,u8"根数", u8"共长(m)", u8"单位重(kg/m)", u8"重量(kg)" };
    for (int col = 0; col < 7; ++col)
    {
        worksheet_write_string(sheet, 0, col, headers[col], header_format);
    }

    // 遍历 ListCtrl 数据
    int nRowCount = listCtrl.GetItemCount();
    int nColCount = listCtrl.GetHeaderCtrl()->GetItemCount();  // 获取列数

    for (int row = 0; row < nRowCount; ++row) {
        for (int col = 0; col < nColCount; ++col) {
            CString strItem = listCtrl.GetItemText(row, col);

            // 转换为 UTF-8
            CT2A utf8Text(strItem, CP_UTF8);

            // 判断是否是数字（简单判断，可根据需求调整）
            if (col == 1 || col == 2 || col == 3 || col == 4 || col == 5)
            {
                double dValue = _ttof(strItem);  // 转换为浮点数
                worksheet_write_number(sheet, row + 1, col, dValue, NULL);
            }
            else
            {
                worksheet_write_string(sheet, row + 1, col, utf8Text.m_psz, NULL);
            }
        }
    }

    // 自动调整列宽（可根据需要调整）
    for (int col = 0; col < nColCount; ++col) {
        worksheet_set_column(sheet, col, col, 15, NULL);  // 设置每列宽度为15
    }

    // 保存文件
    lxw_error error = workbook_close(workbook);
    if (error != LXW_NO_ERROR) {
        std::cerr << "保存失败，错误代码: " << error << std::endl;
        return false;
    }

    std::cout << "Excel 文件已生成: " << utf8Path.m_psz << std::endl;
    return true;
}
// 辅助函数：格式化 double 值
CString FormatDouble(double value) {
    if (value == 0.0) return _T("");

    CString str;
    str.Format(_T("%.2f"), value);
    return str;
}
// 辅助函数：格式化 int 值
CString FormatInt(int value) {
    if (value == 0) return _T("");

    CString str;
    str.Format(_T("%d"), value);
    return str;
}
// 将单个 SteelRebarInfo 对象转换为指定格式的字符串
CString ConvertRebarInfoToString(const SteelRebarInfo& rebar)
{
    CString result;  // 开头加上@

    // 按照指定顺序处理每个字段
    std::vector<std::pair<CString, CString>> fields = {
        {_T("is2D"), rebar.is2D},
        {_T("projectNumber"), rebar.projectNumber},
        {_T("drawingNumber"), rebar.drawingNumber},
        {_T("versionNumber"), rebar.versionNumber},
        {_T("rebarPositionCode"), rebar.rebarPositionCode},
        {_T("singleRebarLength"), FormatDouble(rebar.singleRebarLength)},
        {_T("rebarQuantity"), FormatInt(rebar.rebarQuantity)},
        {_T("singleRebarWeight"), FormatDouble(rebar.singleRebarWeight)},
        {_T("rebarDiameter"), FormatDouble(rebar.rebarDiameter)},
        {_T("rebarSpecification"), rebar.rebarSpecification},
        {_T("bendDiameter"), FormatDouble(rebar.bendDiameter)},
        {_T("rebarLayer"), rebar.rebarLayer},
        {_T("geometryInfo"), rebar.geometryInfo},
        {_T("bendAngle"), FormatDouble(rebar.bendAngle)},
        {_T("inspectionCode"), rebar.inspectionCode}
    };

    bool firstField = true;
    for (const auto& field : fields)
    {
        CString prefix = prefixMap[field.first];
        CString value = field.second;

        //// 跳过空值
        //if (value.IsEmpty())
        //{
        //    continue;
        //}

        // 添加@符号分隔符（不是第一个字段才加）
        if (!firstField)
        {
            result += _T("@");
        }
        firstField = false;

        // 拼接前缀和值
        if (!prefix.IsEmpty())
        {
            result += prefix + value;
        }
        else
        {
            result += value;
        }
    }

    result += _T("@");  // 结尾加上@
    return result;
}

// 遍历整个 vector，生成字符串数组
std::vector<CString> ConvertRebarListToStrings(const std::vector<SteelRebarInfo>& vecRebarList) {
    std::vector<CString> result;
    
    for (const auto& rebar : vecRebarList) {
        CString line = ConvertRebarInfoToString(rebar);
        if (!line.IsEmpty()) {
            result.push_back(line);
        }
    }
    return result;
}

bool RebarDetailsDialog::ExportListToBVBS(vector< SteelRebarInfo> &vecRebarList, const CString& filePath)
{
    // 尝试打开文件
    CStdioFile file;
    if (!file.Open(filePath, CFile::modeCreate | CFile::modeWrite | CFile::typeText))
    {
        AfxMessageBox(_T("错误：无法创建或写入文件！"));
        return false;
    }

    // 逐行写入数据
    for (const auto& strLine : vecRebarList)
    {
        CString line = ConvertRebarInfoToString(strLine);
        file.WriteString(line + _T("\n"));
    }
    file.Close();
    return true;
}

CString GetSavePath(int nType)
{
    // 参数校验
    if (nType != 1 && nType != 2) 
    {
        AfxMessageBox(_T("参数错误：nType 必须为 1（Excel）或 2（文本文件）"));
        return _T("");
    }

    // 根据类型设置默认文件名和过滤器
    CString strDefaultExt, strDefaultName, strFilter;
    if (nType == 1) {
        strDefaultExt = _T("xlsx");
        strDefaultName = _T("Excel_Report.xlsx");
        strFilter = _T("Excel 文件 (*.xlsx)|*.xlsx|所有文件 (*.*)|*.*||");
    }
    else {
        strDefaultExt = _T("txt");
        strDefaultName = _T("Txt_Report.txt");
        strFilter = _T("文本文件 (*.txt)|*.txt|所有文件 (*.*)|*.*||");
    }

    // 初始化文件对话框
    CFileDialog fileDlg
    (
        FALSE,                      // 保存模式
        strDefaultExt,              // 默认扩展名
        strDefaultName,             // 默认文件名
        OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
        strFilter
    );

    // 设置对话框标题
    fileDlg.m_ofn.lpstrTitle = _T("请选择保存路径");

    // 显示对话框
    if (fileDlg.DoModal() == IDOK) {
        CString filePath = fileDlg.GetPathName();

        // 检查用户是否手动修改了扩展名
        CString userExt = filePath.Mid(filePath.ReverseFind('.') + 1);
        if (userExt.IsEmpty()) {
            // 用户未输入扩展名，自动补充
            filePath += _T(".") + strDefaultExt;
        }
        else if ((nType == 1 && userExt.CompareNoCase(_T("xlsx")) != 0) ||
            (nType == 2 && userExt.CompareNoCase(_T("txt")) != 0)) {
            AfxMessageBox(_T("警告：文件扩展名与所选类型不匹配！"));
        }

        return filePath;
    }
    return _T(""); // 用户取消
}

void RebarDetailsDialog::OnBnClickedButtonExportExcel()
{
    CString filePath = GetSavePath(1);
    if (filePath.IsEmpty()) 
    {
        return;
    }
    // 2. 导出 Excel（使用方法1或方法2）
    if (ExportListToExcel(m_lstReberDetails, filePath)) 
    {
        AfxMessageBox(_T("导出成功！"));
    }
    else {
        AfxMessageBox(_T("导出失败！"));
    }
}

void RebarDetailsDialog::OnBnClickedButtonExportBvbs()
{
    CString filePath = GetSavePath(2);
    if (filePath.IsEmpty())
    {
        return;
    }
    // 2. 导出 Excel（使用方法1或方法2）
    if (ExportListToBVBS(vecRebarList, filePath))
    {
        AfxMessageBox(_T("导出成功！"));
    }
    else 
    {
        AfxMessageBox(_T("导出失败！"));
    }
}

void RebarDetailsDialog::OnBnClickedCancel()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnCancel();
}

BOOL RebarDetailsDialog::OnInitDialog()
{
    CDialogEx::OnInitDialog();
    InitBVBSListHeader();
    ObtainGroupData();//获取钢筋数据 
    ExtractGroupData();//加载组数据
    //LoadBVBSDataToList(); 

    return TRUE;  
}

void RebarDetails()
{
    if (!ReinDataFun::getCCLicense(L"钢筋明细查看"))
    {
        return;
    }

    RebarDetailsDialog *pop = new RebarDetailsDialog();
    pop->DoModal();
    delete pop;
}

void RebarDetailsDialog::OnLvnItemchangedListRebarDetails(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
    // TODO: 在此添加控件通知处理程序代码
    *pResult = 0;
}

AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("RebarDetails"), &RebarDetails);
AutoDoRegisterFunctionsEnd


