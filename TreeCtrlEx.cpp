#include "pch.h"
#include "TreeCtrlEx.h"
#include "ReinDataFun.h"

const double EPS = 1e-5;

using namespace ReinDataFun;

CTreeCtrlEx::CTreeCtrlEx() : m_hLastSelected(NULL) {}

CTreeCtrlEx::~CTreeCtrlEx() {}

BEGIN_MESSAGE_MAP(CTreeCtrlEx, CTreeCtrl)
    ON_WM_LBUTTONDOWN()
    ON_WM_KEYDOWN()
    ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, &CTreeCtrlEx::OnNMCustomdraw) // 添加自定义绘制
END_MESSAGE_MAP()

// 多选核心逻辑：处理鼠标点击
void CTreeCtrlEx::OnLButtonDown(UINT nFlags, CPoint point) {
    UINT nHitFlags = 0;
    HTREEITEM hItem = HitTest(point, &nHitFlags);

    if (hItem && (nHitFlags & TVHT_ONITEM)) {
        BOOL bCtrl = (::GetKeyState(VK_CONTROL) & 0x8000);
        BOOL bShift = (::GetKeyState(VK_SHIFT) & 0x8000);

        if (bShift && m_hLastSelected) {
            // Shift+点击：范围选择
            ClearSelection();
            SelectRange(m_hLastSelected, hItem);
        }
        else if (bCtrl) {
            // Ctrl+点击：切换选中状态
            ToggleSelection(hItem);
        }
        else {
            // 单选模式
            ClearSelection();
            SelectItemEx(hItem);
        }
        m_hLastSelected = hItem;
        Invalidate(); // 触发重绘
    }
    CTreeCtrl::OnLButtonDown(nFlags, point);
}

// 键盘事件处理（支持Shift/Ctrl）
void CTreeCtrlEx::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) {
    if (nChar == VK_CONTROL || nChar == VK_SHIFT) {
        // 更新键盘状态，无需额外操作
    }
    CTreeCtrl::OnKeyDown(nChar, nRepCnt, nFlags);
}
// 自定义绘制处理函数
void CTreeCtrlEx::OnNMCustomdraw(NMHDR* pNMHDR, LRESULT* pResult) {
    NMTVCUSTOMDRAW* pCD = reinterpret_cast<NMTVCUSTOMDRAW*>(pNMHDR);
    *pResult = CDRF_DODEFAULT;

    switch (pCD->nmcd.dwDrawStage) {
        case CDDS_PREPAINT:
            *pResult = CDRF_NOTIFYITEMDRAW; // 请求节点绘制通知
            break;

        case CDDS_ITEMPREPAINT: {
            HTREEITEM hItem = (HTREEITEM)pCD->nmcd.dwItemSpec;

            // 设置选中节点的背景色
            if (IsItemSelected(hItem)) {
                pCD->clrText = GetSysColor(COLOR_WINDOWTEXT); // 保持文字颜色
                pCD->clrTextBk = RGB(180, 215, 255);        // 浅蓝背景
            }
            *pResult = CDRF_DODEFAULT;
            break;
        }
    }
}

// --- 辅助函数实现 ---
void CTreeCtrlEx::SelectItemEx(HTREEITEM hItem, BOOL bSelect)
{

    if (bSelect && !IsItemSelected(hItem))
    {
        m_vecSelectedItems.push_back(hItem);
        return;
#if 1
        HTREEITEM childitem = GetChildItem(hItem);
        if (!childitem)  // 如果没有子节点
            return;      // 直接返回
        //LPNMTREEVIEW pNMTreeView = reinterpret_cast<LPNMTREEVIEW>(hItem);
        //HTREEITEM hSelectedItem = pNMTreeView->itemNew.hItem;

        DWORD_PTR dwData = GetItemData(childitem);
#endif
        if (dwData != NULL)
        {
            BPSelectionSetManager::getInstance().emptyAll();
            ReinDataFun::ReinData* pData = reinterpret_cast<ReinDataFun::ReinData*>(dwData);
            if (pData == NULL)
                return;
            BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
            if (pProjectManager == nullptr)
                return;
            BPProjectP pProject = pProjectManager->getMainProject();
            if (pProject == nullptr)
                return;
            BPModelBaseP ptrModel = pProject->getActiveModel();

            BPEntityPtr ptrRebar = pProject->getEntityById(pData->m_bindReinId);
            if (ptrRebar.isNull())
                return;

            p3d::PString pstrName;
            ptrRebar->getClassName(pstrName);
            int r_sign;
            if (pstrName == PBM_CLASS_LineRebar_W)
            {
                r_sign = 1;
            }
            else if (pstrName == PBM_CLASS_HoopRein_W)
            {
                r_sign = 2;
            }
            else if (pstrName == PBM_CLASS_PointRebar_W)
            {
                r_sign = 3;
            }
            if (!m_vecSelectedItems.empty())
            {
                if (sign != r_sign)
                {
                    AfxMessageBox(L"请选择同类型钢筋组!");
                    return;
                }
                bool iskey = NodeTypeComparison(m_vecSelectedItems[0], hItem);
                if (iskey)
                {
                    m_vecSelectedItems.push_back(hItem);
                }
            }
            else
            {
                sign = r_sign;
                m_vecSelectedItems.push_back(hItem);
            }
        }
    }
    else if (!bSelect)
    {
        auto it = std::find(m_vecSelectedItems.begin(), m_vecSelectedItems.end(), hItem);
        if (it != m_vecSelectedItems.end())
            m_vecSelectedItems.erase(it);
    }
}

void CTreeCtrlEx::ToggleSelection(HTREEITEM hItem) 
{
    if (IsItemSelected(hItem)) 
    {
        SelectItemEx(hItem, FALSE);
    }
    else 
    {
        SelectItemEx(hItem, TRUE);
    }
}

void CTreeCtrlEx::SelectRange(HTREEITEM hStart, HTREEITEM hEnd) 
{
    std::vector<HTREEITEM> arrNodes;
    FlattenSubtree(GetRootItem(), arrNodes); // 扁平化所有节点

    auto itStart = std::find(arrNodes.begin(), arrNodes.end(), hStart);
    auto itEnd = std::find(arrNodes.begin(), arrNodes.end(), hEnd);
    if (itStart == arrNodes.end() || itEnd == arrNodes.end()) return;

    if (itStart > itEnd) std::swap(itStart, itEnd);
    for (auto it = itStart; it <= itEnd; ++it) {
        SelectItemEx(*it, TRUE);
    }
}

void CTreeCtrlEx::FlattenSubtree(HTREEITEM hRoot, std::vector<HTREEITEM>& arrItems) 
{
    if (!hRoot) return;
    HTREEITEM hChild = GetChildItem(hRoot);
    while (hChild) {
        arrItems.push_back(hChild);
        if (ItemHasChildren(hChild))
            FlattenSubtree(hChild, arrItems); // 递归遍历子节点
        hChild = GetNextSiblingItem(hChild);
    }
}

BOOL CTreeCtrlEx::IsItemSelected(HTREEITEM hItem) const {
    return std::find(m_vecSelectedItems.begin(), m_vecSelectedItems.end(), hItem) != m_vecSelectedItems.end();
}

void CTreeCtrlEx::ClearSelection() {
    m_vecSelectedItems.clear();
}

std::vector<HTREEITEM> CTreeCtrlEx::GetSelectedItems() const {
    return m_vecSelectedItems;
}

void CTreeCtrlEx::TreeNodeMerging()
{
    // 检查选中列表是否至少有一个节点作为目标父节点
    if (m_vecSelectedItems.empty())
        return;

    HTREEITEM hFirstItem = m_vecSelectedItems[0];
    DWORD_PTR hFirstData = GetItemData(hFirstItem);
    ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(hFirstData);
    ReinGroupData *newData =new  ReinGroupData();

    newData = new ReinGroupData(*pData); // 调用拷贝构造函数
    pData->m_vecReinGroupData.push_back(newData);
    if (!hFirstItem)
        return;

    // 遍历除第一个节点外的所有选中节点
    for (size_t i = 1; i < m_vecSelectedItems.size(); ++i)
    {
        HTREEITEM hCurrentItem = m_vecSelectedItems[i];
        if (!hCurrentItem)
            continue;
        DWORD_PTR hFirstData = GetItemData(hCurrentItem);
        ReinGroupData* hCurrentData = reinterpret_cast<ReinGroupData*>(hFirstData);
        pData->m_vecReinGroupData.push_back(hCurrentData);
        for (auto it : hCurrentData->m_vecRebar) 
        {
            pData->m_vecRebar.push_back(it);
        }
        // 处理当前节点的所有子节点
        HTREEITEM hChild = GetChildItem(hCurrentItem);
        while (hChild)
        {
            // 保存下一个子节点的句柄，因为当前节点会被删除
            HTREEITEM hNextChild = GetNextSiblingItem(hChild);

            // 1. 获取原节点的文本
            CString strText = GetItemText(hChild);

            DWORD_PTR dwData = GetItemData(hChild);      // 附加数据

            // 3. 在目标父节点下新建一个相同的节点
            HTREEITEM hNewItem = InsertItem(strText, hFirstItem, TVI_LAST);

            // 4. 设置新节点的附加数据
            if (hNewItem)
            {
                SetItemData(hNewItem, dwData);
            }

            // 5. 删除原节点
            DeleteItem(hChild);

            // 处理下一个子节点
            hChild = hNextChild;
        }
        DeleteItem(hCurrentItem);
    }
}

void CTreeCtrlEx::TreeNodeSplitting()
{
    // 检查选中列表是否只有一个节点
    if (m_vecSelectedItems.size() != 1)
        return;

    HTREEITEM hSelectedItem = m_vecSelectedItems[0];
    if (!hSelectedItem)
        return;

    // 获取选中节点的文本，作为新父节点的基础名称
    CString strBaseName = GetItemText(hSelectedItem);

    // 从原节点名称中提取前缀和数字部分（例如从"配筋组1"中提取"配筋组"和1）
    CString strPrefix;
    int nBaseNumber = 1;
    int nFirstDigitPos = -1;

    // 查找第一个数字的位置
    for (int i = 0; i < strBaseName.GetLength(); i++)
    {
        if (_istdigit(strBaseName[i]))
        {
            nFirstDigitPos = i;
            break;  // 找到第一个数字就停止
        }
    }

    // 提取前缀和数字
    if (nFirstDigitPos >= 0)
    {
        // 前缀是从开始到第一个数字之前的部分
        strPrefix = strBaseName.Left(nFirstDigitPos);
        // 数字部分是从第一个数字到结尾
        CString strNumber = strBaseName.Mid(nFirstDigitPos);
        nBaseNumber = _ttoi(strNumber);

        // 处理数字转换失败的情况
        if (nBaseNumber == 0 && strNumber.Compare(_T("0")) != 0)
        {
            nBaseNumber = 1; // 如果不是"0"但转换失败，默认使用1
        }
    }
    else
    {
        // 如果没有数字，使用整个名称作为前缀，基数为1
        strPrefix = strBaseName;
        nBaseNumber = 1;
    }

    // 获取第一个子节点（需要保留的节点）
    HTREEITEM hFirstChild = GetChildItem(hSelectedItem);
    if (!hFirstChild)
        return; // 没有子节点，无需处理

    // 收集剩余的子节点
    std::vector<HTREEITEM> vecOtherChildren;
    HTREEITEM hChild = GetNextSiblingItem(hFirstChild);
    while (hChild)
    {
        vecOtherChildren.push_back(hChild);
        hChild = GetNextSiblingItem(hChild);
    }

    // 如果没有其他子节点，无需继续处理
    if (vecOtherChildren.empty())
        return;

    // 获取选中节点的父节点，作为新创建节点的父节点
    HTREEITEM hParent = GetParentItem(hSelectedItem);

    DWORD_PTR dwData = GetItemData(hSelectedItem);
    ReinGroupData* pData = reinterpret_cast<ReinGroupData*>(dwData);
    pData->m_vecRebar = pData->m_vecReinGroupData[0]->m_vecRebar;
    SetItemData(hSelectedItem, DWORD_PTR(pData));

    // 遍历其余子节点，为每个创建新的父节点
    for (size_t i = 0; i < vecOtherChildren.size(); ++i)
    {
        HTREEITEM hCurrentChild = vecOtherChildren[i];
        if (!hCurrentChild)
            continue;

        // 创建新的父节点名称（前缀 + 递增数字，如"配筋组2"、"配筋组3"等）
        CString strNewParentName;
        strNewParentName.Format(_T("%s%d"), strPrefix, nBaseNumber + i + 1);

        // 创建新的父节点，插入到原节点之后
        HTREEITEM hNewParent = InsertItem(strNewParentName, hParent, hSelectedItem);
        if (!hNewParent)
            continue;

        //// 复制原节点的附加数据到新父节点
        //DWORD_PTR dwData = GetItemData(hSelectedItem);
        //SetItemData(hNewParent, dwData);

        SetItemData(hNewParent, DWORD_PTR(pData->m_vecReinGroupData[i+1]));

        // 保存子节点的文本和数据
        CString strChildText = GetItemText(hCurrentChild);
        DWORD_PTR dwChildData = GetItemData(hCurrentChild);
         
        // 在新父节点下创建相同的子节点
        HTREEITEM hNewChild = InsertItem(strChildText, hNewParent, TVI_LAST);
        if (hNewChild)
        {
            SetItemData(hNewChild, dwChildData);
        }

        // 删除原位置的子节点
        DeleteItem(hCurrentChild);
    }
}

bool CTreeCtrlEx::NodeTypeComparison(HTREEITEM Node1, HTREEITEM Node2)
{
    DWORD_PTR dwData1 = GetItemData(Node1);
    ReinGroupData* pData1 = reinterpret_cast<ReinGroupData*>(dwData1);

    DWORD_PTR dwData2 = GetItemData(Node2);
    ReinGroupData* pData2 = reinterpret_cast<ReinGroupData*>(dwData2);

    //几何方向
    BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
    if (pProjectManager == nullptr)
        return false;
    BPProjectP pProject = pProjectManager->getMainProject();
    if (pProject == nullptr)
        return false;

    PModelId ModelId = pProject->getActiveModel()->getModelId();

    BPEntityId  EntID1(ModelId, pData1->ReferReinID.m_entityId);
    BPEntityPtr bpentBody1 = pProject->getEntityById(EntID1);
    PString pstrClassName;
    bpentBody1->getClassName(pstrClassName);
    BPDataPtr entdata1 = BPDataUtil::getDataOnEntity(*bpentBody1);

    BPEntityId  EntID2(ModelId, pData2->ReferReinID.m_entityId);
    BPEntityPtr bpentBody2 = pProject->getEntityById(EntID2);
    PString pstrClassName2;
    bpentBody2->getClassName(pstrClassName2);
    BPDataPtr entdata2 = BPDataUtil::getDataOnEntity(*bpentBody2);

    //钢筋类型
    if (pData1->m_eRebarType != pData2->m_eRebarType)
    {
        return false;
    }
    //布置方式
    if (pData1->m_eCreateTypeRG != pData2->m_eCreateTypeRG)
    {
        AfxMessageBox(L"合并的钢筋布置方式不一致!");
        return false;
    }

    //构造参数
    double Radius1 = pData1->m_dReinRadiusRG;
    double Radius2 = pData2->m_dReinRadiusRG;

    if (abs(Radius1 - Radius2) > EPS)
    {
        AfxMessageBox(L"合并的钢筋构造参数式不一致!");
        return false;
    }
    if (pstrClassName == PBM_CLASS_LineRebar_W)
    {
        TbdpLineRebar rein1;
        rein1.initFromData(*entdata1);
        GePoint3d ptStart1 = rein1.m_ptStart;
        GePoint3d m_ptEnd1 = rein1.m_ptEnd;
        GeVec3d vec3d1 = GetFAVecTest(ptStart1, m_ptEnd1, GetCricleCenterTest(ptStart1, m_ptEnd1));
        vec3d1.normalize();

        TbdpLineRebar rein2;
        rein2.initFromData(*entdata2);
        GePoint3d ptStart2 = rein2.m_ptStart;
        GePoint3d m_ptEnd2 = rein2.m_ptEnd;
        GeVec3d vec3d2 = GetFAVecTest(ptStart2, m_ptEnd2, GetCricleCenterTest(ptStart2, m_ptEnd2));
        vec3d2.normalize();

        if (rein1.m_nFaceID != rein2.m_nFaceID)
        {
            AfxMessageBox(L"合并的钢筋面不一致!");
            return false;
        }

        if (vec3d1 != vec3d2)
        {
            return false;
        }
        rein1.m_strPrefix = L"合并直筋";
    }
    else if (pstrClassName == PBM_CLASS_HoopRein_W)
    {
        TbdpHoopRebar rein1;
        rein1.initFromData(*entdata1);

        TbdpHoopRebar rein2;
        rein2.initFromData(*entdata2);

        if (rein1.m_vecPoints.size() != rein2.m_vecPoints.size())
        {
            return false;
        }
        double dist1 = rein1.m_vecPoints[0].distance(rein2.m_vecPoints[0]);

        for (size_t i = 0; i < rein1.m_vecPoints.size(); ++i) {
            double dist = rein1.m_vecPoints[i].distance(rein2.m_vecPoints[i]);
            if (abs(dist - dist1) > EPS)
            {
                return false;
            }
        }
        if (rein1.m_nFaceID != rein2.m_nFaceID)
        {
            AfxMessageBox(L"合并的钢筋面不一致!");
            return false;
        }
        rein1.m_strPrefix = L"合并箍筋";
    }
    else if (pstrClassName == PBM_CLASS_PointRebar_W)
    {
        TbdpPointRebar rein1;
        rein1.initFromData(*entdata1);

        TbdpPointRebar rein2;
        rein2.initFromData(*entdata2);
        if (rein1.m_vecPoints.size() != rein2.m_vecPoints.size())
        {
            return false;
        }
        double dist1 = rein1.m_vecPoints[0].distance(rein2.m_vecPoints[0]);

        for (size_t i = 0; i < rein1.m_vecPoints.size(); ++i) {
            double dist = rein1.m_vecPoints[i].distance(rein2.m_vecPoints[i]);
            if (abs(dist - dist1) > EPS)
            {
                return false;
            }
        }
        rein1.m_strPrefix = L"合并点筋";
    }
    return true;
}
//获取法向量
GeVec3d CTreeCtrlEx::GetFAVecTest(GePoint3d point1, GePoint3d point2, GePoint3d pointCenter)
{
    //向量1
    GeVec3d vec1 = GeVec3d::create(point1.x - pointCenter.x, point1.y - pointCenter.y, point1.z - pointCenter.z);
    //向量2
    GeVec3d vec2 = GeVec3d::create(point2.x - pointCenter.x, point2.y - pointCenter.y, point2.z - pointCenter.z);
    //最终向量
    GeVec3d vec = GeVec3d::create(vec1.x * vec2.x, vec1.y * vec2.y, vec1.z * vec2.z);
    return vec;
}

// 获取圆心
GePoint3d CTreeCtrlEx::GetCricleCenterTest(GePoint3d point1, GePoint3d point2)
{
    //圆心
    GePoint3d centerPoint = GePoint3d::create(point2.x - point1.x, point2.y - point1.y, point2.z - point1.z);
    centerPoint.x += point1.x;
    centerPoint.y += point1.y;
    centerPoint.z += point1.z;

    return centerPoint;
}
