#ifndef	T_STLSORT_H
#define	T_STLSORT_H

#include <iterator>

const int	STL_SORT_THRESHOLD	= 16;

template<class T, class Compare>
inline const T&	StlMedian(const T& a, const T& b, const T& c, Compare comp)
{
	if(comp(a, b))
	{
		if(comp(b, c))
			return b;
		else if(comp(a, c))
			return c;
		else
			return a;
	}
	else if(comp(a, c))
		return a;
	else if(comp(b, c))
		return c;
	else
		return b;
}

template<class RandomIt, class T, class Compare>
RandomIt	StlUnguardedPartition(RandomIt first, RandomIt last, T pivot, Compare comp)
{
	for(;;)
	{
		while(comp(*first, pivot))
			++first;
		--last;
		while(comp(pivot, *last))
			--last;
		if(!(first < last))
			return first;
		T tmp = *first;
		*first = *last;
		*last = tmp;
		++first;
	}
}

template<class RandomIt, class Distance, class T, class Compare>
void	StlPushHeap(RandomIt first, Distance holeIndex, Distance topIndex, T value, Compare comp)
{
	Distance parent = (holeIndex - 1) / 2;
	while(holeIndex > topIndex && comp(*(first + parent), value))
	{
		*(first + holeIndex) = *(first + parent);
		holeIndex = parent;
		parent = (holeIndex - 1) / 2;
	}
	*(first + holeIndex) = value;
}

template<class RandomIt, class Distance, class T, class Compare>
void	StlAdjustHeap(RandomIt first, Distance holeIndex, Distance len, T value, Compare comp)
{
	Distance topIndex = holeIndex;
	Distance secondChild = 2 * holeIndex + 2;
	while(secondChild < len)
	{
		if(comp(*(first + secondChild), *(first + (secondChild - 1))))
			secondChild--;
		*(first + holeIndex) = *(first + secondChild);
		holeIndex = secondChild;
		secondChild = 2 * (secondChild + 1);
	}
	if(secondChild == len)
	{
		*(first + holeIndex) = *(first + (secondChild - 1));
		holeIndex = secondChild - 1;
	}
	StlPushHeap(first, holeIndex, topIndex, value, comp);
}

template<class RandomIt, class Compare>
void	StlMakeHeap(RandomIt first, RandomIt last, Compare comp)
{
	typedef typename std::iterator_traits<RandomIt>::value_type		T;
	typedef typename std::iterator_traits<RandomIt>::difference_type	Distance;
	Distance len = last - first;
	if(len < 2)
		return;
	Distance parent = (len - 2) / 2;
	for(;;)
	{
		T value = *(first + parent);
		StlAdjustHeap(first, parent, len, value, comp);
		if(parent == 0)
			return;
		parent--;
	}
}

template<class RandomIt, class Compare>
void	StlSortHeap(RandomIt first, RandomIt last, Compare comp)
{
	typedef typename std::iterator_traits<RandomIt>::value_type		T;
	typedef typename std::iterator_traits<RandomIt>::difference_type	Distance;
	while(last - first > 1)
	{
		--last;
		T value = *last;
		*last = *first;
		StlAdjustHeap(first, (Distance)0, (Distance)(last - first), value, comp);
	}
}

template<class RandomIt, class T, class Compare>
void	StlUnguardedLinearInsert(RandomIt last, T val, Compare comp)
{
	RandomIt next = last;
	--next;
	while(comp(val, *next))
	{
		*last = *next;
		last = next;
		--next;
	}
	*last = val;
}

template<class RandomIt, class Compare>
void	StlInsertionSort(RandomIt first, RandomIt last, Compare comp)
{
	typedef typename std::iterator_traits<RandomIt>::value_type		T;
	if(first == last)
		return;
	for(RandomIt i = first + 1; i != last; ++i)
	{
		T val = *i;
		if(comp(val, *first))
		{
			for(RandomIt j = i; j != first; --j)
				*j = *(j - 1);
			*first = val;
		}
		else
			StlUnguardedLinearInsert(i, val, comp);
	}
}

template<class RandomIt, class Compare>
void	StlIntrosortLoop(RandomIt first, RandomIt last, int nDepthLimit, Compare comp)
{
	typedef typename std::iterator_traits<RandomIt>::value_type		T;
	while(last - first > STL_SORT_THRESHOLD)
	{
		if(nDepthLimit == 0)
		{
			StlMakeHeap(first, last, comp);
			StlSortHeap(first, last, comp);
			return;
		}
		--nDepthLimit;
		T pivot = StlMedian(*first, *(first + (last - first) / 2), *(last - 1), comp);
		RandomIt cut = StlUnguardedPartition(first, last, pivot, comp);
		StlIntrosortLoop(cut, last, nDepthLimit, comp);
		last = cut;
	}
}

template<class RandomIt, class Compare>
void	StlSort(RandomIt first, RandomIt last, Compare comp)
{
	typedef typename std::iterator_traits<RandomIt>::value_type		T;
	if(first == last)
		return;
	int nLg = 0;
	for(int n = (int)(last - first); n != 1; n >>= 1)
		++nLg;
	StlIntrosortLoop(first, last, nLg * 2, comp);
	if(last - first > STL_SORT_THRESHOLD)
	{
		StlInsertionSort(first, first + STL_SORT_THRESHOLD, comp);
		for(RandomIt i = first + STL_SORT_THRESHOLD; i != last; ++i)
		{
			T val = *i;
			StlUnguardedLinearInsert(i, val, comp);
		}
	}
	else
		StlInsertionSort(first, last, comp);
}

template<class T>
struct StlLess
{
	bool operator()(const T& a, const T& b) const	{ return a < b; }
};

template<class RandomIt>
void	StlSort(RandomIt first, RandomIt last)
{
	typedef typename std::iterator_traits<RandomIt>::value_type		T;
	StlSort(first, last, StlLess<T>());
}

#endif
