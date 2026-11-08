#include "headers/Inventory.h"

//ITEM IDs not stored in Block.h
//-1 is nothing
//20 is pickaxe

//default constructor, sets size of inventory and initializes all slots to empty
Inventory::Inventory(int maxItems_) {
		maxItems = maxItems_;
		//item id of -1 is nothing
		items = std::vector<std::array<int, 2>>(maxItems,std::array<int, 2>{ -1, 0 }
		);
};

//adds the quantity of an item at index, true if successful, false if not
bool Inventory::AddItem(const int itemId, const int quantity, const int index) {
	//check if index is valid
	if (index < 0 || index >= maxItems) {
		return false;
	}
	//check if the slot is empty or has the same item
	if (items[index][0] != -1 && items[index][0] != itemId) {
		return false;
	}
	items[index][0] = itemId;
	items[index][1] += quantity;
	return true;
};

//removes the quantity at index, true if successful, false if not
bool Inventory::RemoveItem(const int quantity, const int index) {
	//check if index is valid
	if (index < 0 || index >= maxItems) {
		return false;
	}
	//check if there is enough quantity to remove
	if (items[index][1] < quantity) {
		return false;
	}
	items[index][1] -= quantity;
	//if quantity becomes 0, set item id to -1
	if (items[index][1] == 0) {
		items[index][0] = -1;
	}
	return true;
};

//returns the item id at index, -1 if empty or out of bounds
int Inventory::ItemAtIndex(const int index) {
	//return nothing if out of bounds
	if (index < 0 || index >= maxItems) {
		return -1;
	}
	return items[index][0];
};

//returns the quantity at index, -1 if empty or out of bounds
int Inventory::QuantityAtIndex(const int index) {
	//return -1 if out of bounds
	if (index < 0 || index >= maxItems) {
		return -1;
	}
	return items[index][1];
};

//returns the first empty slot index, -1 if none
int Inventory::FirstEmptySlot() {
	for (int i = 0; i < maxItems; i++) {
		if (items[i][0] == -1) {
			return i;
		}
	}
	return -1;
}

//returns index of the item id, -1 if not found
int Inventory::FindItemSlot(const int itemId){
	for (int i = 0; i < maxItems; i++) {
		if (items[i][0] == itemId) {
			return i;
		}
	}
	return -1;
}
;