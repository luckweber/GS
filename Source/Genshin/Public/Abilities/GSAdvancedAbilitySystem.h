// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "GSAdvancedAbilitySystem.generated.h"

UENUM(BlueprintType)
enum class EGSAbilityCategory : uint8
{
	Combat		UMETA(DisplayName = "Combat"),
	Magic		UMETA(DisplayName = "Magic"),
	Support		UMETA(DisplayName = "Support"),
	Passive		UMETA(DisplayName = "Passive"),
	Ultimate	UMETA(DisplayName = "Ultimate"),
	Special		UMETA(DisplayName = "Special")
};

UENUM(BlueprintType)
enum class EGSAdvancedAbilityType : uint8
{
	Active		UMETA(DisplayName = "Active"),
	Passive		UMETA(DisplayName = "Passive"),
	Toggle		UMETA(DisplayName = "Toggle"),
	Channeled	UMETA(DisplayName = "Channeled"),
	Ultimate	UMETA(DisplayName = "Ultimate")
};

UENUM(BlueprintType)
enum class EGSAbilityRank : uint8
{
	Novice		UMETA(DisplayName = "Novice"),
	Apprentice	UMETA(DisplayName = "Apprentice"),
	Adept		UMETA(DisplayName = "Adept"),
	Expert		UMETA(DisplayName = "Expert"),
	Master		UMETA(DisplayName = "Master"),
	Grandmaster	UMETA(DisplayName = "Grandmaster")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAbilityRequirement
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RequirementName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RequirementDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag RequirementTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredPoints = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsRequired = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsPrerequisite = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer IgnoreTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAbilityUpgrade
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString UpgradeName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString UpgradeDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag UpgradeTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 UpgradeLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 UpgradeCost = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DamageMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CooldownReduction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ManaCostReduction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float RangeIncrease = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DurationIncrease = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bUnlocksNewEffect = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer NewTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAdvancedAbility
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AbilityName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AbilityDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAbilityCategory AbilityCategory = EGSAbilityCategory::Combat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAdvancedAbilityType AbilityType = EGSAdvancedAbilityType::Active;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAbilityRank AbilityRank = EGSAbilityRank::Novice;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag ElementTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseDamage = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseCooldown = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseManaCost = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseRange = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseDuration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxLevel = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentLevel = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 UpgradePoints = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsUnlocked = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsActive = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanUpgrade = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSAbilityRequirement> Requirements;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSAbilityUpgrade> Upgrades;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer IgnoreTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAbilityTree
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString TreeName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString TreeDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAbilityCategory TreeCategory = EGSAbilityCategory::Combat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSAdvancedAbility> Abilities;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxPoints = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentPoints = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 AvailablePoints = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsUnlocked = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

UCLASS()
class GENSHIN_API AGSAdvancedAbilitySystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSAdvancedAbilitySystem();

protected:
	virtual void BeginPlay() override;

	// Ability trees
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability System")
	TArray<FGSAbilityTree> AbilityTrees;

	// Current abilities
	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	TArray<FGSAdvancedAbility> UnlockedAbilities;

	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	TArray<FGSAdvancedAbility> ActiveAbilities;

	// Ability points
	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	int32 TotalAbilityPoints = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	int32 AvailableAbilityPoints = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	int32 SpentAbilityPoints = 0;

	// Ability settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableAbilitySystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableAbilityTrees = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableAbilityUpgrades = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnablePassiveAbilities = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableUltimateAbilities = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	int32 DefaultAbilityPoints = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	int32 MaxAbilityPoints = 1000;

public:	
	virtual void Tick(float DeltaTime) override;

	// Ability management
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool UnlockAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool LockAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool ActivateAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool DeactivateAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool ToggleAbility(const FString& AbilityName);

	// Ability upgrades
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool UpgradeAbility(const FString& AbilityName, int32 UpgradeLevel = 1);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool CanUpgradeAbility(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	int32 GetAbilityUpgradeCost(const FString& AbilityName, int32 UpgradeLevel = 1) const;

	// Ability queries
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool IsAbilityUnlocked(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool IsAbilityActive(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool CanUnlockAbility(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool CanActivateAbility(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	int32 GetAbilityLevel(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	int32 GetAbilityMaxLevel(const FString& AbilityName) const;

	// Ability data
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	FGSAdvancedAbility GetAbility(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	TArray<FGSAdvancedAbility> GetAbilitiesByCategory(EGSAbilityCategory Category) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	TArray<FGSAdvancedAbility> GetAbilitiesByType(EGSAdvancedAbilityType Type) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	TArray<FGSAdvancedAbility> GetAbilitiesByRank(EGSAbilityRank Rank) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	TArray<FGSAdvancedAbility> GetUnlockedAbilities() const { return UnlockedAbilities; }

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	TArray<FGSAdvancedAbility> GetActiveAbilities() const { return ActiveAbilities; }

	// Ability tree management
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	FGSAbilityTree GetAbilityTree(const FString& TreeName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	TArray<FGSAbilityTree> GetAbilityTrees() const { return AbilityTrees; }

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool UnlockAbilityTree(const FString& TreeName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool CanUnlockAbilityTree(const FString& TreeName) const;

	// Ability points
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void AddAbilityPoints(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void SpendAbilityPoints(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void RefundAbilityPoints(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	int32 GetTotalAbilityPoints() const { return TotalAbilityPoints; }

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	int32 GetAvailableAbilityPoints() const { return AvailableAbilityPoints; }

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	int32 GetSpentAbilityPoints() const { return SpentAbilityPoints; }

	// Ability system management
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void AddAbility(const FGSAdvancedAbility& NewAbility);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void RemoveAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void UpdateAbility(const FString& AbilityName, const FGSAdvancedAbility& NewAbility);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void AddAbilityTree(const FGSAbilityTree& NewTree);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void RemoveAbilityTree(const FString& TreeName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void UpdateAbilityTree(const FString& TreeName, const FGSAbilityTree& NewTree);

	// Ability events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityUnlocked, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityLocked, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityActivated, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityDeactivated, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAbilityUpgraded, const FString&, AbilityName, int32, NewLevel);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAbilityPointsChanged, int32, TotalPoints, int32, AvailablePoints);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityTreeUnlocked, const FString&, TreeName);

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityUnlocked OnAbilityUnlocked;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityLocked OnAbilityLocked;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityActivated OnAbilityActivated;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityDeactivated OnAbilityDeactivated;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityUpgraded OnAbilityUpgraded;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityPointsChanged OnAbilityPointsChanged;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityTreeUnlocked OnAbilityTreeUnlocked;

private:
	// Internal functions
	void InitializeAbilitySystem();
	void UpdateAbilityStates();
	void CheckAbilityRequirements();
	void CalculateAbilityPoints();
	bool ValidateAbility(const FGSAdvancedAbility& Ability) const;
	bool ValidateAbilityTree(const FGSAbilityTree& Tree) const;
	bool CheckAbilityRequirements(const FGSAdvancedAbility& Ability) const;
	bool CheckAbilityTreeRequirements(const FGSAbilityTree& Tree) const;
};
