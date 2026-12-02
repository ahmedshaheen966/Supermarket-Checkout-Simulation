#pragma once
#include <string>
#include "Product.h"

class ProductCatalogue
{
private:
	struct ProductNode
	{
		Product* data;
		ProductNode* next;
		ProductNode(Product* p) : data(p), next(0) {}
	};

	ProductNode* head;
	int count;

	// Cursor cache so that sequential at(0), at(1), at(2)... stays O(1) each
	mutable ProductNode* cacheNode;
	mutable int cacheIdx;

	ProductCatalogue(const ProductCatalogue&) = delete;
	ProductCatalogue& operator=(const ProductCatalogue&) = delete;

	ProductNode* walkTo(int id, ProductNode*& prev) const
	{
		prev = 0;
		ProductNode* cur = head;
		while (cur && cur->data->getId() < id)
		{
			prev = cur;
			cur = cur->next;
		}
		return cur;
	}

	void invalidateCache() { cacheNode = 0; cacheIdx = -1; }


	// true if a must come BEFORE b. Ties on the key are broken by ID ascending.
	static bool before(const Product* a, const Product* b, char key, bool asc)
	{
		int ka = (key == 'P') ? a->getPrice() : a->getStock();
		int kb = (key == 'P') ? b->getPrice() : b->getStock();
		if (ka != kb) return asc ? (ka < kb) : (ka > kb);
		return a->getId() < b->getId();
	}

	static void mergeSort(Product** arr, Product** tmp, int lo, int hi,
		char key, bool asc)
	{
		if (lo >= hi) return;
		int mid = lo + (hi - lo) / 2;
		mergeSort(arr, tmp, lo, mid, key, asc);
		mergeSort(arr, tmp, mid + 1, hi, key, asc);

		int i = lo, j = mid + 1, k = lo;
		while (i <= mid && j <= hi)
			tmp[k++] = before(arr[j], arr[i], key, asc) ? arr[j++] : arr[i++];
		while (i <= mid) tmp[k++] = arr[i++];
		while (j <= hi)  tmp[k++] = arr[j++];
		for (k = lo; k <= hi; k++) arr[k] = tmp[k];
	}

public:
	ProductCatalogue(int = 16)
		: head(0), count(0), cacheNode(0), cacheIdx(-1) {
	}

	~ProductCatalogue()
	{
		ProductNode* cur = head;
		while (cur)
		{
			ProductNode* nxt = cur->next;
			delete cur->data;
			delete cur;
			cur = nxt;
		}
	}

	int size() const { return count; }

	const Product* at(int index) const
	{
		if (index < 0 || index >= count) return 0;

		ProductNode* cur = head;
		int i = 0;
		if (cacheNode && cacheIdx <= index) { cur = cacheNode; i = cacheIdx; }
		while (i < index) { cur = cur->next; i++; }

		cacheNode = cur;
		cacheIdx = index;
		return cur->data;
	}

	Product* findById(int id) const
	{
		ProductNode* prev;
		ProductNode* n = walkTo(id, prev);
		return (n && n->data->getId() == id) ? n->data : 0;
	}

	Product* findByName(const std::string& name) const
	{
		for (ProductNode* cur = head; cur; cur = cur->next)
			if (cur->data->getName() == name) return cur->data;
		return 0;
	}

	bool addProduct(int id, const std::string& name, const std::string& category,
		int price, int stock, std::string& reason)
	{
		if (!Product::isValidPrice(price)) { reason = "invalid price";  return false; }
		if (!Product::isValidStock(stock)) { reason = "invalid stock";  return false; }

		ProductNode* prev;
		ProductNode* n = walkTo(id, prev);
		if (n && n->data->getId() == id)
		{
			reason = "ID already exists";
			return false;
		}

		ProductNode* fresh = new ProductNode(new Product(id, name, category, price, stock));
		fresh->next = n;
		if (prev) prev->next = fresh;
		else      head = fresh;
		count++;
		invalidateCache();
		return true;
	}

	bool removeProduct(int id, std::string& reason)
	{
		ProductNode* prev;
		ProductNode* n = walkTo(id, prev);
		if (!n || n->data->getId() != id) { reason = "ID does not exist"; return false; }

		if (prev) prev->next = n->next;
		else      head = n->next;
		delete n->data;
		delete n;
		count--;
		invalidateCache();
		return true;
	}

	bool updateProduct(int id, int newPrice, int newStock, std::string& reason)
	{
		Product* p = findById(id);
		if (!p) { reason = "ID does not exist"; return false; }
		if (!Product::isValidStock(newStock)) { reason = "negative stock"; return false; }
		if (!Product::isValidPrice(newPrice)) { reason = "invalid price";  return false; }
		return p->update(newPrice, newStock);
	}

	bool restockProduct(int id, int qty, std::string& reason)
	{
		Product* p = findById(id);
		if (!p) { reason = "ID does not exist"; return false; }
		if (!p->restock(qty)) { reason = "invalid quantity"; return false; }
		return true;
	}

	Product** buildSortedView(char key, bool ascending, int& n,
		bool hideOutOfStock = false) const
	{
		Product** view = new Product * [count > 0 ? count : 1];
		Product** tmp = new Product * [count > 0 ? count : 1];
		n = 0;
		for (ProductNode* cur = head; cur; cur = cur->next)   // pointer copy only
			if (!hideOutOfStock || cur->data->getStock() > 0)
				view[n++] = cur->data;
		mergeSort(view, tmp, 0, n - 1, key, ascending);
		delete[] tmp;
		return view;
	}

	int countOutOfStock() const
	{
		int c = 0;
		for (ProductNode* cur = head; cur; cur = cur->next)
			if (cur->data->getStock() == 0) c++;
		return c;
	}
};