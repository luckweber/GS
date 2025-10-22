// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayEffects/GSGameplayEffectBase.h"
#include "GameplayTagsModule.h"
#include "GameplayEffectTypes.h"

UGSGameplayEffectBase::UGSGameplayEffectBase()
{
	EffectType = EGSGameplayEffectType::Duration;
	bCanStack = false;
	MaxStacks = 1;
	EffectStackingType = EGSGameplayEffectStackingType::None;
	Duration = 0.0f;
	bCanRefresh = false;
	bCanRemove = true;
	EffectPeriod = 0.0f;
	bExecutePeriodicOnApplication = false;
	CurrentStacks = 0;
	RemainingDuration = 0.0f;
	bIsActive = false;

	// Initialize effect data
	EffectData.EffectName = TEXT("Base Effect");
	EffectData.EffectDescription = TEXT("Base gameplay effect");
	EffectData.EffectType = EGSGameplayEffectType::Duration;
	EffectData.StackingType = EGSGameplayEffectStackingType::None;
	EffectData.MaxStacks = 1;
	EffectData.Duration = 0.0f;
	EffectData.Period = 0.0f;
	EffectData.bCanStack = false;
	EffectData.bCanRefresh = false;
	EffectData.bCanRemove = true;
}

void UGSGameplayEffectBase::PostInitProperties()
{
	Super::PostInitProperties();
	InitializeEffectProperties();
}

void UGSGameplayEffectBase::PostLoad()
{
	Super::PostLoad();
	InitializeEffectProperties();
}

void UGSGameplayEffectBase::InitializeEffectProperties()
{
	// Set effect type based on duration
	if (Duration <= 0.0f)
	{
		EffectType = EGSGameplayEffectType::Instant;
	}
	else if (Duration > 0.0f && EffectPeriod > 0.0f)
	{
		EffectType = EGSGameplayEffectType::Periodic;
	}
	else if (Duration > 0.0f)
	{
		EffectType = EGSGameplayEffectType::Duration;
	}
	else
	{
		EffectType = EGSGameplayEffectType::Infinite;
	}

	// Initialize effect data
	EffectData.EffectType = EffectType;
	EffectData.StackingType = EffectStackingType;
	EffectData.MaxStacks = MaxStacks;
	EffectData.Duration = Duration;
	EffectData.Period = EffectPeriod;
	EffectData.bCanStack = bCanStack;
	EffectData.bCanRefresh = bCanRefresh;
	EffectData.bCanRemove = bCanRemove;
	EffectData.RequiredTags = RequiredTags;
	EffectData.IgnoreTags = IgnoreTags;
	EffectData.ApplicationTags = ApplicationTags;
	EffectData.RemovalTags = RemovalTags;
}

bool UGSGameplayEffectBase::CanApplyEffect(const FGameplayTagContainer& TargetTags) const
{
	// Check required tags
	if (!RequiredTags.IsEmpty())
	{
		if (!TargetTags.HasAll(RequiredTags))
		{
			return false;
		}
	}

	// Check ignore tags
	if (!IgnoreTags.IsEmpty())
	{
		if (TargetTags.HasAny(IgnoreTags))
		{
			return false;
		}
	}

	return true;
}

bool UGSGameplayEffectBase::CanStackWith(const UGSGameplayEffectBase* OtherEffect) const
{
	if (!OtherEffect)
	{
		return false;
	}

	// Check if both effects can stack
	if (!bCanStack || !OtherEffect->bCanStack)
	{
		return false;
	}

	// Check if stacking type is compatible
	if (StackingType != OtherEffect->StackingType)
	{
		return false;
	}

	// Check if max stacks allows stacking
	if (CurrentStacks >= MaxStacks)
	{
		return false;
	}

	return true;
}

int32 UGSGameplayEffectBase::GetCurrentStacks() const
{
	return CurrentStacks;
}

void UGSGameplayEffectBase::SetCurrentStacks(int32 NewStacks)
{
	CurrentStacks = FMath::Clamp(NewStacks, 0, MaxStacks);
}

float UGSGameplayEffectBase::GetRemainingDuration() const
{
	return RemainingDuration;
}

void UGSGameplayEffectBase::SetRemainingDuration(float NewDuration)
{
	RemainingDuration = FMath::Max(0.0f, NewDuration);
}

bool UGSGameplayEffectBase::IsEffectActive() const
{
	return bIsActive;
}

void UGSGameplayEffectBase::RefreshEffect()
{
	if (bCanRefresh && bIsActive)
	{
		RemainingDuration = Duration;
		UE_LOG(LogTemp, Warning, TEXT("Effect refreshed: %s"), *EffectData.EffectName);
	}
}

void UGSGameplayEffectBase::RemoveEffect()
{
	if (bCanRemove && bIsActive)
	{
		bIsActive = false;
		CurrentStacks = 0;
		RemainingDuration = 0.0f;
		UE_LOG(LogTemp, Warning, TEXT("Effect removed: %s"), *EffectData.EffectName);
	}
}
