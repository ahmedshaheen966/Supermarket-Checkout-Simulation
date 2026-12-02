#include <iostream>
#include "ProductCatalogue_linked_list.h"
using namespace std;

static void printView(const ProductCatalogue& cat, char key, bool asc)
{
	int n;
	Product** v = cat.buildSortedView(key, asc, n, true);
	for (int i = 0; i < n; i++)
		cout << "  " << v[i]->getId() << " " << v[i]->getName() << " "
		<< v[i]->getPrice() << " " << v[i]->getStock() << endl;
	delete[] v;
}

int main()
{
	ProductCatalogue cat;
	string why;

	cat.addProduct(105, "Juice", "Drinks", 30, 4, why);
	cat.addProduct(101, "Milk", "Dairy", 25, 40, why);
	cat.addProduct(104, "Eggs", "Dairy", 5, 100, why);
	cat.addProduct(103, "Rice", "Grocery", 60, 15, why);
	cat.addProduct(102, "Bread", "Bakery", 10, 30, why);

	cout << "Duplicate add: " << (cat.addProduct(101, "X", "Y", 1, 1, why) ? "OK" : "REJECTED (" + why + ")") << endl;
	cout << "Bad price add: " << (cat.addProduct(200, "X", "Y", 0, 1, why) ? "OK" : "REJECTED (" + why + ")") << endl;
	cout << "New add: " << (cat.addProduct(106, "Steak", "Meats", 65, 10, why) ? "OK" : "REJECTED (" + why + ")") << endl;

	cout << "\nCatalogue in ID order:" << endl;
	for (int i = 0; i < cat.size(); i++)
	{
		if (cat.at(i)->isOutOfStock()) continue;
		cout << "  " << cat.at(i)->getId() << " " << cat.at(i)->getName() << endl;
	}

	cout << "\nSearchById(103): " << (cat.findById(103) ? cat.findById(103)->getName() : "not found") << endl;
	cout << "SearchById(999): " << (cat.findById(999) ? "found" : "not found") << endl;
	cout << "SearchByName(Eggs): " << (cat.findByName("Eggs") ? "found" : "not found") << endl;

	Product* juice = cat.findById(105);
	cout << "\nJuice stock " << juice->getStock() << ", request 7 -> accepted " << juice->deduct(7) << ", stock now " << juice->getStock() << endl;

	cat.updateProduct(101, 28, 35, why);
	cout << "Update with positive stock: " << (cat.updateProduct(101, 30, 36, why) ? "OK" : "REJECTED (" + why + ")") << endl;

	cout << "\nSort by price ascending:" << endl;  printView(cat, 'P', true);
	cout << "Sort by stock descending:" << endl;   printView(cat, 'S', false);

	cat.removeProduct(104, why);
	cout << "\nAfter removing 104, remove again: " << (cat.removeProduct(104, why) ? "OK" : "REJECTED (" + why + ")") << endl;
	cout << "Size: " << cat.size() << endl;

	return 0;
}