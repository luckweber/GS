// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "GSGameplayEffectBase.generated.h"

UENUM(BlueprintType)
enum class EGSGameplayEffectType : uint8
{
	Instant		UMETA(DisplayName = "Instant"),
	Duration	UMETA(DisplayName = "Duration"),
	Infinite	UMETA(DisplayName = "Infinite"),
	Periodic	UMETA(DisplayName = "Periodic")
};

UENUM(BlueprintType)
enum class EGSGameplayEffectStackingType : uint8
{
	None		UMETA(DisplayName = "None"),
	Add		UMETA(DisplayName = "Add"),
	Multiply	UMETA(DisplayName = "Multiply"),
	Override	UMETA(DisplayName = "Override")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSGameplayEffectData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EffectName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EffectDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSGameplayEffectType EffectType = EGSGameplayEffectType::Duration;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSGameplayEffectStackingType StackingType = EGSGameplayEffectStackingType::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxStacks = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Duration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Period = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanStack = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanRefresh = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanRemove = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer IgnoreTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RemovalTags;
};

UCLASS()
class GENSHIN_API UGSGameplayEffectBase : public UGameplayEffect
{
	GENERATED_BODY()

public:
	UGSGameplayEffectBase();

	// Effect data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect Data")
	FGSGameplayEffectData EffectData;

	// Effect type
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect Settings")
	EGSGameplayEffectType EffectType = EGSGameplayEffectType::Duration;

	// Stacking settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stacking")
	bool bCanStack = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stacking")
	int32 MaxStacks = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stacking")
	EGSGameplayEffectStackingType EffectStackingType = EGSGameplayEffectStackingType::None;

	// Duration settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Duration")
	float Duration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Duration")
	bool bCanRefresh = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Duration")
	bool bCanRemove = true;

	// Periodic settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Periodic")
	float EffectPeriod = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Periodic")
	bool bExecutePeriodicOnApplication = false;

	// Tag requirements
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	FGameplayTagContainer IgnoreTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	FGameplayTagContainer ApplicationTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
	FGameplayTagContainer RemovalTags;

	// Effect events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEffectApplied, const FGameplayEffectSpecHandle&, SpecHandle, const FGameplayEffectContextHandle&, ContextHandle, const FGameplayTagContainer&, ApplicationTags);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEffectRemoved, const FGameplayEffectSpecHandle&, SpecHandle, const FGameplayEffectContextHandle&, ContextHandle, const FGameplayTagContainer&, RemovalTags);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEffectPeriodic, const FGameplayEffectSpecHandle&, SpecHandle, const FGameplayEffectContextHandle&, ContextHandle, const FGameplayTagContainer&, PeriodicTags);

	UPROPERTY(BlueprintAssignable, Category = "Effect Events")
	FOnEffectApplied OnEffectApplied;

	UPROPERTY(BlueprintAssignable, Category = "Effect Events")
	FOnEffectRemoved OnEffectRemoved;

	UPROPERTY(BlueprintAssignable, Category = "Effect Events")
	FOnEffectPeriodic OnEffectPeriodic;

	// Utility functions
	UFUNCTION(BlueprintCallable, Category = "Effect")
	bool CanApplyEffect(const FGameplayTagContainer& TargetTags) const;

	UFUNCTION(BlueprintCallable, Category = "Effect")
	bool CanStackWith(const UGSGameplayEffectBase* OtherEffect) const;

	UFUNCTION(BlueprintCallable, Category = "Effect")
	int32 GetCurrentStacks() const;

	UFUNCTION(BlueprintCallable, Category = "Effect")
	void SetCurrentStacks(int32 NewStacks);

	UFUNCTION(BlueprintCallable, Category = "Effect")
	float GetRemainingDuration() const;

	UFUNCTION(BlueprintCallable, Category = "Effect")
	void SetRemainingDuration(float NewDuration);

	UFUNCTION(BlueprintCallable, Category = "Effect")
	bool IsEffectActive() const;

	UFUNCTION(BlueprintCallable, Category = "Effect")
	void RefreshEffect();

	UFUNCTION(BlueprintCallable, Category = "Effect")
	void RemoveEffect();

	// Override functions
	virtual void PostInitProperties() override;
	virtual void PostLoad() override;

protected:
	// Current effect state
	UPROPERTY(BlueprintReadOnly, Category = "Effect State")
	int32 CurrentStacks = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Effect State")
	float RemainingDuration = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Effect State")
	bool bIsActive = false;

	// Initialize effect properties
	void InitializeEffectProperties();
};
