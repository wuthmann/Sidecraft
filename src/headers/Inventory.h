#pragma once

#include <vector>

struct InventorySlot {
	int itemId = -1;
	int quantity = 0;
};

class Inventory {

public:
	Inventory(int maxItems_ = 10);
	bool AddItem(int itemId, int quantity, int index);
	bool RemoveItem(int quantity, int index);
	int ItemAtIndex(int index) const;
	int QuantityAtIndex(int index) const;
	int FirstEmptySlot() const;
	int FindItemSlot(int itemId) const;
	int GetSlotCount() const;
	void Clear();

private:
	int maxItems;
	std::vector<InventorySlot> items;
};