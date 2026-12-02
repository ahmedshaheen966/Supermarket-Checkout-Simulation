#ifndef COMPARATOR_H
#define COMPARATOR_H

template <typename T>
class MinFirst
{
public:
	bool isHigherPriority(const T& a, const T& b) const { return a < b; }
};

template <typename T>
class MaxFirst
{
public:
	bool isHigherPriority(const T& a, const T& b) const { return b < a; }
};

template <typename T>
class ExpressComparator
{
private:
	int itemWeight;

public:
	explicit ExpressComparator(int weight = 1)
	{
		itemWeight = (weight > 0) ? weight : 1;
	}

	int getItemWeight() const { return itemWeight; }

	int priorityScore(const T& customer) const
	{
		return customer->getCheckInTime() + itemWeight * customer->getNumItems();
	}

	bool isHigherPriority(const T& a, const T& b) const
	{
		int scoreA = priorityScore(a);
		int scoreB = priorityScore(b);
		if (scoreA != scoreB)
			return scoreA < scoreB;

		if (a->getCheckInTime() != b->getCheckInTime())
			return a->getCheckInTime() < b->getCheckInTime();

		return a->getID() < b->getID();
	}
};

#endif
