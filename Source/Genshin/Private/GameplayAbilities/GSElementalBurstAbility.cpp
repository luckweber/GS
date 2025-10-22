// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayAbilities/GSElementalBurstAbility.h"
#include "Character/GSCharacterBase.h"
#include "AttributeSet/UGSAttributeSet.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

UGSElementalBurstAbility::UGSElementalBurstAbility()
{
	// Set up ability properties
	AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.ElementalBurst")));
	CooldownDuration = 15.0f;
	EnergyCost = 100.0f;
	StaminaCost = 0.0f;
	
	// Set up burst properties
	BurstDamage = 200.0f;
	BurstRange = 500.0f;
	BurstCooldown = 15.0f;
	BurstDuration = 3.0f;
	EnergyCost = 100.0f;
}

void UGSElementalBurstAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// Perform the elemental burst
	PerformElementalBurst();

	// End the ability
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGSElementalBurstAbility::PerformElementalBurst()
{
	AGSCharacterBase* Character = GetGSCharacterFromActorInfo();
	if (!Character)
	{
		return;
	}

	// Get targets in range
	TArray<AActor*> Targets = GetTargetsInRange();
	
	// Calculate damage
	float FinalDamage = CalculateBurstDamage();

	// Apply damage to targets
	for (AActor* Target : Targets)
	{
		if (Target && Target != Character)
		{
			// Apply elemental burst damage to target
			// This would typically involve applying a gameplay effect or dealing damage directly
			UE_LOG(LogTemp, Warning, TEXT("Elemental Burst hit %s for %f damage"), *Target->GetName(), FinalDamage);
		}
	}

	// Play elemental burst animation or effects
	UE_LOG(LogTemp, Warning, TEXT("Character performed elemental burst for %f damage"), FinalDamage);
}

float UGSElementalBurstAbility::CalculateBurstDamage() const
{
	float BaseDamage = BurstDamage;
	
	// Get character's attack stat
	if (UUGSAttributeSet* AttributeSet = GetGSAttributeSetFromActorInfo())
	{
		BaseDamage += AttributeSet->GetAttack() * 1.0f; // Elemental bursts scale with attack
	}

	return BaseDamage;
}

TArray<AActor*> UGSElementalBurstAbility::GetTargetsInRange() const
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
			if (Distance <= BurstRange)
			{
				Targets.Add(Actor);
			}
		}
	}

	return Targets;
}
