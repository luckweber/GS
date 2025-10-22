// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbility.h"
#include "GSGameplayAbility.generated.h"

UCLASS()
class GENSHIN_API UGSGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGSGameplayAbility();

	// Ability Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Tags")
	FGameplayTagContainer CustomAbilityTags;

	// Cooldown Tag
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooldown")
	FGameplayTag CooldownTag;

	// Cost Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cost")
	FGameplayTagContainer CostTags;

	// Energy Cost
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cost")
	float EnergyCost = 0.0f;

	// Stamina Cost
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cost")
	float StaminaCost = 0.0f;

	// Cooldown Duration
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooldown")
	float CooldownDuration = 0.0f;

	// Ability Type
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
	FGameplayTag AbilityType;

	// Element Type
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
	FGameplayTag ElementType;

	// Can be used while moving
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
	bool bCanUseWhileMoving = true;

	// Can be used while in air
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
	bool bCanUseInAir = true;

	// Can be used while falling
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability")
	bool bCanUseWhileFalling = true;

	// Override activation
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	// Override end ability
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	// Check if ability can be activated
	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const override;

	// Get cooldown duration
	virtual float GetCooldownDuration() const;

	// Get cost
	virtual FGameplayTagContainer GetCostTags() const;

	// Apply cost
	virtual void ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;

	// Check cost
	virtual bool CheckCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, OUT FGameplayTagContainer* OptionalRelevantTags) const override;

protected:
	// Helper function to get character from actor info
	class AGSCharacterBase* GetGSCharacterFromActorInfo() const;

	// Helper function to get attribute set from actor info
	class UUGSAttributeSet* GetGSAttributeSetFromActorInfo() const;
};
