// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Inventory/GSInventorySystem.h"
#include "GSInventoryWidget.generated.h"

class AGSPlayerCharacter;

UCLASS()
class GENSHIN_API UGSInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UGSInventoryWidget(const FObjectInitializer& ObjectInitializer);

	// Character reference
	UPROPERTY(BlueprintReadOnly, Category = "Character")
	AGSPlayerCharacter* PlayerCharacter;

	// Inventory system reference
	UPROPERTY(BlueprintReadOnly, Category = "Inventory")
	AGSInventorySystem* InventorySystem;

	// Inventory grid
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UUniformGridPanel* InventoryGrid;

	// Currency text
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* MoraText;

	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* PrimogemsText;

	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* GenesisCrystalsText;

	// Initialize widget
	UFUNCTION(BlueprintCallable, Category = "UI")
	void InitializeWidget(AGSPlayerCharacter* Character);

	// Update inventory grid
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateInventoryGrid();

	// Update currency text
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateCurrencyText();

	// Update all UI elements
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateAllUI();

	// Create inventory slot widget
	UFUNCTION(BlueprintCallable, Category = "UI")
	class UUserWidget* CreateInventorySlotWidget(int32 SlotIndex, const FGSInventorySlot& InventorySlot);

	// On inventory slot clicked
	UFUNCTION(BlueprintCallable, Category = "UI")
	void OnInventorySlotClicked(int32 SlotIndex);

	// On inventory slot hovered
	UFUNCTION(BlueprintCallable, Category = "UI")
	void OnInventorySlotHovered(int32 SlotIndex);

	// On inventory slot unhovered
	UFUNCTION(BlueprintCallable, Category = "UI")
	void OnInventorySlotUnhovered(int32 SlotIndex);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// Update UI periodically
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	float UpdateInterval = 0.5f;

	UPROPERTY(BlueprintReadOnly, Category = "UI")
	float LastUpdateTime = 0.0f;

	// Inventory slot widgets
	UPROPERTY(BlueprintReadOnly, Category = "UI")
	TArray<class UUserWidget*> InventorySlotWidgets;
};
