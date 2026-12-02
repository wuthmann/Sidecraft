#include "headers/Inventory.h"

//ITEM IDs not stored in Block.h
//-1 is nothing
//20 is pickaxe

//default constructor, sets size of inventory ensuring maxsize is not negative and initializes all slots to empty
Inventory::Inventory(int maxItems_)
	: maxItems(maxItems_ > 0 ? maxItems_ : 0),items(maxItems)
{}

//adds the quantity of an item at index, true if successful, false if not
bool Inventory::AddItem(const int itemId, const int quantity, const int index) {
	//check if index, id, and quantity are valid
	if (index < 0 || index >= maxItems || itemId < 0 || quantity <= 0) {
		return false;
	}

	InventorySlot& slot = items[index];

	//check if the slot is empty or has the same item, if not return false
	if (slot.itemId != -1 && slot.itemId != itemId) {
		return false;
	}
	slot.itemId = itemId;
	slot.quantity += quantity;
	return true;
};

//removes the quantity at index, true if successful, false if not
bool Inventory::RemoveItem(const int quantity, const int index) {
	//check if index and quantity are valid
	if (index < 0 || index >= maxItems || quantity <= 0) {
		return false;
	}

	InventorySlot& slot = items[index];

	//check if there is enough quantity to remove and the slot is not empty
	if (slot.itemId == -1 || slot.quantity < quantity) {
		return false;
	}
	slot.quantity -= quantity;
	//if quantity becomes 0, set item id to -1
	if (slot.quantity == 0) {
		slot.itemId = -1;
	}
	return true;
};

//returns the item id at index, -1 if empty or out of bounds
int Inventory::ItemAtIndex(int index) const{
	//return nothing if out of bounds
	if (index < 0 || index >= maxItems) {
		return -1;
	}
	return items[index].itemId;
};

//returns the quantity at index, -1 if empty or out of bounds
int Inventory::QuantityAtIndex(int index) const{
	//return -1 if out of bounds
	if (index < 0 || index >= maxItems) {
		return -1;
	}
	return items[index].quantity;
};

//returns the first empty slot index, -1 if none
int Inventory::FirstEmptySlot() const{
	for (int i = 0; i < maxItems; i++) {
		if (items[i].itemId == -1) {
			return i;
		}
	}
	return -1;
}

//returns index of the item id, -1 if not found
int Inventory::FindItemSlot(int itemId) const{
	for (int i = 0; i < maxItems; i++) {
		if (items[i].itemId == itemId) {
			return i;
		}
	}

	return -1;
}

int Inventory::GetSlotCount() const {
	return maxItems;
}

//used to avoid problems during load
void Inventory::Clear() {
	for (InventorySlot& slot : items) {
		slot.itemId = -1;
		slot.quantity = 0;
	}
}