class RebarDim
{
protected:

	virtual ~RebarDim();

public:
	RebarDim();
	static BPDimensionStylePtr CreateDimStyle(BPProjectP pProject, PString strStyleName, double scale);
	static void AddDimension(BPProjectP pProject, PModelId modelID, GePoint3d ptFirst, GePoint3d ptSecond, PString strStyleName);
	static void AddDimension(BPProjectP pProject, PModelId modelID, vector<GePoint3d> m_vctPoint, PString strStyleName);

	static void CreateDim();
	static void dim(BPProjectP pProject, BPModelBaseP pModel, vector <GePoint3d> m_GroupPts, BPEntityCR m_pPathEntity, GePoint3d m_OffsetPoint, vector <GePoint3d> m_LeaderlinePts);

};
