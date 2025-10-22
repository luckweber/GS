// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSConstellationSystem.generated.h"

USTRUCT(BlueprintType)
struct GENSHIN_API FGSConstellationLevel
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Level = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString LevelName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString LevelDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AbilityName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AbilityDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> RequiredMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredStellaFortuna = 1;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSConstellationData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSConstellationData();

	// Constellation Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Constellation Info")
	FString CharacterID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Constellation Info")
	FString ConstellationName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Constellation Info")
	FString ConstellationDescription;

	// Constellation Levels
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Constellation Levels")
	TArray<FGSConstellationLevel> ConstellationLevels;

	// Constellation Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Constellation Visual")
	UTexture2D* ConstellationIcon;
};

UCLASS()
class GENSHIN_API AGSConstellationSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSConstellationSystem();

protected:
	virtual void BeginPlay() override;

	// Character constellations
	UPROPERTY(BlueprintReadOnly, Category = "Constellation System")
	TMap<FString, int32> CharacterConstellations;

	// Stella Fortuna currency
	UPROPERTY(BlueprintReadOnly, Category = "Constellation System")
	TMap<FString, int32> StellaFortuna;

public:	
	virtual void Tick(float DeltaTime) override;

	// Unlock constellation level
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	bool UnlockConstellationLevel(const FString& CharacterID, int32 Level);

	// Get constellation level
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	int32 GetConstellationLevel(const FString& CharacterID) const;

	// Check if constellation level is unlocked
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	bool IsConstellationLevelUnlocked(const FString& CharacterID, int32 Level) const;

	// Add Stella Fortuna
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	void AddStellaFortuna(const FString& CharacterID, int32 Amount);

	// Get Stella Fortuna
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	int32 GetStellaFortuna(const FString& CharacterID) const;

	// Spend Stella Fortuna
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	bool SpendStellaFortuna(const FString& CharacterID, int32 Amount);

	// Get constellation data
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	UGSConstellationData* GetConstellationData(const FString& CharacterID) const;

	// Get all constellation levels for character
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	TArray<FGSConstellationLevel> GetConstellationLevels(const FString& CharacterID) const;

	// Get constellation level data
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	FGSConstellationLevel GetConstellationLevelData(const FString& CharacterID, int32 Level) const;

	// Check if can unlock constellation level
	UFUNCTION(BlueprintCallable, Category = "Constellation System")
	bool CanUnlockConstellationLevel(const FString& CharacterID, int32 Level) const;

	// Constellation events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnConstellationUnlocked, const FString&, CharacterID, int32, Level);

	UPROPERTY(BlueprintAssignable, Category = "Constellation System")
	FOnConstellationUnlocked OnConstellationUnlocked;
};
