#ifndef HEAP_POSITION_H
#define HEAP_POSITION_H

enum HeapPositionValue { NOT_IN_HEAP = -1 };

template <typename T>
class NoHeapPosition
{
public:
	static void set(T&, int) {}
	static int  get(const T&) { return NOT_IN_HEAP; }
	static bool canStore(const T&) { return true; }
};

template <typename T>
class CustomerHeapPosition
{
public:
	static void set(T& item, int pos)
	{
		if (item != nullptr)
			item->setHeapIndex(pos);
	}

	static int get(const T& item)
	{
		return (item != nullptr) ? item->getHeapIndex() : NOT_IN_HEAP;
	}

	static bool canStore(const T& item) { return item != nullptr; }
};

#endif
