#include "pch.h"
#include "TableUnit.h"
#include <BimLogger.h>
#include "TodwgFun.h"
#include "AlignUtil.h"
#include "ThumbnailRebar.h"
#include <rapidjson/document.h>
#include <rapidjson/encodedstream.h>
#include <rapidjson/reader.h>
#include "JsonUnit.h"
#include "ModelUnit.h"
using namespace rapidjson;

TableUnit::TableUnit()
{

}

TableUnit::~TableUnit()
{


}

TbdpSheet::TbdpSpreadSheetPtr TableUnit::CreateTableTemplate(BIMBase::PModelId modelID, vector<SteelBar> arrSteelBar, TableStyle tStyle)
{
	TbdpSheet::TbdpSpreadSheetP pSheet = TbdpSheet::TbdpSpreadSheet::create();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return pSheet;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return pSheet;
	int iRow = arrSteelBar.size() + 1;
	int iCol = tStyle.Columns.size();

	std::vector<double> vecRowHeight;
	for (int i = 0; i < iRow; i++)
	{
		if (i == 0) vecRowHeight.push_back(tStyle.headRowHeight);
		else vecRowHeight.push_back(tStyle.DataRowHeight);
	}
	std::vector<double> vecColumnWidth;
	for (int i = 0; i < tStyle.Columns.size(); i++) vecColumnWidth.push_back(tStyle.Columns.at(i).ColWidth);

	pSheet->setColumnWidth(vecColumnWidth);
	pSheet->setRowHeight(vecRowHeight);
	pSheet->setOrigin(GePoint3d::create(0.0, 0.0, 0.0));
	pSheet->AddCellToSheet();
	TbdpSheet::TbdpSpreadSheetUtil util(pSheet);

	iCol = 0;
	iRow = 0;
	for (int i = 0; i < tStyle.Columns.size(); i++)
	{
		TbdpSheet::TbdpSpreadSheetCellPtr pCell = pSheet->GetCellFromTable(iRow, iCol);
		if (pCell != nullptr) pCell->setAlignment(TbdpSheet::SpreadSheetCellAlignment::enCenterAlignment);
		PString strValue(tStyle.Columns.at(i).varCaption.c_str());
		//TbdpMTextEntityPtr  pMText = TableUnit::CreateText(pProject,strValue);
		//util.InsertTextToCell(pMText, iRow, iCol);
		util.InsertTextToCell(strValue.c_str(), iRow, iCol, BIMBase::COLOR_BYLAYER, GePoint2d::create(20, 20));
		auto st = pSheet->replaceInProject(*pProject);
		iCol++;
	}
	iRow = 1;
	iCol = 0;
	for (auto steelBar : arrSteelBar)
	{
		iCol = 0;
		//BPEntityId  entityId(modelID.m_id, steelBar.id);
		BPEntityPtr entityPtr = pProject->getEntityById(steelBar.entityID);
		BPDataPtr entdata = BPDataUtil::getDataOnEntity(*entityPtr);
		TbdpLineRebar rebar;
		rebar.initFromData(*entdata);
		if (entdata == nullptr) continue;

	//	p3d::Json::Value json;
	//	JsonUnit::structToJson(&steelBar, json);

		for (int i = 0; i < tStyle.Columns.size(); i++)
		{
			TbdpSheet::TbdpSpreadSheetCellPtr pCell = pSheet->GetCellFromTable(iRow, iCol);
			if (pCell != nullptr) pCell->setAlignment(TbdpSheet::SpreadSheetCellAlignment::enCenterAlignment);
			if (tStyle.Columns.at(i).varCaption.compare("型式") == 0)
			{
				BPModelPtr ptrTargetModel = pProject->getModelById(modelID);
				BPGraphicsPtr curveArrayPtr = TableUnit::GetThumbnailRebar(ptrTargetModel, steelBar.entityID, tStyle.Columns.at(i).ColWidth, tStyle.DataRowHeight, rebar.m_dDiameter);
				if (curveArrayPtr != nullptr) util.InsertGraphicsToCell(curveArrayPtr, iRow, iCol);
			}
			else if (tStyle.Columns.at(i).varCaption.compare("部位") == 0)
			{

			}
			else
			{
				PString strValue = L"";
				if (tStyle.Columns.at(i).varCaption.compare("序号") == 0)
				{
					strValue = PString(steelBar.Order.GetBuffer());
					steelBar.Order.ReleaseBuffer();
				}
				else if (tStyle.Columns.at(i).varCaption.compare("规格") == 0) strValue.sprintf(L"Φ%.0f", steelBar.diameter);
				else if (tStyle.Columns.at(i).varCaption.compare("根数") == 0) strValue.sprintf(L"%d", steelBar.num);
				else if (tStyle.Columns.at(i).varCaption.compare("单根长(mm)") == 0) strValue.sprintf(L"%d", steelBar.length);
				else if (tStyle.Columns.at(i).varCaption.compare("总长(m)") == 0) strValue.sprintf(L"%.2f", steelBar.totalLength);
				else if (tStyle.Columns.at(i).varCaption.compare("总重(kg)") == 0) strValue.sprintf(L"%.2f", steelBar.totalWeight);

				//TbdpMTextEntityPtr  pMText = TableUnit::CreateText(pProject, strValue);
				//util.InsertTextToCell(pMText, iRow, iCol);
				util.InsertTextToCell(strValue.c_str(), iRow, iCol, BIMBase::COLOR_BYLAYER, GePoint2d::create(20, 20));
				auto st = pSheet->replaceInProject(*pProject);
				//BIMLog::BIMLogger::OutputLogInfo("varName<%s>strValue<%s>iRow<%d>iCol<%d>", varProperty.c_str(), utf.c_str(), iRow, iCol);
			}
			iCol++;
		}
		iRow++;
	}
	TbdpSheet::CellMergeRange cellMergeRange(1, 0, iRow - 1, 0);
	util.SetCellMerge(cellMergeRange);
	pSheet->replaceInProject(*pProject);

	pSheet->addToModel(*pProject, modelID);
	return pSheet;
}


BPGraphicsPtr TableUnit::GetThumbnailRebar(BPModelPtr ptrTargetModel, BPEntityId entityID, double xCellWidth, double yCellHeight, double dRebarDiameter, p3d::GePoint3d ptInsert)
{
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == nullptr) return nullptr;
	GeCurveArrayPtr GeCurves = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
	BPEntityPtr EntPtr = pProject->getEntityById(entityID);
	PString pstrClassName;
	EntPtr->getClassName(pstrClassName);
	BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*EntPtr);
	//取出几何数据
	for (BPGraphics::EntryPtr& loadedEntry : *ptrGraphic)
	{
		BPGraphics::Entry::Type entryType = loadedEntry->getType();
		if (entryType == BPGraphics::Entry::Type::GeCurveArray)
		{
			GeCurveArrayP curveArrayPtr = loadedEntry->getAsGeCurveArrayP();
			if (curveArrayPtr->size() > 0)
				GeCurves->addCurveBaseFromCurveArray(*curveArrayPtr);
		}
	}
	return TbdpOnBIMBase::ThumbnailRebar::RebarCurverConveter(ptrTargetModel.get(), GeCurves, xCellWidth, yCellHeight, ptInsert, dRebarDiameter);
}


void TableUnit::jsontest()
{
	/*
	TableStyle ts = TableStyle();
	ts.headRowHeight = 50;
	ts.DataRowHeight = 40;
	ts.DefaultColWidth = 260;
	// 创建一个Person对象
	Person person;
	person.name = "张三";
	person.age = 30;
	person.height = 175.5;
	person.hobbies = { "读书", "游泳", "编程" };
	person.tableStyle = ts;
	// 将Person对象转换为JSON
	p3d::Json::Value json;
	structToJson(person, json);
	std::string jsonString = jsonToString(json);
	Person person2;
	jsonToStruct(json, person2);
	BIMLog::BIMLogger::OutputLogInfo("JSON<%s>", jsonString.c_str());*/
}



TbdpSheet::TbdpSpreadSheetPtr TableUnit::CreateTable(BIMBase::PModelId modelID, std::string varJson, std::string strStyleJson, BPGraphicsPtr curveArrayPtr)
{
	TbdpSheet::TbdpSpreadSheetP pSheet = TbdpSheet::TbdpSpreadSheet::create();
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)	return pSheet;
	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)  return pSheet;
	p3d::Json::Reader reader;
	p3d::Json::Value pRootJson;
	bool isOK = reader.parse(varJson.c_str(), pRootJson);
	
	if (!isOK)  return pSheet;
	int iRow = pRootJson.size();
	int iCol = pRootJson.begin()->size();
	std::vector<std::string> propertyList = ExtractMemberNamesFromJsonString(varJson);

	//p3d::Json::Value::Members memberPropertys = pRootJson.begin()->getMemberNames();
	TableStyle ts = TableStyle();
	std::vector<double> vecRowHeight;
	for (int i = 0; i < iRow; i++)
	{
		if (i == 0 ) vecRowHeight.push_back(ts.headRowHeight);
		else vecRowHeight.push_back(ts.DataRowHeight);
	}
	std::vector<double> vecColumnWidth;
	for (int i = 0; i < iCol; i++) vecColumnWidth.push_back(ts.DefaultColWidth);

	pSheet->setColumnWidth(vecColumnWidth);
	pSheet->setRowHeight(vecRowHeight);
	pSheet->setOrigin(GePoint3d::create(0.0, 0.0, 0.0));
	pSheet->AddCellToSheet();
	TbdpSheet::TbdpSpreadSheetUtil util(pSheet);

	iCol = 0;
	iRow = 0;
	for (const auto& varProperty : propertyList)
	{
		TbdpSheet::TbdpSpreadSheetCellPtr pCell = pSheet->GetCellFromTable(iRow, iCol);
		if (pCell != nullptr) pCell->setAlignment(TbdpSheet::SpreadSheetCellAlignment::enCenterAlignment);
		PString strValue = PString(varProperty.c_str());
		//TbdpMTextEntityPtr  pMText = TableUnit::CreateText(pProject,strValue);
		//util.InsertTextToCell(pMText, iRow, iCol);
		util.InsertTextToCell(strValue.c_str(), iRow, iCol, BIMBase::COLOR_BYLAYER, GePoint2d::create(20, 20));
		auto st = pSheet->replaceInProject(*pProject);
		iCol++;
	}
	iRow = 1;
	iCol = 0;
	for (const auto& json : pRootJson)
	{
		iCol = 0;
		for (const auto& varProperty : propertyList)
		{
			TbdpSheet::TbdpSpreadSheetCellPtr pCell = pSheet->GetCellFromTable(iRow, iCol);
			if (pCell != nullptr) pCell->setAlignment(TbdpSheet::SpreadSheetCellAlignment::enCenterAlignment);
			
			PString strPropertyName = PString(varProperty.c_str());
			if (strPropertyName.compare(L"型式") == 0)
			{
				util.InsertGraphicsToCell(curveArrayPtr, iRow, iCol);
			}
			else
			{
				PString strValue = PString(json[varProperty.c_str()].asCString());
				//TbdpMTextEntityPtr  pMText = TableUnit::CreateText(pProject, strValue);
				//util.InsertTextToCell(pMText, iRow, iCol);
				util.InsertTextToCell(strValue.c_str(), iRow, iCol, BIMBase::COLOR_BYLAYER, GePoint2d::create(20,20));
				auto st = pSheet->replaceInProject(*pProject);
				BIMLog::BIMLogger::OutputLogInfo("varName<%s>strValue<%s>iRow<%d>iCol<%d>", varProperty.c_str(), varProperty.c_str(), iRow, iCol);
			}
			iCol++;
		}
		iRow++;
	}
	TbdpSheet::CellMergeRange cellMergeRange(1, 0, iRow-2, 0);
	util.SetCellMerge(cellMergeRange);
	pSheet->replaceInProject(*pProject);


	pSheet->addToModel(*pProject, modelID);
	return pSheet;
}
//bimbase table

BPTableEntityP TableUnit::CreateTable(PBModelInfoPtr modelInfo, Utf8String varJson, Utf8String varCode)
{
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == nullptr) return new BPTableEntity;
	p3d::Json::Reader reader;
	p3d::Json::Value pRootJson;
	bool isOK = reader.parse(varJson, pRootJson);
	if ( ! isOK)  return new BPTableEntity;
	int iRow = pRootJson.size();
	int iCol = pRootJson.begin()->size();
	BPTableEntityP table = new BPTableEntity;
	table->setCode(varCode);
	table->setRowNum(iRow + 1);
	table->setColumnNum(iCol);
	table->setColWidths(260.0);
	table->setRowHeight(40.0);
	table->addCellForTable();
	BPTableEntityManager tablemanager = BPTableEntityManager(table);
	table->setTransform(p3d::GeTransform::create(0, 0, 0));
	p3d::P3DStatus status = table->addToProject(*pProject, modelInfo->GetModelId());
	BPFont font = BIMBase::Core::BPFontUtil::getDefaultTrueTypeFont();	
	p3d::Json::Value::Members memberNames = pRootJson.begin()->getMemberNames();
	iCol = 0;
	iRow = 0;
	BPTextStyle::constructDefaultTextStyle();
	for (const auto& varName : memberNames)
	{
		PString strValue = PString(varName.c_str(), P3DCharEncoding::Utf8);
		//Utf8String Ustr = Utf8String(layerNames);
		BPMTextEntity pbmtext = TodwgFun::CreateMText(strValue);
		tablemanager.setContextEntityForCell(&pbmtext, iRow, iCol);
		iCol++;
	}
	iRow = 1;
	iCol = 0;
	for (const auto& json : pRootJson)
	{
		iCol = 0;
		for (const auto& varName : memberNames)
		{
			Utf8String utf = json[varName].asString();
			PString strValue = PString(utf.c_str(), P3DCharEncoding::Utf8);
			BPMTextEntity pbmtext = TodwgFun::CreateMText(strValue);
			tablemanager.setContextEntityForCell(&pbmtext, iRow, iCol);
			//BIMLog::BIMLogger::OutputLogInfo("varName<%s>strValue<%s>iRow<%d>iCol<%d>", varName.c_str(), utf.c_str(), iRow, iCol);
			iCol++;
		}
		iRow++;
	}

	return table;
}

BPTableEntityP TableUnit::CopyTable(PBModelInfoPtr modelInfo, CString varJson, Utf8String varCode)
{
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == nullptr) return new BPTableEntity;
	BPTableEntityP table = new BPTableEntity;

	return table;
}


TbdpMTextEntityPtr TableUnit::CreateText(BPProjectP pProject, PString text)
{
	//	创建多行文本
	TbdpMTextEntityPtr pMTextEntity = TbdpMTextEntity::create();
	//	设置文字样式，属于标注样式管理器的文字中样式
	pMTextEntity->setTextStyle(L"Standard");
	//	设置行间距（实际参与设置行间距的值）
	pMTextEntity->setRowDistance(5);
	//	设置行距比例（做参考，不做实际作用）
	pMTextEntity->setRowDistanceScale(1);
	//	设置页宽（如果一行的文字长度大于该值，则会自动换行）
	pMTextEntity->setWidth(240);
	//pMTextEntity->setOrigin(GePoint3d::create(10, 10, 0));

	pMTextEntity->setAlignment(MultiTextAlignment::enLeftMid);
	//
	//	创建一个文字属性，该文字属性作用于后续的文字内容
	TbdpMTextPropertyUnitPtr pPropertyUnit = new TbdpMTextPropertyUnit();
	//	设置颜色
	COLORREF ref = RGB(0, 0, 0);// 红色
	BPColorDef colorDef;
	colorDef.m_rgb.red = GetRValue(ref);
	colorDef.m_rgb.green = GetGValue(ref);
	colorDef.m_rgb.blue = GetBValue(ref);
	UInt32 nColorIndex = BPColorUtil::getEntityColor(colorDef, *pProject, true);
	pPropertyUnit->setColor(nColorIndex);
	//	设置文字大小
	pPropertyUnit->setFontSize(GePoint2d::create(20, 20));
	//	加入到多行文本中
	pMTextEntity->AppendMTextUnit(pPropertyUnit);

	//	创建一个文字
	TbdpMTextLineUnitPtr pTextUnit = new TbdpMTextLineUnit();
	pTextUnit->setContext(text);
	//	加入到多行文本中
	pMTextEntity->AppendMTextUnit(pTextUnit);
	/*
		//	创建一个文字属性，该文字属性作用于后续的文字内容
		TbdpMTextPropertyUnitPtr pPropertyUnit1 = new TbdpMTextPropertyUnit();
		//	设置颜色
		COLORREF ref1 = RGB(0, 255, 0);// 绿色
		BPColorDef colorDef1;
		colorDef1.m_rgb.red = GetRValue(ref1);
		colorDef1.m_rgb.green = GetGValue(ref1);
		colorDef1.m_rgb.blue = GetBValue(ref1);
		UInt32 nColorIndex1 = BPColorUtil::getEntityColor(colorDef1, *pProject, true);
		pPropertyUnit1->setColor(nColorIndex1);
		//	设置文字大小
		pPropertyUnit1->setFontSize(GePoint2d::create(7, 7));
		//	加入到多行文本中
		pMTextEntity->AppendMTextUnit(pPropertyUnit1);

		//	创建一个文字
		TbdpMTextLineUnitPtr pTextUnit1 = new TbdpMTextLineUnit();
		pTextUnit1->setContext(text);
		//	加入到多行文本中
		pMTextEntity->AppendMTextUnit(pTextUnit1);


		//	创建一个换行
		TbdpMTextLineBreakUnitPtr pBreakUnit = new TbdpMTextLineBreakUnit();
		pMTextEntity->AppendMTextUnit(pBreakUnit);

		//	创建一个文字
		TbdpMTextLineUnitPtr pTextUnit2 = new TbdpMTextLineUnit();
		pTextUnit2->setContext(L"测试文字1");
		//	加入到多行文本中
		pMTextEntity->AppendMTextUnit(pTextUnit2);
		*/
	return pMTextEntity;

}


