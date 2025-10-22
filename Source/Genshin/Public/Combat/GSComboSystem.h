// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "GSComboSystem.generated.h"

UENUM(BlueprintType)
enum class EGSComboType : uint8
{
	Normal		UMETA(DisplayName = "Normal Combo"),
	Charged		UMETA(DisplayName = "Charged Combo"),
	Plunging	UMETA(DisplayName = "Plunging Combo"),
	Elemental	UMETA(DisplayName = "Elemental Combo"),
	Special		UMETA(DisplayName = "Special Combo")
};

UENUM(BlueprintType)
enum class EGSComboState : uint8
{
	Idle		UMETA(DisplayName = "Idle"),
	Active		UMETA(DisplayName = "Active"),
	Charging	UMETA(DisplayName = "Charging"),
	Executing	UMETA(DisplayName = "Executing"),
	Cooldown	UMETA(DisplayName = "Cooldown")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSComboStep
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 StepIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString StepName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString StepDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag InputTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DamageMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TimingWindow = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AnimationDuration = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanCancel = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanHold = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float HoldTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSComboSystemChain
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ChainName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ChainDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSComboType ComboType = EGSComboType::Normal;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSComboStep> ComboSteps;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TotalDuration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TotalDamageMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanInterrupt = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanCancel = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RemovalTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSComboData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ComboName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ComboDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSComboType ComboType = EGSComboType::Normal;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSComboSystemChain> ComboChains;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ComboWindow = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ComboResetTime = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxComboCount = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ComboDamageBonus = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanExtendCombo = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanResetCombo = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

UCLASS()
class GENSHIN_API AGSComboSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSComboSystem();

protected:
	virtual void BeginPlay() override;

	// Combo data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo System")
	TArray<FGSComboData> ComboData;

	// Current combo state
	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	EGSComboState ComboState = EGSComboState::Idle;

	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	FGSComboData CurrentCombo;

	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	FGSComboSystemChain CurrentChain;

	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	FGSComboStep CurrentStep;

	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	int32 CurrentComboCount = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	int32 CurrentStepIndex = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	float ComboTimer = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	float StepTimer = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Combo System")
	float ComboDamageMultiplier = 1.0f;

	// Combo settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo Settings")
	float DefaultComboWindow = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo Settings")
	float DefaultComboResetTime = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo Settings")
	int32 DefaultMaxComboCount = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo Settings")
	float DefaultComboDamageBonus = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo Settings")
	bool bEnableComboSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo Settings")
	bool bEnableComboTiming = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo Settings")
	bool bEnableComboDamage = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combo Settings")
	bool bEnableComboVisuals = true;

public:	
	virtual void Tick(float DeltaTime) override;
	void InitializeComboSystem();

	// Combo management
	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool StartCombo(const FString& ComboName);

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool ExecuteComboStep(const FGameplayTag& InputTag);

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool CanExecuteComboStep(const FGameplayTag& InputTag) const;

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	void ResetCombo();

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	void CancelCombo();

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	void ExtendCombo();

	// Combo queries
	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool IsComboActive() const;

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool IsComboCharging() const;

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool IsComboExecuting() const;

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool IsComboInCooldown() const;

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	int32 GetCurrentComboCount() const { return CurrentComboCount; }

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	int32 GetCurrentStepIndex() const { return CurrentStepIndex; }

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	float GetComboTimer() const { return ComboTimer; }

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	float GetStepTimer() const { return StepTimer; }

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	float GetComboDamageMultiplier() const { return ComboDamageMultiplier; }

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	FGSComboData GetCurrentCombo() const { return CurrentCombo; }

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	FGSComboSystemChain GetCurrentChain() const { return CurrentChain; }

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	FGSComboStep GetCurrentStep() const { return CurrentStep; }

	// Combo data management
	UFUNCTION(BlueprintCallable, Category = "Combo System")
	FGSComboData GetComboData(const FString& ComboName) const;

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	TArray<FGSComboData> GetAllComboData() const { return ComboData; }

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	void AddComboData(const FGSComboData& NewComboData);

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	void RemoveComboData(const FString& ComboName);

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	void UpdateComboData(const FString& ComboName, const FGSComboData& NewComboData);

	// Combo validation
	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool IsComboValid(const FString& ComboName) const;

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool CanStartCombo(const FString& ComboName) const;

	UFUNCTION(BlueprintCallable, Category = "Combo System")
	bool CanExecuteStep(const FGameplayTag& InputTag) const;

	// Combo events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboStarted, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnComboStepExecuted, const FString&, ComboName, int32, StepIndex);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboCompleted, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboReset, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComboCancelled, const FString&, ComboName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnComboExtended, const FString&, ComboName, int32, NewComboCount);

	UPROPERTY(BlueprintAssignable, Category = "Combo System")
	FOnComboStarted OnComboStarted;

	UPROPERTY(BlueprintAssignable, Category = "Combo System")
	FOnComboStepExecuted OnComboStepExecuted;

	UPROPERTY(BlueprintAssignable, Category = "Combo System")
	FOnComboCompleted OnComboCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Combo System")
	FOnComboReset OnComboReset;

	UPROPERTY(BlueprintAssignable, Category = "Combo System")
	FOnComboCancelled OnComboCancelled;

	UPROPERTY(BlueprintAssignable, Category = "Combo System")
	FOnComboExtended OnComboExtended;

private:
	// Internal functions
	void UpdateComboTimer(float DeltaTime);
	void UpdateStepTimer(float DeltaTime);
	void CheckComboTimeout();
	void CheckStepTimeout();
	void CalculateComboDamageMultiplier();
	bool ValidateComboStep(const FGSComboStep& Step) const;
	bool ValidateComboChain(const FGSComboSystemChain& Chain) const;
	bool ValidateComboData(const FGSComboData& Combo) const;
};
