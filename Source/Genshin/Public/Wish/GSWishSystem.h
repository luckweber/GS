// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSWishSystem.generated.h"

UENUM(BlueprintType)
enum class EGSWishType : uint8
{
	CharacterEvent	UMETA(DisplayName = "Character Event Wish"),
	WeaponEvent		UMETA(DisplayName = "Weapon Event Wish"),
	Standard		UMETA(DisplayName = "Standard Wish"),
	Beginner		UMETA(DisplayName = "Beginner Wish")
};

UENUM(BlueprintType)
enum class EGSWishRarity : uint8
{
	ThreeStar	UMETA(DisplayName = "3 Star"),
	FourStar	UMETA(DisplayName = "4 Star"),
	FiveStar	UMETA(DisplayName = "5 Star")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSWishItem
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSWishRarity Rarity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemType; // Character, Weapon, etc.

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DropRate = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsRateUp = false;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSWishResult
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSWishRarity Rarity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItemType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsNew = false;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSWishData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSWishData();

	// Wish Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wish Info")
	FString WishID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wish Info")
	FString WishName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wish Info")
	FString WishDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wish Info")
	EGSWishType WishType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wish Info")
	int32 CostPerWish = 160;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wish Info")
	int32 CostPerTenWish = 1600;

	// Wish Items
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wish Items")
	TArray<FGSWishItem> WishItems;

	// Wish Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Wish Visual")
	UTexture2D* WishBanner;
};

UCLASS()
class GENSHIN_API AGSWishSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSWishSystem();

protected:
	virtual void BeginPlay() override;

	// Wish pity counters
	UPROPERTY(BlueprintReadOnly, Category = "Wish System")
	TMap<EGSWishType, int32> PityCounters;

	UPROPERTY(BlueprintReadOnly, Category = "Wish System")
	TMap<EGSWishType, bool> GuaranteedFourStar;

	UPROPERTY(BlueprintReadOnly, Category = "Wish System")
	TMap<EGSWishType, bool> GuaranteedFiveStar;

	// Wish history
	UPROPERTY(BlueprintReadOnly, Category = "Wish System")
	TArray<FGSWishResult> WishHistory;

	// Current wish banner
	UPROPERTY(BlueprintReadOnly, Category = "Wish System")
	UGSWishData* CurrentWishBanner;

public:	
	virtual void Tick(float DeltaTime) override;

	// Perform single wish
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	FGSWishResult PerformSingleWish(EGSWishType WishType);

	// Perform ten wishes
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	TArray<FGSWishResult> PerformTenWishes(EGSWishType WishType);

	// Set current wish banner
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	void SetCurrentWishBanner(UGSWishData* WishBanner);

	// Get current wish banner
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	UGSWishData* GetCurrentWishBanner() const { return CurrentWishBanner; }

	// Get pity counter
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	int32 GetPityCounter(EGSWishType WishType) const;

	// Get guaranteed status
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	bool IsGuaranteedFourStar(EGSWishType WishType) const;

	UFUNCTION(BlueprintCallable, Category = "Wish System")
	bool IsGuaranteedFiveStar(EGSWishType WishType) const;

	// Get wish history
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	TArray<FGSWishResult> GetWishHistory() const { return WishHistory; }

	// Clear wish history
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	void ClearWishHistory();

	// Get wish items by rarity
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	TArray<FGSWishItem> GetWishItemsByRarity(EGSWishType WishType, EGSWishRarity Rarity) const;

	// Get rate up items
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	TArray<FGSWishItem> GetRateUpItems(EGSWishType WishType) const;

	// Calculate wish cost
	UFUNCTION(BlueprintCallable, Category = "Wish System")
	int32 CalculateWishCost(EGSWishType WishType, int32 WishCount) const;

	// Wish events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWishPerformed, FGSWishResult, Result);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTenWishesPerformed, TArray<FGSWishResult>, Results);

	UPROPERTY(BlueprintAssignable, Category = "Wish System")
	FOnWishPerformed OnWishPerformed;

	UPROPERTY(BlueprintAssignable, Category = "Wish System")
	FOnTenWishesPerformed OnTenWishesPerformed;
};
