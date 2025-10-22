// Fill out your copyright notice in the Description page of Project Settings.

#include "Inventory/GSInventorySystem.h"
#include "Engine/World.h"

UGSInventoryItemData::UGSInventoryItemData()
{
	// Initialize default values
	ItemData.ItemID = TEXT("Unknown");
	ItemData.ItemName = TEXT("Unknown Item");
	ItemData.ItemDescription = TEXT("A mysterious item");
	ItemData.ItemType = EGSItemType::Other;
	ItemData.Rarity = EGSRarity::Common;
}

AGSInventorySystem::AGSInventorySystem()
{
	PrimaryActorTick.bCanEverTick = true;
	MaxInventorySize = 100;
	Mora = 0;
	Primogems = 0;
	GenesisCrystals = 0;
}

void AGSInventorySystem::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize inventory slots
	InventorySlots.SetNum(MaxInventorySize);
	for (int32 i = 0; i < MaxInventorySize; i++)
	{
		InventorySlots[i].SlotIndex = i;
		InventorySlots[i].bIsEmpty = true;
		InventorySlots[i].Quantity = 0;
	}
}

void AGSInventorySystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSInventorySystem::AddItem(const FGSItemData& ItemData, int32 Quantity)
{
	if (Quantity <= 0)
	{
		return false;
	}

	// Check if item is stackable
	if (ItemData.bIsStackable)
	{
		// Find existing stack
		int32 ExistingSlotIndex = FindItemSlot(ItemData.ItemID);
		if (ExistingSlotIndex != -1)
		{
			FGSInventorySlot& ExistingSlot = InventorySlots[ExistingSlotIndex];
			int32 AvailableSpace = ExistingSlot.ItemData.MaxStackSize - ExistingSlot.Quantity;
			int32 AmountToAdd = FMath::Min(Quantity, AvailableSpace);
			
			ExistingSlot.Quantity += AmountToAdd;
			Quantity -= AmountToAdd;
			
			// Broadcast item added event
			OnItemAdded.Broadcast(ItemData, AmountToAdd);
			OnInventoryChanged.Broadcast(ExistingSlotIndex);
			
			// If we've added all items, return true
			if (Quantity <= 0)
			{
				return true;
			}
		}
	}

	// Find empty slots for remaining items
	while (Quantity > 0)
	{
		int32 EmptySlotIndex = FindEmptySlot();
		if (EmptySlotIndex == -1)
		{
			// Inventory is full
			return false;
		}

		FGSInventorySlot& NewSlot = InventorySlots[EmptySlotIndex];
		NewSlot.ItemData = ItemData;
		NewSlot.bIsEmpty = false;
		NewSlot.Quantity = FMath::Min(Quantity, ItemData.MaxStackSize);
		Quantity -= NewSlot.Quantity;

		// Broadcast item added event
		OnItemAdded.Broadcast(ItemData, NewSlot.Quantity);
		OnInventoryChanged.Broadcast(EmptySlotIndex);
	}

	return true;
}

bool AGSInventorySystem::RemoveItem(const FString& ItemID, int32 Quantity)
{
	if (Quantity <= 0)
	{
		return false;
	}

	int32 RemainingQuantity = Quantity;
	TArray<int32> SlotsToRemove;

	// Find all slots with this item
	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		if (!InventorySlots[i].bIsEmpty && InventorySlots[i].ItemData.ItemID == ItemID)
		{
			FGSInventorySlot& Slot = InventorySlots[i];
			int32 AmountToRemove = FMath::Min(RemainingQuantity, Slot.Quantity);
			
			Slot.Quantity -= AmountToRemove;
			RemainingQuantity -= AmountToRemove;

			// Broadcast item removed event
			OnItemRemoved.Broadcast(Slot.ItemData, AmountToRemove);
			OnInventoryChanged.Broadcast(i);

			// If slot is now empty, mark it for removal
			if (Slot.Quantity <= 0)
			{
				SlotsToRemove.Add(i);
			}

			// If we've removed all items, break
			if (RemainingQuantity <= 0)
			{
				break;
			}
		}
	}

	// Clear empty slots
	for (int32 SlotIndex : SlotsToRemove)
	{
		InventorySlots[SlotIndex].bIsEmpty = true;
		InventorySlots[SlotIndex].Quantity = 0;
		InventorySlots[SlotIndex].ItemData = FGSItemData();
	}

	return RemainingQuantity <= 0;
}

int32 AGSInventorySystem::GetItemQuantity(const FString& ItemID) const
{
	int32 TotalQuantity = 0;
	for (const FGSInventorySlot& Slot : InventorySlots)
	{
		if (!Slot.bIsEmpty && Slot.ItemData.ItemID == ItemID)
		{
			TotalQuantity += Slot.Quantity;
		}
	}
	return TotalQuantity;
}

bool AGSInventorySystem::HasItem(const FString& ItemID, int32 Quantity) const
{
	return GetItemQuantity(ItemID) >= Quantity;
}

FGSInventorySlot AGSInventorySystem::GetInventorySlot(int32 SlotIndex) const
{
	if (SlotIndex >= 0 && SlotIndex < InventorySlots.Num())
	{
		return InventorySlots[SlotIndex];
	}
	return FGSInventorySlot();
}

bool AGSInventorySystem::SetInventorySlot(int32 SlotIndex, const FGSInventorySlot& Slot)
{
	if (SlotIndex >= 0 && SlotIndex < InventorySlots.Num())
	{
		InventorySlots[SlotIndex] = Slot;
		InventorySlots[SlotIndex].SlotIndex = SlotIndex;
		OnInventoryChanged.Broadcast(SlotIndex);
		return true;
	}
	return false;
}

int32 AGSInventorySystem::FindEmptySlot() const
{
	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		if (InventorySlots[i].bIsEmpty)
		{
			return i;
		}
	}
	return -1;
}

int32 AGSInventorySystem::FindItemSlot(const FString& ItemID) const
{
	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		if (!InventorySlots[i].bIsEmpty && InventorySlots[i].ItemData.ItemID == ItemID)
		{
			return i;
		}
	}
	return -1;
}

TArray<FGSInventorySlot> AGSInventorySystem::GetItemsOfType(EGSItemType ItemType) const
{
	TArray<FGSInventorySlot> ItemsOfType;
	for (const FGSInventorySlot& Slot : InventorySlots)
	{
		if (!Slot.bIsEmpty && Slot.ItemData.ItemType == ItemType)
		{
			ItemsOfType.Add(Slot);
		}
	}
	return ItemsOfType;
}

TArray<FGSInventorySlot> AGSInventorySystem::GetItemsOfRarity(EGSRarity Rarity) const
{
	TArray<FGSInventorySlot> ItemsOfRarity;
	for (const FGSInventorySlot& Slot : InventorySlots)
	{
		if (!Slot.bIsEmpty && Slot.ItemData.Rarity == Rarity)
		{
			ItemsOfRarity.Add(Slot);
		}
	}
	return ItemsOfRarity;
}

void AGSInventorySystem::SortInventory()
{
	// Simple sorting by item type and rarity
	InventorySlots.Sort([](const FGSInventorySlot& A, const FGSInventorySlot& B) {
		if (A.bIsEmpty && !B.bIsEmpty) return false;
		if (!A.bIsEmpty && B.bIsEmpty) return true;
		if (A.bIsEmpty && B.bIsEmpty) return false;
		
		if (A.ItemData.ItemType != B.ItemData.ItemType)
		{
			return A.ItemData.ItemType < B.ItemData.ItemType;
		}
		
		return A.ItemData.Rarity > B.ItemData.Rarity;
	});

	// Update slot indices
	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		InventorySlots[i].SlotIndex = i;
		OnInventoryChanged.Broadcast(i);
	}
}

void AGSInventorySystem::ClearInventory()
{
	for (int32 i = 0; i < InventorySlots.Num(); i++)
	{
		InventorySlots[i].bIsEmpty = true;
		InventorySlots[i].Quantity = 0;
		InventorySlots[i].ItemData = FGSItemData();
		OnInventoryChanged.Broadcast(i);
	}
}

void AGSInventorySystem::AddMora(int32 Amount)
{
	Mora += Amount;
}

void AGSInventorySystem::AddPrimogems(int32 Amount)
{
	Primogems += Amount;
}

void AGSInventorySystem::AddGenesisCrystals(int32 Amount)
{
	GenesisCrystals += Amount;
}

bool AGSInventorySystem::SpendMora(int32 Amount)
{
	if (Mora >= Amount)
	{
		Mora -= Amount;
		return true;
	}
	return false;
}

bool AGSInventorySystem::SpendPrimogems(int32 Amount)
{
	if (Primogems >= Amount)
	{
		Primogems -= Amount;
		return true;
	}
	return false;
}

bool AGSInventorySystem::SpendGenesisCrystals(int32 Amount)
{
	if (GenesisCrystals >= Amount)
	{
		GenesisCrystals -= Amount;
		return true;
	}
	return false;
}
