#pragma once

#include "pch.h"

class RButtonClickEvent : public BIMBase::FrameWork::BPViewRButtonClickListener
{
protected:
	virtual void _setMenu(BIMBase::FrameWork::RButtonClickItemPtr& initMenu) override;
};

