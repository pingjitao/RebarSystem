#pragma once

#define TXT_DEFAULT_PAGE_PREFIX  L"#PAGE#"   //图纸模型名称前缀
#define TXT_DEFAULT_PAGE_TREENAME  L"出图"   //树根目录名称
#define TXT_DEFAULT_CLIP_PREFIX  L"#CLIP#"   //剖切名称前缀
class TodwgFun
{
protected:

	virtual ~TodwgFun();

public:
	TodwgFun();

	static char* WcharToChar(const wchar_t* wstr);
	static wchar_t* CharToWchar(const char* str);
	static int CStringTostring(const CString* cs, string* ss);
	static int stringToCString(const string* ss, CString* cs);
	static std::string ReadJsonFile(const std::string& varJsonFile);

	static PBModelInfoPtr CreateModel(p3d::PString strModelName, p3d::platform::P3DModelType modelType = P3DModelType::enSheet);

	static std::vector<p3d::Utf8String> GetAllModelNames(BPProjectP pProject);
	static BPModelPtr GetModelByName(BPProjectP pProject, p3d::Utf8String strModelName);
	static PBModelInfoPtr GetModelInfoByName(BPProjectP pProject, p3d::Utf8String strModelName);
	static void GetModelToView(BPProjectP pProject, p3d::Utf8String strModelName, PString strViewCaption=L"");
	static void GetModelToView2(BPProjectP pProject, p3d::Utf8String strModelName);
	static PBModelInfoPtr  GetModelInfo(BPProjectP pProject,PString sName);
	

	static void EntityItems(BPEntityPtr EntPtr);  //遍历实体

	static CString InputDialog(CString labelText, CString deftext = L"",CString title= L"");
	static CString OpenDwgFile(const CString& lpszFilter = _T("请选择图框文件【.Dwg】|*.Dwg||"));
	static CString SaveFileDialog(const CString& defaultFileName = _T(""),const CString& fileType = _T("Dwg|*.Dwg||"));
	static BPTableEntityP drawTable(PBModelInfoPtr modelInfo);
	static GeRange3d getModelRange(PBModelInfoPtr outModel);
	static PBBimCore::PBModelInfoPtr getModelInfo(PString sName);

	static void getSinglePathFormCurveVector(GeCurveArrayR path, GeCurveArrayCR loop);
	static bool ConvertEntity(BPProjectP pProject, BPModelPtr pModel, BPEntityPtr EntPtr);
	static BPTextEntityPtr BPTextToBPTextEntity(BPTextPtr oldText);
	static BPMTextEntity CreateMText(PString text,bool bUnderlinedCur = false, bool bBold = false, UInt32 colorCur = 0);
	static int stoiConvert(const std::wstring& pstr);
	static double stodConvert(const std::wstring& pstr);


	GeCurveArrayPtr GetEntGraphic(BPEntityPtr EntPtr);
	// 实体炸碎方法
	static void explodeEntities(const pset<BPEntityId>& entitySet);

	  // 递归处理实体图形的辅助函数
	static void explodeEntityGraphics(BPEntityPtr entityPtr, BPProjectP projectPtr);

};

