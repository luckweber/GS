// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSAchievementSystem.generated.h"

UENUM(BlueprintType)
enum class EGSAchievementType : uint8
{
	Progress		UMETA(DisplayName = "Progress Achievement"),
	Combat			UMETA(DisplayName = "Combat Achievement"),
	Exploration		UMETA(DisplayName = "Exploration Achievement"),
	Collection		UMETA(DisplayName = "Collection Achievement"),
	Social			UMETA(DisplayName = "Social Achievement"),
	Special			UMETA(DisplayName = "Special Achievement")
};

UENUM(BlueprintType)
enum class EGSAchievementRarity : uint8
{
	Common		UMETA(DisplayName = "Common"),
	Uncommon	UMETA(DisplayName = "Uncommon"),
	Rare		UMETA(DisplayName = "Rare"),
	Epic		UMETA(DisplayName = "Epic"),
	Legendary	UMETA(DisplayName = "Legendary")
};

UENUM(BlueprintType)
enum class EGSAchievementStatus : uint8
{
	Locked		UMETA(DisplayName = "Locked"),
	Unlocked	UMETA(DisplayName = "Unlocked"),
	Completed	UMETA(DisplayName = "Completed"),
	Claimed		UMETA(DisplayName = "Claimed")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAchievementReward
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
	bool bIsClaimed = false;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAchievementProgress
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AchievementID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentProgress = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredProgress = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAchievementStatus Status = EGSAchievementStatus::Locked;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime UnlockDate;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime CompletionDate;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime ClaimDate;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSAchievementData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSAchievementData();

	// Achievement Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Info")
	FString AchievementID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Info")
	FString AchievementName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Info")
	FString AchievementDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Info")
	EGSAchievementType AchievementType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Info")
	EGSAchievementRarity Rarity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Info")
	FString Category;

	// Achievement Requirements
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Requirements")
	int32 RequiredProgress = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Requirements")
	int32 RequiredAdventureRank = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Requirements")
	TArray<FString> RequiredAchievements;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Requirements")
	TArray<FString> RequiredQuests;

	// Achievement Rewards
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Rewards")
	TArray<FGSAchievementReward> Rewards;

	// Achievement Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Visual")
	UTexture2D* AchievementIcon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Visual")
	UTexture2D* AchievementBanner;

	// Achievement Settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Settings")
	bool bIsHidden = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Settings")
	bool bIsSecret = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Settings")
	bool bIsRepeatable = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Achievement Settings")
	int32 MaxCompletions = 1;
};

UCLASS()
class GENSHIN_API AGSAchievementSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSAchievementSystem();

protected:
	virtual void BeginPlay() override;

	// Available achievements
	UPROPERTY(BlueprintReadOnly, Category = "Achievement System")
	TArray<UGSAchievementData*> AvailableAchievements;

	// Player progress
	UPROPERTY(BlueprintReadOnly, Category = "Achievement System")
	TArray<FGSAchievementProgress> PlayerProgress;

	// Completed achievements
	UPROPERTY(BlueprintReadOnly, Category = "Achievement System")
	TArray<FString> CompletedAchievements;

	// Claimed achievements
	UPROPERTY(BlueprintReadOnly, Category = "Achievement System")
	TArray<FString> ClaimedAchievements;

	// Achievement categories
	UPROPERTY(BlueprintReadOnly, Category = "Achievement System")
	TArray<FString> AchievementCategories;

	// Achievement points
	UPROPERTY(BlueprintReadOnly, Category = "Achievement System")
	int32 TotalAchievementPoints = 0;

	// Achievement level
	UPROPERTY(BlueprintReadOnly, Category = "Achievement System")
	int32 AchievementLevel = 1;

	// Achievement experience
	UPROPERTY(BlueprintReadOnly, Category = "Achievement System")
	int32 AchievementExperience = 0;

public:	
	virtual void Tick(float DeltaTime) override;

	// Update achievement progress
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool UpdateAchievementProgress(const FString& AchievementID, int32 Progress);

	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool UpdateAchievementProgressByType(EGSAchievementType AchievementType, int32 Progress);

	// Complete achievement
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool CompleteAchievement(const FString& AchievementID);

	// Claim achievement
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool ClaimAchievement(const FString& AchievementID);

	// Check if achievement is unlocked
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool IsAchievementUnlocked(const FString& AchievementID) const;

	// Check if achievement is completed
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool IsAchievementCompleted(const FString& AchievementID) const;

	// Check if achievement is claimed
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool IsAchievementClaimed(const FString& AchievementID) const;

	// Get achievement progress
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	FGSAchievementProgress GetAchievementProgress(const FString& AchievementID) const;

	// Get achievement data
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	UGSAchievementData* GetAchievementData(const FString& AchievementID) const;

	// Get achievements by type
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	TArray<UGSAchievementData*> GetAchievementsByType(EGSAchievementType AchievementType) const;

	// Get achievements by category
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	TArray<UGSAchievementData*> GetAchievementsByCategory(const FString& Category) const;

	// Get achievements by rarity
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	TArray<UGSAchievementData*> GetAchievementsByRarity(EGSAchievementRarity Rarity) const;

	// Get available achievements
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	TArray<UGSAchievementData*> GetAvailableAchievements() const { return AvailableAchievements; }

	// Get completed achievements
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	TArray<FString> GetCompletedAchievements() const { return CompletedAchievements; }

	// Get claimed achievements
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	TArray<FString> GetClaimedAchievements() const { return ClaimedAchievements; }

	// Get achievement categories
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	TArray<FString> GetAchievementCategories() const { return AchievementCategories; }

	// Get total achievement points
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	int32 GetTotalAchievementPoints() const { return TotalAchievementPoints; }

	// Get achievement level
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	int32 GetAchievementLevel() const { return AchievementLevel; }

	// Get achievement experience
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	int32 GetAchievementExperience() const { return AchievementExperience; }

	// Add achievement
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	void AddAchievement(UGSAchievementData* AchievementData);

	// Remove achievement
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool RemoveAchievement(UGSAchievementData* AchievementData);

	// Check if can unlock achievement
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool CanUnlockAchievement(const FString& AchievementID) const;

	// Check if can complete achievement
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool CanCompleteAchievement(const FString& AchievementID) const;

	// Check if can claim achievement
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool CanClaimAchievement(const FString& AchievementID) const;

	// Get achievement rewards
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	TArray<FGSAchievementReward> GetAchievementRewards(const FString& AchievementID) const;

	// Claim achievement reward
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	bool ClaimAchievementReward(const FString& AchievementID, const FString& RewardID);

	// Get achievement statistics
	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	int32 GetAchievementCount() const;

	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	int32 GetCompletedAchievementCount() const;

	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	int32 GetClaimedAchievementCount() const;

	UFUNCTION(BlueprintCallable, Category = "Achievement System")
	float GetAchievementCompletionPercentage() const;

	// Achievement events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAchievementUnlocked, const FString&, AchievementID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAchievementCompleted, const FString&, AchievementID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAchievementClaimed, const FString&, AchievementID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAchievementProgressUpdated, const FString&, AchievementID);

	UPROPERTY(BlueprintAssignable, Category = "Achievement System")
	FOnAchievementUnlocked OnAchievementUnlocked;

	UPROPERTY(BlueprintAssignable, Category = "Achievement System")
	FOnAchievementCompleted OnAchievementCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Achievement System")
	FOnAchievementClaimed OnAchievementClaimed;

	UPROPERTY(BlueprintAssignable, Category = "Achievement System")
	FOnAchievementProgressUpdated OnAchievementProgressUpdated;
};
