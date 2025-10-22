// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSCookingSystem.generated.h"

UENUM(BlueprintType)
enum class EGSCookingRarity : uint8
{
	OneStar		UMETA(DisplayName = "1 Star"),
	TwoStar		UMETA(DisplayName = "2 Star"),
	ThreeStar	UMETA(DisplayName = "3 Star"),
	FourStar	UMETA(DisplayName = "4 Star"),
	FiveStar	UMETA(DisplayName = "5 Star")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCookingIngredient
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString IngredientID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsOptional = false;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCookingEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EffectName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EffectDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EffectValue = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EffectDuration = 0.0f;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSCookingData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSCookingData();

	// Cooking Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Info")
	FString RecipeID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Info")
	FString RecipeName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Info")
	FString RecipeDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Info")
	EGSCookingRarity Rarity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Info")
	FString RecipeType;

	// Cooking Ingredients
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Ingredients")
	TArray<FGSCookingIngredient> Ingredients;

	// Cooking Effects
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Effects")
	TArray<FGSCookingEffect> Effects;

	// Cooking Requirements
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Requirements")
	int32 RequiredCookingLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Requirements")
	int32 RequiredMora = 0;

	// Cooking Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooking Visual")
	UTexture2D* RecipeIcon;
};

UCLASS()
class GENSHIN_API AGSCookingSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSCookingSystem();

protected:
	virtual void BeginPlay() override;

	// Cooking level
	UPROPERTY(BlueprintReadOnly, Category = "Cooking System")
	int32 CookingLevel = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Cooking System")
	int32 CookingExperience = 0;

	// Known recipes
	UPROPERTY(BlueprintReadOnly, Category = "Cooking System")
	TArray<UGSCookingData*> KnownRecipes;

	// Cooking history
	UPROPERTY(BlueprintReadOnly, Category = "Cooking System")
	TArray<FString> CookingHistory;

public:	
	virtual void Tick(float DeltaTime) override;

	// Cook recipe
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	bool CookRecipe(UGSCookingData* RecipeData);

	// Learn recipe
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	void LearnRecipe(UGSCookingData* RecipeData);

	// Check if recipe is known
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	bool IsRecipeKnown(UGSCookingData* RecipeData) const;

	// Get cooking level
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	int32 GetCookingLevel() const { return CookingLevel; }

	// Get cooking experience
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	int32 GetCookingExperience() const { return CookingExperience; }

	// Add cooking experience
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	void AddCookingExperience(int32 Experience);

	// Level up cooking
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	void LevelUpCooking();

	// Get known recipes
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	TArray<UGSCookingData*> GetKnownRecipes() const { return KnownRecipes; }

	// Get recipes by rarity
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	TArray<UGSCookingData*> GetRecipesByRarity(EGSCookingRarity Rarity) const;

	// Get recipes by type
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	TArray<UGSCookingData*> GetRecipesByType(const FString& RecipeType) const;

	// Check if can cook recipe
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	bool CanCookRecipe(UGSCookingData* RecipeData) const;

	// Get cooking history
	UFUNCTION(BlueprintCallable, Category = "Cooking System")
	TArray<FString> GetCookingHistory() const { return CookingHistory; }

	// Cooking events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRecipeCooked, UGSCookingData*, RecipeData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRecipeLearned, UGSCookingData*, RecipeData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCookingLeveledUp, int32, NewLevel);

	UPROPERTY(BlueprintAssignable, Category = "Cooking System")
	FOnRecipeCooked OnRecipeCooked;

	UPROPERTY(BlueprintAssignable, Category = "Cooking System")
	FOnRecipeLearned OnRecipeLearned;

	UPROPERTY(BlueprintAssignable, Category = "Cooking System")
	FOnCookingLeveledUp OnCookingLeveledUp;
};
