#include <string>
#pragma once
class Product
{
private:
	int id;
	std::string name;
	std::string category;
	int price;
	int stock;

	Product(const Product&) = delete;
	Product& operator=(const Product&) = delete;

public:
	Product(int pid, const std::string& pname, const std::string& pcat,
		int pprice, int pstock)
		: id(pid), name(pname), category(pcat), price(pprice), stock(pstock) {
	}

	int getId() const { return id; }
	const std::string& getName() const { return name; }
	const std::string& getCategory() const { return category; }
	int getPrice() const { return price; }
	int getStock() const { return stock; }
	static bool isValidPrice(int p) { return p > 0; }
	static bool isValidStock(int s) { return s >= 0; }
	bool isOutOfStock() const { return stock == 0; }

	bool update(int newPrice, int newStock)
	{
		if (!isValidPrice(newPrice) || !isValidStock(newStock)) return false;
		price = newPrice;
		stock = newStock;
		return true;
	}

	bool restock(int qty)
	{
		if (qty <= 0) return false;
		stock += qty;
		return true;
	}

	int deduct(int requestedQty)
	{
		if (requestedQty <= 0) return 0;
		int accepted = (requestedQty < stock) ? requestedQty : stock;
		stock -= accepted;
		return accepted;
	}

	void returnUnits(int qty)
	{
		if (qty > 0) stock += qty;
	}
};