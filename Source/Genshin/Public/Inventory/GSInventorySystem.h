// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSInventorySystem.generated.h"

UENUM(BlueprintType)
enum class EGSItemType : uint8
{
	Weapon		UMETA(DisplayName = "Weapon"),
	Artifact	UMETA(DisplayName = "Artifact"),
	Material	UMETA(DisplayName = "Material"),
	Food		UMETA(DisplayName = "Food"),
	Potion		UMETA(DisplayName = "Potion"),
	Quest		UMETA(DisplayName = "Quest Item"),
	Other		UMETA(DisplayName = "Other")
};

UENUM(BlueprintType)
enum class EGSRarity : uint8
{
	Common		UMETA(DisplayName = "Common"),
	Uncommon	UMETA(DisplayName = "Uncommon"),
	Rare		UMETA(DisplayName = "Rare"),
	Epic		UMETA(DisplayName = "Epic"),
	Legendary	UMETA(DisplayName = "Legendary")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSItemData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemID = TEXT("Unknown");

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemName = TEXT("Unknown Item");

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemDescription = TEXT("A mysterious item");

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSItemType ItemType = EGSItemType::Other;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSRarity Rarity = EGSRarity::Common;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxStackSize = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsStackable = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UTexture2D* ItemIcon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UStaticMesh* ItemMesh;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSInventorySlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGSItemData ItemData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Quantity = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsEmpty = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 SlotIndex = -1;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSInventoryItemData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSInventoryItemData();

	// Item Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item Info")
	FGSItemData ItemData;
};

UCLASS()
class GENSHIN_API AGSInventorySystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSInventorySystem();

	// Maximum inventory size
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inventory")
	int32 MaxInventorySize = 100;

protected:
	virtual void BeginPlay() override;

	// Inventory slots
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	TArray<FGSInventorySlot> InventorySlots;

	// Currency
	UPROPERTY(BlueprintReadOnly, Category = "Currency")
	int32 Mora = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Currency")
	int32 Primogems = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Currency")
	int32 GenesisCrystals = 0;

public:	
	virtual void Tick(float DeltaTime) override;

	// Add item to inventory
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItem(const FGSItemData& ItemData, int32 Quantity = 1);

	// Remove item from inventory
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(const FString& ItemID, int32 Quantity = 1);

	// Get item quantity
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetItemQuantity(const FString& ItemID) const;

	// Check if item exists in inventory
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool HasItem(const FString& ItemID, int32 Quantity = 1) const;

	// Get inventory slot
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	FGSInventorySlot GetInventorySlot(int32 SlotIndex) const;

	// Set inventory slot
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool SetInventorySlot(int32 SlotIndex, const FGSInventorySlot& Slot);

	// Find empty slot
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 FindEmptySlot() const;

	// Find item slot
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 FindItemSlot(const FString& ItemID) const;

	// Get all items of type
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	TArray<FGSInventorySlot> GetItemsOfType(EGSItemType ItemType) const;

	// Get all items of rarity
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	TArray<FGSInventorySlot> GetItemsOfRarity(EGSRarity Rarity) const;

	// Sort inventory
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void SortInventory();

	// Clear inventory
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void ClearInventory();

	// Currency functions
	UFUNCTION(BlueprintCallable, Category = "Currency")
	void AddMora(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Currency")
	void AddPrimogems(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Currency")
	void AddGenesisCrystals(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Currency")
	bool SpendMora(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Currency")
	bool SpendPrimogems(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Currency")
	bool SpendGenesisCrystals(int32 Amount);

	// Getters
	UFUNCTION(BlueprintCallable, Category = "Currency")
	int32 GetMora() const { return Mora; }

	UFUNCTION(BlueprintCallable, Category = "Currency")
	int32 GetPrimogems() const { return Primogems; }

	UFUNCTION(BlueprintCallable, Category = "Currency")
	int32 GetGenesisCrystals() const { return GenesisCrystals; }

	// Inventory events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemAdded, const FGSItemData&, ItemData, int32, Quantity);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnItemRemoved, const FGSItemData&, ItemData, int32, Quantity);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnInventoryChanged, int32, SlotIndex);

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnItemAdded OnItemAdded;

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnItemRemoved OnItemRemoved;

	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;
};
