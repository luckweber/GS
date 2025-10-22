// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayAbilities/GSGameplayAbility.h"
#include "Character/GSCharacterBase.h"
#include "AttributeSet/UGSAttributeSet.h"
#include "GameplayTagsModule.h"
#include "GameplayEffectTypes.h"
#include "GameplayEffect.h"
#include "AbilitySystemComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

UGSGameplayAbility::UGSGameplayAbility()
{
	// Initialize default values
	EnergyCost = 0.0f;
	StaminaCost = 0.0f;
	CooldownDuration = 0.0f;
	bCanUseWhileMoving = true;
	bCanUseInAir = true;
	bCanUseWhileFalling = true;
}

void UGSGameplayAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UGSGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool UGSGameplayAbility::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// Check if character can use ability while moving
	if (!bCanUseWhileMoving && ActorInfo->AvatarActor.IsValid())
	{
		if (AGSCharacterBase* Character = Cast<AGSCharacterBase>(ActorInfo->AvatarActor.Get()))
		{
			if (Character->GetVelocity().Size() > 0.0f)
			{
				return false;
			}
		}
	}

	// Check if character can use ability in air
	if (!bCanUseInAir && ActorInfo->AvatarActor.IsValid())
	{
		if (AGSCharacterBase* Character = Cast<AGSCharacterBase>(ActorInfo->AvatarActor.Get()))
		{
			if (!Character->GetCharacterMovement()->IsMovingOnGround())
			{
				return false;
			}
		}
	}

	// Check if character can use ability while falling
	if (!bCanUseWhileFalling && ActorInfo->AvatarActor.IsValid())
	{
		if (AGSCharacterBase* Character = Cast<AGSCharacterBase>(ActorInfo->AvatarActor.Get()))
		{
			if (Character->GetCharacterMovement()->IsFalling())
			{
				return false;
			}
		}
	}

	return true;
}

float UGSGameplayAbility::GetCooldownDuration() const
{
	return CooldownDuration;
}

FGameplayTagContainer UGSGameplayAbility::GetCostTags() const
{
	return CostTags;
}

void UGSGameplayAbility::ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
	Super::ApplyCost(Handle, ActorInfo, ActivationInfo);

	// Apply energy cost
	if (EnergyCost > 0.0f)
	{
		UUGSAttributeSet* AttributeSet = GetGSAttributeSetFromActorInfo();
		if (AttributeSet)
		{
			float CurrentEnergy = AttributeSet->GetEnergy();
			float NewEnergy = FMath::Max(0.0f, CurrentEnergy - EnergyCost);
			AttributeSet->SetEnergy(NewEnergy);
		}
	}

	// Apply stamina cost
	if (StaminaCost > 0.0f)
	{
		UUGSAttributeSet* AttributeSet = GetGSAttributeSetFromActorInfo();
		if (AttributeSet)
		{
			float CurrentStamina = AttributeSet->GetStamina();
			float NewStamina = FMath::Max(0.0f, CurrentStamina - StaminaCost);
			AttributeSet->SetStamina(NewStamina);
		}
	}
}

bool UGSGameplayAbility::CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, OUT FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CheckCost(Handle, ActorInfo, OptionalRelevantTags))
	{
		return false;
	}

	// Check energy cost
	if (EnergyCost > 0.0f)
	{
		UUGSAttributeSet* AttributeSet = GetGSAttributeSetFromActorInfo();
		if (AttributeSet && AttributeSet->GetEnergy() < EnergyCost)
		{
			return false;
		}
	}

	// Check stamina cost
	if (StaminaCost > 0.0f)
	{
		UUGSAttributeSet* AttributeSet = GetGSAttributeSetFromActorInfo();
		if (AttributeSet && AttributeSet->GetStamina() < StaminaCost)
		{
			return false;
		}
	}

	return true;
}

AGSCharacterBase* UGSGameplayAbility::GetGSCharacterFromActorInfo() const
{
	return Cast<AGSCharacterBase>(GetAvatarActorFromActorInfo());
}

UUGSAttributeSet* UGSGameplayAbility::GetGSAttributeSetFromActorInfo() const
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		return const_cast<UUGSAttributeSet*>(ASC->GetSet<UUGSAttributeSet>());
	}
	return nullptr;
}
