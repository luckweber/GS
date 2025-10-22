// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSSaveSystem.generated.h"

USTRUCT(BlueprintType)
struct GENSHIN_API FGSPlayerSaveData
{
	GENERATED_BODY()

	// Character Data
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString CharacterName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 AdventureRank = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 AdventureExperience = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Resin = 160;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Mora = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Primogems = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 GenesisCrystals = 0;

	// Character Stats
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Health = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Attack = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Defense = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Stamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxStamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Energy = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxEnergy = 100.0f;

	// Position Data
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector PlayerPosition = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FRotator PlayerRotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString CurrentLocation = TEXT("Mondstadt");

	// Inventory Data
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> InventoryItems;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<int32> InventoryQuantities;

	// Quest Data
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> ActiveQuests;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> CompletedQuests;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> FailedQuests;

	// Equipment Data
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> EquippedWeapons;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> EquippedArtifacts;

	// Progress Data
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> UnlockedLocations;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> CompletedDomains;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> KnownRecipes;

	// Timestamp
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime SaveTimestamp;
};

UCLASS()
class GENSHIN_API AGSSaveSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSSaveSystem();

protected:
	virtual void BeginPlay() override;

	// Save slots
	UPROPERTY(BlueprintReadOnly, Category = "Save System")
	TArray<FGSPlayerSaveData> SaveSlots;

	UPROPERTY(BlueprintReadOnly, Category = "Save System")
	int32 MaxSaveSlots = 10;

	// Current save slot
	UPROPERTY(BlueprintReadOnly, Category = "Save System")
	int32 CurrentSaveSlot = 0;

	// Auto save settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Save System")
	bool bAutoSaveEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Save System")
	float AutoSaveInterval = 300.0f; // 5 minutes

	UPROPERTY(BlueprintReadOnly, Category = "Save System")
	float LastAutoSaveTime = 0.0f;

	// Save file path
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Save System")
	FString SaveDirectory = TEXT("SaveGames");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Save System")
	FString SaveFilePrefix = TEXT("GenshinSave");

public:	
	virtual void Tick(float DeltaTime) override;

	// Save game
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool SaveGame(int32 SlotIndex = -1);

	// Load game
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool LoadGame(int32 SlotIndex);

	// Delete save
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool DeleteSave(int32 SlotIndex);

	// Check if save exists
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool DoesSaveExist(int32 SlotIndex) const;

	// Get save data
	UFUNCTION(BlueprintCallable, Category = "Save System")
	FGSPlayerSaveData GetSaveData(int32 SlotIndex) const;

	// Set save data
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SetSaveData(int32 SlotIndex, const FGSPlayerSaveData& SaveData);

	// Get all save slots
	UFUNCTION(BlueprintCallable, Category = "Save System")
	TArray<FGSPlayerSaveData> GetAllSaveSlots() const { return SaveSlots; }

	// Get current save slot
	UFUNCTION(BlueprintCallable, Category = "Save System")
	int32 GetCurrentSaveSlot() const { return CurrentSaveSlot; }

	// Set current save slot
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SetCurrentSaveSlot(int32 SlotIndex);

	// Auto save
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void AutoSave();

	// Check if auto save is enabled
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool IsAutoSaveEnabled() const { return bAutoSaveEnabled; }

	// Set auto save enabled
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SetAutoSaveEnabled(bool bEnabled);

	// Get auto save interval
	UFUNCTION(BlueprintCallable, Category = "Save System")
	float GetAutoSaveInterval() const { return AutoSaveInterval; }

	// Set auto save interval
	UFUNCTION(BlueprintCallable, Category = "Save System")
	void SetAutoSaveInterval(float Interval);

	// Get save file path
	UFUNCTION(BlueprintCallable, Category = "Save System")
	FString GetSaveFilePath(int32 SlotIndex) const;

	// Export save data
	UFUNCTION(BlueprintCallable, Category = "Save System")
	FString ExportSaveData(int32 SlotIndex) const;

	// Import save data
	UFUNCTION(BlueprintCallable, Category = "Save System")
	bool ImportSaveData(int32 SlotIndex, const FString& SaveData);

	// Save events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameSaved, int32, SlotIndex);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameLoaded, int32, SlotIndex);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSaveDeleted, int32, SlotIndex);

	UPROPERTY(BlueprintAssignable, Category = "Save System")
	FOnGameSaved OnGameSaved;

	UPROPERTY(BlueprintAssignable, Category = "Save System")
	FOnGameLoaded OnGameLoaded;

	UPROPERTY(BlueprintAssignable, Category = "Save System")
	FOnSaveDeleted OnSaveDeleted;
};
