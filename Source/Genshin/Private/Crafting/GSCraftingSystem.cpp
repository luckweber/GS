// Fill out your copyright notice in the Description page of Project Settings.

#include "Crafting/GSCraftingSystem.h"
#include "Engine/World.h"

UGSCraftingData::UGSCraftingData()
{
	RecipeID = TEXT("Unknown");
	RecipeName = TEXT("Unknown Recipe");
	RecipeDescription = TEXT("A mysterious recipe");
	CraftingType = EGSCraftingType::Alchemy;
	Rarity = EGSCraftingRarity::Common;
	RequiredMora = 0;
	RequiredCraftingLevel = 1;
}

AGSCraftingSystem::AGSCraftingSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	CraftingLevel = 1;
	CraftingExperience = 0;
}

void AGSCraftingSystem::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize default crafting stations
	AvailableStations.Add(TEXT("Alchemy Table"));
	AvailableStations.Add(TEXT("Forge"));
	AvailableStations.Add(TEXT("Processing Station"));
	AvailableStations.Add(TEXT("Creation Station"));
}

void AGSCraftingSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSCraftingSystem::CraftItem(UGSCraftingData* RecipeData)
{
	if (!RecipeData)
	{
		return false;
	}

	// Check if recipe is known
	if (!IsRecipeKnown(RecipeData))
	{
		return false;
	}

	// Check if can craft recipe
	if (!CanCraftRecipe(RecipeData))
	{
		return false;
	}

	// This would typically consume materials and mora
	// For now, just add to crafting history
	
	// Add to crafting history
	CraftingHistory.Add(RecipeData->RecipeName);

	// Add crafting experience
	AddCraftingExperience(static_cast<int32>(RecipeData->Rarity) * 10); // Experience based on rarity

	// Broadcast item crafted event
	OnItemCrafted.Broadcast(RecipeData);

	return true;
}

void AGSCraftingSystem::LearnRecipe(UGSCraftingData* RecipeData)
{
	if (RecipeData && !IsRecipeKnown(RecipeData))
	{
		KnownRecipes.Add(RecipeData);
		OnRecipeLearned.Broadcast(RecipeData);
	}
}

bool AGSCraftingSystem::IsRecipeKnown(UGSCraftingData* RecipeData) const
{
	return RecipeData && KnownRecipes.Contains(RecipeData);
}

void AGSCraftingSystem::AddCraftingExperience(int32 Experience)
{
	CraftingExperience += Experience;
	
	// Check if should level up
	int32 RequiredExperience = CraftingLevel * 100; // Simple formula
	if (CraftingExperience >= RequiredExperience)
	{
		LevelUpCrafting();
	}
}

void AGSCraftingSystem::LevelUpCrafting()
{
	CraftingLevel++;
	CraftingExperience = 0;
	OnCraftingLeveledUp.Broadcast(CraftingLevel);
}

TArray<UGSCraftingData*> AGSCraftingSystem::GetRecipesByType(EGSCraftingType CraftingType) const
{
	TArray<UGSCraftingData*> RecipesOfType;
	for (UGSCraftingData* Recipe : KnownRecipes)
	{
		if (Recipe && Recipe->CraftingType == CraftingType)
		{
			RecipesOfType.Add(Recipe);
		}
	}
	return RecipesOfType;
}

TArray<UGSCraftingData*> AGSCraftingSystem::GetRecipesByRarity(EGSCraftingRarity Rarity) const
{
	TArray<UGSCraftingData*> RecipesOfRarity;
	for (UGSCraftingData* Recipe : KnownRecipes)
	{
		if (Recipe && Recipe->Rarity == Rarity)
		{
			RecipesOfRarity.Add(Recipe);
		}
	}
	return RecipesOfRarity;
}

bool AGSCraftingSystem::CanCraftRecipe(UGSCraftingData* RecipeData) const
{
	if (!RecipeData)
	{
		return false;
	}

	// Check crafting level requirement
	if (CraftingLevel < RecipeData->RequiredCraftingLevel)
	{
		return false;
	}

	// Check if has required materials
	// This would typically check inventory
	// For now, assume always true

	// Check if has required mora
	// This would typically check currency
	// For now, assume always true

	// Check if required station is available
	// This would typically check if player is at the right station
	// For now, assume always true

	return true;
}

void AGSCraftingSystem::AddCraftingStation(const FString& StationName)
{
	if (!AvailableStations.Contains(StationName))
	{
		AvailableStations.Add(StationName);
	}
}

bool AGSCraftingSystem::RemoveCraftingStation(const FString& StationName)
{
	return AvailableStations.Remove(StationName) > 0;
}

bool AGSCraftingSystem::IsStationAvailable(const FString& StationName) const
{
	return AvailableStations.Contains(StationName);
}
