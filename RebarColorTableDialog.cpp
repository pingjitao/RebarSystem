// RebarColorTableDialog.cpp: 实现文件
//

#include "pch.h"
#include "RebarColorTableDialog.h"
#include "RebarGroupManager.h"



// RebarColorTableDialog 对话框

IMPLEMENT_DYNAMIC(RebarColorTableDialog, CDialogEx)

RebarColorTableDialog::RebarColorTableDialog(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_REBAR_COLOR_TABLE, pParent)
	,m_nRowHeight(20)  // 设置行高为20像素
{

}

RebarColorTableDialog::~RebarColorTableDialog()
{
}

void RebarColorTableDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_REBAR_COLOR_TABLE, m_listCtrl);
}


BEGIN_MESSAGE_MAP(RebarColorTableDialog, CDialogEx)
	ON_NOTIFY(NM_CUSTOMDRAW, IDC_LIST_REBAR_COLOR_TABLE, &RebarColorTableDialog::OnLvnItemchangedListRebarColorTable)
	ON_BN_CLICKED(IDC_BUTTON_APPLY_PROJECT, &RebarColorTableDialog::OnBnClickedButtonApplytoProject)
    ON_NOTIFY(NM_CLICK, IDC_LIST_REBAR_COLOR_TABLE, &RebarColorTableDialog::OnNMClickListRebarColorTable)
END_MESSAGE_MAP()

// RebarColorTableDialog 消息处理程序
void RebarColorTableDialog::OnLvnItemchangedListRebarColorTable(NMHDR* pNMHDR, LRESULT* pResult)
{
    NMLVCUSTOMDRAW* pLVCD = reinterpret_cast<NMLVCUSTOMDRAW*>(pNMHDR);
    *pResult = CDRF_DODEFAULT;

    switch (pLVCD->nmcd.dwDrawStage)
    {
        case CDDS_PREPAINT:
            *pResult = CDRF_NOTIFYITEMDRAW;
            break;
        case CDDS_ITEMPREPAINT:
            // 设置行高为20像素
            pLVCD->nmcd.rc.bottom = pLVCD->nmcd.rc.top + m_nRowHeight;
            *pResult = CDRF_NOTIFYSUBITEMDRAW | CDRF_NEWFONT;
            break;

        case CDDS_ITEMPREPAINT | CDDS_SUBITEM:
        {
            int row = static_cast<int>(pLVCD->nmcd.dwItemSpec);
            int col = pLVCD->iSubItem;

            // 查找单元格数据
            auto cellKey = std::make_pair(row, col);
            auto it = m_cellData.find(cellKey);

            if (it != m_cellData.end())
            {
                // 使用存储的单元格数据设置背景色
                pLVCD->clrTextBk = it->second.color;

                // 设置文本颜色（根据背景色自动调整）
                COLORREF textColor = (GetRValue(it->second.color) +
                    GetGValue(it->second.color) +
                    GetBValue(it->second.color)) < 382 ?
                    RGB(255, 255, 255) : RGB(0, 0, 0);
                pLVCD->clrText = textColor;
            }
            else
            {
                // 默认颜色设置
                pLVCD->clrText = RGB(0, 0, 0);
                pLVCD->clrTextBk = RGB(255, 255, 255);
            }
            *pResult = CDRF_NEWFONT;
            break;
        }
    }
}
// 新增：点击单元格事件处理
void RebarColorTableDialog::OnNMClickListRebarColorTable(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMITEMACTIVATE pNMItemActivate = reinterpret_cast<LPNMITEMACTIVATE>(pNMHDR);

    // 获取点击的行和列
    int nItem = pNMItemActivate->iItem;
    int nSubItem = pNMItemActivate->iSubItem;

    // 确保点击的是有效单元格（排除表头）
    if (nItem > 0 && nSubItem > 0)
    {
        // 获取当前单元格颜色
        COLORREF currentColor = RGB(255, 255, 255); // 默认白色
        auto it = m_cellData.find({ nItem, nSubItem });
        if (it != m_cellData.end())
        {
            currentColor = it->second.color;
        }

        // 创建颜色选择对话框
        CColorDialog dlg(currentColor, CC_FULLOPEN | CC_RGBINIT, this);

        // 显示对话框
        if (dlg.DoModal() == IDOK)
        {
            // 获取选择的颜色
            COLORREF newColor = dlg.GetColor();

            // 保存到单元格数据
            SetCellColor(nItem, nSubItem, newColor);

            // 刷新显示
            CRect rect;
            if (m_listCtrl.GetSubItemRect(nItem, nSubItem, LVIR_BOUNDS, rect))
            {
                m_listCtrl.InvalidateRect(rect);
                m_listCtrl.UpdateWindow();
            }
        }
    }
    m_listCtrl.SetItemState(-1, 0, LVIS_SELECTED);
    *pResult = 0;
}

void RebarColorTableDialog::OnBnClickedButtonApplytoProject()
{
    BPProjectP pProject = BIMBase::Core::BPApplication::getInstance().getProjectManager()->getMainProject();
    pvector<BPEntityPtr>* vecBPEntityPtr = pProject->getActiveModel()->getGraphicEntitys();
    mapRebarColorGroup.clear();
    for (auto entityItem : *vecBPEntityPtr)
    {
        BPDataPtr dataPtr = BPDataUtil::getDataOnEntity(*entityItem);
        p3d::PString pstrName;
        entityItem->getClassName(pstrName);
        BPEntityId EntityId = entityItem->getEntityId();
        RebarGroupManager* pop = RebarGroupManager::GetInstance();
        COLORREF color;
        int b;
        int g;
        int r;
        if (pstrName == PBM_CLASS_LineRebar_W)
        {
            TbdpLineRebar tempRebar;
            tempRebar.initFromData(*dataPtr);
            CString strRebarGrade;
            if (tempRebar.m_eRebarGrade == 0)
            {
                strRebarGrade = L"HPB300";
            }
            else if (tempRebar.m_eRebarGrade == 1)
            {
                strRebarGrade = L"HRB400";
            }
            else
            {
                strRebarGrade = L"HRB500";
            }
            CString strDiameter;
            strDiameter.Format(_T("%d"), static_cast<int>(tempRebar.m_dDiameter));
            color = FindColorByDiameterAndStrength(strDiameter, strRebarGrade);
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            tempRebar.m_nColor = BIMBase::BPColorDef((double)r, (double)g, (double)b);
            tempRebar.replaceInProject(*pProject);
        }
        else if (pstrName == PBM_CLASS_HoopRein_W)
        {
            TbdpHoopRebar tempHoop;
            tempHoop.initFromData(*dataPtr);
            CString strRebarGrade;
            if (tempHoop.m_eRebarGrade == 0)
            {
                strRebarGrade = L"HPB300";
            }
            else if (tempHoop.m_eRebarGrade == 1)
            {
                strRebarGrade = L"HRB400";
            }
            else
            {
                strRebarGrade = L"HRB500";
            }
            CString strDiameter;
            strDiameter.Format(_T("%d"), static_cast<int>(tempHoop.m_dDiameter));
            color = FindColorByDiameterAndStrength(strDiameter, strRebarGrade);
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            tempHoop.m_nColor = BIMBase::BPColorDef((double)r, (double)g, (double)b);
            tempHoop.replaceInProject(*pProject);
        }
        else if (pstrName == PBM_CLASS_PointRebar_W)
        {
            TbdpPointRebar tempPoint;
            tempPoint.initFromData(*dataPtr);
            CString strRebarGrade;
            if (tempPoint.m_eRebarGrade == 0)
            {
                strRebarGrade = L"HPB300";
            }
            else if (tempPoint.m_eRebarGrade == 1)
            {
                strRebarGrade = L"HRB400";
            }
            else
            {
                strRebarGrade = L"HRB500";
            }
            CString strDiameter;
            strDiameter.Format(_T("%d"), static_cast<int>(tempPoint.m_dDiameter));
            color = FindColorByDiameterAndStrength(strDiameter, strRebarGrade);
            b = (color >> 16) & 0xFF;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            tempPoint.m_nColor = BIMBase::BPColorDef((double)r, (double)g, (double)b);
            tempPoint.replaceInProject(*pProject);
        }

        uint64_t ReberGroupID = pop->FindRebarGroupId(EntityId);
        ReinDataFun::ReinGroupData* ReinGroupdata = pop->GetRebarGroupData(ReberGroupID);
        if (mapRebarColorGroup.find(ReberGroupID) == mapRebarColorGroup.end())
        {
            ReinDataFun::ReinGroupData* ReinGroupdata = pop->GetRebarGroupData(ReberGroupID);
            if (ReinGroupdata)
            {
                mapRebarColorGroup[ReberGroupID] = ReinGroupdata->m_ColorRG;

                GePoint3d gecolor;
                gecolor.x = (double)r;
                gecolor.y = (double)g;
                gecolor.z = (double)b;
                ReinGroupdata->m_ColorRG = gecolor;
            }
        }
    }
    AfxMessageBox(_T("已应用到工程！"), MB_OK | MB_ICONINFORMATION);
    CDialogEx::OnOK();
}
COLORREF RebarColorTableDialog::FindColorByDiameterAndStrength(const CString & diameter, const CString & strength)
{
    for (const auto& pair : m_cellData)
    {
        const CellData& data = pair.second;
        if (data.diameter == diameter && data.strength == strength)
        {
            return data.color;
        }
    }
    return RGB(0, 0, 0); // 返回默认颜色（白色）表示未找到
}

void RebarColorTableDialog::SetRowColor(int row, COLORREF color)
{
}

void RebarColorTableDialog::SetColumnColor(int col, COLORREF color)
{
}

void RebarColorTableDialog::SetCellColor(int row, int col, COLORREF color)
{
	auto it = m_cellData.find({ row, col });
	if (it != m_cellData.end()) 
	{
		it->second.color = color;
	}
	else 
	{
		// 如果单元格数据不存在，创建新的
		CellData data;
		data.color = color;
		data.diameter = m_listCtrl.GetItemText(row, 0);
		data.strength = m_columnTitles[col];
		m_cellData[{row, col}] = data;
	}
}

void RebarColorTableDialog::ResetColors()
{
}


BOOL RebarColorTableDialog::OnInitDialog()
{
	CDialogEx::OnInitDialog();
	// 设置列表控件样式
	m_listCtrl.SetExtendedStyle(LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

	// 设置列宽
	int columnWidths[COLUMN_COUNT] = { 100, 80, 80, 80, 80, 90, 90, 80, 90, 80 };

	// 添加列
	for (int i = 0; i < COLUMN_COUNT; i++)
	{
		m_listCtrl.InsertColumn(i, m_columnTitles[i], LVCFMT_CENTER, columnWidths[i]);
	}
    // 添加行数据

	for (int i = 0; i < ROW_COUNT; i++)
	{
		int nItem = m_listCtrl.InsertItem(i, m_diameterData[i]);

		// 为每个单元格添加示例数据
		for (int j = 1; j < COLUMN_COUNT; j++)
		{
			CString value;

			value = _T(""); // 其他单元格为空

			m_listCtrl.SetItemText(nItem, j, value);
		}
	}

    // 第1列：蓝色系（由浅到深）
    COLORREF blueColors[17] = 
    {
        RGB(173, 216, 230), // 浅蓝色
        RGB(160, 200, 220),
        RGB(145, 185, 210),
        RGB(130, 170, 200),
        RGB(115, 155, 190),
        RGB(100, 140, 180),
        RGB(85, 125, 170),
        RGB(70, 110, 160),
        RGB(55, 95, 150),
        RGB(40, 80, 140),
        RGB(25, 65, 130),
        RGB(10, 50, 120),
        RGB(0, 35, 110),
        RGB(0, 20, 100),
        RGB(0, 10, 90),
        RGB(0, 5, 80),
        RGB(0, 0, 70)      // 深蓝色
    };

    // 第2列：红色系（由浅到深）
    COLORREF redColors[17] = 
    {
        RGB(255, 182, 193), // 浅粉红
        RGB(245, 172, 183),
        RGB(235, 162, 173),
        RGB(225, 152, 163),
        RGB(215, 142, 153),
        RGB(205, 132, 143),
        RGB(195, 122, 133),
        RGB(185, 112, 123),
        RGB(175, 102, 113),
        RGB(165, 92, 103),
        RGB(155, 82, 93),
        RGB(145, 72, 83),
        RGB(135, 62, 73),
        RGB(125, 52, 63),
        RGB(115, 42, 53),
        RGB(105, 32, 43),
        RGB(95, 0, 0)      // 深红色
    };

    // 第3列：绿色系（由浅到深）
    COLORREF greenColors[17] = 
    {
        RGB(144, 238, 144), // 浅绿色
        RGB(134, 228, 134),
        RGB(124, 218, 124),
        RGB(114, 208, 114),
        RGB(104, 198, 104),
        RGB(94, 188, 94),
        RGB(84, 178, 84),
        RGB(74, 168, 74),
        RGB(64, 158, 64),
        RGB(54, 148, 54),
        RGB(44, 138, 44),
        RGB(34, 128, 34),
        RGB(24, 118, 24),
        RGB(14, 108, 14),
        RGB(4, 98, 4),
        RGB(0, 88, 0),
        RGB(0, 78, 0)      // 深绿色
    };

    // 第4列：紫色系（由浅到深）
    COLORREF purpleColors[17] = 
    {
        RGB(221, 160, 221), // 梅红色
        RGB(211, 150, 211),
        RGB(201, 140, 201),
        RGB(191, 130, 191),
        RGB(181, 120, 181),
        RGB(171, 110, 171),
        RGB(161, 100, 161),
        RGB(151, 90, 151),
        RGB(141, 80, 141),
        RGB(131, 70, 131),
        RGB(121, 60, 121),
        RGB(111, 50, 111),
        RGB(101, 40, 101),
        RGB(91, 30, 91),
        RGB(81, 20, 81),
        RGB(71, 10, 71),
        RGB(61, 0, 61)     // 深紫色
    };

    // 新增第5列：黄色系（由浅到深）
    COLORREF yellowColors[17] = 
    {
        RGB(255, 255, 204), // 浅黄色
        RGB(255, 255, 179),
        RGB(255, 255, 153),
        RGB(255, 255, 128),
        RGB(255, 255, 102),
        RGB(255, 255, 77),
        RGB(255, 255, 51),
        RGB(255, 255, 26),
        RGB(255, 255, 0),   // 纯黄色
        RGB(230, 230, 0),
        RGB(204, 204, 0),
        RGB(179, 179, 0),
        RGB(153, 153, 0),
        RGB(128, 128, 0),
        RGB(102, 102, 0),
        RGB(77, 77, 0),
        RGB(51, 51, 0)      // 深黄色
    };

    // 新增第6列：灰色系（由浅到深）
    COLORREF grayColors1[17] = 
    {
        RGB(240, 240, 240), // 浅灰色
        RGB(230, 230, 230),
        RGB(220, 220, 220),
        RGB(210, 210, 210),
        RGB(200, 200, 200),
        RGB(190, 190, 190),
        RGB(180, 180, 180),
        RGB(170, 170, 170),
        RGB(160, 160, 160),
        RGB(150, 150, 150),
        RGB(140, 140, 140),
        RGB(130, 130, 130),
        RGB(120, 120, 120),
        RGB(110, 110, 110),
        RGB(100, 100, 100),
        RGB(90, 90, 90),
        RGB(80, 80, 80)     // 深灰色
    };

    // 新增第7列：青色系（由浅到深）
    COLORREF cyanColors[17] = 
    {
        RGB(204, 255, 255), // 浅青色
        RGB(179, 255, 255),
        RGB(153, 255, 255),
        RGB(128, 255, 255),
        RGB(102, 255, 255),
        RGB(77, 255, 255),
        RGB(51, 255, 255),
        RGB(26, 255, 255),
        RGB(0, 255, 255),   // 纯青色
        RGB(0, 230, 230),
        RGB(0, 204, 204),
        RGB(0, 179, 179),
        RGB(0, 153, 153),
        RGB(0, 128, 128),
        RGB(0, 102, 102),
        RGB(0, 77, 77),
        RGB(0, 51, 51)      // 深青色
    };

    // 新增第8列：橙色系（由浅到深）
    COLORREF orangeColors[17] = 
    {
        RGB(255, 229, 204), // 浅橙色
        RGB(255, 214, 179),
        RGB(255, 198, 153),
        RGB(255, 183, 128),
        RGB(255, 167, 102),
        RGB(255, 152, 77),
        RGB(255, 136, 51),
        RGB(255, 121, 26),
        RGB(255, 165, 0),   // 纯橙色
        RGB(230, 149, 0),
        RGB(204, 132, 0),
        RGB(179, 116, 0),
        RGB(153, 99, 0),
        RGB(128, 83, 0),
        RGB(102, 66, 0),
        RGB(77, 50, 0),
        RGB(51, 33, 0)      // 深橙色
    };
                    //粉色
    COLORREF pinkColors[17] = 
    {
        RGB(255, 230, 240), // 浅粉色1
        RGB(255, 220, 235),
        RGB(255, 210, 230),
        RGB(255, 200, 225),
        RGB(255, 190, 220),
        RGB(255, 180, 215),
        RGB(255, 170, 210),
        RGB(255, 160, 205),
        RGB(255, 150, 200),
        RGB(255, 140, 195),
        RGB(255, 130, 190),
        RGB(255, 120, 185),
        RGB(255, 110, 180),
        RGB(255, 100, 175),
        RGB(255, 90, 170),
        RGB(255, 80, 165),
        RGB(255, 70, 160)  // 深粉色1
    };

    // 应用颜色方案 (17行)
    for (int row = 0; row < 17; row++)
    {
        // 第1列：蓝色系
        SetCellColor(row, 1, blueColors[row]);

        // 第2列：红色系
        SetCellColor(row, 2, redColors[row]);

        // 第3列：绿色系
        SetCellColor(row, 3, greenColors[row]);

        // 第4列：紫色系
        SetCellColor(row, 4, purpleColors[row]);

        // 第5列：黄色系
        SetCellColor(row, 5, yellowColors[row]);

        // 第6列：灰色系1
        SetCellColor(row, 6, grayColors1[row]);

        // 第7列：青色系
        SetCellColor(row, 7, cyanColors[row]);

        // 第8列：橙色系
        SetCellColor(row, 8, orangeColors[row]);

        // 第9列：灰色系2
        SetCellColor(row, 9, pinkColors[row]);
    }


	// 立即重绘该单元格
	//CRect rect;
	//m_listCtrl.GetSubItemRect(1, 1, LVIR_BOUNDS, rect);
	//m_listCtrl.InvalidateRect(rect);
	//m_listCtrl.UpdateWindow();

	//// 刷新显示
	//m_listCtrl.Invalidate();
	//// 设置自定义绘制
	//m_listCtrl.ModifyStyle(0, LVS_OWNERDRAWFIXED);
	return TRUE;
}

void RebarColorTable()
{
    RebarColorTableDialog& dialog = RebarColorTableDialog::getInstance();
    dialog.ShowWindow(SW_SHOW);
}
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("RebarColorTable"), &RebarColorTable);
AutoDoRegisterFunctionsEnd
