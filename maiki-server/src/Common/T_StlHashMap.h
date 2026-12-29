#ifndef	T_STLHASHMAP_H
#define	T_STLHASHMAP_H

#include <vector>
#include <utility>

static const unsigned long	s_setStlPrimes[28] =
{
	53ul, 97ul, 193ul, 389ul, 769ul, 1543ul, 3079ul, 6151ul, 12289ul, 24593ul, 49157ul, 98317ul, 196613ul, 393241ul,
	786433ul, 1572869ul, 3145739ul, 6291469ul, 12582917ul, 25165843ul, 50331653ul, 100663319ul, 201326611ul,
	402653189ul, 805306457ul, 1610612741ul, 3221225473ul, 4294967291ul
};

inline unsigned long StlNextPrime(unsigned long n)
{
	for(int i = 0; i < 28; i++)
		if(s_setStlPrimes[i] >= n)
			return s_setStlPrimes[i];
	return s_setStlPrimes[27];
}

template<class K, class V>
class CStlHashMap
{
public:
	typedef	std::pair<const K, V>	value_type;
private:
	struct Node
	{
		Node*		next;
		value_type	val;
		Node(const K& k, Node* n) : next(n), val(k, V())	{}
	};
public:
	class iterator
	{
	public:
		iterator() : m_pNode(0), m_pTable(0)						{}
		iterator(Node* p, CStlHashMap* t) : m_pNode(p), m_pTable(t)	{}
		value_type&	operator*() const		{ return m_pNode->val; }
		value_type*	operator->() const		{ return &m_pNode->val; }
		iterator&	operator++()			{ m_pNode = m_pTable->NextNode(m_pNode); return *this; }
		iterator	operator++(int)			{ iterator tmp = *this; ++*this; return tmp; }
		bool		operator==(const iterator& o) const		{ return m_pNode == o.m_pNode; }
		bool		operator!=(const iterator& o) const		{ return m_pNode != o.m_pNode; }
	private:
		Node*			m_pNode;
		CStlHashMap*	m_pTable;
		friend class CStlHashMap;
	};

public:
	explicit CStlHashMap(unsigned long nHint = 100) : m_nNum(0)	{ m_setBucket.assign(StlNextPrime(nHint), (Node*)0); }
	~CStlHashMap()				{ clear(); }

	iterator	begin()
	{
		for(size_t n = 0; n < m_setBucket.size(); n++)
			if(m_setBucket[n])
				return iterator(m_setBucket[n], this);
		return end();
	}
	iterator	end()			{ return iterator(0, this); }
	size_t		size() const	{ return m_nNum; }
	bool		empty() const	{ return m_nNum == 0; }

	iterator	find(const K& key)
	{
		for(Node* p = m_setBucket[Bucket(key, m_setBucket.size())]; p; p = p->next)
			if(p->val.first == key)
				return iterator(p, this);
		return end();
	}
	V&			operator[](const K& key)
	{
		Resize(m_nNum + 1);
		size_t n = Bucket(key, m_setBucket.size());
		for(Node* p = m_setBucket[n]; p; p = p->next)
			if(p->val.first == key)
				return p->val.second;
		Node* pNew = new Node(key, m_setBucket[n]);
		m_setBucket[n] = pNew;
		m_nNum++;
		return pNew->val.second;
	}
	size_t		erase(const K& key)
	{
		size_t n = Bucket(key, m_setBucket.size());
		for(Node** pp = &m_setBucket[n]; *pp; pp = &(*pp)->next)
		{
			if((*pp)->val.first == key)
			{
				Node* p = *pp;
				*pp = p->next;
				delete p;
				m_nNum--;
				return 1;
			}
		}
		return 0;
	}
	void		erase(iterator it)
	{
		if(!it.m_pNode)
			return;
		size_t n = Bucket(it.m_pNode->val.first, m_setBucket.size());
		for(Node** pp = &m_setBucket[n]; *pp; pp = &(*pp)->next)
		{
			if(*pp == it.m_pNode)
			{
				*pp = it.m_pNode->next;
				delete it.m_pNode;
				m_nNum--;
				return;
			}
		}
	}
	void		clear()
	{
		for(size_t n = 0; n < m_setBucket.size(); n++)
		{
			Node* p = m_setBucket[n];
			while(p)
			{
				Node* pNext = p->next;
				delete p;
				p = pNext;
			}
			m_setBucket[n] = 0;
		}
		m_nNum = 0;
	}
	size_t		bucket_count() const	{ return m_setBucket.size(); }

private:
	static size_t	Bucket(const K& key, size_t nBuckets)	{ return (size_t)((unsigned long)key % nBuckets); }
	Node*		NextNode(Node* p)
	{
		if(p->next)
			return p->next;
		for(size_t n = Bucket(p->val.first, m_setBucket.size()) + 1; n < m_setBucket.size(); n++)
			if(m_setBucket[n])
				return m_setBucket[n];
		return 0;
	}
	void		Resize(size_t nHint)
	{
		size_t nOld = m_setBucket.size();
		if(nHint <= nOld)
			return;
		size_t nNew = StlNextPrime((unsigned long)nHint);
		if(nNew <= nOld)
			return;
		std::vector<Node*>	setNew(nNew, (Node*)0);
		for(size_t n = 0; n < nOld; n++)
		{
			Node* pFirst = m_setBucket[n];
			while(pFirst)
			{
				size_t nTo = Bucket(pFirst->val.first, nNew);
				m_setBucket[n] = pFirst->next;
				pFirst->next = setNew[nTo];
				setNew[nTo] = pFirst;
				pFirst = m_setBucket[n];
			}
		}
		m_setBucket.swap(setNew);
	}

private:
	CStlHashMap(const CStlHashMap&);
	CStlHashMap& operator=(const CStlHashMap&);

private:
	char				m_xFunctors[4];
	std::vector<Node*>	m_setBucket;
	size_t				m_nNum;
};

#endif
