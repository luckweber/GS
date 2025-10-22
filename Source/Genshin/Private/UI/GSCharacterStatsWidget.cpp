// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/GSCharacterStatsWidget.h"
#include "Character/GSPlayerCharacter.h"
#include "AttributeSet/UGSAttributeSet.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

UGSCharacterStatsWidget::UGSCharacterStatsWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	UpdateInterval = 0.1f;
	LastUpdateTime = 0.0f;
}

void UGSCharacterStatsWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UGSCharacterStatsWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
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

void UGSCharacterStatsWidget::InitializeWidget(AGSPlayerCharacter* Character)
{
	PlayerCharacter = Character;
	
	if (PlayerCharacter && PlayerCharacter->GetAbilitySystemComponent())
	{
		AttributeSet = const_cast<UUGSAttributeSet*>(PlayerCharacter->GetAbilitySystemComponent()->GetSet<UUGSAttributeSet>());
	}
	
	UpdateAllUI();
}

void UGSCharacterStatsWidget::UpdateHealthBar()
{
	if (HealthBar && AttributeSet)
	{
		float CurrentHealth = AttributeSet->GetHealth();
		float MaxHealth = AttributeSet->GetMaxHealth();
		float HealthPercentage = MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
		
		HealthBar->SetPercent(HealthPercentage);
	}
	
	if (HealthText && AttributeSet)
	{
		float CurrentHealth = AttributeSet->GetHealth();
		float MaxHealth = AttributeSet->GetMaxHealth();
		HealthText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), CurrentHealth, MaxHealth)));
	}
}

void UGSCharacterStatsWidget::UpdateStaminaBar()
{
	if (StaminaBar && AttributeSet)
	{
		float CurrentStamina = AttributeSet->GetStamina();
		float MaxStamina = AttributeSet->GetMaxStamina();
		float StaminaPercentage = MaxStamina > 0.0f ? CurrentStamina / MaxStamina : 0.0f;
		
		StaminaBar->SetPercent(StaminaPercentage);
	}
	
	if (StaminaText && AttributeSet)
	{
		float CurrentStamina = AttributeSet->GetStamina();
		float MaxStamina = AttributeSet->GetMaxStamina();
		StaminaText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), CurrentStamina, MaxStamina)));
	}
}

void UGSCharacterStatsWidget::UpdateEnergyBar()
{
	if (EnergyBar && AttributeSet)
	{
		float CurrentEnergy = AttributeSet->GetEnergy();
		float MaxEnergy = AttributeSet->GetMaxEnergy();
		float EnergyPercentage = MaxEnergy > 0.0f ? CurrentEnergy / MaxEnergy : 0.0f;
		
		EnergyBar->SetPercent(EnergyPercentage);
	}
	
	if (EnergyText && AttributeSet)
	{
		float CurrentEnergy = AttributeSet->GetEnergy();
		float MaxEnergy = AttributeSet->GetMaxEnergy();
		EnergyText->SetText(FText::FromString(FString::Printf(TEXT("%.0f / %.0f"), CurrentEnergy, MaxEnergy)));
	}
}

void UGSCharacterStatsWidget::UpdateLevelText()
{
	if (LevelText && AttributeSet)
	{
		float Level = AttributeSet->GetLevel();
		LevelText->SetText(FText::FromString(FString::Printf(TEXT("Level: %.0f"), Level)));
	}
}

void UGSCharacterStatsWidget::UpdateAdventureRankText()
{
	if (AdventureRankText && PlayerCharacter)
	{
		int32 AdventureRank = PlayerCharacter->GetAdventureRank();
		AdventureRankText->SetText(FText::FromString(FString::Printf(TEXT("AR: %d"), AdventureRank)));
	}
}

void UGSCharacterStatsWidget::UpdateResinText()
{
	if (ResinText && PlayerCharacter)
	{
		int32 Resin = PlayerCharacter->GetResin();
		int32 MaxResin = PlayerCharacter->GetMaxResin();
		ResinText->SetText(FText::FromString(FString::Printf(TEXT("Resin: %d / %d"), Resin, MaxResin)));
	}
}

void UGSCharacterStatsWidget::UpdateAllUI()
{
	UpdateHealthBar();
	UpdateStaminaBar();
	UpdateEnergyBar();
	UpdateLevelText();
	UpdateAdventureRankText();
	UpdateResinText();
}
