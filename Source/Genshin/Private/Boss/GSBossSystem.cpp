// Fill out your copyright notice in the Description page of Project Settings.

#include "Boss/GSBossSystem.h"
#include "Engine/World.h"

UGSBossData::UGSBossData()
{
	BossID = TEXT("Unknown");
	BossName = TEXT("Unknown Boss");
	BossDescription = TEXT("A mysterious boss");
	BossType = EGSBossType::WorldBoss;
	Difficulty = EGSBossDifficulty::Normal;
	BaseHealth = 1000.0f;
	BaseAttack = 100.0f;
	BaseDefense = 50.0f;
	BossLevel = 1;
	RequiredAdventureRank = 1;
	RequiredResin = 40;
}

AGSBossCharacter::AGSBossCharacter()
{
	// Initialize boss properties
	CurrentPhase = 1;
	bIsEnraged = false;
	EnrageThreshold = 0.3f;
	EnrageMultiplier = 1.5f;
}

void AGSBossCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AGSBossCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Check if should enrage
	if (!bIsEnraged && ShouldEnrage())
	{
		SetEnraged(true);
	}

	// Update boss phase
	UpdateBossPhase();
}

void AGSBossCharacter::SetBossData(UGSBossData* NewBossData)
{
	BossData = NewBossData;
	
	if (BossData)
	{
		// Set boss stats from data
		EnemyData.BaseHealth = BossData->BaseHealth;
		EnemyData.BaseAttack = BossData->BaseAttack;
		EnemyData.BaseDefense = BossData->BaseDefense;
		EnemyData.EnemyLevel = BossData->BossLevel;
		
		// Set boss abilities
		BossAbilities.Empty();
		for (const FGSBossPhase& Phase : BossData->BossPhases)
		{
			for (const FString& Ability : Phase.PhaseAbilities)
			{
				if (!BossAbilities.Contains(Ability))
				{
					BossAbilities.Add(Ability);
				}
			}
		}
	}
}

void AGSBossCharacter::SetCurrentPhase(int32 Phase)
{
	if (Phase != CurrentPhase && Phase > 0)
	{
		int32 OldPhase = CurrentPhase;
		CurrentPhase = Phase;
		OnBossPhaseChanged.Broadcast(OldPhase, CurrentPhase);
	}
}

void AGSBossCharacter::SetEnraged(bool bNewEnraged)
{
	if (bIsEnraged != bNewEnraged)
	{
		bIsEnraged = bNewEnraged;
		if (bIsEnraged)
		{
			OnBossEnraged.Broadcast(this);
		}
	}
}

void AGSBossCharacter::AddBossAbility(const FString& AbilityName)
{
	if (!BossAbilities.Contains(AbilityName))
	{
		BossAbilities.Add(AbilityName);
	}
}

bool AGSBossCharacter::RemoveBossAbility(const FString& AbilityName)
{
	return BossAbilities.Remove(AbilityName) > 0;
}

void AGSBossCharacter::UseBossAbility(const FString& AbilityName)
{
	if (BossAbilities.Contains(AbilityName))
	{
		// This would typically trigger the ability
		UE_LOG(LogTemp, Warning, TEXT("Boss %s used ability: %s"), *GetName(), *AbilityName);
		OnBossAbilityUsed.Broadcast(this, AbilityName);
	}
}

bool AGSBossCharacter::ShouldEnrage() const
{
	if (!BossData)
	{
		return false;
	}

	// Check if health is below enrage threshold
	float CurrentHealth = BossData ? BossData->BaseHealth : 1000.0f; // Use base health as current for now
	float MaxHealth = BossData ? BossData->BaseHealth : 1000.0f;
	float HealthPercentage = MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 1.0f;
	
	return HealthPercentage <= EnrageThreshold;
}

void AGSBossCharacter::UpdateBossPhase()
{
	if (!BossData)
	{
		return;
	}

	// Check if should change phase based on health
	float CurrentHealth = BossData ? BossData->BaseHealth : 1000.0f; // Use base health as current for now
	float MaxHealth = BossData ? BossData->BaseHealth : 1000.0f;
	float HealthPercentage = MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 1.0f;

	// Find appropriate phase based on health
	int32 NewPhase = 1;
	for (const FGSBossPhase& Phase : BossData->BossPhases)
	{
		if (HealthPercentage <= Phase.HealthThreshold)
		{
			NewPhase = Phase.PhaseNumber;
		}
	}

	// Set new phase if different
	if (NewPhase != CurrentPhase)
	{
		SetCurrentPhase(NewPhase);
	}
}

FGSBossPhase AGSBossCharacter::GetBossPhaseData(int32 Phase) const
{
	if (!BossData)
	{
		return FGSBossPhase();
	}

	for (const FGSBossPhase& PhaseData : BossData->BossPhases)
	{
		if (PhaseData.PhaseNumber == Phase)
		{
			return PhaseData;
		}
	}
	
	return FGSBossPhase();
}
