// Fill out your copyright notice in the Description page of Project Settings.

#include "Cooking/GSCookingSystem.h"
#include "Engine/World.h"

UGSCookingData::UGSCookingData()
{
	RecipeID = TEXT("Unknown");
	RecipeName = TEXT("Unknown Recipe");
	RecipeDescription = TEXT("A mysterious recipe");
	Rarity = EGSCookingRarity::OneStar;
	RecipeType = TEXT("Unknown");
	RequiredCookingLevel = 1;
	RequiredMora = 0;
}

AGSCookingSystem::AGSCookingSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	CookingLevel = 1;
	CookingExperience = 0;
}

void AGSCookingSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSCookingSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSCookingSystem::CookRecipe(UGSCookingData* RecipeData)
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

	// Check if can cook recipe
	if (!CanCookRecipe(RecipeData))
	{
		return false;
	}

	// This would typically consume ingredients and mora
	// For now, just add to cooking history
	
	// Add to cooking history
	CookingHistory.Add(RecipeData->RecipeName);

	// Add cooking experience
	AddCookingExperience(static_cast<int32>(RecipeData->Rarity) * 10); // Experience based on rarity

	// Broadcast recipe cooked event
	OnRecipeCooked.Broadcast(RecipeData);

	return true;
}

void AGSCookingSystem::LearnRecipe(UGSCookingData* RecipeData)
{
	if (RecipeData && !IsRecipeKnown(RecipeData))
	{
		KnownRecipes.Add(RecipeData);
		OnRecipeLearned.Broadcast(RecipeData);
	}
}

bool AGSCookingSystem::IsRecipeKnown(UGSCookingData* RecipeData) const
{
	return RecipeData && KnownRecipes.Contains(RecipeData);
}

void AGSCookingSystem::AddCookingExperience(int32 Experience)
{
	CookingExperience += Experience;
	
	// Check if should level up
	int32 RequiredExperience = CookingLevel * 100; // Simple formula
	if (CookingExperience >= RequiredExperience)
	{
		LevelUpCooking();
	}
}

void AGSCookingSystem::LevelUpCooking()
{
	CookingLevel++;
	CookingExperience = 0;
	OnCookingLeveledUp.Broadcast(CookingLevel);
}

TArray<UGSCookingData*> AGSCookingSystem::GetRecipesByRarity(EGSCookingRarity Rarity) const
{
	TArray<UGSCookingData*> RecipesOfRarity;
	for (UGSCookingData* Recipe : KnownRecipes)
	{
		if (Recipe && Recipe->Rarity == Rarity)
		{
			RecipesOfRarity.Add(Recipe);
		}
	}
	return RecipesOfRarity;
}

TArray<UGSCookingData*> AGSCookingSystem::GetRecipesByType(const FString& RecipeType) const
{
	TArray<UGSCookingData*> RecipesOfType;
	for (UGSCookingData* Recipe : KnownRecipes)
	{
		if (Recipe && Recipe->RecipeType == RecipeType)
		{
			RecipesOfType.Add(Recipe);
		}
	}
	return RecipesOfType;
}

bool AGSCookingSystem::CanCookRecipe(UGSCookingData* RecipeData) const
{
	if (!RecipeData)
	{
		return false;
	}

	// Check cooking level requirement
	if (CookingLevel < RecipeData->RequiredCookingLevel)
	{
		return false;
	}

	// Check if has required ingredients
	// This would typically check inventory
	// For now, assume always true

	// Check if has required mora
	// This would typically check currency
	// For now, assume always true

	return true;
}
