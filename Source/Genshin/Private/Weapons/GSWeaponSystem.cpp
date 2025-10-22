// Fill out your copyright notice in the Description page of Project Settings.

#include "Weapons/GSWeaponSystem.h"
#include "Engine/World.h"

UGSWeaponData::UGSWeaponData()
{
	WeaponID = TEXT("Unknown");
	WeaponName = TEXT("Unknown Weapon");
	WeaponDescription = TEXT("A mysterious weapon");
	Rarity = EGSWeaponRarity::ThreeStar;
	WeaponType = EGSWeaponType::Sword;
	WeaponSeries = TEXT("Unknown");
}

AGSWeaponSystem::AGSWeaponSystem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGSWeaponSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSWeaponSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSWeaponSystem::EquipWeapon(const FString& CharacterID, UGSWeaponData* WeaponData)
{
	if (!WeaponData)
	{
		return false;
	}

	// Check if weapon is in inventory
	if (!WeaponInventory.Contains(WeaponData))
	{
		return false;
	}

	// Unequip current weapon
	UnequipWeapon(CharacterID);

	// Equip new weapon
	EquippedWeapons.Add(CharacterID, WeaponData);

	// Broadcast weapon equipped event
	OnWeaponEquipped.Broadcast(CharacterID, WeaponData);

	return true;
}

bool AGSWeaponSystem::UnequipWeapon(const FString& CharacterID)
{
	UGSWeaponData* EquippedWeapon = EquippedWeapons.FindRef(CharacterID);
	if (EquippedWeapon)
	{
		EquippedWeapons.Remove(CharacterID);
		return true;
	}
	return false;
}

UGSWeaponData* AGSWeaponSystem::GetEquippedWeapon(const FString& CharacterID) const
{
	return EquippedWeapons.FindRef(CharacterID);
}

void AGSWeaponSystem::AddWeaponToInventory(UGSWeaponData* WeaponData)
{
	if (WeaponData && !WeaponInventory.Contains(WeaponData))
	{
		WeaponInventory.Add(WeaponData);
		
		// Initialize weapon level and refinement
		WeaponLevels.Add(WeaponData->WeaponID, 1);
		WeaponRefinements.Add(WeaponData->WeaponID, 1);
	}
}

bool AGSWeaponSystem::RemoveWeaponFromInventory(UGSWeaponData* WeaponData)
{
	if (WeaponData && WeaponInventory.Contains(WeaponData))
	{
		WeaponInventory.Remove(WeaponData);
		WeaponLevels.Remove(WeaponData->WeaponID);
		WeaponRefinements.Remove(WeaponData->WeaponID);
		return true;
	}
	return false;
}

bool AGSWeaponSystem::LevelUpWeapon(const FString& WeaponID, int32 Levels)
{
	int32* CurrentLevel = WeaponLevels.Find(WeaponID);
	if (CurrentLevel)
	{
		*CurrentLevel += Levels;
		OnWeaponLeveledUp.Broadcast(WeaponID, *CurrentLevel);
		return true;
	}
	return false;
}

bool AGSWeaponSystem::RefineWeapon(const FString& WeaponID)
{
	int32* CurrentRefinement = WeaponRefinements.Find(WeaponID);
	if (CurrentRefinement && *CurrentRefinement < 5)
	{
		(*CurrentRefinement)++;
		OnWeaponRefined.Broadcast(WeaponID, *CurrentRefinement);
		return true;
	}
	return false;
}

int32 AGSWeaponSystem::GetWeaponLevel(const FString& WeaponID) const
{
	const int32* Level = WeaponLevels.Find(WeaponID);
	return Level ? *Level : 1;
}

int32 AGSWeaponSystem::GetWeaponRefinement(const FString& WeaponID) const
{
	const int32* Refinement = WeaponRefinements.Find(WeaponID);
	return Refinement ? *Refinement : 1;
}

FGSWeaponStats AGSWeaponSystem::GetWeaponStatsAtLevel(UGSWeaponData* WeaponData, int32 Level) const
{
	if (!WeaponData)
	{
		return FGSWeaponStats();
	}

	// Get base stats
	FGSWeaponStats Stats = WeaponData->BaseStats;

	// Apply level scaling
	if (WeaponData->LevelStats.IsValidIndex(Level - 1))
	{
		FGSWeaponStats LevelStats = WeaponData->LevelStats[Level - 1];
		Stats.BaseAttack += LevelStats.BaseAttack;
		Stats.AttackPercent += LevelStats.AttackPercent;
		Stats.CriticalRate += LevelStats.CriticalRate;
		Stats.CriticalDamage += LevelStats.CriticalDamage;
		Stats.ElementalMastery += LevelStats.ElementalMastery;
		Stats.EnergyRecharge += LevelStats.EnergyRecharge;
		Stats.HPPercent += LevelStats.HPPercent;
		Stats.DefensePercent += LevelStats.DefensePercent;
	}

	return Stats;
}

TArray<UGSWeaponData*> AGSWeaponSystem::GetWeaponsByRarity(EGSWeaponRarity Rarity) const
{
	TArray<UGSWeaponData*> WeaponsOfRarity;
	for (UGSWeaponData* Weapon : WeaponInventory)
	{
		if (Weapon && Weapon->Rarity == Rarity)
		{
			WeaponsOfRarity.Add(Weapon);
		}
	}
	return WeaponsOfRarity;
}

TArray<UGSWeaponData*> AGSWeaponSystem::GetWeaponsByType(EGSWeaponType WeaponType) const
{
	TArray<UGSWeaponData*> WeaponsOfType;
	for (UGSWeaponData* Weapon : WeaponInventory)
	{
		if (Weapon && Weapon->WeaponType == WeaponType)
		{
			WeaponsOfType.Add(Weapon);
		}
	}
	return WeaponsOfType;
}
