// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "GSElementalSystem.generated.h"

UENUM(BlueprintType)
enum class EGSElementalReaction : uint8
{
	None			UMETA(DisplayName = "None"),
	Overloaded		UMETA(DisplayName = "Overloaded"),
	Superconduct	UMETA(DisplayName = "Superconduct"),
	ElectroCharged	UMETA(DisplayName = "Electro-Charged"),
	Swirl			UMETA(DisplayName = "Swirl"),
	Frozen			UMETA(DisplayName = "Frozen"),
	Melt			UMETA(DisplayName = "Melt"),
	Vaporize		UMETA(DisplayName = "Vaporize"),
	Burning			UMETA(DisplayName = "Burning"),
	Bloom			UMETA(DisplayName = "Bloom"),
	Hyperbloom		UMETA(DisplayName = "Hyperbloom"),
	Burgeon			UMETA(DisplayName = "Burgeon"),
	Aggravate		UMETA(DisplayName = "Aggravate"),
	Spread			UMETA(DisplayName = "Spread"),
	Crystallize		UMETA(DisplayName = "Crystallize")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSElementalReactionData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSElementalReaction ReactionType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag FirstElement;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag SecondElement;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DamageMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Duration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag EffectTag;
};

UCLASS()
class GENSHIN_API AGSElementalSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSElementalSystem();

protected:
	virtual void BeginPlay() override;

	// Elemental Reaction Data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elemental Reactions")
	TArray<FGSElementalReactionData> ElementalReactions;

	// Element Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag PyroTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag HydroTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag ElectroTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag CryoTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag AnemoTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag GeoTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag DendroTag;

public:	
	virtual void Tick(float DeltaTime) override;

	// Get elemental reaction between two elements
	UFUNCTION(BlueprintCallable, Category = "Elemental System")
	EGSElementalReaction GetElementalReaction(const FGameplayTag& FirstElement, const FGameplayTag& SecondElement) const;

	// Get reaction data
	UFUNCTION(BlueprintCallable, Category = "Elemental System")
	FGSElementalReactionData GetReactionData(EGSElementalReaction ReactionType) const;

	// Apply elemental reaction
	UFUNCTION(BlueprintCallable, Category = "Elemental System")
	void ApplyElementalReaction(AActor* Target, EGSElementalReaction ReactionType, float BaseDamage, const FGameplayTag& SourceElement);

	// Check if element can react with another
	UFUNCTION(BlueprintCallable, Category = "Elemental System")
	bool CanElementsReact(const FGameplayTag& FirstElement, const FGameplayTag& SecondElement) const;

	// Get element damage multiplier
	UFUNCTION(BlueprintCallable, Category = "Elemental System")
	float GetElementDamageMultiplier(const FGameplayTag& Element, const FGameplayTag& TargetElement) const;

	// Initialize elemental system
	UFUNCTION(BlueprintCallable, Category = "Elemental System")
	void InitializeElementalSystem();
};
