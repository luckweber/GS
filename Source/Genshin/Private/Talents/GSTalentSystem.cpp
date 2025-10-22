// Fill out your copyright notice in the Description page of Project Settings.

#include "Talents/GSTalentSystem.h"
#include "Engine/World.h"

UGSTalentData::UGSTalentData()
{
	CharacterID = TEXT("Unknown");
	TalentType = EGSTalentType::NormalAttack;
	TalentName = TEXT("Unknown Talent");
	TalentDescription = TEXT("A mysterious talent");
}

AGSTalentSystem::AGSTalentSystem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGSTalentSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSTalentSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSTalentSystem::LevelUpTalent(const FString& CharacterID, EGSTalentType TalentType, int32 Levels)
{
	if (Levels <= 0)
	{
		return false;
	}

	// Check if can level up
	if (!CanLevelUpTalent(CharacterID, TalentType))
	{
		return false;
	}

	// Get current level
	int32 CurrentLevel = GetTalentLevel(CharacterID, TalentType);
	int32 NewLevel = CurrentLevel + Levels;

	// Get character talents
	FGSTalentLevels* CharacterTalentsData = CharacterTalents.Find(CharacterID);
	if (!CharacterTalentsData)
	{
		CharacterTalents.Add(CharacterID, FGSTalentLevels());
		CharacterTalentsData = CharacterTalents.Find(CharacterID);
	}

	// Update talent level
	CharacterTalentsData->Levels.Add(TalentType, NewLevel);

	// Broadcast talent leveled up event
	OnTalentLeveledUp.Broadcast(CharacterID, TalentType, NewLevel);

	return true;
}

int32 AGSTalentSystem::GetTalentLevel(const FString& CharacterID, EGSTalentType TalentType) const
{
	const FGSTalentLevels* CharacterTalentsData = CharacterTalents.Find(CharacterID);
	if (CharacterTalentsData)
	{
		const int32* Level = CharacterTalentsData->Levels.Find(TalentType);
		return Level ? *Level : 1;
	}
	return 1;
}

int32 AGSTalentSystem::GetTalentExperience(const FString& CharacterID, EGSTalentType TalentType) const
{
	const FGSTalentLevels* CharacterExperienceData = TalentExperience.Find(CharacterID);
	if (CharacterExperienceData)
	{
		const int32* Experience = CharacterExperienceData->Levels.Find(TalentType);
		return Experience ? *Experience : 0;
	}
	return 0;
}

void AGSTalentSystem::AddTalentExperience(const FString& CharacterID, EGSTalentType TalentType, int32 Experience)
{
	FGSTalentLevels* CharacterExperienceData = TalentExperience.Find(CharacterID);
	if (!CharacterExperienceData)
	{
		TalentExperience.Add(CharacterID, FGSTalentLevels());
		CharacterExperienceData = TalentExperience.Find(CharacterID);
	}

	int32* CurrentExperience = CharacterExperienceData->Levels.Find(TalentType);
	if (CurrentExperience)
	{
		*CurrentExperience += Experience;
	}
	else
	{
		CharacterExperienceData->Levels.Add(TalentType, Experience);
	}
}

UGSTalentData* AGSTalentSystem::GetTalentData(const FString& CharacterID, EGSTalentType TalentType) const
{
	// This would typically load from a data asset or database
	// For now, return nullptr as this would be implemented in Blueprint
	return nullptr;
}

FGSTalentLevel AGSTalentSystem::GetTalentLevelData(const FString& CharacterID, EGSTalentType TalentType, int32 Level) const
{
	UGSTalentData* TalentData = GetTalentData(CharacterID, TalentType);
	if (TalentData)
	{
		for (const FGSTalentLevel& LevelData : TalentData->TalentLevels)
		{
			if (LevelData.Level == Level)
			{
				return LevelData;
			}
		}
	}
	
	return FGSTalentLevel();
}

bool AGSTalentSystem::CanLevelUpTalent(const FString& CharacterID, EGSTalentType TalentType) const
{
	int32 CurrentLevel = GetTalentLevel(CharacterID, TalentType);
	
	// Check if at max level
	if (CurrentLevel >= 10)
	{
		return false;
	}

	// Get talent data
	UGSTalentData* TalentData = GetTalentData(CharacterID, TalentType);
	if (!TalentData)
	{
		return false;
	}

	// Get level data
	FGSTalentLevel LevelData = GetTalentLevelData(CharacterID, TalentType, CurrentLevel + 1);
	if (LevelData.Level == 0)
	{
		return false;
	}

	// Check if has required materials and mora
	// This would typically check inventory and currency
	// For now, assume always true
	
	return true;
}

TMap<EGSTalentType, int32> AGSTalentSystem::GetCharacterTalents(const FString& CharacterID) const
{
	const FGSTalentLevels* CharacterTalentsData = CharacterTalents.Find(CharacterID);
	if (CharacterTalentsData)
	{
		return CharacterTalentsData->Levels;
	}
	return TMap<EGSTalentType, int32>();
}

float AGSTalentSystem::GetTalentDamageMultiplier(const FString& CharacterID, EGSTalentType TalentType) const
{
	int32 Level = GetTalentLevel(CharacterID, TalentType);
	FGSTalentLevel LevelData = GetTalentLevelData(CharacterID, TalentType, Level);
	return LevelData.DamageMultiplier;
}

float AGSTalentSystem::GetTalentCooldownReduction(const FString& CharacterID, EGSTalentType TalentType) const
{
	int32 Level = GetTalentLevel(CharacterID, TalentType);
	FGSTalentLevel LevelData = GetTalentLevelData(CharacterID, TalentType, Level);
	return LevelData.CooldownReduction;
}

float AGSTalentSystem::GetTalentEnergyCostReduction(const FString& CharacterID, EGSTalentType TalentType) const
{
	int32 Level = GetTalentLevel(CharacterID, TalentType);
	FGSTalentLevel LevelData = GetTalentLevelData(CharacterID, TalentType, Level);
	return LevelData.EnergyCostReduction;
}
