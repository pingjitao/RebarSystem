#pragma once
#ifndef APP_RebarToDWG_H
#define APP_RebarToDWG_H

class RebarToDWG 
{

protected:

	virtual ~RebarToDWG();

public:
	RebarToDWG();


	static void LoadPage();
	static void SavePage();
	static void CreateAllView();
	static void ExplodeEntities();
	static PString strDefaultPageName;
private:
	
	

};







#endif