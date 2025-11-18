#pragma once
enum AxisType
{
	Cavalier = 0,
	Cabinet = 1,
	Isometric = 2
};

class ToThreeView
{
protected:

	virtual ~ToThreeView();

public:
	ToThreeView();
	static GeMatrix4d CreateAxisProjection(double alphaDeg, double betaDeg);
	static GeMatrix4d GetPresetAxis(AxisType type);
	static GePoint3d MultiplyMatrixPoint(const GeMatrix4d& m, const GePoint3d& p);
	static IGeCurveBasePtr ProjectLine(const IGeCurveBasePtr& c3, const GeMatrix4d& m);
	static void CreateThreeView(int iType, const pset<BPEntityId> entitySet, bool Convert = false);
	static WCharCP GetAxisTypeName(int iType);
	static WCharCP GetAxisTypeCaption(int iType);

	
};