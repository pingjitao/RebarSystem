#pragma once
#include "pch.h"
class DomainChangeEvent :public BIMBase::Data::IBPDomainEventHandle//רҵ
{
public:
	virtual bool refreshDomainState(::BIMBase::Core::BPProjectP pPrj);
	virtual bool refreshDomainUi(::BIMBase::Core::BPProjectP pPrj);
	virtual bool initalDomainData(::BIMBase::Core::BPProjectP pPrj);
	virtual bool closedDomainNotify(::BIMBase::Core::BPProjectP pPrj);
};