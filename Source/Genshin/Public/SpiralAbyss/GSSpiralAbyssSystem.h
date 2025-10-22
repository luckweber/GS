// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSSpiralAbyssSystem.generated.h"

UENUM(BlueprintType)
enum class EGSSpiralAbyssFloor : uint8
{
	Floor1		UMETA(DisplayName = "Floor 1"),
	Floor2		UMETA(DisplayName = "Floor 2"),
	Floor3		UMETA(DisplayName = "Floor 3"),
	Floor4		UMETA(DisplayName = "Floor 4"),
	Floor5		UMETA(DisplayName = "Floor 5"),
	Floor6		UMETA(DisplayName = "Floor 6"),
	Floor7		UMETA(DisplayName = "Floor 7"),
	Floor8		UMETA(DisplayName = "Floor 8"),
	Floor9		UMETA(DisplayName = "Floor 9"),
	Floor10		UMETA(DisplayName = "Floor 10"),
	Floor11		UMETA(DisplayName = "Floor 11"),
	Floor12		UMETA(DisplayName = "Floor 12")
};

UENUM(BlueprintType)
enum class EGSSpiralAbyssChamber : uint8
{
	Chamber1	UMETA(DisplayName = "Chamber 1"),
	Chamber2	UMETA(DisplayName = "Chamber 2"),
	Chamber3	UMETA(DisplayName = "Chamber 3")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSSpiralAbyssEnemy
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnemyID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnemyName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 EnemyLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EnemyHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector SpawnLocation;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSSpiralAbyssChamberData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSSpiralAbyssChamber ChamberNumber;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ChamberName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ChamberDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSSpiralAbyssEnemy> Enemies;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TimeLimit = 300.0f; // 5 minutes

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredStars = 1;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSSpiralAbyssFloorData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSSpiralAbyssFloor FloorNumber;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString FloorName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString FloorDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSSpiralAbyssChamberData> Chambers;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredAdventureRank = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> Rewards;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSSpiralAbyssProgress
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSSpiralAbyssFloor FloorNumber;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSSpiralAbyssChamber ChamberNumber;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 StarsEarned = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsCompleted = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CompletionTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime CompletionDate;
};

UCLASS()
class GENSHIN_API AGSSpiralAbyssSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSSpiralAbyssSystem();

protected:
	virtual void BeginPlay() override;

	// Spiral Abyss floors
	UPROPERTY(BlueprintReadOnly, Category = "Spiral Abyss System")
	TArray<FGSSpiralAbyssFloorData> SpiralAbyssFloors;

	// Player progress
	UPROPERTY(BlueprintReadOnly, Category = "Spiral Abyss System")
	TArray<FGSSpiralAbyssProgress> PlayerProgress;

	// Current floor
	UPROPERTY(BlueprintReadOnly, Category = "Spiral Abyss System")
	EGSSpiralAbyssFloor CurrentFloor = EGSSpiralAbyssFloor::Floor1;

	// Current chamber
	UPROPERTY(BlueprintReadOnly, Category = "Spiral Abyss System")
	EGSSpiralAbyssChamber CurrentChamber = EGSSpiralAbyssChamber::Chamber1;

	// Total stars earned
	UPROPERTY(BlueprintReadOnly, Category = "Spiral Abyss System")
	int32 TotalStarsEarned = 0;

	// Reset date
	UPROPERTY(BlueprintReadOnly, Category = "Spiral Abyss System")
	FDateTime ResetDate;

	// Reset interval (in days)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spiral Abyss System")
	int32 ResetIntervalDays = 15;

public:	
	virtual void Tick(float DeltaTime) override;

	// Start floor
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	bool StartFloor(EGSSpiralAbyssFloor FloorNumber);

	// Start chamber
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	bool StartChamber(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber);

	// Complete chamber
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	bool CompleteChamber(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber, int32 StarsEarned, float CompletionTime);

	// Get floor data
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	FGSSpiralAbyssFloorData GetFloorData(EGSSpiralAbyssFloor FloorNumber) const;

	// Get chamber data
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	FGSSpiralAbyssChamberData GetChamberData(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber) const;

	// Get player progress
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	FGSSpiralAbyssProgress GetPlayerProgress(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber) const;

	// Check if floor is unlocked
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	bool IsFloorUnlocked(EGSSpiralAbyssFloor FloorNumber) const;

	// Check if chamber is completed
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	bool IsChamberCompleted(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber) const;

	// Get total stars earned
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	int32 GetTotalStarsEarned() const { return TotalStarsEarned; }

	// Get stars earned for floor
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	int32 GetStarsEarnedForFloor(EGSSpiralAbyssFloor FloorNumber) const;

	// Get all floors
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	TArray<FGSSpiralAbyssFloorData> GetAllFloors() const { return SpiralAbyssFloors; }

	// Get player progress for all floors
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	TArray<FGSSpiralAbyssProgress> GetAllPlayerProgress() const { return PlayerProgress; }

	// Check if should reset
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	bool ShouldReset() const;

	// Reset spiral abyss
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	void ResetSpiralAbyss();

	// Get reset date
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	FDateTime GetResetDate() const { return ResetDate; }

	// Get days until reset
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	int32 GetDaysUntilReset() const;

	// Initialize spiral abyss
	UFUNCTION(BlueprintCallable, Category = "Spiral Abyss System")
	void InitializeSpiralAbyss();

	// Spiral Abyss events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFloorStarted, EGSSpiralAbyssFloor, FloorNumber);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnChamberCompleted, EGSSpiralAbyssFloor, FloorNumber, EGSSpiralAbyssChamber, ChamberNumber);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpiralAbyssReset, FDateTime, ResetDate);

	UPROPERTY(BlueprintAssignable, Category = "Spiral Abyss System")
	FOnFloorStarted OnFloorStarted;

	UPROPERTY(BlueprintAssignable, Category = "Spiral Abyss System")
	FOnChamberCompleted OnChamberCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Spiral Abyss System")
	FOnSpiralAbyssReset OnSpiralAbyssReset;
};
