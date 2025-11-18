#pragma once
#include "pch.h"

class ProjectEventToDwg : public BPProjectEventListener
{
private:

	void TreeInit();
protected:
	virtual bool    _onPreOpen(const ProjectPreOpenArg& arg);
	virtual bool    _onPostOpen(::BIMBase::Core::BPProjectR project);

	virtual bool    _onPreClose(::BIMBase::Core::BPProjectR project);
	virtual bool    _onPostClose(::BIMBase::Core::BPProjectR project);

	virtual bool    _onPreSave(::BIMBase::Core::BPProjectR project);

public :

  static	void TreeRefresh();
};