#if !defined(AFX_BANK_H__5939BA75_0046_4474_8E55_5009B0B9A993__INCLUDED_)
#define AFX_BANK_H__5939BA75_0046_4474_8E55_5009B0B9A993__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"

class CBank  
{
	friend struct BankProbe;
public:
	CBank();
	virtual ~CBank();
private:
	OBJID m_idBank;
	__int64 m_i64Money;
public:
	void	Open(OBJID idBank){m_idBank = idBank; m_i64Money = 0;}
	void	Close(){m_idBank = ID_NONE; m_i64Money = 0;}
	__int64	GetMoney(){return m_i64Money;}
	void	SetMoney(__int64 i64Money){m_i64Money = i64Money;}
	OBJID	GetId(){return m_idBank;}
};

#endif
