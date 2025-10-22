// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GSBalanceComponent.generated.h"

UENUM(BlueprintType)
enum class EGSBalanceType : uint8
{
	Damage		UMETA(DisplayName = "Damage"),
	Cost		UMETA(DisplayName = "Cost"),
	Cooldown	UMETA(DisplayName = "Cooldown"),
	Duration	UMETA(DisplayName = "Duration"),
	Range		UMETA(DisplayName = "Range"),
	Speed		UMETA(DisplayName = "Speed")
};

UENUM(BlueprintType)
enum class EGSBalanceCategory : uint8
{
	Combat		UMETA(DisplayName = "Combat"),
	Magic		UMETA(DisplayName = "Magic"),
	Movement	UMETA(DisplayName = "Movement"),
	Abilities	UMETA(DisplayName = "Abilities"),
	Equipment	UMETA(DisplayName = "Equipment"),
	General		UMETA(DisplayName = "General")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSBalanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString BalanceName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString BalanceDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSBalanceType BalanceType = EGSBalanceType::Damage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSBalanceCategory BalanceCategory = EGSBalanceCategory::Combat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag BalanceTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseValue = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MinValue = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxValue = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CurrentValue = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Multiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Additive = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsLocked = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsHidden = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSBalanceModifier
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ModifierName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ModifierDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag ModifierTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Multiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Additive = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Duration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsPermanent = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsStackable = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxStacks = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSBalanceComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSBalanceComponent();

protected:
	virtual void BeginPlay() override;

	// Balance data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance System")
	TArray<FGSBalanceData> BalanceData;

	// Active modifiers
	UPROPERTY(BlueprintReadOnly, Category = "Balance System")
	TArray<FGSBalanceModifier> ActiveModifiers;

	// Balance settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	bool bEnableBalanceSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	bool bEnableAutoBalance = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	bool bEnableBalanceModifiers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	bool bEnableBalanceEvents = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	float BalanceUpdateRate = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Balance System")
	float BalanceUpdateTimer = 0.0f;

	// Balance limits
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	float MinDamageMultiplier = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	float MaxDamageMultiplier = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	float MinCostMultiplier = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	float MaxCostMultiplier = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	float MinCooldownMultiplier = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Balance Settings")
	float MaxCooldownMultiplier = 10.0f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializeBalanceSystem();

	// Balance management
	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool SetBalanceValue(const FString& BalanceName, float NewValue);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool SetBalanceMultiplier(const FString& BalanceName, float NewMultiplier);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool SetBalanceAdditive(const FString& BalanceName, float NewAdditive);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool ResetBalanceValue(const FString& BalanceName);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool ResetAllBalanceValues();

	// Balance queries
	UFUNCTION(BlueprintCallable, Category = "Balance System")
	float GetBalanceValue(const FString& BalanceName) const;

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	float GetBalanceMultiplier(const FString& BalanceName) const;

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	float GetBalanceAdditive(const FString& BalanceName) const;

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool IsBalanceEnabled(const FString& BalanceName) const;

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool IsBalanceLocked(const FString& BalanceName) const;

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	FGSBalanceData GetBalanceData(const FString& BalanceName) const;

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	TArray<FGSBalanceData> GetAllBalanceData() const { return BalanceData; }

	// Balance modifiers
	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool ApplyModifier(const FGSBalanceModifier& Modifier);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool RemoveModifier(const FString& ModifierName);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool RemoveModifierByTag(const FGameplayTag& ModifierTag);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool RemoveAllModifiers();

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool HasModifier(const FString& ModifierName) const;

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	bool HasModifierByTag(const FGameplayTag& ModifierTag) const;

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	TArray<FGSBalanceModifier> GetActiveModifiers() const { return ActiveModifiers; }

	// Balance data management
	UFUNCTION(BlueprintCallable, Category = "Balance System")
	void AddBalanceData(const FGSBalanceData& NewBalanceData);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	void RemoveBalanceData(const FString& BalanceName);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	void UpdateBalanceData(const FString& BalanceName, const FGSBalanceData& NewBalanceData);

	// Balance settings
	UFUNCTION(BlueprintCallable, Category = "Balance System")
	void SetBalanceEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	void SetAutoBalanceEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	void SetBalanceModifiersEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Balance System")
	void SetBalanceLimits(float MinDamage, float MaxDamage, float MinCost, float MaxCost, float MinCooldown, float MaxCooldown);

	// Balance events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBalanceValueChanged, const FString&, BalanceName, float, NewValue);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBalanceMultiplierChanged, const FString&, BalanceName, float, NewMultiplier);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBalanceAdditiveChanged, const FString&, BalanceName, float, NewAdditive);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnModifierApplied, const FString&, ModifierName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnModifierRemoved, const FString&, ModifierName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBalanceReset, const FString&, BalanceName);

	UPROPERTY(BlueprintAssignable, Category = "Balance System")
	FOnBalanceValueChanged OnBalanceValueChanged;

	UPROPERTY(BlueprintAssignable, Category = "Balance System")
	FOnBalanceMultiplierChanged OnBalanceMultiplierChanged;

	UPROPERTY(BlueprintAssignable, Category = "Balance System")
	FOnBalanceAdditiveChanged OnBalanceAdditiveChanged;

	UPROPERTY(BlueprintAssignable, Category = "Balance System")
	FOnModifierApplied OnModifierApplied;

	UPROPERTY(BlueprintAssignable, Category = "Balance System")
	FOnModifierRemoved OnModifierRemoved;

	UPROPERTY(BlueprintAssignable, Category = "Balance System")
	FOnBalanceReset OnBalanceReset;

private:
	// Internal functions
	void UpdateBalance(float DeltaTime);
	void UpdateModifiers(float DeltaTime);
	void CheckModifierExpiration();
	void CalculateBalanceValue(const FString& BalanceName);
	bool ValidateBalance(const FGSBalanceData& InBalanceData) const;
	bool CheckBalanceRequirements(const FGSBalanceData& InBalanceData) const;
	void NotifyBalanceValueChanged(const FString& BalanceName, float NewValue);
	void NotifyBalanceMultiplierChanged(const FString& BalanceName, float NewMultiplier);
	void NotifyBalanceAdditiveChanged(const FString& BalanceName, float NewAdditive);
	void NotifyModifierApplied(const FString& ModifierName);
	void NotifyModifierRemoved(const FString& ModifierName);
	void NotifyBalanceReset(const FString& BalanceName);
};
