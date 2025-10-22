// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSCraftingSystem.generated.h"

UENUM(BlueprintType)
enum class EGSCraftingType : uint8
{
	Alchemy		UMETA(DisplayName = "Alchemy"),
	Forge		UMETA(DisplayName = "Forge"),
	Processing	UMETA(DisplayName = "Processing"),
	Creation	UMETA(DisplayName = "Creation")
};

UENUM(BlueprintType)
enum class EGSCraftingRarity : uint8
{
	Common		UMETA(DisplayName = "Common"),
	Uncommon	UMETA(DisplayName = "Uncommon"),
	Rare		UMETA(DisplayName = "Rare"),
	Epic		UMETA(DisplayName = "Epic"),
	Legendary	UMETA(DisplayName = "Legendary")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCraftingMaterial
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString MaterialID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsOptional = false;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCraftingResult
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ResultID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ResultName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ResultType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSCraftingRarity Rarity;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSCraftingData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSCraftingData();

	// Crafting Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Info")
	FString RecipeID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Info")
	FString RecipeName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Info")
	FString RecipeDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Info")
	EGSCraftingType CraftingType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Info")
	EGSCraftingRarity Rarity;

	// Crafting Requirements
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Requirements")
	TArray<FGSCraftingMaterial> RequiredMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Requirements")
	int32 RequiredMora = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Requirements")
	int32 RequiredCraftingLevel = 1;

	// Crafting Results
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Results")
	TArray<FGSCraftingResult> Results;

	// Crafting Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crafting Visual")
	UTexture2D* RecipeIcon;
};

UCLASS()
class GENSHIN_API AGSCraftingSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSCraftingSystem();

protected:
	virtual void BeginPlay() override;

	// Crafting level
	UPROPERTY(BlueprintReadOnly, Category = "Crafting System")
	int32 CraftingLevel = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Crafting System")
	int32 CraftingExperience = 0;

	// Known recipes
	UPROPERTY(BlueprintReadOnly, Category = "Crafting System")
	TArray<UGSCraftingData*> KnownRecipes;

	// Crafting history
	UPROPERTY(BlueprintReadOnly, Category = "Crafting System")
	TArray<FString> CraftingHistory;

	// Crafting stations
	UPROPERTY(BlueprintReadOnly, Category = "Crafting System")
	TArray<FString> AvailableStations;

public:	
	virtual void Tick(float DeltaTime) override;

	// Craft item
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	bool CraftItem(UGSCraftingData* RecipeData);

	// Learn recipe
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	void LearnRecipe(UGSCraftingData* RecipeData);

	// Check if recipe is known
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	bool IsRecipeKnown(UGSCraftingData* RecipeData) const;

	// Get crafting level
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	int32 GetCraftingLevel() const { return CraftingLevel; }

	// Get crafting experience
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	int32 GetCraftingExperience() const { return CraftingExperience; }

	// Add crafting experience
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	void AddCraftingExperience(int32 Experience);

	// Level up crafting
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	void LevelUpCrafting();

	// Get known recipes
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	TArray<UGSCraftingData*> GetKnownRecipes() const { return KnownRecipes; }

	// Get recipes by type
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	TArray<UGSCraftingData*> GetRecipesByType(EGSCraftingType CraftingType) const;

	// Get recipes by rarity
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	TArray<UGSCraftingData*> GetRecipesByRarity(EGSCraftingRarity Rarity) const;

	// Check if can craft recipe
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	bool CanCraftRecipe(UGSCraftingData* RecipeData) const;

	// Get crafting history
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	TArray<FString> GetCraftingHistory() const { return CraftingHistory; }

	// Add crafting station
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	void AddCraftingStation(const FString& StationName);

	// Remove crafting station
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	bool RemoveCraftingStation(const FString& StationName);

	// Check if station is available
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	bool IsStationAvailable(const FString& StationName) const;

	// Get available stations
	UFUNCTION(BlueprintCallable, Category = "Crafting System")
	TArray<FString> GetAvailableStations() const { return AvailableStations; }

	// Crafting events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnItemCrafted, UGSCraftingData*, RecipeData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRecipeLearned, UGSCraftingData*, RecipeData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCraftingLeveledUp, int32, NewLevel);

	UPROPERTY(BlueprintAssignable, Category = "Crafting System")
	FOnItemCrafted OnItemCrafted;

	UPROPERTY(BlueprintAssignable, Category = "Crafting System")
	FOnRecipeLearned OnRecipeLearned;

	UPROPERTY(BlueprintAssignable, Category = "Crafting System")
	FOnCraftingLeveledUp OnCraftingLeveledUp;
};
