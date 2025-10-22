// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayAbilities/GSElementalSkillAbility.h"
#include "Character/GSCharacterBase.h"
#include "AttributeSet/UGSAttributeSet.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

UGSElementalSkillAbility::UGSElementalSkillAbility()
{
	// Set up ability properties
	AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.ElementalSkill")));
	CooldownDuration = 5.0f;
	EnergyCost = 20.0f;
	StaminaCost = 0.0f;
	
	// Set up skill properties
	SkillDamage = 100.0f;
	SkillRange = 300.0f;
	SkillCooldown = 5.0f;
	SkillDuration = 0.0f;
	EnergyCost = 20.0f;
}

void UGSElementalSkillAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// Perform the elemental skill
	PerformElementalSkill();

	// End the ability
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGSElementalSkillAbility::PerformElementalSkill()
{
	AGSCharacterBase* Character = GetGSCharacterFromActorInfo();
	if (!Character)
	{
		return;
	}

	// Get targets in range
	TArray<AActor*> Targets = GetTargetsInRange();
	
	// Calculate damage
	float FinalDamage = CalculateSkillDamage();

	// Apply damage to targets
	for (AActor* Target : Targets)
	{
		if (Target && Target != Character)
		{
			// Apply elemental damage to target
			// This would typically involve applying a gameplay effect or dealing damage directly
			UE_LOG(LogTemp, Warning, TEXT("Elemental Skill hit %s for %f damage"), *Target->GetName(), FinalDamage);
		}
	}

	// Play elemental skill animation or effects
	UE_LOG(LogTemp, Warning, TEXT("Character performed elemental skill for %f damage"), FinalDamage);
}

float UGSElementalSkillAbility::CalculateSkillDamage() const
{
	float BaseDamage = SkillDamage;
	
	// Get character's attack stat
	if (UUGSAttributeSet* AttributeSet = GetGSAttributeSetFromActorInfo())
	{
		BaseDamage += AttributeSet->GetAttack() * 0.5f; // Elemental skills scale with attack
	}

	return BaseDamage;
}

TArray<AActor*> UGSElementalSkillAbility::GetTargetsInRange() const
{
	TArray<AActor*> Targets;
	
	AGSCharacterBase* Character = GetGSCharacterFromActorInfo();
	if (!Character)
	{
		return Targets;
	}

	// Get all actors in range
	TArray<AActor*> AllActors;
	UGameplayStatics::GetAllActorsOfClass(Character->GetWorld(), AActor::StaticClass(), AllActors);

	FVector CharacterLocation = Character->GetActorLocation();

	for (AActor* Actor : AllActors)
	{
		if (Actor && Actor != Character)
		{
			FVector TargetLocation = Actor->GetActorLocation();
			float Distance = FVector::Dist(CharacterLocation, TargetLocation);
			
			// Check if target is in range
			if (Distance <= SkillRange)
			{
				Targets.Add(Actor);
			}
		}
	}

	return Targets;
}
