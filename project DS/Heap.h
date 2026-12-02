#ifndef HEAP_H
#define HEAP_H

#include "Comparator.h"
#include "HeapPosition.h"

template <typename T, typename Comparator, typename Position = NoHeapPosition<T>>
class Heap
{
private:
	T* items;
	int count;
	int capacity;
	Comparator comp;

	static int parent(int i) { return (i - 1) / 2; }
	static int leftChild(int i) { return 2 * i + 1; }
	static int rightChild(int i) { return 2 * i + 2; }

	void place(const T& item, int pos)
	{
		items[pos] = item;
		Position::set(items[pos], pos);
	}

	void swapItems(int i, int j)
	{
		T temp = items[i];
		place(items[j], i);
		place(temp, j);
	}

	void reheapUp(int i)
	{
		while (i > 0 && comp.isHigherPriority(items[i], items[parent(i)]))
		{
			swapItems(i, parent(i));
			i = parent(i);
		}
	}

	void reheapDown(int i)
	{
		while (true)
		{
			int best = i;
			int left = leftChild(i);
			int right = rightChild(i);

			if (left < count && comp.isHigherPriority(items[left], items[best]))
				best = left;
			if (right < count && comp.isHigherPriority(items[right], items[best]))
				best = right;

			if (best == i)
				return;

			swapItems(i, best);
			i = best;
		}
	}

	void grow()
	{
		int newCapacity = capacity * 2;
		T* newItems = new T[newCapacity];
		for (int i = 0; i < count; i++)
			newItems[i] = items[i];
		delete[] items;
		items = newItems;
		capacity = newCapacity;
	}

	void removeAt(int pos, T& removed)
	{
		removed = items[pos];
		Position::set(removed, NOT_IN_HEAP);

		count--;
		if (pos == count)
			return;

		place(items[count], pos);
		reheapUp(pos);
		reheapDown(pos);
	}

	int findPosition(const T& item) const
	{
		int pos = Position::get(item);
		if (pos >= 0 && pos < count && items[pos] == item)
			return pos;
		return NOT_IN_HEAP;
	}

public:
	explicit Heap(const Comparator& comparator = Comparator(), int initialCapacity = 16)
		: comp(comparator)
	{
		capacity = (initialCapacity > 0) ? initialCapacity : 16;
		items = new T[capacity];
		count = 0;
	}

	~Heap()
	{
		delete[] items;
	}

	Heap(const Heap&) = delete;
	Heap& operator=(const Heap&) = delete;

	bool isEmpty() const { return count == 0; }
	int getCount() const { return count; }

	bool enqueue(const T& newItem)
	{
		if (!Position::canStore(newItem) || findPosition(newItem) != NOT_IN_HEAP)
			return false;
		if (count == capacity)
			grow();
		place(newItem, count);
		count++;
		reheapUp(count - 1);
		return true;
	}

	bool dequeue(T& topItem)
	{
		if (count == 0)
			return false;
		removeAt(0, topItem);
		return true;
	}

	bool peek(T& topItem) const
	{
		if (count == 0)
			return false;
		topItem = items[0];
		return true;
	}

	bool remove(const T& item)
	{
		int pos = findPosition(item);
		if (pos == NOT_IN_HEAP)
			return false;
		T removed;
		removeAt(pos, removed);
		return true;
	}

	bool update(const T& item)
	{
		int pos = findPosition(item);
		if (pos == NOT_IN_HEAP)
			return false;
		reheapUp(pos);
		reheapDown(pos);
		return true;
	}

	bool getAt(int index, T& item) const
	{
		if (index < 0 || index >= count)
			return false;
		item = items[index];
		return true;
	}

	void getSortedItems(T* dest) const
	{
		Heap<T, Comparator> temp(comp, count);
		for (int i = 0; i < count; i++)
			temp.enqueue(items[i]);
		for (int i = 0; i < count; i++)
			temp.dequeue(dest[i]);
	}

	void clear()
	{
		for (int i = 0; i < count; i++)
			Position::set(items[i], NOT_IN_HEAP);
		count = 0;
	}
};

#endif
