// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSWeaponSystem.generated.h"

UENUM(BlueprintType)
enum class EGSWeaponRarity : uint8
{
	OneStar		UMETA(DisplayName = "1 Star"),
	TwoStar		UMETA(DisplayName = "2 Star"),
	ThreeStar	UMETA(DisplayName = "3 Star"),
	FourStar	UMETA(DisplayName = "4 Star"),
	FiveStar	UMETA(DisplayName = "5 Star")
};

UENUM(BlueprintType)
enum class EGSWeaponType : uint8
{
	Sword		UMETA(DisplayName = "Sword"),
	Claymore	UMETA(DisplayName = "Claymore"),
	Polearm		UMETA(DisplayName = "Polearm"),
	Catalyst	UMETA(DisplayName = "Catalyst"),
	Bow			UMETA(DisplayName = "Bow")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSWeaponStats
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseAttack = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AttackPercent = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CriticalRate = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CriticalDamage = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ElementalMastery = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EnergyRecharge = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float HPPercent = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DefensePercent = 0.0f;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSWeaponRefinement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RefinementLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float PassiveEffectValue = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PassiveEffectDescription;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSWeaponData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSWeaponData();

	// Weapon Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Info")
	FString WeaponID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Info")
	FString WeaponName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Info")
	FString WeaponDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Info")
	EGSWeaponRarity Rarity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Info")
	EGSWeaponType WeaponType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Info")
	FString WeaponSeries;

	// Weapon Stats
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Stats")
	FGSWeaponStats BaseStats;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Stats")
	TArray<FGSWeaponStats> LevelStats;

	// Weapon Passive
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Passive")
	FString PassiveName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Passive")
	FString PassiveDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Passive")
	TArray<FGSWeaponRefinement> RefinementLevels;

	// Weapon Materials
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Materials")
	TArray<FString> AscensionMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Materials")
	TArray<FString> RefinementMaterials;

	// Weapon Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Visual")
	UTexture2D* WeaponIcon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon Visual")
	UStaticMesh* WeaponMesh;
};

UCLASS()
class GENSHIN_API AGSWeaponSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSWeaponSystem();

protected:
	virtual void BeginPlay() override;

	// Equipped weapons
	UPROPERTY(BlueprintReadOnly, Category = "Weapon System")
	TMap<FString, UGSWeaponData*> EquippedWeapons;

	// Weapon inventory
	UPROPERTY(BlueprintReadOnly, Category = "Weapon System")
	TArray<UGSWeaponData*> WeaponInventory;

	// Weapon levels
	UPROPERTY(BlueprintReadOnly, Category = "Weapon System")
	TMap<FString, int32> WeaponLevels;

	// Weapon refinements
	UPROPERTY(BlueprintReadOnly, Category = "Weapon System")
	TMap<FString, int32> WeaponRefinements;

public:	
	virtual void Tick(float DeltaTime) override;

	// Equip weapon
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	bool EquipWeapon(const FString& CharacterID, UGSWeaponData* WeaponData);

	// Unequip weapon
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	bool UnequipWeapon(const FString& CharacterID);

	// Get equipped weapon
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	UGSWeaponData* GetEquippedWeapon(const FString& CharacterID) const;

	// Add weapon to inventory
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	void AddWeaponToInventory(UGSWeaponData* WeaponData);

	// Remove weapon from inventory
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	bool RemoveWeaponFromInventory(UGSWeaponData* WeaponData);

	// Level up weapon
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	bool LevelUpWeapon(const FString& WeaponID, int32 Levels = 1);

	// Refine weapon
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	bool RefineWeapon(const FString& WeaponID);

	// Get weapon level
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	int32 GetWeaponLevel(const FString& WeaponID) const;

	// Get weapon refinement
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	int32 GetWeaponRefinement(const FString& WeaponID) const;

	// Get weapon stats at level
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	FGSWeaponStats GetWeaponStatsAtLevel(UGSWeaponData* WeaponData, int32 Level) const;

	// Get weapon inventory
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	TArray<UGSWeaponData*> GetWeaponInventory() const { return WeaponInventory; }

	// Get weapons by rarity
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	TArray<UGSWeaponData*> GetWeaponsByRarity(EGSWeaponRarity Rarity) const;

	// Get weapons by type
	UFUNCTION(BlueprintCallable, Category = "Weapon System")
	TArray<UGSWeaponData*> GetWeaponsByType(EGSWeaponType WeaponType) const;

	// Weapon events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWeaponEquipped, const FString&, CharacterID, UGSWeaponData*, WeaponData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWeaponLeveledUp, const FString&, WeaponID, int32, NewLevel);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnWeaponRefined, const FString&, WeaponID, int32, NewRefinement);

	UPROPERTY(BlueprintAssignable, Category = "Weapon System")
	FOnWeaponEquipped OnWeaponEquipped;

	UPROPERTY(BlueprintAssignable, Category = "Weapon System")
	FOnWeaponLeveledUp OnWeaponLeveledUp;

	UPROPERTY(BlueprintAssignable, Category = "Weapon System")
	FOnWeaponRefined OnWeaponRefined;
};
