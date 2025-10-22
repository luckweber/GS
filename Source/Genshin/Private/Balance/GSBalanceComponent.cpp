// Fill out your copyright notice in the Description page of Project Settings.

#include "Balance/GSBalanceComponent.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

UGSBalanceComponent::UGSBalanceComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	BalanceUpdateTimer = 0.0f;
	bEnableBalanceSystem = true;
	bEnableAutoBalance = true;
	bEnableBalanceModifiers = true;
	bEnableBalanceEvents = true;
	BalanceUpdateRate = 1.0f;
	MinDamageMultiplier = 0.1f;
	MaxDamageMultiplier = 10.0f;
	MinCostMultiplier = 0.1f;
	MaxCostMultiplier = 10.0f;
	MinCooldownMultiplier = 0.1f;
	MaxCooldownMultiplier = 10.0f;
}

void UGSBalanceComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeBalanceSystem();
}

void UGSBalanceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableBalanceSystem)
	{
		UpdateBalance(DeltaTime);
		UpdateModifiers(DeltaTime);
		CheckModifierExpiration();
	}
}

void UGSBalanceComponent::InitializeBalanceSystem()
{
	// Initialize default balance data
	FGSBalanceData DamageBalance;
	DamageBalance.BalanceName = TEXT("Damage");
	DamageBalance.BalanceDescription = TEXT("Damage multiplier");
	DamageBalance.BalanceType = EGSBalanceType::Damage;
	DamageBalance.BalanceCategory = EGSBalanceCategory::Combat;
	DamageBalance.BalanceTag = FGameplayTag::RequestGameplayTag(TEXT("Balance.Damage"));
	DamageBalance.BaseValue = 1.0f;
	DamageBalance.MinValue = MinDamageMultiplier;
	DamageBalance.MaxValue = MaxDamageMultiplier;
	DamageBalance.CurrentValue = 1.0f;
	DamageBalance.Multiplier = 1.0f;
	DamageBalance.Additive = 0.0f;
	DamageBalance.bIsEnabled = true;
	DamageBalance.bIsLocked = false;
	DamageBalance.bIsHidden = false;
	BalanceData.Add(DamageBalance);

	FGSBalanceData CostBalance;
	CostBalance.BalanceName = TEXT("Cost");
	CostBalance.BalanceDescription = TEXT("Cost multiplier");
	CostBalance.BalanceType = EGSBalanceType::Cost;
	CostBalance.BalanceCategory = EGSBalanceCategory::Combat;
	CostBalance.BalanceTag = FGameplayTag::RequestGameplayTag(TEXT("Balance.Cost"));
	CostBalance.BaseValue = 1.0f;
	CostBalance.MinValue = MinCostMultiplier;
	CostBalance.MaxValue = MaxCostMultiplier;
	CostBalance.CurrentValue = 1.0f;
	CostBalance.Multiplier = 1.0f;
	CostBalance.Additive = 0.0f;
	CostBalance.bIsEnabled = true;
	CostBalance.bIsLocked = false;
	CostBalance.bIsHidden = false;
	BalanceData.Add(CostBalance);

	FGSBalanceData CooldownBalance;
	CooldownBalance.BalanceName = TEXT("Cooldown");
	CooldownBalance.BalanceDescription = TEXT("Cooldown multiplier");
	CooldownBalance.BalanceType = EGSBalanceType::Cooldown;
	CooldownBalance.BalanceCategory = EGSBalanceCategory::Combat;
	CooldownBalance.BalanceTag = FGameplayTag::RequestGameplayTag(TEXT("Balance.Cooldown"));
	CooldownBalance.BaseValue = 1.0f;
	CooldownBalance.MinValue = MinCooldownMultiplier;
	CooldownBalance.MaxValue = MaxCooldownMultiplier;
	CooldownBalance.CurrentValue = 1.0f;
	CooldownBalance.Multiplier = 1.0f;
	CooldownBalance.Additive = 0.0f;
	CooldownBalance.bIsEnabled = true;
	CooldownBalance.bIsLocked = false;
	CooldownBalance.bIsHidden = false;
	BalanceData.Add(CooldownBalance);

	UE_LOG(LogTemp, Warning, TEXT("Balance component initialized"));
}

void UGSBalanceComponent::UpdateBalance(float DeltaTime)
{
	BalanceUpdateTimer += DeltaTime;
	if (BalanceUpdateTimer >= BalanceUpdateRate)
	{
		BalanceUpdateTimer = 0.0f;
		// Update balance logic
	}
}

void UGSBalanceComponent::UpdateModifiers(float DeltaTime)
{
	// Update modifier durations
	for (FGSBalanceModifier& Modifier : ActiveModifiers)
	{
		if (!Modifier.bIsPermanent && Modifier.Duration > 0.0f)
		{
			Modifier.Duration -= DeltaTime;
			if (Modifier.Duration <= 0.0f)
			{
				// Modifier expired
				RemoveModifier(Modifier.ModifierName);
			}
		}
	}
}

void UGSBalanceComponent::CheckModifierExpiration()
{
	// Remove expired modifiers
	ActiveModifiers.RemoveAll([this](const FGSBalanceModifier& Modifier) {
		return !Modifier.bIsPermanent && Modifier.Duration <= 0.0f;
	});
}

bool UGSBalanceComponent::SetBalanceValue(const FString& BalanceName, float NewValue)
{
	if (!bEnableBalanceSystem)
	{
		return false;
	}

	// Find balance data
	for (FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			// Check if balance is locked
			if (Balance.bIsLocked)
			{
				return false;
			}

			// Clamp value to limits
			NewValue = FMath::Clamp(NewValue, Balance.MinValue, Balance.MaxValue);

			// Set new value
			Balance.CurrentValue = NewValue;
			CalculateBalanceValue(BalanceName);

			// Notify value changed
			NotifyBalanceValueChanged(BalanceName, NewValue);

			UE_LOG(LogTemp, Warning, TEXT("Balance value changed: %s = %f"), *BalanceName, NewValue);
			return true;
		}
	}

	return false;
}

bool UGSBalanceComponent::SetBalanceMultiplier(const FString& BalanceName, float NewMultiplier)
{
	if (!bEnableBalanceSystem)
	{
		return false;
	}

	// Find balance data
	for (FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			// Check if balance is locked
			if (Balance.bIsLocked)
			{
				return false;
			}

			// Set new multiplier
			Balance.Multiplier = NewMultiplier;
			CalculateBalanceValue(BalanceName);

			// Notify multiplier changed
			NotifyBalanceMultiplierChanged(BalanceName, NewMultiplier);

			UE_LOG(LogTemp, Warning, TEXT("Balance multiplier changed: %s = %f"), *BalanceName, NewMultiplier);
			return true;
		}
	}

	return false;
}

bool UGSBalanceComponent::SetBalanceAdditive(const FString& BalanceName, float NewAdditive)
{
	if (!bEnableBalanceSystem)
	{
		return false;
	}

	// Find balance data
	for (FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			// Check if balance is locked
			if (Balance.bIsLocked)
			{
				return false;
			}

			// Set new additive
			Balance.Additive = NewAdditive;
			CalculateBalanceValue(BalanceName);

			// Notify additive changed
			NotifyBalanceAdditiveChanged(BalanceName, NewAdditive);

			UE_LOG(LogTemp, Warning, TEXT("Balance additive changed: %s = %f"), *BalanceName, NewAdditive);
			return true;
		}
	}

	return false;
}

bool UGSBalanceComponent::ResetBalanceValue(const FString& BalanceName)
{
	if (!bEnableBalanceSystem)
	{
		return false;
	}

	// Find balance data
	for (FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			// Check if balance is locked
			if (Balance.bIsLocked)
			{
				return false;
			}

			// Reset to base value
			Balance.CurrentValue = Balance.BaseValue;
			Balance.Multiplier = 1.0f;
			Balance.Additive = 0.0f;

			// Notify balance reset
			NotifyBalanceReset(BalanceName);

			UE_LOG(LogTemp, Warning, TEXT("Balance reset: %s"), *BalanceName);
			return true;
		}
	}

	return false;
}

bool UGSBalanceComponent::ResetAllBalanceValues()
{
	if (!bEnableBalanceSystem)
	{
		return false;
	}

	// Reset all balance values
	for (FGSBalanceData& Balance : BalanceData)
	{
		if (!Balance.bIsLocked)
		{
			Balance.CurrentValue = Balance.BaseValue;
			Balance.Multiplier = 1.0f;
			Balance.Additive = 0.0f;
		}
	}

	// Remove all modifiers
	ActiveModifiers.Empty();

	UE_LOG(LogTemp, Warning, TEXT("All balance values reset"));
	return true;
}

float UGSBalanceComponent::GetBalanceValue(const FString& BalanceName) const
{
	for (const FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			return Balance.CurrentValue;
		}
	}
	return 0.0f;
}

float UGSBalanceComponent::GetBalanceMultiplier(const FString& BalanceName) const
{
	for (const FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			return Balance.Multiplier;
		}
	}
	return 1.0f;
}

float UGSBalanceComponent::GetBalanceAdditive(const FString& BalanceName) const
{
	for (const FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			return Balance.Additive;
		}
	}
	return 0.0f;
}

bool UGSBalanceComponent::IsBalanceEnabled(const FString& BalanceName) const
{
	for (const FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			return Balance.bIsEnabled;
		}
	}
	return false;
}

bool UGSBalanceComponent::IsBalanceLocked(const FString& BalanceName) const
{
	for (const FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			return Balance.bIsLocked;
		}
	}
	return false;
}

FGSBalanceData UGSBalanceComponent::GetBalanceData(const FString& BalanceName) const
{
	for (const FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			return Balance;
		}
	}
	return FGSBalanceData();
}

bool UGSBalanceComponent::ApplyModifier(const FGSBalanceModifier& Modifier)
{
	if (!bEnableBalanceSystem || !bEnableBalanceModifiers)
	{
		return false;
	}

	// Check if modifier already exists
	for (FGSBalanceModifier& ExistingModifier : ActiveModifiers)
	{
		if (ExistingModifier.ModifierName == Modifier.ModifierName)
		{
			// Update existing modifier
			ExistingModifier = Modifier;
			NotifyModifierApplied(Modifier.ModifierName);
			UE_LOG(LogTemp, Warning, TEXT("Modifier updated: %s"), *Modifier.ModifierName);
			return true;
		}
	}

	// Add new modifier
	ActiveModifiers.Add(Modifier);
	NotifyModifierApplied(Modifier.ModifierName);

	UE_LOG(LogTemp, Warning, TEXT("Modifier applied: %s"), *Modifier.ModifierName);
	return true;
}

bool UGSBalanceComponent::RemoveModifier(const FString& ModifierName)
{
	if (!bEnableBalanceSystem || !bEnableBalanceModifiers)
	{
		return false;
	}

	// Find and remove modifier
	for (int32 i = 0; i < ActiveModifiers.Num(); i++)
	{
		if (ActiveModifiers[i].ModifierName == ModifierName)
		{
			ActiveModifiers.RemoveAt(i);
			NotifyModifierRemoved(ModifierName);
			UE_LOG(LogTemp, Warning, TEXT("Modifier removed: %s"), *ModifierName);
			return true;
		}
	}

	return false;
}

bool UGSBalanceComponent::RemoveModifierByTag(const FGameplayTag& ModifierTag)
{
	if (!bEnableBalanceSystem || !bEnableBalanceModifiers)
	{
		return false;
	}

	// Find and remove modifier by tag
	for (int32 i = ActiveModifiers.Num() - 1; i >= 0; i--)
	{
		if (ActiveModifiers[i].ModifierTag == ModifierTag)
		{
			FString ModifierName = ActiveModifiers[i].ModifierName;
			ActiveModifiers.RemoveAt(i);
			NotifyModifierRemoved(ModifierName);
			UE_LOG(LogTemp, Warning, TEXT("Modifier removed by tag: %s"), *ModifierName);
		}
	}

	return true;
}

bool UGSBalanceComponent::RemoveAllModifiers()
{
	if (!bEnableBalanceSystem || !bEnableBalanceModifiers)
	{
		return false;
	}

	// Remove all modifiers
	for (const FGSBalanceModifier& Modifier : ActiveModifiers)
	{
		NotifyModifierRemoved(Modifier.ModifierName);
	}

	ActiveModifiers.Empty();
	UE_LOG(LogTemp, Warning, TEXT("All modifiers removed"));
	return true;
}

bool UGSBalanceComponent::HasModifier(const FString& ModifierName) const
{
	for (const FGSBalanceModifier& Modifier : ActiveModifiers)
	{
		if (Modifier.ModifierName == ModifierName)
		{
			return true;
		}
	}
	return false;
}

bool UGSBalanceComponent::HasModifierByTag(const FGameplayTag& ModifierTag) const
{
	for (const FGSBalanceModifier& Modifier : ActiveModifiers)
	{
		if (Modifier.ModifierTag == ModifierTag)
		{
			return true;
		}
	}
	return false;
}

void UGSBalanceComponent::AddBalanceData(const FGSBalanceData& NewBalanceData)
{
	// Check if balance data already exists
	for (int32 i = 0; i < BalanceData.Num(); i++)
	{
		if (BalanceData[i].BalanceName == NewBalanceData.BalanceName)
		{
			BalanceData[i] = NewBalanceData;
			return;
		}
	}

	// Add new balance data
	BalanceData.Add(NewBalanceData);
}

void UGSBalanceComponent::RemoveBalanceData(const FString& BalanceName)
{
	BalanceData.RemoveAll([BalanceName](const FGSBalanceData& Balance) {
		return Balance.BalanceName == BalanceName;
	});
}

void UGSBalanceComponent::UpdateBalanceData(const FString& BalanceName, const FGSBalanceData& NewBalanceData)
{
	for (int32 i = 0; i < BalanceData.Num(); i++)
	{
		if (BalanceData[i].BalanceName == BalanceName)
		{
			BalanceData[i] = NewBalanceData;
			return;
		}
	}
}

void UGSBalanceComponent::SetBalanceEnabled(bool bEnabled)
{
	bEnableBalanceSystem = bEnabled;
	if (!bEnabled)
	{
		ResetAllBalanceValues();
	}
}

void UGSBalanceComponent::SetAutoBalanceEnabled(bool bEnabled)
{
	bEnableAutoBalance = bEnabled;
}

void UGSBalanceComponent::SetBalanceModifiersEnabled(bool bEnabled)
{
	bEnableBalanceModifiers = bEnabled;
	if (!bEnabled)
	{
		RemoveAllModifiers();
	}
}

void UGSBalanceComponent::SetBalanceLimits(float MinDamage, float MaxDamage, float MinCost, float MaxCost, float MinCooldown, float MaxCooldown)
{
	MinDamageMultiplier = MinDamage;
	MaxDamageMultiplier = MaxDamage;
	MinCostMultiplier = MinCost;
	MaxCostMultiplier = MaxCost;
	MinCooldownMultiplier = MinCooldown;
	MaxCooldownMultiplier = MaxCooldown;

	// Update balance data limits
	for (FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceType == EGSBalanceType::Damage)
		{
			Balance.MinValue = MinDamage;
			Balance.MaxValue = MaxDamage;
		}
		else if (Balance.BalanceType == EGSBalanceType::Cost)
		{
			Balance.MinValue = MinCost;
			Balance.MaxValue = MaxCost;
		}
		else if (Balance.BalanceType == EGSBalanceType::Cooldown)
		{
			Balance.MinValue = MinCooldown;
			Balance.MaxValue = MaxCooldown;
		}
	}
}

void UGSBalanceComponent::CalculateBalanceValue(const FString& BalanceName)
{
	// Find balance data
	for (FGSBalanceData& Balance : BalanceData)
	{
		if (Balance.BalanceName == BalanceName)
		{
			// Calculate final value
			float FinalValue = (Balance.BaseValue * Balance.Multiplier) + Balance.Additive;

			// Apply modifiers
			for (const FGSBalanceModifier& Modifier : ActiveModifiers)
			{
				FinalValue = (FinalValue * Modifier.Multiplier) + Modifier.Additive;
			}

			// Clamp to limits
			FinalValue = FMath::Clamp(FinalValue, Balance.MinValue, Balance.MaxValue);

			// Update current value
			Balance.CurrentValue = FinalValue;
		}
	}
}

bool UGSBalanceComponent::ValidateBalance(const FGSBalanceData& InBalanceData) const
{
	// Check if balance is valid
	if (InBalanceData.BalanceName.IsEmpty())
	{
		return false;
	}

	// Check if balance is enabled
	if (!InBalanceData.bIsEnabled)
	{
		return false;
	}

	// Check if balance tag is valid
	if (InBalanceData.BalanceTag.IsValid())
	{
		// This would typically validate the balance tag
		// For now, assume always true
	}

	// Check if base value is valid
	if (InBalanceData.BaseValue <= 0.0f)
	{
		return false;
	}

	// Check if min/max values are valid
	if (InBalanceData.MinValue >= InBalanceData.MaxValue)
	{
		return false;
	}

	return true;
}

bool UGSBalanceComponent::CheckBalanceRequirements(const FGSBalanceData& InBalanceData) const
{
	// Check required tags
	if (!InBalanceData.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

void UGSBalanceComponent::NotifyBalanceValueChanged(const FString& BalanceName, float NewValue)
{
	OnBalanceValueChanged.Broadcast(BalanceName, NewValue);
}

void UGSBalanceComponent::NotifyBalanceMultiplierChanged(const FString& BalanceName, float NewMultiplier)
{
	OnBalanceMultiplierChanged.Broadcast(BalanceName, NewMultiplier);
}

void UGSBalanceComponent::NotifyBalanceAdditiveChanged(const FString& BalanceName, float NewAdditive)
{
	OnBalanceAdditiveChanged.Broadcast(BalanceName, NewAdditive);
}

void UGSBalanceComponent::NotifyModifierApplied(const FString& ModifierName)
{
	OnModifierApplied.Broadcast(ModifierName);
}

void UGSBalanceComponent::NotifyModifierRemoved(const FString& ModifierName)
{
	OnModifierRemoved.Broadcast(ModifierName);
}

void UGSBalanceComponent::NotifyBalanceReset(const FString& BalanceName)
{
	OnBalanceReset.Broadcast(BalanceName);
}
