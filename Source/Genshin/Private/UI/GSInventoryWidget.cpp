// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/GSInventoryWidget.h"
#include "Character/GSPlayerCharacter.h"
#include "Inventory/GSInventorySystem.h"
#include "Components/UniformGridPanel.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

UGSInventoryWidget::UGSInventoryWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	UpdateInterval = 0.5f;
	LastUpdateTime = 0.0f;
}

void UGSInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UGSInventoryWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// Update UI periodically
	LastUpdateTime += InDeltaTime;
	if (LastUpdateTime >= UpdateInterval)
	{
		UpdateAllUI();
		LastUpdateTime = 0.0f;
	}
}

void UGSInventoryWidget::InitializeWidget(AGSPlayerCharacter* Character)
{
	PlayerCharacter = Character;
	
	if (PlayerCharacter)
	{
		InventorySystem = PlayerCharacter->GetInventorySystem();
	}
	
	UpdateAllUI();
}

void UGSInventoryWidget::UpdateInventoryGrid()
{
	if (!InventoryGrid || !InventorySystem)
	{
		return;
	}

	// Clear existing widgets
	InventoryGrid->ClearChildren();
	InventorySlotWidgets.Empty();

	// Create inventory slot widgets
	for (int32 i = 0; i < InventorySystem->MaxInventorySize; i++)
	{
		FGSInventorySlot InventorySlot = InventorySystem->GetInventorySlot(i);
		UUserWidget* SlotWidget = CreateInventorySlotWidget(i, InventorySlot);
		
		if (SlotWidget)
		{
			InventoryGrid->AddChildToUniformGrid(SlotWidget, i / 10, i % 10); // 10 columns
			InventorySlotWidgets.Add(SlotWidget);
		}
	}
}

void UGSInventoryWidget::UpdateCurrencyText()
{
	if (MoraText && InventorySystem)
	{
		int32 Mora = InventorySystem->GetMora();
		MoraText->SetText(FText::FromString(FString::Printf(TEXT("Mora: %d"), Mora)));
	}
	
	if (PrimogemsText && InventorySystem)
	{
		int32 Primogems = InventorySystem->GetPrimogems();
		PrimogemsText->SetText(FText::FromString(FString::Printf(TEXT("Primogems: %d"), Primogems)));
	}
	
	if (GenesisCrystalsText && InventorySystem)
	{
		int32 GenesisCrystals = InventorySystem->GetGenesisCrystals();
		GenesisCrystalsText->SetText(FText::FromString(FString::Printf(TEXT("Genesis Crystals: %d"), GenesisCrystals)));
	}
}

void UGSInventoryWidget::UpdateAllUI()
{
	UpdateInventoryGrid();
	UpdateCurrencyText();
}

UUserWidget* UGSInventoryWidget::CreateInventorySlotWidget(int32 SlotIndex, const FGSInventorySlot& InventorySlot)
{
	// This would typically create a custom inventory slot widget
	// For now, we'll just return nullptr as this would be implemented in Blueprint
	return nullptr;
}

void UGSInventoryWidget::OnInventorySlotClicked(int32 SlotIndex)
{
	if (!InventorySystem)
	{
		return;
	}

	FGSInventorySlot InventorySlot = InventorySystem->GetInventorySlot(SlotIndex);
	if (!InventorySlot.bIsEmpty)
	{
		UE_LOG(LogTemp, Warning, TEXT("Clicked inventory slot %d with item: %s"), SlotIndex, *InventorySlot.ItemData.ItemName);
	}
}

void UGSInventoryWidget::OnInventorySlotHovered(int32 SlotIndex)
{
	if (!InventorySystem)
	{
		return;
	}

	FGSInventorySlot InventorySlot = InventorySystem->GetInventorySlot(SlotIndex);
	if (!InventorySlot.bIsEmpty)
	{
		UE_LOG(LogTemp, Warning, TEXT("Hovered inventory slot %d with item: %s"), SlotIndex, *InventorySlot.ItemData.ItemName);
	}
}

void UGSInventoryWidget::OnInventorySlotUnhovered(int32 SlotIndex)
{
	// Handle unhovered event
	UE_LOG(LogTemp, Warning, TEXT("Unhovered inventory slot %d"), SlotIndex);
}
