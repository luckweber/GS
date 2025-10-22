// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayAbilities/GSAttackAbility.h"
#include "Character/GSCharacterBase.h"
#include "AttributeSet/UGSAttributeSet.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"

UGSAttackAbility::UGSAttackAbility()
{
	// Set up ability properties
	FGameplayTag AttackTag = FGameplayTag::RequestGameplayTag(FName("Ability.Attack"));
	SetAssetTags(FGameplayTagContainer(AttackTag));
	CooldownDuration = 1.0f;
	EnergyCost = 0.0f;
	StaminaCost = 0.0f;
	
	// Set up attack properties
	AttackDamage = 50.0f;
	AttackRange = 200.0f;
	AttackCooldown = 1.0f;
	ElementalDamage = 0.0f;
}

void UGSAttackAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	// Perform the attack
	PerformAttack();

	// End the ability
	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

void UGSAttackAbility::PerformAttack()
{
	AGSCharacterBase* Character = GetGSCharacterFromActorInfo();
	if (!Character)
	{
		return;
	}

	// Get targets in range
	TArray<AActor*> Targets = GetTargetsInRange();
	
	// Calculate damage
	float FinalDamage = CalculateDamage();

	// Apply damage to targets
	for (AActor* Target : Targets)
	{
		if (Target && Target != Character)
		{
			// Apply damage to target
			// This would typically involve applying a gameplay effect or dealing damage directly
			UE_LOG(LogTemp, Warning, TEXT("Attack hit %s for %f damage"), *Target->GetName(), FinalDamage);
		}
	}

	// Play attack animation or effects
	UE_LOG(LogTemp, Warning, TEXT("Character performed attack for %f damage"), FinalDamage);
}

float UGSAttackAbility::CalculateDamage() const
{
	float BaseDamage = AttackDamage;
	
	// Get character's attack stat
	if (UUGSAttributeSet* AttributeSet = GetGSAttributeSetFromActorInfo())
	{
		BaseDamage += AttributeSet->GetAttack();
	}

	// Add elemental damage if applicable
	if (ElementalDamage > 0.0f)
	{
		BaseDamage += ElementalDamage;
	}

	return BaseDamage;
}

TArray<AActor*> UGSAttackAbility::GetTargetsInRange() const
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
	FVector CharacterForward = Character->GetActorForwardVector();

	for (AActor* Actor : AllActors)
	{
		if (Actor && Actor != Character)
		{
			FVector TargetLocation = Actor->GetActorLocation();
			float Distance = FVector::Dist(CharacterLocation, TargetLocation);
			
			// Check if target is in range
			if (Distance <= AttackRange)
			{
				// Check if target is in front of character
				FVector ToTarget = (TargetLocation - CharacterLocation).GetSafeNormal();
				float DotProduct = FVector::DotProduct(CharacterForward, ToTarget);
				
				if (DotProduct > 0.0f) // Target is in front
				{
					Targets.Add(Actor);
				}
			}
		}
	}

	return Targets;
}
