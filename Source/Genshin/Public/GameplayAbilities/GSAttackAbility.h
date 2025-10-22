// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilities/GSGameplayAbility.h"
#include "GSAttackAbility.generated.h"

UCLASS()
class GENSHIN_API UGSAttackAbility : public UGSGameplayAbility
{
	GENERATED_BODY()

public:
	UGSAttackAbility();

	// Attack damage
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float AttackDamage = 50.0f;

	// Attack range
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float AttackRange = 200.0f;

	// Attack cooldown
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float AttackCooldown = 1.0f;

	// Elemental damage
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	float ElementalDamage = 0.0f;

	// Element type
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	FGameplayTag AttackElementType;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	// Perform attack
	UFUNCTION(BlueprintCallable, Category = "Attack")
	void PerformAttack();

	// Calculate damage
	UFUNCTION(BlueprintCallable, Category = "Attack")
	float CalculateDamage() const;

	// Get targets in range
	UFUNCTION(BlueprintCallable, Category = "Attack")
	TArray<AActor*> GetTargetsInRange() const;
};
