// Fill out your copyright notice in the Description page of Project Settings.

#include "Artifacts/GSArtifactSystem.h"
#include "Engine/World.h"

UGSArtifactData::UGSArtifactData()
{
	ArtifactID = TEXT("Unknown");
	ArtifactName = TEXT("Unknown Artifact");
	ArtifactDescription = TEXT("A mysterious artifact");
	Rarity = EGSArtifactRarity::FourStar;
	Slot = EGSArtifactSlot::Flower;
	SetName = TEXT("Unknown Set");
}

AGSArtifactSystem::AGSArtifactSystem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGSArtifactSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSArtifactSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSArtifactSystem::EquipArtifact(const FString& CharacterID, EGSArtifactSlot Slot, UGSArtifactData* ArtifactData)
{
	if (!ArtifactData)
	{
		return false;
	}

	// Check if artifact is in inventory
	if (!ArtifactInventory.Contains(ArtifactData))
	{
		return false;
	}

	// Check if artifact slot matches
	if (ArtifactData->Slot != Slot)
	{
		return false;
	}

	// Get character's equipped artifacts
	FGSArtifactSlots* CharacterArtifacts = EquippedArtifacts.Find(CharacterID);
	if (!CharacterArtifacts)
	{
		EquippedArtifacts.Add(CharacterID, FGSArtifactSlots());
		CharacterArtifacts = EquippedArtifacts.Find(CharacterID);
	}

	// Equip artifact
	CharacterArtifacts->Slots.Add(Slot, ArtifactData);

	// Broadcast artifact equipped event
	OnArtifactEquipped.Broadcast(CharacterID, Slot, ArtifactData);

	return true;
}

bool AGSArtifactSystem::UnequipArtifact(const FString& CharacterID, EGSArtifactSlot Slot)
{
	FGSArtifactSlots* CharacterArtifacts = EquippedArtifacts.Find(CharacterID);
	if (CharacterArtifacts)
	{
		UGSArtifactData* EquippedArtifact = CharacterArtifacts->Slots.FindRef(Slot);
		if (EquippedArtifact)
		{
			CharacterArtifacts->Slots.Remove(Slot);
			return true;
		}
	}
	return false;
}

UGSArtifactData* AGSArtifactSystem::GetEquippedArtifact(const FString& CharacterID, EGSArtifactSlot Slot) const
{
	const FGSArtifactSlots* CharacterArtifacts = EquippedArtifacts.Find(CharacterID);
	if (CharacterArtifacts)
	{
		return CharacterArtifacts->Slots.FindRef(Slot);
	}
	return nullptr;
}

void AGSArtifactSystem::AddArtifactToInventory(UGSArtifactData* ArtifactData)
{
	if (ArtifactData && !ArtifactInventory.Contains(ArtifactData))
	{
		ArtifactInventory.Add(ArtifactData);
		
		// Initialize artifact level and experience
		ArtifactLevels.Add(ArtifactData->ArtifactID, 1);
		ArtifactExperience.Add(ArtifactData->ArtifactID, 0);
	}
}

bool AGSArtifactSystem::RemoveArtifactFromInventory(UGSArtifactData* ArtifactData)
{
	if (ArtifactData && ArtifactInventory.Contains(ArtifactData))
	{
		ArtifactInventory.Remove(ArtifactData);
		ArtifactLevels.Remove(ArtifactData->ArtifactID);
		ArtifactExperience.Remove(ArtifactData->ArtifactID);
		return true;
	}
	return false;
}

bool AGSArtifactSystem::LevelUpArtifact(const FString& ArtifactID, int32 Experience)
{
	int32* CurrentExperience = ArtifactExperience.Find(ArtifactID);
	if (CurrentExperience)
	{
		*CurrentExperience += Experience;
		
		// Check if artifact should level up
		int32* CurrentLevel = ArtifactLevels.Find(ArtifactID);
		if (CurrentLevel)
		{
			int32 RequiredExperience = (*CurrentLevel) * 1000; // Simple formula
			if (*CurrentExperience >= RequiredExperience)
			{
				(*CurrentLevel)++;
				*CurrentExperience -= RequiredExperience;
				OnArtifactLeveledUp.Broadcast(ArtifactID, *CurrentLevel);
				return true;
			}
		}
	}
	return false;
}

int32 AGSArtifactSystem::GetArtifactLevel(const FString& ArtifactID) const
{
	const int32* Level = ArtifactLevels.Find(ArtifactID);
	return Level ? *Level : 1;
}

int32 AGSArtifactSystem::GetArtifactExperience(const FString& ArtifactID) const
{
	const int32* Experience = ArtifactExperience.Find(ArtifactID);
	return Experience ? *Experience : 0;
}

TArray<FGSArtifactStat> AGSArtifactSystem::GetArtifactStatsAtLevel(UGSArtifactData* ArtifactData, int32 Level) const
{
	TArray<FGSArtifactStat> Stats;
	
	if (!ArtifactData)
	{
		return Stats;
	}

	// Add main stat
	FGSArtifactStat MainStat = ArtifactData->MainStat;
	MainStat.StatValue *= Level; // Scale with level
	Stats.Add(MainStat);

	// Add sub stats
	for (const FGSArtifactStat& SubStat : ArtifactData->SubStats)
	{
		FGSArtifactStat ScaledSubStat = SubStat;
		ScaledSubStat.StatValue *= Level; // Scale with level
		Stats.Add(ScaledSubStat);
	}

	return Stats;
}

TArray<FGSArtifactSetBonus> AGSArtifactSystem::GetActiveSetBonuses(const FString& CharacterID) const
{
	TArray<FGSArtifactSetBonus> ActiveBonuses;
	
	const FGSArtifactSlots* CharacterArtifacts = EquippedArtifacts.Find(CharacterID);
	if (!CharacterArtifacts)
	{
		return ActiveBonuses;
	}

	// Count artifacts by set
	TMap<FString, int32> SetCounts;
	for (const auto& ArtifactPair : CharacterArtifacts->Slots)
	{
		UGSArtifactData* Artifact = ArtifactPair.Value;
		if (Artifact)
		{
			FString SetName = Artifact->SetName;
			SetCounts.FindOrAdd(SetName, 0)++;
		}
	}

	// Check for set bonuses
	for (const auto& SetCount : SetCounts)
	{
		FString SetName = SetCount.Key;
		int32 Count = SetCount.Value;
		
		// Find artifacts of this set to get bonuses
		for (UGSArtifactData* Artifact : ArtifactInventory)
		{
			if (Artifact && Artifact->SetName == SetName)
			{
				for (const FGSArtifactSetBonus& Bonus : Artifact->SetBonuses)
				{
					if (Count >= Bonus.RequiredPieces)
					{
						ActiveBonuses.Add(Bonus);
					}
				}
				break; // Only need to check one artifact from the set
			}
		}
	}

	return ActiveBonuses;
}

TArray<UGSArtifactData*> AGSArtifactSystem::GetArtifactsBySet(const FString& SetName) const
{
	TArray<UGSArtifactData*> ArtifactsOfSet;
	for (UGSArtifactData* Artifact : ArtifactInventory)
	{
		if (Artifact && Artifact->SetName == SetName)
		{
			ArtifactsOfSet.Add(Artifact);
		}
	}
	return ArtifactsOfSet;
}

TArray<UGSArtifactData*> AGSArtifactSystem::GetArtifactsByRarity(EGSArtifactRarity Rarity) const
{
	TArray<UGSArtifactData*> ArtifactsOfRarity;
	for (UGSArtifactData* Artifact : ArtifactInventory)
	{
		if (Artifact && Artifact->Rarity == Rarity)
		{
			ArtifactsOfRarity.Add(Artifact);
		}
	}
	return ArtifactsOfRarity;
}

TArray<UGSArtifactData*> AGSArtifactSystem::GetArtifactsBySlot(EGSArtifactSlot Slot) const
{
	TArray<UGSArtifactData*> ArtifactsOfSlot;
	for (UGSArtifactData* Artifact : ArtifactInventory)
	{
		if (Artifact && Artifact->Slot == Slot)
		{
			ArtifactsOfSlot.Add(Artifact);
		}
	}
	return ArtifactsOfSlot;
}
