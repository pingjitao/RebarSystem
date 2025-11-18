// ThumbnailRebarProps.cpp: 实现文件
//

#include "pch.h"
#include "ThumbnailRebarProps.h"
#include "afxdialogex.h"
#include "ThumbnailManager.h"

// ThumbnailRebarProps 对话框

IMPLEMENT_DYNAMIC(ThumbnailRebarProps, CDialogEx)

ThumbnailRebarProps::ThumbnailRebarProps(XTHUMBNAIL::XThumbnailId thumbnailIdx, CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_THUMBNAIL_PROPS, pParent), m_nThumbnailIdx(thumbnailIdx)
{

}

ThumbnailRebarProps::~ThumbnailRebarProps()
{
	m_ctrlPropertyGrid.RemoveAll();
}

void ThumbnailRebarProps::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MFCPROPERTYGRID_REBAR_PROPS, m_ctrlPropertyGrid);
}


BEGIN_MESSAGE_MAP(ThumbnailRebarProps, CDialogEx)
END_MESSAGE_MAP()


// ThumbnailRebarProps 消息处理程序


BOOL ThumbnailRebarProps::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	m_strRebarClassType = _T(PBM_CLASS_LineRebar);

	CRect rect;
	m_ctrlPropertyGrid.GetClientRect(rect);

	HDITEM hdItem;
	hdItem.mask = HDI_WIDTH;
	hdItem.cxy = m_ctrlPropertyGrid.GetListRect().Width() / 2;	//近似等分的效果，可以设置自己喜欢的宽度
	m_ctrlPropertyGrid.GetHeaderCtrl().SetItem(0, &hdItem);


	m_ctrlPropertyGrid.EnableHeaderCtrl(TRUE, _T("属性"), _T("值"));
	m_ctrlPropertyGrid.SetVSDotNetLook(TRUE);
	m_ctrlPropertyGrid.MarkModifiedProperties(TRUE);

	if (m_strRebarClassType == _T(PBM_CLASS_LineRebar))
	{
		InitEndPointsProperties();
	}
	else if (m_strRebarClassType == _T(PBM_CLASS_HoopRein))
	{
		InitEndPointsProperties();
	}
	else if (m_strRebarClassType == _T(PBM_CLASS_PointRebar))
	{

	}
	else
	{

	}
	// TODO:  在此添加额外的初始化

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 异常: OCX 属性页应返回 FALSE
}


void ThumbnailRebarProps::InitEndPointsProperties()
{
	auto lpPropertyGroup = new CMFCPropertyGridProperty(_T("端头参数"));

	// 连接类型选项..
	const std::vector<XTHUMBNAIL::XEndPoints_TypeOption> &options = XTHUMBNAIL::XEndPointsTypeOptions;
	auto lpProperty1 = new CMFCPropertyGridProperty(_T("起点端头形式"), options[0].name, nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropType_start);
	for (auto& x : options)
	{
		lpProperty1->AddOption(x.name);
	}
	lpProperty1->AllowEdit(FALSE);

	auto lpProperty2 = new CMFCPropertyGridProperty(_T("起点弯折角度"), _T("0.00"),nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropAngle_start);
	auto lpProperty3 = new CMFCPropertyGridProperty(_T("起点弯折半径"), _T("0.00"), nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckRadius_start);
	auto lpProperty4 = new CMFCPropertyGridProperty(_T("起点弯折后直段长度"), _T("0.00"), nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckLength_start);
	auto lpProperty5 = new CMFCPropertyGridProperty(_T("起点端头转交"), _T("0.00"), nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBendRoatAngle_start);


	auto lpProperty6 = new CMFCPropertyGridProperty(_T("终点端头形式"), options[0].name, nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropType_end);
	for (auto& x : options)
	{
		lpProperty6->AddOption(x.name);
	}
	lpProperty6->AllowEdit(FALSE);

	auto lpProperty7 = new CMFCPropertyGridProperty(_T("终点弯折角度"), _T("0.00"), nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropAngle_end);
	auto lpProperty8 = new CMFCPropertyGridProperty(_T("终点弯折半径"), _T("0.00"), nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckRadius_end);
	auto lpProperty9 = new CMFCPropertyGridProperty(_T("终点弯折后直段长度"), _T("0.00"), nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckLength_end);
	auto lpProperty10 = new CMFCPropertyGridProperty(_T("终点端头转交"), _T("0.00"), nullptr, XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBendRoatAngle_end);

	//起点
	lpPropertyGroup->AddSubItem(lpProperty1);
	lpPropertyGroup->AddSubItem(lpProperty2);
	lpPropertyGroup->AddSubItem(lpProperty3);
	lpPropertyGroup->AddSubItem(lpProperty4);
	lpPropertyGroup->AddSubItem(lpProperty5);

	//终点
	lpPropertyGroup->AddSubItem(lpProperty6);
	lpPropertyGroup->AddSubItem(lpProperty7);
	lpPropertyGroup->AddSubItem(lpProperty8);
	lpPropertyGroup->AddSubItem(lpProperty9);
	lpPropertyGroup->AddSubItem(lpProperty10);

	m_ctrlPropertyGrid.AddProperty(lpPropertyGroup);

	// 加载简图设置....
	LoadThumbnailEndPointsParameter();
}

void ThumbnailRebarProps::LoadThumbnailEndPointsParameter()
{
	const auto * thumbnail = ThumbnailManager::GetInstance()->GetThumbnail(m_nThumbnailIdx);
	
	if (thumbnail == nullptr)
	{
		return;
	}

	CMFCPropertyGridProperty* lpProperty = nullptr;
	// 起点端头
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropType_start);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::FindXEndPointsTypeOptText(thumbnail->endpoints[0].Type));
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropAngle_start);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::ToEndPointsValueText(thumbnail->endpoints[0].Angle));
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckRadius_start);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::ToEndPointsValueText(thumbnail->endpoints[0].BuckRadius));
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckLength_start);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::ToEndPointsValueText(thumbnail->endpoints[0].BuckLength));
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBendRoatAngle_start);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::ToEndPointsValueText(thumbnail->endpoints[0].BendRoatAngle));
	}
	
	// 终点端头
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropType_end);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::FindXEndPointsTypeOptText(thumbnail->endpoints[1].Type));
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropAngle_end);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::ToEndPointsValueText(thumbnail->endpoints[1].Angle));
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckRadius_end);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::ToEndPointsValueText(thumbnail->endpoints[1].BuckRadius));
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckLength_end);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::ToEndPointsValueText(thumbnail->endpoints[1].BuckLength));
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBendRoatAngle_end);
	if (lpProperty != nullptr)
	{
		lpProperty->SetValue(XTHUMBNAIL::ToEndPointsValueText(thumbnail->endpoints[1].BendRoatAngle));
	}
}

// 保存简图参数...
void ThumbnailRebarProps::SaveThumbnailEndPointsParameter()
{
	XEndPoints endpoints[2];
	CMFCPropertyGridProperty* lpProperty = nullptr;
	// 起点端头
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropType_start);
	if (lpProperty != nullptr)
	{
		endpoints[0].Type = XTHUMBNAIL::FindXEndPointsTypeOptValue(lpProperty->GetValue().bstrVal);
	}
	
	LPTSTR endptr = nullptr;
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropAngle_start);
	if (lpProperty != nullptr)
	{
		endpoints[0].Angle = _tcstod(lpProperty->GetValue().bstrVal, &endptr);
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckRadius_start);
	if (lpProperty != nullptr)
	{
		endpoints[0].BuckRadius = _tcstod(lpProperty->GetValue().bstrVal, &endptr);
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckLength_start);
	if (lpProperty != nullptr)
	{
		endpoints[0].BuckLength = _tcstod(lpProperty->GetValue().bstrVal, &endptr);
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBendRoatAngle_start);
	if (lpProperty != nullptr)
	{
		endpoints[0].BendRoatAngle = _tcstod(lpProperty->GetValue().bstrVal, &endptr);
	}

	// 终点端头参数
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropType_end);
	if (lpProperty != nullptr)
	{
		endpoints[1].Type = XTHUMBNAIL::FindXEndPointsTypeOptValue(lpProperty->GetValue().bstrVal);
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropAngle_end);
	if (lpProperty != nullptr)
	{
		endpoints[1].Angle = _tcstod(lpProperty->GetValue().bstrVal, &endptr);
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckRadius_end);
	if (lpProperty != nullptr)
	{
		endpoints[1].BuckRadius = _tcstod(lpProperty->GetValue().bstrVal, &endptr);
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBuckLength_end);
	if (lpProperty != nullptr)
	{
		endpoints[1].BuckLength = _tcstod(lpProperty->GetValue().bstrVal, &endptr);
	}
	lpProperty = m_ctrlPropertyGrid.FindItemByData(XTHUMBNAIL::XEndPointsProperties::XEndPointsPropBendRoatAngle_end);
	if (lpProperty != nullptr)
	{
		endpoints[1].BendRoatAngle = _tcstod(lpProperty->GetValue().bstrVal, &endptr);
	}

	ThumbnailManager::GetInstance()->SetThumbnailEndPoints(m_nThumbnailIdx, endpoints);
}

void ThumbnailRebarProps::OnOK()
{
	// TODO: 在此添加专用代码和/或调用基类
	SaveThumbnailEndPointsParameter();

	CDialogEx::OnOK();
}
