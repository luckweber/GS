// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "Enemy/GSEnemyCharacter.h"
#include "GSBossSystem.generated.h"

UENUM(BlueprintType)
enum class EGSBossType : uint8
{
	WeeklyBoss	UMETA(DisplayName = "Weekly Boss"),
	DomainBoss	UMETA(DisplayName = "Domain Boss"),
	WorldBoss	UMETA(DisplayName = "World Boss"),
	EventBoss	UMETA(DisplayName = "Event Boss")
};

UENUM(BlueprintType)
enum class EGSBossDifficulty : uint8
{
	Easy		UMETA(DisplayName = "Easy"),
	Normal		UMETA(DisplayName = "Normal"),
	Hard		UMETA(DisplayName = "Hard"),
	Expert		UMETA(DisplayName = "Expert"),
	Master		UMETA(DisplayName = "Master")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSBossPhase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 PhaseNumber = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PhaseName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float HealthThreshold = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> PhaseAbilities;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float PhaseDuration = 0.0f;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSBossReward
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RewardID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RewardName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RewardType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DropRate = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsGuaranteed = false;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSBossData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSBossData();

	// Boss Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Info")
	FString BossID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Info")
	FString BossName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Info")
	FString BossDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Info")
	EGSBossType BossType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Info")
	EGSBossDifficulty Difficulty;

	// Boss Stats
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Stats")
	float BaseHealth = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Stats")
	float BaseAttack = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Stats")
	float BaseDefense = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Stats")
	int32 BossLevel = 1;

	// Boss Phases
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Phases")
	TArray<FGSBossPhase> BossPhases;

	// Boss Rewards
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Rewards")
	TArray<FGSBossReward> Rewards;

	// Boss Requirements
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Requirements")
	int32 RequiredAdventureRank = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Requirements")
	int32 RequiredResin = 40;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Requirements")
	TArray<FString> RequiredCharacters;

	// Boss Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Visual")
	UTexture2D* BossIcon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss Visual")
	USkeletalMesh* BossMesh;
};

UCLASS()
class GENSHIN_API AGSBossCharacter : public AGSEnemyCharacter
{
	GENERATED_BODY()

public:
	AGSBossCharacter();

protected:
	virtual void BeginPlay() override;

	// Boss data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss")
	UGSBossData* BossData;

	// Current phase
	UPROPERTY(BlueprintReadOnly, Category = "Boss")
	int32 CurrentPhase = 1;

	// Boss abilities
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss")
	TArray<FString> BossAbilities;

	// Boss enrage
	UPROPERTY(BlueprintReadOnly, Category = "Boss")
	bool bIsEnraged = false;

	// Boss enrage threshold
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss")
	float EnrageThreshold = 0.3f;

	// Boss enrage multiplier
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Boss")
	float EnrageMultiplier = 1.5f;

public:
	virtual void Tick(float DeltaTime) override;

	// Set boss data
	UFUNCTION(BlueprintCallable, Category = "Boss")
	void SetBossData(UGSBossData* NewBossData);

	// Get boss data
	UFUNCTION(BlueprintCallable, Category = "Boss")
	UGSBossData* GetBossData() const { return BossData; }

	// Get current phase
	UFUNCTION(BlueprintCallable, Category = "Boss")
	int32 GetCurrentPhase() const { return CurrentPhase; }

	// Set current phase
	UFUNCTION(BlueprintCallable, Category = "Boss")
	void SetCurrentPhase(int32 Phase);

	// Check if boss is enraged
	UFUNCTION(BlueprintCallable, Category = "Boss")
	bool IsEnraged() const { return bIsEnraged; }

	// Set enraged state
	UFUNCTION(BlueprintCallable, Category = "Boss")
	void SetEnraged(bool bNewEnraged);

	// Get boss abilities
	UFUNCTION(BlueprintCallable, Category = "Boss")
	TArray<FString> GetBossAbilities() const { return BossAbilities; }

	// Add boss ability
	UFUNCTION(BlueprintCallable, Category = "Boss")
	void AddBossAbility(const FString& AbilityName);

	// Remove boss ability
	UFUNCTION(BlueprintCallable, Category = "Boss")
	bool RemoveBossAbility(const FString& AbilityName);

	// Use boss ability
	UFUNCTION(BlueprintCallable, Category = "Boss")
	void UseBossAbility(const FString& AbilityName);

	// Check if should enrage
	UFUNCTION(BlueprintCallable, Category = "Boss")
	bool ShouldEnrage() const;

	// Update boss phase
	UFUNCTION(BlueprintCallable, Category = "Boss")
	void UpdateBossPhase();

	// Get boss phase data
	UFUNCTION(BlueprintCallable, Category = "Boss")
	FGSBossPhase GetBossPhaseData(int32 Phase) const;

	// Boss events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBossPhaseChanged, int32, OldPhase, int32, NewPhase);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBossEnraged, AGSBossCharacter*, Boss);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBossAbilityUsed, AGSBossCharacter*, Boss, const FString&, AbilityName);

	UPROPERTY(BlueprintAssignable, Category = "Boss")
	FOnBossPhaseChanged OnBossPhaseChanged;

	UPROPERTY(BlueprintAssignable, Category = "Boss")
	FOnBossEnraged OnBossEnraged;

	UPROPERTY(BlueprintAssignable, Category = "Boss")
	FOnBossAbilityUsed OnBossAbilityUsed;
};
