// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilities/GSGameplayAbility.h"
#include "GSElementalSkillAbility.generated.h"

UCLASS()
class GENSHIN_API UGSElementalSkillAbility : public UGSGameplayAbility
{
	GENERATED_BODY()

public:
	UGSElementalSkillAbility();

	// Elemental skill damage
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Skill")
	float SkillDamage = 100.0f;

	// Elemental skill range
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Skill")
	float SkillRange = 300.0f;

	// Elemental skill cooldown
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Skill")
	float SkillCooldown = 5.0f;

	// Element type
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Skill")
	FGameplayTag SkillElementType;

	// Skill duration
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Skill")
	float SkillDuration = 0.0f;

	// Energy cost
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Skill")
	float SkillEnergyCost = 20.0f;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	// Perform elemental skill
	UFUNCTION(BlueprintCallable, Category = "Elemental Skill")
	void PerformElementalSkill();

	// Calculate skill damage
	UFUNCTION(BlueprintCallable, Category = "Elemental Skill")
	float CalculateSkillDamage() const;

	// Get targets in range
	UFUNCTION(BlueprintCallable, Category = "Elemental Skill")
	TArray<AActor*> GetTargetsInRange() const;
};
