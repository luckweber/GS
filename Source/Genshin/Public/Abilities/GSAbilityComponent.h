// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GSAbilityComponent.generated.h"

UENUM(BlueprintType)
enum class EGSAbilityState : uint8
{
	Idle		UMETA(DisplayName = "Idle"),
	Activating	UMETA(DisplayName = "Activating"),
	Active		UMETA(DisplayName = "Active"),
	Cooldown	UMETA(DisplayName = "Cooldown"),
	Disabled	UMETA(DisplayName = "Disabled")
};

UENUM(BlueprintType)
enum class EGSAbilityType : uint8
{
	Instant		UMETA(DisplayName = "Instant"),
	Duration	UMETA(DisplayName = "Duration"),
	Channeled	UMETA(DisplayName = "Channeled"),
	Toggle		UMETA(DisplayName = "Toggle"),
	Passive		UMETA(DisplayName = "Passive")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAbilityData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AbilityName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AbilityDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAbilityType AbilityType = EGSAbilityType::Instant;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag ElementTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Cooldown = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Duration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ManaCost = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float StaminaCost = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Range = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Damage = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanInterrupt = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bRequiresTarget = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bRequiresLineOfSight = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanMoveWhileActive = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanUseWhileMoving = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer IgnoreTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSActiveAbility
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FGSAbilityData AbilityData;

	UPROPERTY(BlueprintReadOnly)
	EGSAbilityState AbilityState = EGSAbilityState::Idle;

	UPROPERTY(BlueprintReadOnly)
	float RemainingCooldown = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float RemainingDuration = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	bool bIsActive = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsOnCooldown = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsDisabled = false;

	UPROPERTY(BlueprintReadOnly)
	FDateTime LastUsedTime;

	UPROPERTY(BlueprintReadOnly)
	FDateTime CooldownEndTime;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSAbilityComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSAbilityComponent();

protected:
	virtual void BeginPlay() override;

	// Available abilities
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability System")
	TArray<FGSAbilityData> AvailableAbilities;

	// Active abilities
	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	TArray<FGSActiveAbility> ActiveAbilities;

	// Current ability
	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	FGSActiveAbility CurrentAbility;

	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	bool bIsUsingAbility = false;

	// Ability settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableAbilitySystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableCooldowns = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableManaSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableStaminaSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	bool bEnableGlobalCooldown = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	float GlobalCooldown = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	float GlobalCooldownTimer = 0.0f;

	// Current resources
	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	float CurrentMana = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	float MaxMana = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	float CurrentStamina = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Ability System")
	float MaxStamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	float ManaRegenRate = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ability Settings")
	float StaminaRegenRate = 10.0f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Ability management
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool ActivateAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool ActivateAbilityByTag(const FGameplayTag& AbilityTag);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool DeactivateAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool DeactivateAbilityByTag(const FGameplayTag& AbilityTag);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool ToggleAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool CanActivateAbility(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool CanActivateAbilityByTag(const FGameplayTag& AbilityTag) const;

	// Ability queries
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool IsAbilityActive(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool IsAbilityOnCooldown(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	bool IsAbilityDisabled(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	float GetAbilityCooldown(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	float GetAbilityRemainingCooldown(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	FGSActiveAbility GetActiveAbility(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	TArray<FGSActiveAbility> GetActiveAbilities() const { return ActiveAbilities; }

	// Ability data management
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void AddAbility(const FGSAbilityData& NewAbility);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void RemoveAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	FGSAbilityData GetAbilityData(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	TArray<FGSAbilityData> GetAvailableAbilities() const { return AvailableAbilities; }

	// Resource management
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void ConsumeMana(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void ConsumeStamina(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void RestoreMana(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void RestoreStamina(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	float GetCurrentMana() const { return CurrentMana; }

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	float GetMaxMana() const { return MaxMana; }

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	float GetCurrentStamina() const { return CurrentStamina; }

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	float GetMaxStamina() const { return MaxStamina; }

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	float GetManaPercentage() const;

	UFUNCTION(BlueprintCallable, Category = "Ability System")
	float GetStaminaPercentage() const;

	// Ability events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityActivated, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityDeactivated, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityCooldownStarted, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAbilityCooldownEnded, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnManaChanged, float, CurrentMana, float, MaxMana);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaminaChanged, float, CurrentStamina, float, MaxStamina);

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityActivated OnAbilityActivated;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityDeactivated OnAbilityDeactivated;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityCooldownStarted OnAbilityCooldownStarted;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnAbilityCooldownEnded OnAbilityCooldownEnded;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnManaChanged OnManaChanged;

	UPROPERTY(BlueprintAssignable, Category = "Ability System")
	FOnStaminaChanged OnStaminaChanged;

private:
	// Internal functions
	void InitializeAbilitySystem();
	void UpdateAbilities(float DeltaTime);
	void UpdateCooldowns(float DeltaTime);
	void UpdateResources(float DeltaTime);
	void ExecuteAbility(const FGSAbilityData& AbilityData);
	void StartAbilityCooldown(const FString& AbilityName, float Cooldown);
	void EndAbilityCooldown(const FString& AbilityName);
	bool ValidateAbility(const FGSAbilityData& AbilityData) const;
	bool CheckAbilityRequirements(const FGSAbilityData& AbilityData) const;
	void ResetAbilityState();
};
