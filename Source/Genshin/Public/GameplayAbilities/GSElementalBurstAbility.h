// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilities/GSGameplayAbility.h"
#include "GSElementalBurstAbility.generated.h"

UCLASS()
class GENSHIN_API UGSElementalBurstAbility : public UGSGameplayAbility
{
	GENERATED_BODY()

public:
	UGSElementalBurstAbility();

	// Elemental burst damage
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Burst")
	float BurstDamage = 200.0f;

	// Elemental burst range
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Burst")
	float BurstRange = 500.0f;

	// Elemental burst cooldown
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Burst")
	float BurstCooldown = 15.0f;

	// Element type
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Burst")
	FGameplayTag BurstElementType;

	// Burst duration
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Burst")
	float BurstDuration = 3.0f;

	// Energy cost
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Burst")
	float BurstEnergyCost = 100.0f;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	// Perform elemental burst
	UFUNCTION(BlueprintCallable, Category = "Elemental Burst")
	void PerformElementalBurst();

	// Calculate burst damage
	UFUNCTION(BlueprintCallable, Category = "Elemental Burst")
	float CalculateBurstDamage() const;

	// Get targets in range
	UFUNCTION(BlueprintCallable, Category = "Elemental Burst")
	TArray<AActor*> GetTargetsInRange() const;
};
