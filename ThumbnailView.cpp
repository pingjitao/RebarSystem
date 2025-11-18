// ThumbnailView.cpp: 实现文件
//

#include "pch.h"
#include "ThumbnailView.h"
#include "afxdialogex.h"

#include "ThumbnailManager.h"
#include "XThumbnailDrawApi.h"
#include "ThumbnailView.h"

// ThumbnailView 对话框
using namespace XTHUMBNAIL;

IMPLEMENT_DYNAMIC(ThumbnailView, CDialogEx)

ThumbnailView * ThumbnailView::m_spInstance = nullptr;
ThumbnailView::ThumbnailView(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_THUMBNAIL_VIEW, pParent)
{
	m_vecThumbnailProvider.clear();
}

ThumbnailView::~ThumbnailView()
{

}

ThumbnailView* ThumbnailView::GetInstance()
{
	static std::mutex s_mutex;

	std::lock_guard<mutex> lock(s_mutex);
	if (m_spInstance == nullptr)
	{
		m_spInstance = new ThumbnailView();

		int nViewIndex = BPUIFrameWorkUtil::getActiveViewIndex();

		if (!m_spInstance->Create(IDD_DIALOG_THUMBNAIL_VIEW, BPUIFrameWorkUtil::getView(nViewIndex)))
		{
			delete m_spInstance;
			m_spInstance = nullptr;
		}
	}
	return m_spInstance;
}

void ThumbnailView::RefreshView()
{
	if (m_spInstance != nullptr)
	{
		XThumbGrpId idx = m_spInstance->GetCurrentSelectThumbGrpId();

		m_spInstance->RefreshThumbnailLibrary(idx);
	}
}

void ThumbnailView::DestoryView()
{
	if (m_spInstance != nullptr)
	{
		m_spInstance->DestroyWindow();
		delete m_spInstance;
	}
	m_spInstance = nullptr;
}

void ThumbnailView::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_THUMBNAIL_TYPE, m_ctrlDropDown);
	DDX_Control(pDX, IDC_LIST_THUMBNAIL_VIEW, m_ctrlThumbnailList);
}

BOOL ThumbnailView::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	RefreshThumbnailLibrary(0);

	return TRUE;
}

const XThumbnail* ThumbnailView::GetCurrentSelectThumbnail()
{
	const int selectIndex = m_ctrlThumbnailList.GetCurSel();

	// 获取该项目的关联数据（如果有）
	LPTHUMBNAILDATA pData = (LPTHUMBNAILDATA)m_ctrlThumbnailList.GetItemDataPtr(selectIndex);
	if (pData == (LPTHUMBNAILDATA)-1 || pData == nullptr)
	{
		AfxMessageBox(_T("该项目无关联数据！"));
		return nullptr;
	}

	return pData;
}

const XThumbGrpId ThumbnailView::GetCurrentSelectThumbGrpId()
{
	XThumbGrpId idx = 0;
	int index = m_ctrlDropDown.GetCurSel();
	if (index != CB_ERR || index >= 0)
	{
		idx = m_ctrlDropDown.GetItemData(index);
	}
	return idx;
}

void ThumbnailView::RefreshThumbnailLibrary(XThumbGrpId idx)
{
	m_ctrlDropDown.ResetContent();

	int defaultIndex = 0;
	const vector<XThumbnailGroup>& list = ThumbnailManager::GetInstance()->GetThumbnailGroupList();

	for (const XThumbnailGroup& x : list)
	{
		int index = m_ctrlDropDown.InsertString(-1, x.description);
		m_ctrlDropDown.SetItemData(index, x.idx);

		if (idx == x.idx)
		{
			defaultIndex = index;
		}
	}
	m_ctrlDropDown.SetCurSel(defaultIndex);

	// 数据结构转换...
	XThumbnailGroup* lpGroup = ThumbnailManager::GetInstance()->GetThumbnailGroup(idx);

	if (lpGroup != nullptr)
	{
		m_ctrlThumbnailList.SetDataProvider(lpGroup->thumbnails);
	}
}

void ThumbnailView::AddThumbnailPoints(LPCTSTR lpClassType, vector<XPoint>& points)
{
	// 转换点 为 矢量数据...
	// 计算idx；
	XThumbnailId next_idx = 1000;
	for (auto& x : m_vecThumbnailProvider)
	{
		next_idx = max(next_idx, x.idx);
	}

	// 加入默认组 。暂时这样处理.
	XThumbGrpId groupId = 0;

	ThumbnailManager::GetInstance()->AddThumbnail(lpClassType, points);

	XThumbnailGroup* lpGroup = ThumbnailManager::GetInstance()->GetThumbnailGroup(groupId);

	if (lpGroup != nullptr)
	{
		m_ctrlThumbnailList.SetDataProvider(lpGroup->thumbnails);
	}
}

BEGIN_MESSAGE_MAP(ThumbnailView, CDialogEx)
	ON_LBN_DBLCLK(IDC_LIST_THUMBNAIL_VIEW, &ThumbnailView::OnLbnDblclkListThumbnailView)
	ON_CBN_SELCHANGE(IDC_COMBO_THUMBNAIL_GROUP, &ThumbnailView::OnCbnSelchangeComboThumbnailGroup)
END_MESSAGE_MAP()



void ThumbnailView::OnCbnSelchangeComboThumbnailGroup()
{
	// TODO: 在此添加控件通知处理程序代码
	RefreshThumbnailLibrary(GetCurrentSelectThumbGrpId());
}


void ThumbnailView::OnLbnDblclkListThumbnailView()
{
	// 获取鼠标当前位置
	CPoint ptCursor;
	GetCursorPos(&ptCursor);
	m_ctrlThumbnailList.ScreenToClient(&ptCursor);

	// 检查鼠标位置是否在某个项目上
	BOOL bOutside = FALSE;
	int nSelectedIndex = m_ctrlThumbnailList.ItemFromPoint(ptCursor, bOutside);

	if (bOutside || nSelectedIndex == LB_ERR)  // 如果双击在空白处
	{
		return;  // 不处理
	}

	// 获取该项目的关联数据（如果有）
	LPTHUMBNAILDATA pData = (LPTHUMBNAILDATA)m_ctrlThumbnailList.GetItemDataPtr(nSelectedIndex);
	if (pData == (LPTHUMBNAILDATA)-1 || pData == nullptr)
	{
		AfxMessageBox(_T("该项目无关联数据！"));
		return;
	}

	// 获取当前需要恢复的面
	if (BPSelectionSetManager::getInstance().getCount() != 1)
	{
		AfxMessageBox(_T("请选择唯一的配筋面！"));
		return;
	}
	
	BPEntityPtr lpEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if(!lpEntity->isValid())
	{
		return;
	}

	PString strClassName;
	lpEntity->getClassName(strClassName);

	if (strClassName != _T(PBM_CLASS_ReinforcementFace))
	{
		AfxMessageBox(_T("请选择配筋面实体！"));
		return;
	}

	TbdpPointRebar rebar;
	TbdpRebarFace face;
	vector<GePoint3d> facePoints;
	face.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));

	// 
	facePoints = face.m_vecPtFaceOutLine;
	if (facePoints.empty())
	{
		AfxMessageBox(_T("配筋面坐标点为空！"));
		return;
	}

	// 启动 简图布置工具...
	BPUserInputManager::exeCommand("StartThumbnailLayoutTool");
}

#include "ThumbnailView.h"
// 缩略图模式.(自绘缩略图/简图)
void LoadThumbnailLibraryDlg()
{
	auto lpDlg =  ThumbnailView::GetInstance();

	if (lpDlg == nullptr)
	{
		return;
	}
	lpDlg->ShowWindow(SW_SHOW);
}

// 获取选择的曲线加入简图库
void AddToThumbnailLib()
{
	xlog("command: AddToThumbnailLib");
	size_t count = BPSelectionSetManager::getInstance().getCount();
	if (count != 1)
	{
		AfxMessageBox(_T("请选择要加入的单根 钢筋"));
		return;
	}
	// 获取选中的 实体
	BPEntityPtr lpEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (!lpEntity.isValid())
	{
		return;
	}
	PString strClassName;
	lpEntity->getClassName(strClassName);

	// 要求加入的必须是钢筋
	if (strClassName != _T(PBM_CLASS_LineRebar) &&
		strClassName != _T(PBM_CLASS_HoopRein) &&
		strClassName != _T(PBM_CLASS_PointRebar) )
	{
		AfxMessageBox(_T("请选择类型为钢筋的实体"));
		return;
	}

	BPEntityId faceId;
	faceId.invalidate();

	vector<GePoint3d> vecPoint;
	if (strClassName == _T(PBM_CLASS_LineRebar))
	{
		TbdpLineRebar rebar;
		rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
		vecPoint.push_back(rebar.m_ptStart);
		vecPoint.push_back(rebar.m_ptEnd);
		
		faceId = BPEntityId(lpEntity->getEntityId().m_modelId, rebar.m_nFaceID);
	}
	else if (strClassName == _T(PBM_CLASS_HoopRein))
	{
		TbdpHoopRebar rebar;
		rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
		vecPoint = rebar.m_vecPoints;

		faceId = BPEntityId(lpEntity->getEntityId().m_modelId, rebar.m_nFaceID);
	}
	else if (strClassName == _T(PBM_CLASS_PointRebar))
	{
		// 获取点筋 数据 (上面的点).
		TbdpPointRebar rebar;
		rebar.initFromData(*BPDataUtil::getDataOnEntity(*lpEntity));
		vecPoint = rebar.m_vecPoints;

		faceId = BPEntityId(lpEntity->getEntityId().m_modelId, rebar.m_nFaceID);
	}
	else
	{
		AfxMessageBox(_T("请选择类型为钢筋的实体"));
		return;
	}

	if (vecPoint.size() < 2)
	{
		AfxMessageBox(_T("非曲线"));
		return;
	}

	BPEntityPtr lpFaceEntity = BPProject::getActiveProject()->getEntityById(faceId);
	if (!lpFaceEntity.isValid())
	{
		AfxMessageBox(_T("获取面失败."));
		return;
	}
	BPDataPtr lpData = BPDataUtil::getDataOnEntity(*lpFaceEntity);
	if (!lpData.isValid())
	{
		AfxMessageBox(_T("获取配筋面实体数据失败."));
		return;
	}
	TbdpRebarFace faceData;
	faceData.initFromData(*lpData);
	const vector<GePoint3d> facePoints = faceData.m_vecPtFaceOutLine;

	// 多段线....(获取线段的平面)
	// GePlane3d plane3d;
	// plane3d.setByThreePoints(vecPoint[0], vecPoint[1], vecPoint[2]);
#if 0
	// 获取当前相机..
	BPCameraInfoPtr lpCamera = BPCameraInfo::create();
	BPViewManager::getInstance().getActivedViewport()->getCameraInfo(*lpCamera);

	// 获取相机位置
	GePoint3d cameraPoint = lpCamera->getPosition();
	// 获取观察目标点.(相机朝向)
	GePoint3d targetPoint = lpCamera->getTargetPoint();
#endif
	// 包围盒 以坐标值 最小的 点为 原点.（这里不合适）
	// GePoint3d origin = computeBoundingBoxOrigin(vecPoint);
	/*
	xlog("plane3d origin: %f,%f,%f, normal: %f,%f,%f",
		plane3d.origin.x, plane3d.origin.y, plane3d.origin.z,
		plane3d.normal.x, plane3d.normal.y, plane3d.normal.z);
	*/
	// _ApiProject3DTo2D 已经做了归一化处理.
	vector<XPoint> polyline = std::move(_ApiProject3DTo2D(vecPoint, facePoints));

	// 加入简图库..
	ThumbnailManager::GetInstance()->AddThumbnail(strClassName.getWCharCP(), polyline);

#if 1
	// 当前模式下。自动显示加载框. 实际情况要看...
	xlog("Polyline 2d:");
	for (auto& point : polyline)
	{
		//xlog("%10.1f, %10.1f", point.x, point.y);
		xlog("%f, %f", point.x, point.y);
	}
	
	LoadThumbnailLibraryDlg();

	ThumbnailView::RefreshView();

#endif
}

void ShowSelectEntityId()
{
	if (BPSelectionSetManager::getInstance().getCount() < 1)
	{
		return;
	}

	BPEntityPtr lpEntity = BPSelectionSetManager::getInstance().getEntityByIndex(0);
	if (!lpEntity.isValid())
	{
		return;
	}

	CString strMessage;
	BPEntityId entityId = lpEntity->getEntityId();
	strMessage.Format(_T("%d, %llu"), entityId.m_modelId.m_id, entityId.m_entityId);
	AfxMessageBox(strMessage);
}

// BImBase 消息
AutoDoRegisterFunctionsBegin
BPToolsManager::registerFun(_T("AddToThumbnailLib"), &AddToThumbnailLib);
BPToolsManager::registerFun(_T("LoadThumbnailLibraryDlg"), &LoadThumbnailLibraryDlg);

BPToolsManager::registerFun(_T("@Add"), &AddToThumbnailLib);
BPToolsManager::registerFun(_T("@ShowEntityId"), &ShowSelectEntityId);
AutoDoRegisterFunctionsEnd
