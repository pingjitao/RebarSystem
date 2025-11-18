#pragma once
#include "pch.h"
#include "BPDataCore/BPObjectChangeEvents.h"
#include "ReinDataFun.h"
class EntityChangeEvent : public BPEntityChangeEventListener
{
public:
	EntityChangeEvent();
	~EntityChangeEvent();

protected:
	virtual bool _onPostNew(BPEntityChangeEventArgCR arg) override;
	virtual bool _onPreNew(BPEntityChangeEventArgCR arg) override;
	virtual bool _onPostEdit(BPEntityChangeEventArgCR arg) override;
	virtual bool _onPreDelete(BPEntityChangeEventArgCR arg) override;
	int m_nstu = 0;
};