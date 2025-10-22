// Fill out your copyright notice in the Description page of Project Settings.

#include "Effects/GSEffectComponent.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

UGSEffectComponent::UGSEffectComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	bEnableEffectSystem = true;
	bEnableEffectStacking = true;
	bEnableEffectRefresh = true;
	bEnableEffectRemoval = true;
	bEnableEffectVisuals = true;
	EffectTickRate = 0.1f;
	EffectTickTimer = 0.0f;
}

void UGSEffectComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeEffectSystem();
}

void UGSEffectComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableEffectSystem)
	{
		UpdateEffects(DeltaTime);
		TickPeriodicEffects(DeltaTime);
		CheckEffectExpiration();
	}
}

void UGSEffectComponent::InitializeEffectSystem()
{
	// Initialize default effects
	FGSEffectData BurnEffect;
	BurnEffect.EffectName = TEXT("Burn");
	BurnEffect.EffectDescription = TEXT("Fire damage over time");
	BurnEffect.EffectType = EGSEffectType::Damage;
	BurnEffect.EffectDuration = EGSEffectDuration::Periodic;
	BurnEffect.EffectTag = FGameplayTag::RequestGameplayTag(TEXT("Effect.Burn"));
	BurnEffect.ElementTag = FGameplayTag::RequestGameplayTag(TEXT("Element.Pyro"));
	BurnEffect.EffectValue = 10.0f;
	BurnEffect.EffectDuration_Time = 5.0f;
	BurnEffect.EffectPeriod = 1.0f;
	BurnEffect.MaxStacks = 5;
	BurnEffect.bCanStack = true;
	BurnEffect.bCanRefresh = true;
	BurnEffect.bCanRemove = true;
	BurnEffect.bIsVisible = true;

	FGSEffectData HealEffect;
	HealEffect.EffectName = TEXT("Regeneration");
	HealEffect.EffectDescription = TEXT("Health regeneration over time");
	HealEffect.EffectType = EGSEffectType::Healing;
	HealEffect.EffectDuration = EGSEffectDuration::Periodic;
	HealEffect.EffectTag = FGameplayTag::RequestGameplayTag(TEXT("Effect.Regeneration"));
	HealEffect.ElementTag = FGameplayTag::RequestGameplayTag(TEXT("Element.Arcane"));
	HealEffect.EffectValue = 5.0f;
	HealEffect.EffectDuration_Time = 10.0f;
	HealEffect.EffectPeriod = 1.0f;
	HealEffect.MaxStacks = 3;
	HealEffect.bCanStack = true;
	HealEffect.bCanRefresh = true;
	HealEffect.bCanRemove = true;
	HealEffect.bIsVisible = true;

	UE_LOG(LogTemp, Warning, TEXT("Effect component initialized"));
}

void UGSEffectComponent::UpdateEffects(float DeltaTime)
{
	EffectTickTimer += DeltaTime;
	if (EffectTickTimer >= EffectTickRate)
	{
		EffectTickTimer = 0.0f;
		// Update all active effects
		for (FGSActiveEffect& Effect : ActiveEffects)
		{
			if (Effect.bIsActive)
			{
				// Update duration
				if (Effect.EffectData.EffectDuration == EGSEffectDuration::Duration)
				{
					Effect.RemainingDuration -= EffectTickRate;
					if (Effect.RemainingDuration <= 0.0f)
					{
						Effect.bIsActive = false;
						OnEffectExpired.Broadcast(Effect.EffectData.EffectName);
					}
				}
			}
		}
	}
}

void UGSEffectComponent::TickPeriodicEffects(float DeltaTime)
{
	for (FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.bIsActive && Effect.EffectData.EffectDuration == EGSEffectDuration::Periodic)
		{
			Effect.LastTickTime += DeltaTime;
			if (Effect.LastTickTime >= Effect.EffectData.EffectPeriod)
			{
				ExecuteEffectTick(Effect);
				Effect.LastTickTime = 0.0f;
			}
		}
	}
}

void UGSEffectComponent::CheckEffectExpiration()
{
	// Remove expired effects
	ActiveEffects.RemoveAll([this](const FGSActiveEffect& Effect) {
		if (!Effect.bIsActive)
		{
			OnEffectRemoved.Broadcast(Effect.EffectData.EffectName);
			return true;
		}
		return false;
	});
}

void UGSEffectComponent::ExecuteEffectTick(const FGSActiveEffect& Effect)
{
	// Execute effect logic based on type
	switch (Effect.EffectData.EffectType)
	{
	case EGSEffectType::Damage:
		// Apply damage
		UE_LOG(LogTemp, Warning, TEXT("Effect tick: %s - Damage: %f"), *Effect.EffectData.EffectName, Effect.EffectData.EffectValue);
		break;
	case EGSEffectType::Healing:
		// Apply healing
		UE_LOG(LogTemp, Warning, TEXT("Effect tick: %s - Healing: %f"), *Effect.EffectData.EffectName, Effect.EffectData.EffectValue);
		break;
	case EGSEffectType::Buff:
		// Apply buff
		UE_LOG(LogTemp, Warning, TEXT("Effect tick: %s - Buff: %f"), *Effect.EffectData.EffectName, Effect.EffectData.EffectValue);
		break;
	case EGSEffectType::Debuff:
		// Apply debuff
		UE_LOG(LogTemp, Warning, TEXT("Effect tick: %s - Debuff: %f"), *Effect.EffectData.EffectName, Effect.EffectData.EffectValue);
		break;
	default:
		break;
	}

	// Broadcast effect tick
	OnEffectTicked.Broadcast(Effect.EffectData.EffectName, Effect.EffectData.EffectValue);
}

bool UGSEffectComponent::ApplyEffect(const FGSEffectData& EffectData)
{
	if (!bEnableEffectSystem)
	{
		return false;
	}

	// Validate effect
	if (!ValidateEffect(EffectData))
	{
		return false;
	}

	// Check requirements
	if (!CheckEffectRequirements(EffectData))
	{
		return false;
	}

	// Check if effect already exists
	for (FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectName == EffectData.EffectName)
		{
			// Check if can stack
			if (CanStackEffect(EffectData))
			{
				// Add stacks
				ApplyEffectStacks(Effect, 1);
				OnEffectStacksChanged.Broadcast(EffectData.EffectName, Effect.CurrentStacks);
				return true;
			}
			else if (EffectData.bCanRefresh)
			{
				// Refresh effect
				RefreshEffectDuration(Effect);
				OnEffectRefreshed.Broadcast(EffectData.EffectName);
				return true;
			}
			else
			{
				// Effect already exists and cannot stack or refresh
				return false;
			}
		}
	}

	// Create new effect
	FGSActiveEffect NewEffect;
	NewEffect.EffectData = EffectData;
	NewEffect.RemainingDuration = EffectData.EffectDuration_Time;
	NewEffect.CurrentStacks = 1;
	NewEffect.LastTickTime = 0.0f;
	NewEffect.bIsActive = true;
	NewEffect.StartTime = FDateTime::Now();
	NewEffect.EndTime = FDateTime::Now() + FTimespan::FromSeconds(EffectData.EffectDuration_Time);

	ActiveEffects.Add(NewEffect);
	OnEffectApplied.Broadcast(EffectData.EffectName);

	UE_LOG(LogTemp, Warning, TEXT("Effect applied: %s"), *EffectData.EffectName);
	return true;
}

bool UGSEffectComponent::ApplyEffectByName(const FString& EffectName)
{
	// Find effect data by name
	FGSEffectData EffectData = GetEffectData(EffectName);
	if (EffectData.EffectName.IsEmpty())
	{
		return false;
	}

	return ApplyEffect(EffectData);
}

bool UGSEffectComponent::ApplyEffectByTag(const FGameplayTag& EffectTag)
{
	// Find effect data by tag
	for (const FGSEffectData& EffectData : GetAllEffectData())
	{
		if (EffectData.EffectTag == EffectTag)
		{
			return ApplyEffect(EffectData);
		}
	}
	return false;
}

bool UGSEffectComponent::RemoveEffect(const FString& EffectName)
{
	if (!bEnableEffectSystem || !bEnableEffectRemoval)
	{
		return false;
	}

	// Find and remove effect
	for (int32 i = 0; i < ActiveEffects.Num(); i++)
	{
		if (ActiveEffects[i].EffectData.EffectName == EffectName)
		{
			ActiveEffects.RemoveAt(i);
			OnEffectRemoved.Broadcast(EffectName);
			UE_LOG(LogTemp, Warning, TEXT("Effect removed: %s"), *EffectName);
			return true;
		}
	}

	return false;
}

bool UGSEffectComponent::RemoveEffectByTag(const FGameplayTag& EffectTag)
{
	// Find and remove effect by tag
	for (int32 i = 0; i < ActiveEffects.Num(); i++)
	{
		if (ActiveEffects[i].EffectData.EffectTag == EffectTag)
		{
			FString EffectName = ActiveEffects[i].EffectData.EffectName;
			ActiveEffects.RemoveAt(i);
			OnEffectRemoved.Broadcast(EffectName);
			UE_LOG(LogTemp, Warning, TEXT("Effect removed by tag: %s"), *EffectName);
			return true;
		}
	}

	return false;
}

bool UGSEffectComponent::RemoveAllEffects()
{
	if (!bEnableEffectSystem || !bEnableEffectRemoval)
	{
		return false;
	}

	// Remove all effects
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		OnEffectRemoved.Broadcast(Effect.EffectData.EffectName);
	}

	ActiveEffects.Empty();
	UE_LOG(LogTemp, Warning, TEXT("All effects removed"));
	return true;
}

bool UGSEffectComponent::RemoveEffectsByType(EGSEffectType EffectType)
{
	if (!bEnableEffectSystem || !bEnableEffectRemoval)
	{
		return false;
	}

	// Remove effects by type
	for (int32 i = ActiveEffects.Num() - 1; i >= 0; i--)
	{
		if (ActiveEffects[i].EffectData.EffectType == EffectType)
		{
			FString EffectName = ActiveEffects[i].EffectData.EffectName;
			ActiveEffects.RemoveAt(i);
			OnEffectRemoved.Broadcast(EffectName);
		}
	}

	return true;
}

bool UGSEffectComponent::RemoveEffectsByElement(const FGameplayTag& ElementTag)
{
	if (!bEnableEffectSystem || !bEnableEffectRemoval)
	{
		return false;
	}

	// Remove effects by element
	for (int32 i = ActiveEffects.Num() - 1; i >= 0; i--)
	{
		if (ActiveEffects[i].EffectData.ElementTag == ElementTag)
		{
			FString EffectName = ActiveEffects[i].EffectData.EffectName;
			ActiveEffects.RemoveAt(i);
			OnEffectRemoved.Broadcast(EffectName);
		}
	}

	return true;
}

bool UGSEffectComponent::HasEffect(const FString& EffectName) const
{
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectName == EffectName && Effect.bIsActive)
		{
			return true;
		}
	}
	return false;
}

bool UGSEffectComponent::HasEffectByTag(const FGameplayTag& EffectTag) const
{
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectTag == EffectTag && Effect.bIsActive)
		{
			return true;
		}
	}
	return false;
}

bool UGSEffectComponent::HasEffectByType(EGSEffectType EffectType) const
{
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectType == EffectType && Effect.bIsActive)
		{
			return true;
		}
	}
	return false;
}

bool UGSEffectComponent::HasEffectByElement(const FGameplayTag& ElementTag) const
{
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.ElementTag == ElementTag && Effect.bIsActive)
		{
			return true;
		}
	}
	return false;
}

FGSActiveEffect UGSEffectComponent::GetEffect(const FString& EffectName) const
{
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectName == EffectName)
		{
			return Effect;
		}
	}
	return FGSActiveEffect();
}

FGSActiveEffect UGSEffectComponent::GetEffectByTag(const FGameplayTag& EffectTag) const
{
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectTag == EffectTag)
		{
			return Effect;
		}
	}
	return FGSActiveEffect();
}

TArray<FGSActiveEffect> UGSEffectComponent::GetEffectsByType(EGSEffectType EffectType) const
{
	TArray<FGSActiveEffect> FoundEffects;
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectType == EffectType && Effect.bIsActive)
		{
			FoundEffects.Add(Effect);
		}
	}
	return FoundEffects;
}

TArray<FGSActiveEffect> UGSEffectComponent::GetEffectsByElement(const FGameplayTag& ElementTag) const
{
	TArray<FGSActiveEffect> FoundEffects;
	for (const FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.ElementTag == ElementTag && Effect.bIsActive)
		{
			FoundEffects.Add(Effect);
		}
	}
	return FoundEffects;
}

int32 UGSEffectComponent::GetEffectStacks(const FString& EffectName) const
{
	FGSActiveEffect Effect = GetEffect(EffectName);
	return Effect.bIsActive ? Effect.CurrentStacks : 0;
}

float UGSEffectComponent::GetEffectRemainingDuration(const FString& EffectName) const
{
	FGSActiveEffect Effect = GetEffect(EffectName);
	return Effect.bIsActive ? Effect.RemainingDuration : 0.0f;
}

bool UGSEffectComponent::RefreshEffect(const FString& EffectName)
{
	if (!bEnableEffectSystem || !bEnableEffectRefresh)
	{
		return false;
	}

	// Find effect
	for (FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectName == EffectName && Effect.bIsActive)
		{
			RefreshEffectDuration(Effect);
			OnEffectRefreshed.Broadcast(EffectName);
			UE_LOG(LogTemp, Warning, TEXT("Effect refreshed: %s"), *EffectName);
			return true;
		}
	}

	return false;
}

bool UGSEffectComponent::ExtendEffect(const FString& EffectName, float AdditionalDuration)
{
	if (!bEnableEffectSystem)
	{
		return false;
	}

	// Find effect
	for (FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectName == EffectName && Effect.bIsActive)
		{
			ExtendEffectDuration(Effect, AdditionalDuration);
			UE_LOG(LogTemp, Warning, TEXT("Effect extended: %s by %f seconds"), *EffectName, AdditionalDuration);
			return true;
		}
	}

	return false;
}

bool UGSEffectComponent::AddEffectStacks(const FString& EffectName, int32 Stacks)
{
	if (!bEnableEffectSystem || !bEnableEffectStacking)
	{
		return false;
	}

	// Find effect
	for (FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectName == EffectName && Effect.bIsActive)
		{
			ApplyEffectStacks(Effect, Stacks);
			OnEffectStacksChanged.Broadcast(EffectName, Effect.CurrentStacks);
			UE_LOG(LogTemp, Warning, TEXT("Effect stacks added: %s +%d"), *EffectName, Stacks);
			return true;
		}
	}

	return false;
}

bool UGSEffectComponent::RemoveEffectStacks(const FString& EffectName, int32 Stacks)
{
	if (!bEnableEffectSystem || !bEnableEffectStacking)
	{
		return false;
	}

	// Find effect
	for (FGSActiveEffect& Effect : ActiveEffects)
	{
		if (Effect.EffectData.EffectName == EffectName && Effect.bIsActive)
		{
			RemoveEffectStacks(Effect, Stacks);
			OnEffectStacksChanged.Broadcast(EffectName, Effect.CurrentStacks);
			UE_LOG(LogTemp, Warning, TEXT("Effect stacks removed: %s -%d"), *EffectName, Stacks);
			return true;
		}
	}

	return false;
}

void UGSEffectComponent::AddEffectData(const FGSEffectData& NewEffectData)
{
	// This would typically add to a data table or configuration
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Effect data added: %s"), *NewEffectData.EffectName);
}

void UGSEffectComponent::RemoveEffectData(const FString& EffectName)
{
	// This would typically remove from a data table or configuration
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Effect data removed: %s"), *EffectName);
}

FGSEffectData UGSEffectComponent::GetEffectData(const FString& EffectName) const
{
	// This would typically retrieve from a data table or configuration
	// For now, return empty effect data
	return FGSEffectData();
}

TArray<FGSEffectData> UGSEffectComponent::GetAllEffectData() const
{
	// This would typically retrieve from a data table or configuration
	// For now, return empty array
	return TArray<FGSEffectData>();
}

bool UGSEffectComponent::ValidateEffect(const FGSEffectData& EffectData) const
{
	// Check if effect is valid
	if (EffectData.EffectName.IsEmpty())
	{
		return false;
	}

	// Check if effect tag is valid
	if (EffectData.EffectTag.IsValid())
	{
		// This would typically validate the effect tag
		// For now, assume always true
	}

	// Check if effect value is valid
	if (EffectData.EffectValue == 0.0f)
	{
		return false;
	}

	// Check if duration is valid
	if (EffectData.EffectDuration == EGSEffectDuration::Duration && EffectData.EffectDuration_Time <= 0.0f)
	{
		return false;
	}

	// Check if period is valid
	if (EffectData.EffectDuration == EGSEffectDuration::Periodic && EffectData.EffectPeriod <= 0.0f)
	{
		return false;
	}

	return true;
}

bool UGSEffectComponent::CheckEffectRequirements(const FGSEffectData& EffectData) const
{
	// Check required tags
	if (!EffectData.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

bool UGSEffectComponent::CanStackEffect(const FGSEffectData& EffectData) const
{
	// Check if effect can stack
	if (!EffectData.bCanStack)
	{
		return false;
	}

	// Check if effect system allows stacking
	if (!bEnableEffectStacking)
	{
		return false;
	}

	// Check if effect has max stacks
	if (EffectData.MaxStacks <= 1)
	{
		return false;
	}

	return true;
}

void UGSEffectComponent::ApplyEffectStacks(FGSActiveEffect& Effect, int32 Stacks)
{
	Effect.CurrentStacks = FMath::Min(Effect.EffectData.MaxStacks, Effect.CurrentStacks + Stacks);
}

void UGSEffectComponent::RemoveEffectStacks(FGSActiveEffect& Effect, int32 Stacks)
{
	Effect.CurrentStacks = FMath::Max(0, Effect.CurrentStacks - Stacks);
	if (Effect.CurrentStacks <= 0)
	{
		Effect.bIsActive = false;
	}
}

void UGSEffectComponent::RefreshEffectDuration(FGSActiveEffect& Effect)
{
	Effect.RemainingDuration = Effect.EffectData.EffectDuration_Time;
	Effect.EndTime = FDateTime::Now() + FTimespan::FromSeconds(Effect.EffectData.EffectDuration_Time);
}

void UGSEffectComponent::ExtendEffectDuration(FGSActiveEffect& Effect, float AdditionalDuration)
{
	Effect.RemainingDuration += AdditionalDuration;
	Effect.EndTime = Effect.EndTime + FTimespan::FromSeconds(AdditionalDuration);
}
