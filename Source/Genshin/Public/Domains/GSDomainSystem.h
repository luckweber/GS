// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSDomainSystem.generated.h"

UENUM(BlueprintType)
enum class EGSDomainType : uint8
{
	Artifact	UMETA(DisplayName = "Artifact Domain"),
	Weapon		UMETA(DisplayName = "Weapon Domain"),
	Talent		UMETA(DisplayName = "Talent Domain"),
	Boss		UMETA(DisplayName = "Boss Domain"),
	LeyLine		UMETA(DisplayName = "Ley Line Domain")
};

UENUM(BlueprintType)
enum class EGSDomainDifficulty : uint8
{
	Level1		UMETA(DisplayName = "Level 1"),
	Level2		UMETA(DisplayName = "Level 2"),
	Level3		UMETA(DisplayName = "Level 3"),
	Level4		UMETA(DisplayName = "Level 4"),
	Level5		UMETA(DisplayName = "Level 5")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSDomainReward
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
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSDomainEnemy
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnemyID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnemyName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 EnemyLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector SpawnLocation;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSDomainData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSDomainData();

	// Domain Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Info")
	FString DomainID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Info")
	FString DomainName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Info")
	FString DomainDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Info")
	EGSDomainType DomainType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Info")
	EGSDomainDifficulty Difficulty;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Info")
	FString Region;

	// Domain Requirements
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Requirements")
	int32 RequiredAdventureRank = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Requirements")
	int32 RequiredResin = 20;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Requirements")
	TArray<FString> RequiredCharacters;

	// Domain Content
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Content")
	TArray<FGSDomainEnemy> Enemies;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Content")
	TArray<FGSDomainReward> Rewards;

	// Domain Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Domain Visual")
	UTexture2D* DomainIcon;
};

UCLASS()
class GENSHIN_API AGSDomainSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSDomainSystem();

protected:
	virtual void BeginPlay() override;

	// Available domains
	UPROPERTY(BlueprintReadOnly, Category = "Domain System")
	TArray<UGSDomainData*> AvailableDomains;

	// Completed domains
	UPROPERTY(BlueprintReadOnly, Category = "Domain System")
	TArray<FString> CompletedDomains;

	// Domain progress
	UPROPERTY(BlueprintReadOnly, Category = "Domain System")
	TMap<FString, int32> DomainProgress;

public:	
	virtual void Tick(float DeltaTime) override;

	// Start domain
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	bool StartDomain(UGSDomainData* DomainData);

	// Complete domain
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	bool CompleteDomain(UGSDomainData* DomainData);

	// Fail domain
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	bool FailDomain(UGSDomainData* DomainData);

	// Get domain rewards
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	TArray<FGSDomainReward> GetDomainRewards(UGSDomainData* DomainData) const;

	// Check if domain is available
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	bool IsDomainAvailable(UGSDomainData* DomainData) const;

	// Check if domain is completed
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	bool IsDomainCompleted(UGSDomainData* DomainData) const;

	// Get domain progress
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	int32 GetDomainProgress(UGSDomainData* DomainData) const;

	// Set domain progress
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	void SetDomainProgress(UGSDomainData* DomainData, int32 Progress);

	// Get available domains
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	TArray<UGSDomainData*> GetAvailableDomains() const { return AvailableDomains; }

	// Get domains by type
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	TArray<UGSDomainData*> GetDomainsByType(EGSDomainType DomainType) const;

	// Get domains by difficulty
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	TArray<UGSDomainData*> GetDomainsByDifficulty(EGSDomainDifficulty Difficulty) const;

	// Get domains by region
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	TArray<UGSDomainData*> GetDomainsByRegion(const FString& Region) const;

	// Add domain to available
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	void AddDomain(UGSDomainData* DomainData);

	// Remove domain from available
	UFUNCTION(BlueprintCallable, Category = "Domain System")
	bool RemoveDomain(UGSDomainData* DomainData);

	// Domain events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDomainStarted, UGSDomainData*, DomainData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDomainCompleted, UGSDomainData*, DomainData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDomainFailed, UGSDomainData*, DomainData);

	UPROPERTY(BlueprintAssignable, Category = "Domain System")
	FOnDomainStarted OnDomainStarted;

	UPROPERTY(BlueprintAssignable, Category = "Domain System")
	FOnDomainCompleted OnDomainCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Domain System")
	FOnDomainFailed OnDomainFailed;
};
