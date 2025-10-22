// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "GSMagicSystem.generated.h"

UENUM(BlueprintType)
enum class EGSMagicType : uint8
{
	Offensive	UMETA(DisplayName = "Offensive"),
	Defensive	UMETA(DisplayName = "Defensive"),
	Support		UMETA(DisplayName = "Support"),
	Healing		UMETA(DisplayName = "Healing"),
	Buff		UMETA(DisplayName = "Buff"),
	Debuff		UMETA(DisplayName = "Debuff"),
	Summon		UMETA(DisplayName = "Summon"),
	Transformation	UMETA(DisplayName = "Transformation")
};

UENUM(BlueprintType)
enum class EGSMagicSchool : uint8
{
	Pyromancy	UMETA(DisplayName = "Pyromancy"),
	Hydromancy	UMETA(DisplayName = "Hydromancy"),
	Electromancy	UMETA(DisplayName = "Electromancy"),
	Cryomancy	UMETA(DisplayName = "Cryomancy"),
	Anemomancy	UMETA(DisplayName = "Anemomancy"),
	Geomancy	UMETA(DisplayName = "Geomancy"),
	Dendromancy	UMETA(DisplayName = "Dendromancy"),
	Arcane		UMETA(DisplayName = "Arcane")
};

UENUM(BlueprintType)
enum class EGSMagicLevel : uint8
{
	Novice		UMETA(DisplayName = "Novice"),
	Apprentice	UMETA(DisplayName = "Apprentice"),
	Adept		UMETA(DisplayName = "Adept"),
	Expert		UMETA(DisplayName = "Expert"),
	Master		UMETA(DisplayName = "Master"),
	Grandmaster	UMETA(DisplayName = "Grandmaster")
};

UENUM(BlueprintType)
enum class EGSMagicState : uint8
{
	Idle		UMETA(DisplayName = "Idle"),
	Casting		UMETA(DisplayName = "Casting"),
	Channeling	UMETA(DisplayName = "Channeling"),
	Executing	UMETA(DisplayName = "Executing"),
	Cooldown	UMETA(DisplayName = "Cooldown")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSMagicEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EffectName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EffectDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag EffectTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EffectValue = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EffectDuration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EffectRange = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsInstant = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsPersistent = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSMagicSpell
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SpellName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SpellDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSMagicType MagicType = EGSMagicType::Offensive;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSMagicSchool MagicSchool = EGSMagicSchool::Arcane;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSMagicLevel MagicLevel = EGSMagicLevel::Novice;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag SpellTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ManaCost = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CastingTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CooldownTime = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SpellRange = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SpellDamage = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SpellDuration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanInterrupt = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanMoveWhileCasting = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bRequiresTarget = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bRequiresLineOfSight = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSMagicEffect> SpellEffects;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer IgnoreTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSMagicCombo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ComboName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ComboDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGameplayTag> SpellSequence;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ComboWindow = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ComboDamageMultiplier = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanInterrupt = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanCancel = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

UCLASS()
class GENSHIN_API AGSMagicSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSMagicSystem();

protected:
	virtual void BeginPlay() override;

	// Magic spells
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Magic System")
	TArray<FGSMagicSpell> AvailableSpells;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Magic System")
	TArray<FGSMagicCombo> MagicCombos;

	// Current magic state
	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	EGSMagicState MagicState = EGSMagicState::Idle;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	FGSMagicSpell CurrentSpell;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	FGSMagicCombo CurrentCombo;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	int32 CurrentComboIndex = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	float CastingTimer = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	float CooldownTimer = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	float ComboTimer = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	float CurrentMana = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	float MaxMana = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Magic System")
	float ManaRegenRate = 5.0f;

	// Magic settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Magic Settings")
	bool bEnableMagicSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Magic Settings")
	bool bEnableManaSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Magic Settings")
	bool bEnableMagicCombos = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Magic Settings")
	bool bEnableMagicVisuals = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Magic Settings")
	float DefaultManaRegenRate = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Magic Settings")
	float DefaultMaxMana = 100.0f;

public:	
	virtual void Tick(float DeltaTime) override;
	void InitializeMagicSystem();

	// Magic casting
	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool CastSpell(const FString& SpellName);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool CastSpellByTag(const FGameplayTag& SpellTag);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool CanCastSpell(const FString& SpellName) const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool CanCastSpellByTag(const FGameplayTag& SpellTag) const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void InterruptCasting();

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void CancelCasting();

	// Magic combos
	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool StartMagicCombo(const FString& ComboName);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool ExecuteComboSpell(const FGameplayTag& SpellTag);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool CanExecuteComboSpell(const FGameplayTag& SpellTag) const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void ResetMagicCombo();

	// Mana management
	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void ConsumeMana(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void RestoreMana(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void SetMaxMana(float NewMaxMana);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void SetManaRegenRate(float NewRegenRate);

	// Magic queries
	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool IsCasting() const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool IsChanneling() const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	bool IsInCooldown() const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	float GetCurrentMana() const { return CurrentMana; }

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	float GetMaxMana() const { return MaxMana; }

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	float GetManaPercentage() const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	float GetCastingProgress() const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	float GetCooldownProgress() const;

	// Spell management
	UFUNCTION(BlueprintCallable, Category = "Magic System")
	FGSMagicSpell GetSpell(const FString& SpellName) const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	FGSMagicSpell GetSpellByTag(const FGameplayTag& SpellTag) const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	TArray<FGSMagicSpell> GetAvailableSpells() const { return AvailableSpells; }

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	TArray<FGSMagicSpell> GetSpellsByType(EGSMagicType MagicType) const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	TArray<FGSMagicSpell> GetSpellsBySchool(EGSMagicSchool MagicSchool) const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	TArray<FGSMagicSpell> GetSpellsByLevel(EGSMagicLevel MagicLevel) const;

	// Spell data management
	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void AddSpell(const FGSMagicSpell& NewSpell);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void RemoveSpell(const FString& SpellName);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void UpdateSpell(const FString& SpellName, const FGSMagicSpell& NewSpell);

	// Magic combo management
	UFUNCTION(BlueprintCallable, Category = "Magic System")
	FGSMagicCombo GetMagicCombo(const FString& ComboName) const;

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	TArray<FGSMagicCombo> GetMagicCombos() const { return MagicCombos; }

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void AddMagicCombo(const FGSMagicCombo& NewCombo);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void RemoveMagicCombo(const FString& ComboName);

	UFUNCTION(BlueprintCallable, Category = "Magic System")
	void UpdateMagicCombo(const FString& ComboName, const FGSMagicCombo& NewCombo);

	// Magic events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpellStarted, const FString&, SpellName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpellCompleted, const FString&, SpellName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpellInterrupted, const FString&, SpellName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSpellCancelled, const FString&, SpellName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnManaChanged, float, CurrentMana, float, MaxMana);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMagicComboStarted, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMagicComboCompleted, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMagicComboReset, const FString&, ComboName);

	UPROPERTY(BlueprintAssignable, Category = "Magic System")
	FOnSpellStarted OnSpellStarted;

	UPROPERTY(BlueprintAssignable, Category = "Magic System")
	FOnSpellCompleted OnSpellCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Magic System")
	FOnSpellInterrupted OnSpellInterrupted;

	UPROPERTY(BlueprintAssignable, Category = "Magic System")
	FOnSpellCancelled OnSpellCancelled;

	UPROPERTY(BlueprintAssignable, Category = "Magic System")
	FOnManaChanged OnManaChanged;

	UPROPERTY(BlueprintAssignable, Category = "Magic System")
	FOnMagicComboStarted OnMagicComboStarted;

	UPROPERTY(BlueprintAssignable, Category = "Magic System")
	FOnMagicComboCompleted OnMagicComboCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Magic System")
	FOnMagicComboReset OnMagicComboReset;

private:
	// Internal functions
	void UpdateCastingTimer(float DeltaTime);
	void UpdateCooldownTimer(float DeltaTime);
	void UpdateComboTimer(float DeltaTime);
	void UpdateManaRegen(float DeltaTime);
	void CheckCastingTimeout();
	void CheckCooldownTimeout();
	void CheckComboTimeout();
	void ExecuteSpellEffects();
	bool ValidateSpell(const FGSMagicSpell& Spell) const;
	bool ValidateMagicCombo(const FGSMagicCombo& Combo) const;
};
