#include "pch.h"
#include "TodwgFun.h"
#include <BimLogger.h>
#include "GenericInputDialog.h"
TodwgFun::TodwgFun()
{

}

TodwgFun::~TodwgFun()
{


}


// 实体炸碎方法实现 - 炸碎后直接添加到模型并删除原对象
void TodwgFun::explodeEntities(const pset<BPEntityId>& entitySet)
{
	// 获取项目管理器和项目
	BIMBase::Core::IBPProjectManagerP pProjectManager = BIMBase::Core::BPApplication::getInstance().getProjectManager();
	if (pProjectManager == nullptr)
		return;

	BPProjectP pProject = pProjectManager->getMainProject();
	if (pProject == nullptr)
		return;

	// 获取当前活动模型
	BPModelBaseP activeModel = pProject->getActiveModel();
	if (activeModel == nullptr)
		return;

	// 存储需要删除的原始实体ID
	std::vector<BPEntityId> entitiesToDelete;

	// 遍历所有实体ID
	for (const auto& entityId : entitySet)
	{
		// 获取实体指针
		BPEntityPtr EntPtr = pProject->getEntityById(entityId);
		if (!EntPtr.isValid()) 	continue;
		// 添加到待删除列表
		entitiesToDelete.push_back(entityId);
		// 处理实体图形
		explodeEntityGraphics(EntPtr, pProject);
	}

	// 删除原始实体
	for (const auto& entityId : entitiesToDelete)
	{
		BPEntityPtr EntPtr = pProject->getEntityById(entityId);
		if (EntPtr.isValid())
		{
			EntPtr->deleteFromModel();
		}
	}
}

// 递归处理实体图形的辅助函数
void TodwgFun::explodeEntityGraphics(BPEntityPtr entityPtr, BPProjectP projectPtr)
{
	// 获取实体的图形表示
	BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*entityPtr);
	if ((!ptrGraphic.isValid()) || (ptrGraphic->isEmpty())) return;
	// 获取当前活动模型
	BPModelBaseP activeModel = projectPtr->getActiveModel();
	if (activeModel == nullptr) return;
	PModelId modelId = entityPtr->getBPModel()->getModelId();
	// 遍历图形中的所有元素
	for (auto iter = ptrGraphic->begin(); iter != ptrGraphic->end(); iter++)
	{
		auto eType = (*iter)->getType();
		switch (eType)
		{
		case BPGraphics::Entry::Type::GeCurveArray:
		{
			// 处理曲线数组
			p3d::GeCurveArrayP curves = (*iter)->getAsGeCurveArrayP();
			if (curves == nullptr) 	continue;

			for (auto curve : *curves)
			{
				IGeCurveBase::CurveBaseType cType = curve->getCurveBaseType();
				switch (cType)
				{
				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Segment:
				{
					GePoint3d pt_star, pt_end;
					curve->getStartEndPoint(pt_star, pt_end);
					BPModelLinePtr line = BPModelLine::create();
					line->SetStartPoint(pt_star);
					line->SetEndPoint(pt_end);
					line->addToProject(*projectPtr, modelId);
					break;
				}

				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString:
				{
					pvector<GePoint3d> const* vecLineStringPoints = curve->getLineStringCP();
					if (vecLineStringPoints == nullptr) continue;

					int nPoints = vecLineStringPoints->size();
					if (nPoints <= 0)  continue;
					if (nPoints == 2)
					{
						BPModelLinePtr line = BPModelLine::create();
						line->SetStartPoint(vecLineStringPoints->at(0));
						line->SetEndPoint(vecLineStringPoints->at(1));
						line->addToProject(*projectPtr, modelId);
					}
					else
					{
						BPPolylineEntityPtr pline = BPPolylineEntity::create();
						for (int j = 0; j < nPoints; j++) pline->addVertex(vecLineStringPoints->at(j));
						pline->addToProject(*projectPtr, modelId);
					}
					break;
				}

				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse:
				{
					GeEllipse3d arc;
					if (!curve->getEllipse(arc)) continue;
					GePoint3d startPoint = GePoint3d::create(0, 0, 0);
					GePoint3d endPoint = GePoint3d::create(0, 0, 0);
					arc.getStartEndPoints(startPoint, endPoint);
					GePoint3d middlePoint = arc.getPointByProportPara(0.5);

					BPModelArc3dPtr pArc = BPModelArc3d::Create(startPoint, middlePoint, endPoint);
					if (pArc->Length() != 0.0)
					{
						pArc->addToProject(*projectPtr, modelId);
					}

					break;
				}

				default:
					// 其他类型的曲线暂不处理
					break;
				}
			}

			break;
		}

		case BPGraphics::Entry::Type::Text:
		{
			BPTextPtr textPtr = (*iter)->getAsTextEntP();
			if (textPtr.isValid())
			{
				BPTextEntityPtr text = BPTextToBPTextEntity(textPtr);
				::p3d::P3DStatus status = text->addToProject(*projectPtr, modelId);
			}

			break;
		}

		// 处理其他可能的类型，如嵌套实体等
		case BPGraphics::Entry::Type::GeCurveBase:
		case BPGraphics::Entry::Type::Polyface:
		case BPGraphics::Entry::Type::GeBsplineCurve:
		case BPGraphics::Entry::Type::GeBsplineSurface:
		case BPGraphics::Entry::Type::GeSolidBase:
		case BPGraphics::Entry::Type::SolidEntity:
		case BPGraphics::Entry::Type::GeCsgTree:
		{
			// 这些类型暂不处理，但可以记录日志
			BIMLog::BIMLogger::OutputLogInfo("未处理的类型: %d", static_cast<int>(eType));
			break;
		}

		default:
		{
			// 未知类型
			BIMLog::BIMLogger::OutputLogInfo("未处理的类型: %d", static_cast<int>(eType));
			break;
		}
		}
	}
}


 void TodwgFun::getSinglePathFormCurveVector(GeCurveArrayR path, GeCurveArrayCR loop)
{
	 for (int i = 0; i < loop.size(); i++)
	 {
		 IGeCurveBasePtr ptrCurve = loop.at(i);
		 if (IGeCurveBase::CURVE_BASE_TYPE_CurveArray == ptrCurve->getCurveBaseType())
		 {
			 GeCurveArrayCP pCv = ptrCurve->getChildCurveArrayCP();
			 getSinglePathFormCurveVector(path, *pCv);
		 }
		 else if (IGeCurveBase::CURVE_BASE_TYPE_LineString == ptrCurve->getCurveBaseType())
		 {
			 pvector<GePoint3d> const* vecLineStringPoints = ptrCurve->getLineStringCP();
			 if (vecLineStringPoints == NULL) continue;
			 int nPoints = vecLineStringPoints->size();
			 if (nPoints <= 0) continue;
			 for (int j = 0; j < nPoints - 1; j++)
			 {
				 GeSegment3d curveSegment;
				 ptrCurve->getSegmentInLineString(curveSegment, j);
				 if (curveSegment.getLength() <= 0.001) continue;
				 IGeCurveBasePtr ptrCurveTemp = IGeCurveBase::createSegment(curveSegment);
				 if (ptrCurveTemp.isValid())
					 path.push_back(ptrCurveTemp);
			 }
		 }
		 else
		 {
			 GePoint3d dStart, dEnd;
			 ptrCurve->getStartEndPoint(dStart, dEnd);
			 path.push_back(ptrCurve);
		 }
	 }
}
 /// <summary>
 /// 获取实体几何信息，统一处理
 /// </summary>
 /// <param name="EntPtr"></param>
 /// <returns></returns>
 GeCurveArrayPtr TodwgFun::GetEntGraphic(BPEntityPtr EntPtr)
 {
	 GeCurveArrayPtr ptrOutCurveVector = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
	 ::BIMBase::Core::BPGraphicsPtr ptrElePhysicas = BPGraphics::getGraphicsFromEntity(*EntPtr);
	 if (ptrElePhysicas.isNull()) return ptrOutCurveVector;
	 for (const BPGraphics::EntryPtr& loadedEntry : *ptrElePhysicas)
	 {
		 switch (loadedEntry->getType())
		 {
		 case BPGraphics::Entry::Type::GeCurveArray:
		 {
			 GeCurveArrayP pCurveVector = loadedEntry->getAsGeCurveArrayP();
			 if (pCurveVector == NULL)
				 continue;
			 GeCurveArrayPtr ptrTemptCurveVector = GeCurveArray::create(GeCurveArray::BOUNDARY_TYPE_Outer);
			 getSinglePathFormCurveVector(*ptrTemptCurveVector, *pCurveVector);
			 for (int i = 0; i < ptrTemptCurveVector->size(); i++)
			 {
				 ptrOutCurveVector->add(ptrTemptCurveVector->at(i));
			 }
		 }
		 break;
		 case BPGraphics::Entry::Type::GeCurveBase:
		 {
			 IGeCurveBaseP pCurvePrimitiveTemp = loadedEntry->getAsGeCurveBaseP();
			 if (pCurvePrimitiveTemp == NULL)
				 continue;
			 if (pCurvePrimitiveTemp->getCurveBaseType() == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
			 {
				 for (int i = 0; i < pCurvePrimitiveTemp->getLineStringP()->size() - 1; i++)
				 {
					 GeSegment3d seg;
					 pCurvePrimitiveTemp->getSegmentInLineString(seg, i);
					 ptrOutCurveVector->add(IGeCurveBase::createSegment(seg));
				 }
			 }
			 else
			 {
				 ptrOutCurveVector->add(pCurvePrimitiveTemp->clone());
			 }
		 }
		 break;
		 case BPGraphics::Entry::Type::GeBsplineCurve:
		 {
			 IGeCurveBaseP pCurvePrimitiveTemp = loadedEntry->getAsGeCurveBaseP();
			 if (pCurvePrimitiveTemp != NULL)
				 ptrOutCurveVector->add(pCurvePrimitiveTemp->clone());
		 }
		 break;
		 case BPGraphics::Entry::Type::Polyface:
		 {
			 PolyfaceHandleP pMesh = loadedEntry->getAsPolyfaceHandleP();
			 if (nullptr == pMesh)
				 return 0;

			 vector<GePoint3d > vctTotalPoints;
			 TemplateVector<GePoint3d> getpts;
			 getpts = pMesh->getPointR();
			 for (auto p : getpts)
			 {
				 vctTotalPoints.push_back(p);
			 }

			 const int nCnt = vctTotalPoints.size();
			 for (int i = 1; i < nCnt; i++)
			 {
				 GeSegment3d seg = GeSegment3d::create(vctTotalPoints[i - 1], vctTotalPoints[i]);
				 IGeCurveBasePtr ptrCurvePrimitiveTemp = IGeCurveBase::createSegment(seg);
				 if (ptrCurvePrimitiveTemp.isValid()/* != NULL*/)
					 ptrOutCurveVector->add(ptrCurvePrimitiveTemp->clone());
			 }

			 GeSegment3d seg = GeSegment3d::create(vctTotalPoints[nCnt - 1], vctTotalPoints[0]);
			 IGeCurveBasePtr pCurvePrimitiveTemp = IGeCurveBase::createSegment(seg).get();
			 if (pCurvePrimitiveTemp.isValid() /*!= NULL*/)
				 ptrOutCurveVector->add(pCurvePrimitiveTemp->clone());
		 }
		 break;
		 default:
			 break;
		 }
	 }

	 return ptrOutCurveVector;
 }



bool TodwgFun::ConvertEntity(BPProjectP pProject, BPModelPtr pModel, BPEntityPtr EntPtr)
{
	
	PString pstrClassName;
	EntPtr->getClassName(pstrClassName);
	BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*EntPtr);
	GeTransform trans = ptrGraphic->getTransform();
	if ((!ptrGraphic.isValid()) || (ptrGraphic->isEmpty())) return false;
	for (auto iter : *ptrGraphic)
	{
		auto eType = (iter)->getType();
		if (eType == BPGraphics::Entry::Type::GeCurveArray)  //条目类型是曲线、带曲线多边形、带洞多边形
		{
			p3d::GeCurveArrayP curves = (iter)->getAsGeCurveArrayP();
			for (auto curve : *curves)
			{
				IGeCurveBase::CurveBaseType cType = curve->getCurveBaseType();
				if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Segment)
				{
					IGeCurveBasePtr ptrCurbase = curve;
					if (ptrCurbase == nullptr) continue;
					// ptrCurbase->setByTransform(trans);
					GePoint3d pt_star, pt_end;
					ptrCurbase->getStartEndPoint(pt_star, pt_end);

					BPModelLinePtr line = BPModelLine::create();
					
					line->SetStartPoint(pt_star);
					line->SetEndPoint(pt_end);
					::p3d::P3DStatus status = line->addToProject(*pProject, pModel->getModelId());
				}
				else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString)
				{
					IGeCurveBasePtr ptrCurbase = curve;
					if (ptrCurbase == nullptr) continue;
					// ptrCurbase->setByTransform(trans);
					pvector<GePoint3d> const* vecLineStringPoints = curve->getLineStringCP();
					if (vecLineStringPoints == NULL) continue;
					int nPoints = vecLineStringPoints->size();
					if (nPoints <= 0) continue;
					BPPolylineEntityPtr pline = BPPolylineEntity::create();
					for (int j = 0; j < nPoints; j++) pline->addVertex(vecLineStringPoints->at(j));
					::p3d::P3DStatus status = pline->addToProject(*pProject, pModel->getModelId());
				}
				else if (cType == IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse)
				{
					GeEllipse3d arc;
					curve->getEllipse(arc);
					double radius = 0.0;
					if (!arc.isCircle(radius)) continue;
					GePoint3d startPoint = GePoint3d::create(0, 0, 0);
					GePoint3d endPoint = GePoint3d::create(0, 0, 0);
					arc.getStartEndPoints(startPoint, endPoint);
					GePoint3d middlePoint = arc.getPointByProportPara(0.5);
					BPModelArc3dPtr pArc = BPModelArc3d::Create(startPoint, middlePoint, endPoint);
					::p3d::P3DStatus status = pArc->addToProject(*pProject, pModel->getModelId());
				}
				else
				{
					BIMLog::BIMLogger::OutputLogInfo("未处理的Curve数据<%d>", cType);
				}
			}
		}

		else if (eType == BPGraphics::Entry::Type::Text)
		{
			BPTextPtr curve = iter->getAsTextEntP();
			BPTextEntityPtr text = BPTextToBPTextEntity(curve);
			::p3d::P3DStatus status = text->addToProject(*pProject, pModel->getModelId());
		}
		else
		{
			BIMLog::BIMLogger::OutputLogInfo("未处理的几何数据<%d>", eType);
		}
	}
	EntPtr->deleteFromModel();
	return true;
}




BPTextEntityPtr TodwgFun::BPTextToBPTextEntity(BPTextPtr oldText)
{
	
	if (!oldText) 	return nullptr;
	BPTextPropertiesPtr props = oldText->getProperties();
	//BIMLog::BIMLogger::OutputLogInfo("Entity<%s>Height<%f>Justification<%d>",props->getFontName().c_str(), oldText->getHeight(), props->getJustification());
	BPTextStyle::constructDefaultTextStyle();
	BPTextEntityPtr newEnt = BPTextEntity::create();
	newEnt->setContent(oldText->getString());                    // 文字
	newEnt->setStyle(props->getFontName());                      //设置字体
	newEnt->setWidthFactor(0.8);                                 // 默认宽度因子 设置无效
	//newEnt->setJustification(props->getJustification());        //对齐
	newEnt->setJustification(P3DTextEntityJustification::LeftBaseline);
	newEnt->setPos(oldText->getOrigin());                        // 位置
	newEnt->setHeight(oldText->getHeight());                     // 字高
	newEnt->setRotation(0.0);                                    // 默认旋转
	newEnt->setIsUpsideDown(false);
	newEnt->setIsBackwards(false);
	newEnt->setUseFixedHeight(false);
	
	return newEnt;
	
}




BPMTextEntity TodwgFun::CreateMText(PString text, bool bUnderlinedCur, bool bBold, UInt32 colorCur)
{
	BPMTextEntity pbmtext;
	BPFont font1 = BIMBase::Core::BPFontUtil::getDefaultTrueTypeFont();
	//多行文字之间的段落设置
	MTextParagraphPropertiesAppenderPtr ptrAppender = new MTextParagraphPropertiesAppender;
	ptrAppender->isFullJustified = false;
	ptrAppender->mtext_FirstLineIndent = 0;
	ptrAppender->mtext_HangingIndent = 0;
	pbmtext.appendTextPart(ptrAppender);
	//多行文字属性设置
	MTextRunPropertiesAppenderPtr ptrRunAppender = new MTextRunPropertiesAppender;
	ptrRunAppender->color = colorCur;
	ptrRunAppender->isBold = bBold;
	ptrRunAppender->isItalic = false;
	ptrRunAppender->isUnderlined = bUnderlinedCur;
	ptrRunAppender->isOverlined = false;
	ptrRunAppender->font = font1;
	ptrRunAppender->overrideFontSize = true;
	ptrRunAppender->fontSize = GePoint2d::create(20, 20);
	pbmtext.appendTextPart(ptrRunAppender);
	//多行文字内容设置
	MTextTextLineAppenderPtr ptrTextAppender = new MTextTextLineAppender;
	ptrTextAppender->mtextLine = text;
	pbmtext.appendTextPart(ptrTextAppender);
	
	return pbmtext;
}





char* TodwgFun::WcharToChar(const wchar_t* wstr)
{
	// 获取所需的缓冲区大小
	int size = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, NULL, 0, NULL, NULL);
	if (size <= 0) return NULL;
	// 分配缓冲区
	char* str = new char[size];
	// 执行转换
	WideCharToMultiByte(CP_UTF8, 0, wstr, -1, str, size, NULL, NULL);
	return str;
}

wchar_t* TodwgFun::CharToWchar(const char* str)
{
	// 获取所需的宽字符字符串长度
	int wideCharLen = MultiByteToWideChar(CP_UTF8, 0, str, -1, NULL, 0);
	if (wideCharLen <= 0) return NULL;
	// 分配宽字符字符串缓冲区
	wchar_t* wstr = new wchar_t[wideCharLen];
	// 执行转换
	MultiByteToWideChar(CP_UTF8, 0, str, -1, wstr, wideCharLen);
	return wstr;
}



int TodwgFun::CStringTostring(const CString* cs, string* ss)
{
	int m_len = WideCharToMultiByte(CP_ACP, 0, *cs, cs->GetLength(),
		NULL, 0, NULL, NULL);
	if (m_len <= 0) {
		return -1;
	}
	char* tmp = new char[m_len + 1];
	WideCharToMultiByte(CP_ACP, 0, *cs, m_len + 1,
		tmp, m_len + 1, NULL, NULL);
	*ss = string(tmp);
	return 0;
}
int TodwgFun::stringToCString(const string* ss, CString* cs) 
{
	int w_len = MultiByteToWideChar(CP_ACP, 0, ss->c_str(), -1, NULL, 0);
	if (w_len <= 0) {
		return -1;
	}
	std::vector<wchar_t> tmp(w_len, 0);
	MultiByteToWideChar(CP_ACP, 0, ss->c_str(), ss->length(), (LPWSTR)&tmp[0], w_len);
	*cs = &tmp[0];
	return 0;
}


std::string TodwgFun::ReadJsonFile(const std::string& varJsonFile)
{
	std::ifstream file(varJsonFile, std::ios::binary);
	if (!file.is_open()) return "";
	// 读取文件内容到vector
	std::vector<char> buffer((std::istreambuf_iterator<char>(file)),std::istreambuf_iterator<char>());
	file.close();
	// 检测并处理UTF-8 BOM (0xEF 0xBB 0xBF)
	size_t start_pos = 0;
	if (buffer.size() >= 3 &&
		static_cast<unsigned char>(buffer[0]) == 0xEF &&
		static_cast<unsigned char>(buffer[1]) == 0xBB &&
		static_cast<unsigned char>(buffer[2]) == 0xBF) {
		start_pos = 3; // 跳过BOM
	}
	// 从指定位置创建字符串
	std::string content(buffer.begin() + start_pos, buffer.end());
	return content;
}



void TodwgFun::EntityItems(BPEntityPtr EntPtr)
{
	BPGraphicsPtr ptrGraphic = BPGraphics::getGraphicsFromEntity(*EntPtr);
	//GeTransform trans = ptrGraphic->getTransform();
	PString pstrClassName;
	EntPtr->getClassName(pstrClassName);
	for (auto iter : *ptrGraphic)
	{
		auto eType = iter->getType();
		switch (eType)
		{
		case BPGraphics::Entry::Type::None:  //条目类型无效
		{
			break;
		}
		case BPGraphics::Entry::Type::GeCurveBase:  //条目类型是基本曲线
		{
			p3d::IGeCurveBaseP curvebase = iter->getAsGeCurveBaseP();
			break;
		}
		case BPGraphics::Entry::Type::GeCurveArray:  //条目类型是曲线、带曲线多边形、带洞多边形
		{
			p3d::GeCurveArrayP curves = iter->getAsGeCurveArrayP();
			if (curves == nullptr) continue;
			vector<GePoint3d> linePoint;
			for (auto curve : *curves)
			{
				
				IGeCurveBase::CurveBaseType cType = curve->getCurveBaseType();
				//BIMLog::BIMLogger::OutputLogInfo("Entity<%s>ptrGraphic count<%d> ptrGraphic type<%d>curve type<%d>", BIMLog::BIMLogger::UnicoudeToUTF8(pstrClassName.c_str()), ptrGraphic->getSize(), eType, cType);
				switch (cType)
				{
				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Invalid:
				{
					break;
				}
				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Segment:
				{
					IGeCurveBasePtr ptrCurbase = curve;
					if (ptrCurbase != nullptr)
					{
						GePoint3d pointA = GePoint3d::create(0, 0, 0);
						GePoint3d pointB = GePoint3d::create(0, 0, 0);
						ptrCurbase->getStartEndPoint(pointA, pointB);
						//ptrCurbase->setByTransform()
					}
				}
				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_LineString:
				{
					pvector<GePoint3d> const* points = curve->getLineStringCP();

					if (points == NULL) continue;
					int nPoints = points->size();
					if (nPoints <= 0) continue;
					for (int j = 0; j < nPoints - 1; j++)
					{
						//points->at(j).createByTransform()
						BIMLog::BIMLogger::OutputLogInfo("CURVE_BASE_TYPE_LineString<%f,%f,%f>", points->at(j).x, points->at(j).y, points->at(j).z);
					}
					break;
				}

				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_Ellipse:
				{
					GeEllipse3d arc;
					if (!curve->getEllipse(arc)) continue;
					BIMLog::BIMLogger::OutputLogInfo("Ellipse<%f,%f,%f>", arc.center.x, arc.center.y, arc.center.z);
					break;
				}
				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_BsplineCurve:
				{
					break;
				}
				case IGeCurveBase::CurveBaseType::CURVE_BASE_TYPE_InterpolationCurve:
				{
					break;
				}

				default:
					break;
				}

			}
		}
		case BPGraphics::Entry::Type::Polyface:  //条目类型是多面体
		{
			p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
		}
		case BPGraphics::Entry::Type::GeBsplineCurve: //条目类型是B样条曲线
		{
			//p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
			break;
		}
		case BPGraphics::Entry::Type::GeBsplineSurface: //条目类型是B样条曲面
		{
			//p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
			break;
		}
		case BPGraphics::Entry::Type::GeSolidBase:  //条目类型是基本体
		{
			//p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
			break;
		}
		case BPGraphics::Entry::Type::Text:   //条目类型是文本
		{
			BPTextPtr curve = iter->getAsTextEntP();
			p3d::WCharCP text = curve->getString();
			p3d::GeRange2dCP range = curve->getExtents();

			//string varText = BIMLog::BIMLogger::UnicoudeToUTF8(text);
			//BIMLog::BIMLogger::OutputLogInfo("text<%s><%f,%f><%f,%f>Origin<%f,%f>", varText.c_str(), range->low.x, range->low.y, range->high.x, range->high.y, curve->getOrigin().x, curve->getOrigin().y);
			break;
		}
		case BPGraphics::Entry::Type::SolidEntity:  //条目类型是实体
		{
			//p3d::PolyfaceHandleP curves = iter->getAsPolyfaceHandleP();
			break;
		}
		default:
			break;
		}

	}

}



PBModelInfoPtr TodwgFun::CreateModel(p3d::PString strModelName, p3d::platform::P3DModelType modelType)
{
	P3DStatus status;
	BPModelPtr ptrNewModel = nullptr;
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == nullptr) return nullptr;
	p3d::Utf8String utfModelName = p3d::Utf8String(strModelName);
	PBModelInfoPtr ptrModelInfo = TodwgFun::GetModelInfoByName(pProject, utfModelName);
	if (ptrModelInfo == nullptr)
	{
		BIMBase::Core::ModelTreeItemInfo modelTreeItemInfo;
		modelTreeItemInfo.m_modeldisplayName = strModelName.c_str();
		ptrNewModel = pProject->createNewModel(status, utfModelName, modelType, true, modelTreeItemInfo);
		ptrModelInfo = PBModelInfoManager::Get().createAnnotationModel(*pProject, ::PBBim::PBBimCore::PBBimDomain::BIMBaseTraffic, strModelName);
	}
	return ptrModelInfo;
}



std::vector<p3d::Utf8String> TodwgFun::GetAllModelNames(BPProjectP pProject)
{
	std::vector<p3d::Utf8String> models;
	BPModelArrayR    arr = pProject->getAllModelsCollection();
	for (auto item : arr)
	{
		models.push_back(item->getModelName());
	}
	return models;
}

BPModelPtr TodwgFun::GetModelByName(BPProjectP pProject, p3d::Utf8String strModelName)
{
	//pProject->findModelIdByName(strModelName.c_str());
	BPModelPtr ptrNewModel = nullptr;
	BPModelArrayR    arr = pProject->getAllModelsCollection();
	for (auto item : arr)
	{
		if (PString(item->getModelName().c_str(), P3DCharEncoding::Utf8).compare(PString(strModelName.c_str(), P3DCharEncoding::Utf8)) == 0)
		{
			//BIMLog::BIMLogger::OutputLogInfo("Models<%s><%s>", item->getModelName().c_str(), strModelName.c_str());
			ptrNewModel = pProject->getModelById(item->getModelId());
			return ptrNewModel;
		}
	}
	return ptrNewModel;
}

PBModelInfoPtr TodwgFun::GetModelInfoByName(BPProjectP pProject, p3d::Utf8String strModelName)
{
	PBModelInfoPtr ptrNewModelInfo = nullptr;
	BPModelArrayR    arr = pProject->getAllModelsCollection();
	for (auto item : arr)
	{
		if (PString(item->getModelName().c_str(), P3DCharEncoding::Utf8).compare(PString(strModelName.c_str(), P3DCharEncoding::Utf8)) == 0)
		{
			//BIMLog::BIMLogger::OutputLogInfo("Models<%s><%s>", item->getModelName().c_str(), strModelName.c_str());
			BPModelPtr ptrNewModel = pProject->getModelById(item->getModelId());
			if (ptrNewModel == nullptr) return nullptr;
			ptrNewModelInfo = PBModelInfoManager::Get().GetModelById(ptrNewModel->getModelId());
			return ptrNewModelInfo;
		}
	}
	return ptrNewModelInfo;
}

void TodwgFun::GetModelToView(BPProjectP pProject, p3d::Utf8String strModelName, PString strViewCaption)
{
	int m_Num = -1;
	BPModelPtr ptrNewModel = GetModelByName(pProject, strModelName);
	if (ptrNewModel == nullptr) return;

	CFrameWnd* pView = BIMBase::FrameWork::BPUIFrameWorkUtil::createView();
	if (pView == nullptr) return;
	m_Num = BIMBase::FrameWork::BPUIFrameWorkUtil::getViewNumber(pView);

	Utf8String ModelName = ptrNewModel->getModelName();
	PString sname;
	P3DStringHelper::utf8ToWChar(sname, ModelName.c_str());
	CString caption = sname.c_str();
	if (strViewCaption.length() > 0) caption = strViewCaption.c_str();
	//caption = L"平面模型";
	BIMBase::FrameWork::BPUIFrameWorkUtil::setViewTitle(m_Num, caption);
	BPViewManager::getInstance().displayModelOnViewPort(ptrNewModel->getModelId(), m_Num);  //创建的新model在view中显示
	BIMBase::Core::BPViewController::fitView(m_Num);  //充满显示活动视口
	BPViewManager::setAllow3DManipulations(m_Num, BPViewManager::BPRotateAxisOption::enRotateNone);  //不可以做任何3D旋转
	//BPViewManager::getInstance().saveViewToPicture(m_Num, L"D:\\abc.jpg");
	//BPViewportP pViewport = BPViewManager::getInstance().getViewport(0);
	return;
}

//如果有1个以上视口，在第二视口显示
void TodwgFun::GetModelToView2(BPProjectP pProject, p3d::Utf8String strModelName)
{
	int m_Num = -1;
	BPModelPtr ptrNewModel = GetModelByName(pProject, strModelName);
	if (ptrNewModel == nullptr) return;

	vector<int> vct;
	BPViewManager::getInstance().getAllActiveViewports(vct);  //获取所有视口
	if (vct.size() <= 1)
	{
		CFrameWnd* pView = BIMBase::FrameWork::BPUIFrameWorkUtil::createView();
		if (pView == nullptr) return;
		m_Num = BIMBase::FrameWork::BPUIFrameWorkUtil::getViewNumber(pView);
	}
	else
	{
		for (auto view : vct)
		{
			if (view != 0) m_Num = view;
			break;
		}
	}
	
	Utf8String ModelName = ptrNewModel->getModelName();
	PString sname;
	P3DStringHelper::utf8ToWChar(sname, ModelName.c_str());
	CString caption = sname.c_str();
	//caption = L"平面模型";
	BIMBase::FrameWork::BPUIFrameWorkUtil::setViewTitle(m_Num, caption);
	BPViewManager::getInstance().displayModelOnViewPort(ptrNewModel->getModelId(), m_Num);  //创建的新model在view中显示
	BIMBase::Core::BPViewController::fitView(m_Num);  //充满显示活动视口
	BPViewManager::setAllow3DManipulations(m_Num, BPViewManager::BPRotateAxisOption::enRotateNone);  //不可以做任何3D旋转
	//BPViewManager::getInstance().saveViewToPicture(m_Num, L"D:\\abc.jpg");
	//BPViewportP pViewport = BPViewManager::getInstance().getViewport(0);
	return;
}

PBBimCore::PBModelInfoPtr  TodwgFun::GetModelInfo(BPProjectP pProject,PString sName)
{
	T_PBModelInfoPtrArrayCR modelInfoArray = PBModelInfoManager::Get().GetAllModels();
	for (PBModelInfoPtr modelInfoPtr : modelInfoArray)
	{
		if (modelInfoPtr == nullptr) continue;
		PModelId id = modelInfoPtr->GetModelId();
		PString name = modelInfoPtr->GetDisplayedName();
		if (sName == name)
		{
			P3DModelUtil::DeleteElementsInModel(*pProject, id, true);
			return modelInfoPtr;
		}
	}

	//CString sguid = PString(BPDataUtil::generateGuidString().c_str()).c_str();
	BIMBase::Core::ModelTreeItemInfo modelTreeItemInfo;
	PBStoreyModelViewInfoPtr modelview = PBStoreyModelViewManager::Get().createSheet(*pProject, modelTreeItemInfo);
	if (modelview == nullptr) 	return nullptr;
	PBSheetModelInfoP sheetmodel = dynamic_cast<PBSheetModelInfoP>(modelview->GetModelInfo().get());
	if (sheetmodel == nullptr) 	return nullptr;
	sheetmodel->SetScale(100);
	sheetmodel->SetDisplayedName(sName);
	sheetmodel->SetModelType(PBModelType::Sheet);
	sheetmodel->replaceInProject(*pProject);
	return sheetmodel;
}
CString TodwgFun::InputDialog(CString labelText,CString title, CString deftext)
{
	try 
	{
		CGenericInputDialog dlg;
		dlg.SetDialogTitle(deftext);
		dlg.SetLabelText(labelText);
		dlg.SetInputText(title);
		int result = dlg.DoModal();
		if (result == IDOK) return dlg.GetInputText();
		else return L"";
	}
	catch (...)
	{
		return L"";
	}
}
CString TodwgFun::OpenDwgFile(const CString& lpszFilter)
{
	CFileDialog openFileDlg(TRUE, 0, 0, OFN_FILEMUSTEXIST | OFN_HIDEREADONLY, lpszFilter, NULL);
	CString varPath = L"";
	if (openFileDlg.DoModal() == IDOK)
	{
		varPath = openFileDlg.GetPathName();
		if (varPath.IsEmpty()) return L"";
	}
	return varPath;

}
CString TodwgFun::SaveFileDialog( const CString& defaultFileName, const CString& fileType)
{
	CFileDialog saveFileDlg(FALSE,        // FALSE表示保存对话框
		NULL,          // 默认扩展名，将从filter中提取
		defaultFileName, // 默认文件名
		OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, // 隐藏只读选项并提示覆盖
		fileType,     // 文件类型过滤器
		AfxGetMainWnd()); // 父窗口

// 设置对话框标题
	saveFileDlg.m_ofn.lpstrTitle = _T("保存文件");

	CString filePath = _T("");
	// 显示对话框并检查用户是否点击了确定按钮
	if (saveFileDlg.DoModal() == IDOK)
	{
		// 获取用户选择的完整文件路径
		filePath = saveFileDlg.GetPathName();
		if (filePath.IsEmpty())
			return _T("");
	}

	return filePath;
}

BPTableEntityP TodwgFun::drawTable(PBModelInfoPtr modelInfo)
{
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == nullptr) return new BPTableEntity;
	std::map<PString, int> elementcount;

	elementcount[L"TbdpRebar"] = 10;
	elementcount[L"TbdpPointRebar"] = 100;
	elementcount[L"CCTV"] = 500;

	//创建表格
	BPTableEntityP table = new BPTableEntity;
	Utf8String varCode = "统计表";
	table->setCode(varCode);
	varCode = "统计表描述";
	table->setUserDescription(varCode);
	varCode = "设置用户标签";
	table->setUserLabel(varCode);
	


	table->setRowNum(elementcount.size() + 2);
	table->setColumnNum(2);
	table->setColWidths(10000);
	table->setRowHeight(2000);
	table->addCellForTable();

	BPTableEntityManager tablemanager = BPTableEntityManager(table);

	table->setTransform(p3d::GeTransform::create(0, 0, 0));
	p3d::P3DStatus status = table->addToProject(*pProject, modelInfo->GetModelId());

	auto fun = [&](PString sCur, bool bUnderlinedCur, bool bBold, UInt32 colorCur, double HangingIndentCur, int cellR, int cellC)//(文字内容 是否下划线 是否加粗 颜色 悬挂缩进量 所在行 所在列)
	{
		//创建一个文字
		BPMTextEntity pbmtext;
		BPFont font1 = BIMBase::Core::BPFontUtil::getDefaultTrueTypeFont();
		//多行文字之间的段落设置
		MTextParagraphPropertiesAppenderPtr ptrAppender = new MTextParagraphPropertiesAppender;
		ptrAppender->isFullJustified = false;
		ptrAppender->mtext_FirstLineIndent = 0;
		ptrAppender->mtext_HangingIndent = HangingIndentCur;
		pbmtext.appendTextPart(ptrAppender);
		//多行文字属性设置
		MTextRunPropertiesAppenderPtr ptrRunAppender = new MTextRunPropertiesAppender;
		ptrRunAppender->color = colorCur;
		ptrRunAppender->isBold = bBold;
		ptrRunAppender->isItalic = false;
		ptrRunAppender->isUnderlined = bUnderlinedCur;
		ptrRunAppender->isOverlined = false;
		ptrRunAppender->font = font1;
		ptrRunAppender->overrideFontSize = true;
		ptrRunAppender->fontSize = GePoint2d::create(400, 600);
		pbmtext.appendTextPart(ptrRunAppender);
		//多行文字内容设置
		MTextTextLineAppenderPtr ptrTextAppender = new MTextTextLineAppender;
		ptrTextAppender->mtextLine = sCur;
		pbmtext.appendTextPart(ptrTextAppender);
		tablemanager.setContextEntityForCell(&pbmtext, cellR, cellC);
		
	};

	//表头unit
	fun(L"统计表", false, true, 0, 0, 0, 0);
	fun(L"构件", false, false, 0, 0, 1, 0);
	fun(L"数量", false, false, 0, 0, 1, 1);
	//合并第一行单元格
	BPTableCellEntity cell1, cell2;
	cell1.m_rowIndex = 0;
	cell1.m_colIndex = 0;
	cell2.m_rowIndex = 0;
	cell2.m_colIndex = 1;
	
	tablemanager.mergeCellsInTable(cell1, cell2);
	//表格内容
	std::map<PString, int>::iterator ele = elementcount.begin();
	int n = 0;
	for (; ele != elementcount.end(); ele++)
	{
		PString str;
		str.sprintf(L"%d", ele->second );
		fun(ele->first, false, false, 0, 0, n + 2, 0);
		fun(str, false, false, 0, 0, n + 2, 1);
		n++;
	}
	return table;
}

GeRange3d TodwgFun::getModelRange(PBModelInfoPtr outModel)
{
	GeRange3d rangeResult = GeRange3d::createByNull();
	BPProjectP pProject = BPApplication::getInstance().getProjectManager()->getMainProject();
	if (pProject == nullptr)
		return rangeResult;
	BPModelP ptrNewModel = pProject->loadModelById(outModel->GetModelId());
	if (ptrNewModel == nullptr)
		return rangeResult;

	//获取当前model上所有的图素
	BPEntityArray entityArray;
	BPEntityUtil::getEntitiesOfModel(entityArray, *pProject, ptrNewModel->getModelId());

	if (entityArray.getCount() == 0) return rangeResult;

	p3d::pvector<BPGraphicsPtr> pvecGraphics;
	for (int i = 0; i < entityArray.getCount(); i++)
	{
		GeRange3d range3dew = GeRange3d::createByNull();
		BPEntityPtr ptrCurr = entityArray.getByIndex(i);
		if (!ptrCurr || !ptrCurr.isValid())
			continue;

		GeTransform tran;
		tran.setByIdentityMatrix();
		BPGraphicsPtr ptrGraphic = BPEntityUtil::transformEntity(*ptrCurr, tran, false);
		pvecGraphics.push_back(ptrGraphic);
		ptrCurr->getRange(range3dew);
		rangeResult.extendRange(range3dew);
	}
	return rangeResult;

}

PBBimCore::PBModelInfoPtr  TodwgFun::getModelInfo(PString sName)
{
	BPProjectPtr project = BPProject::getMainProject();
	if (project == nullptr)
		return nullptr;
	T_PBModelInfoPtrArrayCR modelInfoArray = PBModelInfoManager::Get().GetAllModels();
	for (PBModelInfoPtr modelInfoPtr : modelInfoArray)
	{
		if (modelInfoPtr == nullptr) continue;
		PModelId id = modelInfoPtr->GetModelId();
		PString name = modelInfoPtr->GetDisplayedName();
		if (sName == name)//说明这个图纸已经生成了
		{
			P3DModelUtil::DeleteElementsInModel(*project, id, true);
			return modelInfoPtr;
		}
	}
	CString sguid = PString(BPDataUtil::generateGuidString().c_str()).c_str();
	BIMBase::Core::ModelTreeItemInfo modelTreeItemInfo;
	PBStoreyModelViewInfoPtr modelview = PBStoreyModelViewManager::Get().createSheet(*project, modelTreeItemInfo);
	if (modelview == nullptr)		return nullptr;
	PBSheetModelInfoP sheetmodel = dynamic_cast<PBSheetModelInfoP>(modelview->GetModelInfo().get());
	if (sheetmodel == nullptr)	return nullptr;
	sheetmodel->SetScale(100);
	sheetmodel->SetDisplayedName(sName);
	sheetmodel->SetModelType(PBModelType::Sheet);
	sheetmodel->replaceInProject(*project);
	return sheetmodel;
}
// 将wstring转换为string，然后使用std::stoi
int TodwgFun::stoiConvert(const std::wstring& pstr)
{
	try 
	{
		std::string str(pstr.begin(), pstr.end());
		return std::stoi(str);
	}
	catch (const std::exception& e) 
	{
		BIMLog::BIMLogger::OutputLogInfo("Error[%s]", std::string(e.what()));
		return 0;
	}
}

double TodwgFun::stodConvert(const std::wstring& pstr)
{
	try
	{
		return std::stod(pstr.c_str());
	}
	catch (const std::exception& e)
	{
		BIMLog::BIMLogger::OutputLogInfo("Error[%s]", std::string(e.what()));
		return 0.0;
	}
}