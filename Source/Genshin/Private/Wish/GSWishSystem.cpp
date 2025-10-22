// Fill out your copyright notice in the Description page of Project Settings.

#include "Wish/GSWishSystem.h"
#include "Engine/World.h"
#include "Math/UnrealMathUtility.h"

UGSWishData::UGSWishData()
{
	WishID = TEXT("Unknown");
	WishName = TEXT("Unknown Wish");
	WishDescription = TEXT("A mysterious wish");
	WishType = EGSWishType::Standard;
	CostPerWish = 160;
	CostPerTenWish = 1600;
}

AGSWishSystem::AGSWishSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	CurrentWishBanner = nullptr;
}

void AGSWishSystem::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize pity counters
	PityCounters.Add(EGSWishType::CharacterEvent, 0);
	PityCounters.Add(EGSWishType::WeaponEvent, 0);
	PityCounters.Add(EGSWishType::Standard, 0);
	PityCounters.Add(EGSWishType::Beginner, 0);

	// Initialize guaranteed status
	GuaranteedFourStar.Add(EGSWishType::CharacterEvent, false);
	GuaranteedFourStar.Add(EGSWishType::WeaponEvent, false);
	GuaranteedFourStar.Add(EGSWishType::Standard, false);
	GuaranteedFourStar.Add(EGSWishType::Beginner, false);

	GuaranteedFiveStar.Add(EGSWishType::CharacterEvent, false);
	GuaranteedFiveStar.Add(EGSWishType::WeaponEvent, false);
	GuaranteedFiveStar.Add(EGSWishType::Standard, false);
	GuaranteedFiveStar.Add(EGSWishType::Beginner, false);
}

void AGSWishSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

FGSWishResult AGSWishSystem::PerformSingleWish(EGSWishType WishType)
{
	FGSWishResult Result;
	
	// Get current pity counter
	int32* PityCounter = PityCounters.Find(WishType);
	if (!PityCounter)
	{
		return Result;
	}

	// Increment pity counter
	(*PityCounter)++;

	// Determine rarity based on pity
	EGSWishRarity Rarity = EGSWishRarity::ThreeStar;
	
	// 5-star pity at 90 wishes
	if (*PityCounter >= 90 || IsGuaranteedFiveStar(WishType))
	{
		Rarity = EGSWishRarity::FiveStar;
		*PityCounter = 0;
		GuaranteedFiveStar[WishType] = false;
	}
	// 4-star pity at 10 wishes
	else if (*PityCounter >= 10 || IsGuaranteedFourStar(WishType))
	{
		Rarity = EGSWishRarity::FourStar;
		GuaranteedFourStar[WishType] = false;
	}
	else
	{
		// Random chance for 5-star (0.6% base rate)
		float FiveStarChance = 0.006f;
		if (FMath::RandRange(0.0f, 1.0f) < FiveStarChance)
		{
			Rarity = EGSWishRarity::FiveStar;
			*PityCounter = 0;
		}
		// Random chance for 4-star (5.1% base rate)
		else if (FMath::RandRange(0.0f, 1.0f) < 0.051f)
		{
			Rarity = EGSWishRarity::FourStar;
		}
	}

	// Get wish items of the determined rarity
	TArray<FGSWishItem> ItemsOfRarity = GetWishItemsByRarity(WishType, Rarity);
	
	if (ItemsOfRarity.Num() > 0)
	{
		// Select random item
		int32 RandomIndex = FMath::RandRange(0, ItemsOfRarity.Num() - 1);
		FGSWishItem SelectedItem = ItemsOfRarity[RandomIndex];
		
		// Create result
		Result.ItemID = SelectedItem.ItemID;
		Result.ItemName = SelectedItem.ItemName;
		Result.Rarity = SelectedItem.Rarity;
		Result.ItemType = SelectedItem.ItemType;
		Result.bIsNew = true; // This would check if item is new to player
	}

	// Add to wish history
	WishHistory.Add(Result);

	// Broadcast wish performed event
	OnWishPerformed.Broadcast(Result);

	return Result;
}

TArray<FGSWishResult> AGSWishSystem::PerformTenWishes(EGSWishType WishType)
{
	TArray<FGSWishResult> Results;
	
	for (int32 i = 0; i < 10; i++)
	{
		FGSWishResult Result = PerformSingleWish(WishType);
		Results.Add(Result);
	}

	// Broadcast ten wishes performed event
	OnTenWishesPerformed.Broadcast(Results);

	return Results;
}

void AGSWishSystem::SetCurrentWishBanner(UGSWishData* WishBanner)
{
	CurrentWishBanner = WishBanner;
}

int32 AGSWishSystem::GetPityCounter(EGSWishType WishType) const
{
	const int32* PityCounter = PityCounters.Find(WishType);
	return PityCounter ? *PityCounter : 0;
}

bool AGSWishSystem::IsGuaranteedFourStar(EGSWishType WishType) const
{
	const bool* Guaranteed = GuaranteedFourStar.Find(WishType);
	return Guaranteed ? *Guaranteed : false;
}

bool AGSWishSystem::IsGuaranteedFiveStar(EGSWishType WishType) const
{
	const bool* Guaranteed = GuaranteedFiveStar.Find(WishType);
	return Guaranteed ? *Guaranteed : false;
}

void AGSWishSystem::ClearWishHistory()
{
	WishHistory.Empty();
}

TArray<FGSWishItem> AGSWishSystem::GetWishItemsByRarity(EGSWishType WishType, EGSWishRarity Rarity) const
{
	TArray<FGSWishItem> ItemsOfRarity;
	
	// This would typically get items from the current wish banner
	// For now, return empty array as this would be implemented in Blueprint
	return ItemsOfRarity;
}

TArray<FGSWishItem> AGSWishSystem::GetRateUpItems(EGSWishType WishType) const
{
	TArray<FGSWishItem> RateUpItems;
	
	// This would typically get rate up items from the current wish banner
	// For now, return empty array as this would be implemented in Blueprint
	return RateUpItems;
}

int32 AGSWishSystem::CalculateWishCost(EGSWishType WishType, int32 WishCount) const
{
	if (WishCount == 1)
	{
		return 160; // 1 Primogem = 1 Wish
	}
	else if (WishCount == 10)
	{
		return 1600; // 10 Wishes
	}
	else
	{
		return WishCount * 160;
	}
}
