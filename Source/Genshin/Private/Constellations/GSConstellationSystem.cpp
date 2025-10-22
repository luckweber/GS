// Fill out your copyright notice in the Description page of Project Settings.

#include "Constellations/GSConstellationSystem.h"
#include "Engine/World.h"

UGSConstellationData::UGSConstellationData()
{
	CharacterID = TEXT("Unknown");
	ConstellationName = TEXT("Unknown Constellation");
	ConstellationDescription = TEXT("A mysterious constellation");
}

AGSConstellationSystem::AGSConstellationSystem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGSConstellationSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSConstellationSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSConstellationSystem::UnlockConstellationLevel(const FString& CharacterID, int32 Level)
{
	if (Level < 1 || Level > 6)
	{
		return false;
	}

	// Check if can unlock
	if (!CanUnlockConstellationLevel(CharacterID, Level))
	{
		return false;
	}

	// Get constellation data
	UGSConstellationData* ConstellationData = GetConstellationData(CharacterID);
	if (!ConstellationData)
	{
		return false;
	}

	// Get level data
	FGSConstellationLevel LevelData = GetConstellationLevelData(CharacterID, Level);
	if (LevelData.Level == 0)
	{
		return false;
	}

	// Spend Stella Fortuna
	if (!SpendStellaFortuna(CharacterID, LevelData.RequiredStellaFortuna))
	{
		return false;
	}

	// Unlock constellation level
	CharacterConstellations.Add(CharacterID, Level);

	// Broadcast constellation unlocked event
	OnConstellationUnlocked.Broadcast(CharacterID, Level);

	return true;
}

int32 AGSConstellationSystem::GetConstellationLevel(const FString& CharacterID) const
{
	const int32* Level = CharacterConstellations.Find(CharacterID);
	return Level ? *Level : 0;
}

bool AGSConstellationSystem::IsConstellationLevelUnlocked(const FString& CharacterID, int32 Level) const
{
	int32 CurrentLevel = GetConstellationLevel(CharacterID);
	return CurrentLevel >= Level;
}

void AGSConstellationSystem::AddStellaFortuna(const FString& CharacterID, int32 Amount)
{
	int32* CurrentAmount = StellaFortuna.Find(CharacterID);
	if (CurrentAmount)
	{
		*CurrentAmount += Amount;
	}
	else
	{
		StellaFortuna.Add(CharacterID, Amount);
	}
}

int32 AGSConstellationSystem::GetStellaFortuna(const FString& CharacterID) const
{
	const int32* Amount = StellaFortuna.Find(CharacterID);
	return Amount ? *Amount : 0;
}

bool AGSConstellationSystem::SpendStellaFortuna(const FString& CharacterID, int32 Amount)
{
	int32* CurrentAmount = StellaFortuna.Find(CharacterID);
	if (CurrentAmount && *CurrentAmount >= Amount)
	{
		*CurrentAmount -= Amount;
		return true;
	}
	return false;
}

UGSConstellationData* AGSConstellationSystem::GetConstellationData(const FString& CharacterID) const
{
	// This would typically load from a data asset or database
	// For now, return nullptr as this would be implemented in Blueprint
	return nullptr;
}

TArray<FGSConstellationLevel> AGSConstellationSystem::GetConstellationLevels(const FString& CharacterID) const
{
	TArray<FGSConstellationLevel> Levels;
	
	UGSConstellationData* ConstellationData = GetConstellationData(CharacterID);
	if (ConstellationData)
	{
		Levels = ConstellationData->ConstellationLevels;
	}
	
	return Levels;
}

FGSConstellationLevel AGSConstellationSystem::GetConstellationLevelData(const FString& CharacterID, int32 Level) const
{
	TArray<FGSConstellationLevel> Levels = GetConstellationLevels(CharacterID);
	
	for (const FGSConstellationLevel& LevelData : Levels)
	{
		if (LevelData.Level == Level)
		{
			return LevelData;
		}
	}
	
	return FGSConstellationLevel();
}

bool AGSConstellationSystem::CanUnlockConstellationLevel(const FString& CharacterID, int32 Level) const
{
	// Check if previous level is unlocked
	if (Level > 1 && !IsConstellationLevelUnlocked(CharacterID, Level - 1))
	{
		return false;
	}

	// Check if already unlocked
	if (IsConstellationLevelUnlocked(CharacterID, Level))
	{
		return false;
	}

	// Get level data
	FGSConstellationLevel LevelData = GetConstellationLevelData(CharacterID, Level);
	if (LevelData.Level == 0)
	{
		return false;
	}

	// Check if has enough Stella Fortuna
	if (GetStellaFortuna(CharacterID) < LevelData.RequiredStellaFortuna)
	{
		return false;
	}

	return true;
}
