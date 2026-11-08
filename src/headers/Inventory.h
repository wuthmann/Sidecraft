#pragma once

#include <array>
#include <vector>

class Inventory{

public:
	Inventory(int maxItems_ = 10);
	bool AddItem(const int itemId, const int quantity, const int index);
	bool RemoveItem(const int quantity, const int index);
	int ItemAtIndex(const int index);
	int QuantityAtIndex(const int index);
	int FirstEmptySlot();
	int FindItemSlot(const int itemId);

private:
	int maxItems;
	//vector to store item IDs and their quantities
	std::vector<std::array<int, 2>> items;

};