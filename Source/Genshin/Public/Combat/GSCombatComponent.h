// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GameplayAbilities/Public/GameplayEffectTypes.h"
#include "GSCombatComponent.generated.h"

UENUM(BlueprintType)
enum class EGSCombatState : uint8
{
	Idle		UMETA(DisplayName = "Idle"),
	Attacking	UMETA(DisplayName = "Attacking"),
	Casting		UMETA(DisplayName = "Casting"),
	Channeling	UMETA(DisplayName = "Channeling"),
	Parrying	UMETA(DisplayName = "Parrying"),
	Dodging		UMETA(DisplayName = "Dodging"),
	Stunned		UMETA(DisplayName = "Stunned"),
	Dead		UMETA(DisplayName = "Dead")
};

UENUM(BlueprintType)
enum class EGSCombatAction : uint8
{
	None		UMETA(DisplayName = "None"),
	Attack		UMETA(DisplayName = "Attack"),
	Block		UMETA(DisplayName = "Block"),
	Parry		UMETA(DisplayName = "Parry"),
	Dodge		UMETA(DisplayName = "Dodge"),
	Counter		UMETA(DisplayName = "Counter")
};

UENUM(BlueprintType)
enum class EGSCombatType : uint8
{
	Melee		UMETA(DisplayName = "Melee"),
	Ranged		UMETA(DisplayName = "Ranged"),
	Magic		UMETA(DisplayName = "Magic"),
	Hybrid		UMETA(DisplayName = "Hybrid")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCombatStats
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseDamage = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AttackSpeed = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CriticalChance = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CriticalMultiplier = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ElementalMastery = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ElementalRecharge = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float PhysicalResistance = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ElementalResistance = 0.0f;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCombatAbility
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AbilityName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AbilityDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag ElementTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Damage = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Cooldown = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ManaCost = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Range = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Duration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanInterrupt = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bRequiresTarget = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsChanneled = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSParryData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ParryWindow = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ParryCooldown = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float CounterDamageMultiplier = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanParry = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ParryTimer = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ParryCooldownTimer = 0.0f;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSDodgeData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DodgeDistance = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DodgeDuration = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DodgeCooldown = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bCanDodge = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DodgeTimer = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DodgeCooldownTimer = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector DodgeDirection = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DodgeSpeed = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bDodgeInvincibility = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bDodgeCanInterrupt = true;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSComboChain
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString ComboName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<FGameplayTag> ComboSequence;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ComboWindow = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float DamageMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 ComboStep = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsActive = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ComboTimer = 0.0f;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSActiveCombo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGSComboChain ComboChain;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float TimeRemaining = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 CurrentStep = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bIsActive = false;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSCombatComponent();

protected:
	void InitializeCombatSystem();
	virtual void BeginPlay() override;

	// Combat state
	UPROPERTY(BlueprintReadOnly, Category = "Combat State")
	EGSCombatState CombatState = EGSCombatState::Idle;

	UPROPERTY(BlueprintReadOnly, Category = "Combat State")
	EGSCombatType CombatType = EGSCombatType::Melee;

	// Combat stats
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Stats")
	FGSCombatStats CombatStats;

	// Available abilities
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat Abilities")
	TArray<FGSCombatAbility> AvailableAbilities;

	// Current ability
	UPROPERTY(BlueprintReadOnly, Category = "Combat State")
	FGSCombatAbility CurrentAbility;

	UPROPERTY(BlueprintReadOnly, Category = "Combat State")
	bool bIsAbilityActive = false;

	UPROPERTY(BlueprintReadOnly, Category = "Combat State")
	float AbilityTimer = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat State")
	float CooldownTimer = 0.0f;

	// Combat settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat Settings")
	bool bEnableCombat = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat Settings")
	bool bEnableAbilities = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat Settings")
	bool bEnableCooldowns = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat Settings")
	bool bEnableManaSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat Settings")
	float GlobalCooldown = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat State")
	float GlobalCooldownTimer = 0.0f;

	// Parry and Dodge systems
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Defense")
	FGSParryData ParryData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Defense")
	FGSDodgeData DodgeData;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Defense")
	bool bIsParrying = false;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Defense")
	bool bIsDodging = false;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Defense")
	AActor* ParryTarget = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Defense")
	FVector DodgeStartLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Defense")
	FVector DodgeTargetLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Defense")
	bool bIsDodgeMoving = false;

	// Combo system
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Combos")
	TArray<FGSComboChain> AvailableCombos;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Combos")
	FGSActiveCombo ActiveCombo;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Combos")
	int32 ComboCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Combos")
	float ComboMultiplier = 1.0f;

	// Advanced Cooldown System
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Cooldowns")
	float GlobalCooldownReduction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Cooldowns")
	float AbilityCooldownReduction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Cooldowns")
	float UltimateCooldownReduction = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Cooldowns")
	TMap<FGameplayTag, float> AbilityCooldowns;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Cooldowns")
	TMap<FString, float> AbilityCooldownsByName;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Cooldowns")
	bool bGlobalCooldownActive = false;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Cooldowns")
	float GlobalCooldownTimeRemaining = 0.0f;

	// Advanced Resource System
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Resources")
	float MaxMana = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Resources")
	float CurrentMana = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Resources")
	float MaxStamina = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Resources")
	float CurrentStamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Resources")
	float MaxEnergy = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Resources")
	float CurrentEnergy = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Resources")
	float ManaRegenRate = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Resources")
	float StaminaRegenRate = 15.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat Resources")
	float EnergyRegenRate = 5.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Resources")
	bool bManaRegenActive = true;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Resources")
	bool bStaminaRegenActive = true;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Resources")
	bool bEnergyRegenActive = true;

	// Target system
	UPROPERTY(BlueprintReadOnly, Category = "Combat Target")
	AActor* CurrentTarget = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "Combat Target")
	TArray<AActor*> NearbyEnemies;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat Settings")
	float DetectionRange = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat Settings")
	float AttackRange = 200.0f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Combat actions
	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool StartAttack(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool StartAttackByTag(const FGameplayTag& AbilityTag);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StopAttack();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void InterruptAttack();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool CanAttack(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool CanAttackByTag(const FGameplayTag& AbilityTag) const;

	// Parry and Dodge actions
	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	bool TryParry(AActor* Target);

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	bool TryDodge(FVector Direction);

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	bool TryCounterAttack(AActor* Target);

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	void StopParry();

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	void StopDodge();

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	bool CanParry() const;

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	bool CanDodge() const;

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	bool IsParrying() const { return bIsParrying; }

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	bool IsDodging() const { return bIsDodging; }

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	void SetParryData(const FGSParryData& NewParryData);

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	void SetDodgeData(const FGSDodgeData& NewDodgeData);

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	FGSParryData GetParryData() const { return ParryData; }

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	FGSDodgeData GetDodgeData() const { return DodgeData; }

	// Dodge movement functions
	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	void SetDodgeSpeed(float NewSpeed);

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	void SetDodgeInvincibility(bool bInvincible);

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	void SetDodgeCanInterrupt(bool bCanInterrupt);

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	bool IsDodgeMoving() const { return bIsDodgeMoving; }

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	FVector GetDodgeStartLocation() const { return DodgeStartLocation; }

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	FVector GetDodgeTargetLocation() const { return DodgeTargetLocation; }

	UFUNCTION(BlueprintCallable, Category = "Combat Defense")
	float GetDodgeProgress() const;

	// Combo system functions
	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	void AddComboChain(const FGSComboChain& ComboChain);

	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	void RemoveComboChain(const FString& ComboName);

	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	bool TryExecuteCombo(FGameplayTag AbilityTag);

	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	void ResetComboChain();

	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	FGSActiveCombo GetActiveCombo() const { return ActiveCombo; }

	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	int32 GetComboCount() const { return ComboCount; }

	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	float GetComboMultiplier() const { return ComboMultiplier; }

	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	bool IsComboActive() const;

	UFUNCTION(BlueprintCallable, Category = "Combat Combos")
	void SetComboMultiplier(float NewMultiplier);

	// Advanced Cooldown System functions
	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void SetGlobalCooldownReduction(float Reduction);

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void SetAbilityCooldownReduction(float Reduction);

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void SetUltimateCooldownReduction(float Reduction);

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void StartAbilityCooldown(FGameplayTag AbilityTag, float CooldownTime);

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void StartAbilityCooldownByName(const FString& AbilityName, float CooldownTime);

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void StartGlobalCooldown(float CooldownTime);

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	bool IsAbilityOnCooldown(FGameplayTag AbilityTag) const;

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	bool IsAbilityOnCooldownByName(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	bool IsGlobalCooldownActive() const { return bGlobalCooldownActive; }

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	float GetAbilityCooldownRemaining(FGameplayTag AbilityTag) const;

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	float GetAbilityCooldownRemainingByName(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	float GetGlobalCooldownRemaining() const { return GlobalCooldownTimeRemaining; }

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void ReduceAllCooldowns(float ReductionAmount);

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void ResetAllCooldowns();

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void ResetAbilityCooldown(FGameplayTag AbilityTag);

	UFUNCTION(BlueprintCallable, Category = "Combat Cooldowns")
	void ResetAbilityCooldownByName(const FString& AbilityName);

	// Advanced Resource System functions
	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetMaxMana(float NewMaxMana);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetMaxStamina(float NewMaxStamina);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetMaxEnergy(float NewMaxEnergy);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetManaRegenRate(float NewRate);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetStaminaRegenRate(float NewRate);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetEnergyRegenRate(float NewRate);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	bool ConsumeMana(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	bool ConsumeStamina(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	bool ConsumeEnergy(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void RestoreMana(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void RestoreStamina(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void RestoreEnergy(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetMana(float NewMana);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetStamina(float NewStamina);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetEnergy(float NewEnergy);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetMana() const { return CurrentMana; }

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetStamina() const { return CurrentStamina; }

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetEnergy() const { return CurrentEnergy; }

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetMaxMana() const { return MaxMana; }

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetMaxStamina() const { return MaxStamina; }

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetMaxEnergy() const { return MaxEnergy; }

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetManaPercentage() const;

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetStaminaPercentage() const;

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	float GetEnergyPercentage() const;

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	bool HasEnoughMana(float Amount) const;

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	bool HasEnoughStamina(float Amount) const;

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	bool HasEnoughEnergy(float Amount) const;

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetManaRegenActive(bool bActive);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetStaminaRegenActive(bool bActive);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void SetEnergyRegenActive(bool bActive);

	UFUNCTION(BlueprintCallable, Category = "Combat Resources")
	void RestoreAllResources();

	// Target management
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetTarget(AActor* NewTarget);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	AActor* GetCurrentTarget() const { return CurrentTarget; }

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ClearTarget();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void FindNearbyEnemies();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	TArray<AActor*> GetNearbyEnemies() const { return NearbyEnemies; }

	UFUNCTION(BlueprintCallable, Category = "Combat")
	AActor* FindNearestEnemy() const;

	// Ability management
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void AddAbility(const FGSCombatAbility& NewAbility);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void RemoveAbility(const FString& AbilityName);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	FGSCombatAbility GetAbility(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	TArray<FGSCombatAbility> GetAvailableAbilities() const { return AvailableAbilities; }

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool HasAbility(const FString& AbilityName) const;
	bool IsAbilityOnCooldown(const FString& AbilityName) const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsCombatAbilityOnCooldown(const FString& AbilityName) const;

	// Combat queries
	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsAttacking() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsCasting() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsChanneling() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsStunned() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsDead() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	EGSCombatState GetCombatState() const { return CombatState; }

	UFUNCTION(BlueprintCallable, Category = "Combat")
	EGSCombatType GetCombatType() const { return CombatType; }

	UFUNCTION(BlueprintCallable, Category = "Combat")
	FGSCombatStats GetCombatStats() const { return CombatStats; }

	// Combat state management
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetCombatState(EGSCombatState NewState);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetCombatType(EGSCombatType NewType);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetCombatStats(const FGSCombatStats& NewStats);

	// Damage calculation
	UFUNCTION(BlueprintCallable, Category = "Combat")
	float CalculateDamage(const FGSCombatAbility& Ability, AActor* Target) const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool IsCriticalHit() const;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	float GetCriticalMultiplier() const;

	// Combat events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttackStarted, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttackCompleted, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttackInterrupted, const FString&, AbilityName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamageDealt, AActor*, Target, float, Damage);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetChanged, AActor*, NewTarget);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombatStateChanged, EGSCombatState, NewState);

	// Parry and Dodge events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnParryStarted, AActor*, Target);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnParryCompleted, AActor*, Target);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnParryFailed, AActor*, Target);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDodgeStarted, FVector, Direction);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDodgeCompleted, FVector, Direction);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCounterAttack, AActor*, Target);

	// Combo events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboStarted, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboStep, int32, Step);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboCompleted, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboFailed, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboReset, int32, ComboCount);

	// Cooldown events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCooldownStarted, FGameplayTag, AbilityTag, float, CooldownTime);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCooldownCompleted, FGameplayTag, AbilityTag);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGlobalCooldownStarted, float, CooldownTime);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGlobalCooldownCompleted, float, CooldownTime);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCooldownReduced, float, ReductionAmount);

	// Resource events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnManaChanged, float, NewMana, float, MaxMana);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaminaChanged, float, NewStamina, float, MaxStamina);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnergyChanged, float, NewEnergy, float, MaxEnergy);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnManaDepleted, float, Amount);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaminaDepleted, float, Amount);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnergyDepleted, float, Amount);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnManaRestored, float, Amount);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaminaRestored, float, Amount);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnergyRestored, float, Amount);

	UPROPERTY(BlueprintAssignable, Category = "Combat Events")
	FOnAttackStarted OnAttackStarted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Events")
	FOnAttackCompleted OnAttackCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Events")
	FOnAttackInterrupted OnAttackInterrupted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Events")
	FOnDamageDealt OnDamageDealt;

	UPROPERTY(BlueprintAssignable, Category = "Combat Events")
	FOnTargetChanged OnTargetChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat Events")
	FOnCombatStateChanged OnCombatStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat Defense Events")
	FOnParryStarted OnParryStarted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Defense Events")
	FOnParryCompleted OnParryCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Defense Events")
	FOnParryFailed OnParryFailed;

	UPROPERTY(BlueprintAssignable, Category = "Combat Defense Events")
	FOnDodgeStarted OnDodgeStarted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Defense Events")
	FOnDodgeCompleted OnDodgeCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Defense Events")
	FOnCounterAttack OnCounterAttack;

	UPROPERTY(BlueprintAssignable, Category = "Combat Combo Events")
	FOnComboStarted OnComboStarted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Combo Events")
	FOnComboStep OnComboStep;

	UPROPERTY(BlueprintAssignable, Category = "Combat Combo Events")
	FOnComboCompleted OnComboCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Combo Events")
	FOnComboFailed OnComboFailed;

	UPROPERTY(BlueprintAssignable, Category = "Combat Combo Events")
	FOnComboReset OnComboReset;

	UPROPERTY(BlueprintAssignable, Category = "Combat Cooldown Events")
	FOnCooldownStarted OnCooldownStarted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Cooldown Events")
	FOnCooldownCompleted OnCooldownCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Cooldown Events")
	FOnGlobalCooldownStarted OnGlobalCooldownStarted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Cooldown Events")
	FOnGlobalCooldownCompleted OnGlobalCooldownCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Cooldown Events")
	FOnCooldownReduced OnCooldownReduced;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnManaChanged OnManaChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnStaminaChanged OnStaminaChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnEnergyChanged OnEnergyChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnManaDepleted OnManaDepleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnStaminaDepleted OnStaminaDepleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnEnergyDepleted OnEnergyDepleted;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnManaRestored OnManaRestored;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnStaminaRestored OnStaminaRestored;

	UPROPERTY(BlueprintAssignable, Category = "Combat Resource Events")
	FOnEnergyRestored OnEnergyRestored;

private:
	// Internal functions
	void UpdateCombatTimers(float DeltaTime);
	void UpdateTargetSystem();
	void CheckAbilityCooldowns();
	void ExecuteAbility(const FGSCombatAbility& Ability);
	void ApplyDamage(AActor* Target, float Damage);
	bool ValidateAbility(const FGSCombatAbility& Ability) const;
	bool CheckAbilityRequirements(const FGSCombatAbility& Ability) const;
	void ResetCombatState();

	// Parry and Dodge internal functions
	void UpdateParrySystem(float DeltaTime);
	void UpdateDodgeSystem(float DeltaTime);
	void ProcessParryWindow(float DeltaTime);
	void ProcessDodgeMovement(float DeltaTime);
	void CompleteParry();
	void CompleteDodge();
	void FailParry();
	void FailDodge();
	bool IsInParryWindow() const;
	bool IsInDodgeWindow() const;

	// Dodge movement internal functions
	void StartDodgeMovement(FVector Direction);
	void UpdateDodgeMovement(float DeltaTime);
	void StopDodgeMovement();
	void CalculateDodgeTarget(FVector Direction);
	bool CanStartDodge() const;
	bool IsDodgeMovementComplete() const;

	// Combo system internal functions
	void UpdateComboSystem(float DeltaTime);
	void ProcessComboStep(FGameplayTag AbilityTag);
	void CompleteCombo();
	void FailCombo();
	void ResetCombo();
	bool IsValidComboStep(FGameplayTag AbilityTag) const;
	FGSComboChain* FindComboChain(const FString& ComboName);
	void StartCombo(const FGSComboChain& ComboChain);

	// Cooldown system internal functions
	void UpdateCooldownSystem(float DeltaTime);
	void UpdateAbilityCooldowns(float DeltaTime);
	void UpdateGlobalCooldown(float DeltaTime);
	void CompleteAbilityCooldown(FGameplayTag AbilityTag);
	void CompleteGlobalCooldown();
	float CalculateReducedCooldown(float BaseCooldown, float Reduction) const;
	void ApplyCooldownReduction(float ReductionAmount);

	// Resource system internal functions
	void UpdateResourceSystem(float DeltaTime);
	void UpdateManaRegen(float DeltaTime);
	void UpdateStaminaRegen(float DeltaTime);
	void UpdateEnergyRegen(float DeltaTime);
	void ClampResources();
	void BroadcastManaChanged();
	void BroadcastStaminaChanged();
	void BroadcastEnergyChanged();
};
