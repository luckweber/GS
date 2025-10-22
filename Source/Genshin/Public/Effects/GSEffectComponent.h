// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GameplayAbilities/Public/GameplayEffectTypes.h"
#include "GSEffectComponent.generated.h"

UENUM(BlueprintType)
enum class EGSEffectType : uint8
{
	Buff		UMETA(DisplayName = "Buff"),
	Debuff		UMETA(DisplayName = "Debuff"),
	Damage		UMETA(DisplayName = "Damage"),
	Healing		UMETA(DisplayName = "Healing"),
	Status		UMETA(DisplayName = "Status"),
	Elemental	UMETA(DisplayName = "Elemental")
};

UENUM(BlueprintType)
enum class EGSEffectDuration : uint8
{
	Instant		UMETA(DisplayName = "Instant"),
	Duration	UMETA(DisplayName = "Duration"),
	Permanent	UMETA(DisplayName = "Permanent"),
	Periodic	UMETA(DisplayName = "Periodic")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSEffectData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EffectName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EffectDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSEffectType EffectType = EGSEffectType::Buff;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSEffectDuration EffectDuration = EGSEffectDuration::Duration;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag EffectTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag ElementTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EffectValue = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EffectDuration_Time = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EffectPeriod = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxStacks = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanStack = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanRefresh = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanRemove = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsVisible = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RemovalTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSActiveEffect
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FGSEffectData EffectData;

	UPROPERTY(BlueprintReadOnly)
	float RemainingDuration = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	int32 CurrentStacks = 1;

	UPROPERTY(BlueprintReadOnly)
	float LastTickTime = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	bool bIsActive = false;

	UPROPERTY(BlueprintReadOnly)
	FDateTime StartTime;

	UPROPERTY(BlueprintReadOnly)
	FDateTime EndTime;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSEffectComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSEffectComponent();

protected:
	virtual void BeginPlay() override;

	// Active effects
	UPROPERTY(BlueprintReadOnly, Category = "Effect System")
	TArray<FGSActiveEffect> ActiveEffects;

	// Effect settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect Settings")
	bool bEnableEffectSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect Settings")
	bool bEnableEffectStacking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect Settings")
	bool bEnableEffectRefresh = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect Settings")
	bool bEnableEffectRemoval = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect Settings")
	bool bEnableEffectVisuals = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Effect Settings")
	float EffectTickRate = 0.1f;

	UPROPERTY(BlueprintReadOnly, Category = "Effect System")
	float EffectTickTimer = 0.0f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializeEffectSystem();

	// Effect management
	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool ApplyEffect(const FGSEffectData& EffectData);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool ApplyEffectByName(const FString& EffectName);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool ApplyEffectByTag(const FGameplayTag& EffectTag);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool RemoveEffect(const FString& EffectName);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool RemoveEffectByTag(const FGameplayTag& EffectTag);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool RemoveAllEffects();

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool RemoveEffectsByType(EGSEffectType EffectType);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool RemoveEffectsByElement(const FGameplayTag& ElementTag);

	// Effect queries
	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool HasEffect(const FString& EffectName) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool HasEffectByTag(const FGameplayTag& EffectTag) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool HasEffectByType(EGSEffectType EffectType) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool HasEffectByElement(const FGameplayTag& ElementTag) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	FGSActiveEffect GetEffect(const FString& EffectName) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	FGSActiveEffect GetEffectByTag(const FGameplayTag& EffectTag) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	TArray<FGSActiveEffect> GetActiveEffects() const { return ActiveEffects; }

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	TArray<FGSActiveEffect> GetEffectsByType(EGSEffectType EffectType) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	TArray<FGSActiveEffect> GetEffectsByElement(const FGameplayTag& ElementTag) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	int32 GetEffectCount() const { return ActiveEffects.Num(); }

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	int32 GetEffectStacks(const FString& EffectName) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	float GetEffectRemainingDuration(const FString& EffectName) const;

	// Effect modification
	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool RefreshEffect(const FString& EffectName);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool ExtendEffect(const FString& EffectName, float AdditionalDuration);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool AddEffectStacks(const FString& EffectName, int32 Stacks);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	bool RemoveEffectStacks(const FString& EffectName, int32 Stacks);

	// Effect system management
	UFUNCTION(BlueprintCallable, Category = "Effect System")
	void AddEffectData(const FGSEffectData& NewEffectData);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	void RemoveEffectData(const FString& EffectName);

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	FGSEffectData GetEffectData(const FString& EffectName) const;

	UFUNCTION(BlueprintCallable, Category = "Effect System")
	TArray<FGSEffectData> GetAllEffectData() const;

	// Effect events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEffectApplied, const FString&, EffectName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEffectRemoved, const FString&, EffectName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEffectRefreshed, const FString&, EffectName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEffectStacksChanged, const FString&, EffectName, int32, NewStacks);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEffectExpired, const FString&, EffectName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEffectTicked, const FString&, EffectName, float, TickValue);

	UPROPERTY(BlueprintAssignable, Category = "Effect System")
	FOnEffectApplied OnEffectApplied;

	UPROPERTY(BlueprintAssignable, Category = "Effect System")
	FOnEffectRemoved OnEffectRemoved;

	UPROPERTY(BlueprintAssignable, Category = "Effect System")
	FOnEffectRefreshed OnEffectRefreshed;

	UPROPERTY(BlueprintAssignable, Category = "Effect System")
	FOnEffectStacksChanged OnEffectStacksChanged;

	UPROPERTY(BlueprintAssignable, Category = "Effect System")
	FOnEffectExpired OnEffectExpired;

	UPROPERTY(BlueprintAssignable, Category = "Effect System")
	FOnEffectTicked OnEffectTicked;

private:
	// Internal functions
	void UpdateEffects(float DeltaTime);
	void TickPeriodicEffects(float DeltaTime);
	void CheckEffectExpiration();
	void ExecuteEffectTick(const FGSActiveEffect& Effect);
	bool ValidateEffect(const FGSEffectData& EffectData) const;
	bool CheckEffectRequirements(const FGSEffectData& EffectData) const;
	bool CanStackEffect(const FGSEffectData& EffectData) const;
	void ApplyEffectStacks(FGSActiveEffect& Effect, int32 Stacks);
	void RemoveEffectStacks(FGSActiveEffect& Effect, int32 Stacks);
	void RefreshEffectDuration(FGSActiveEffect& Effect);
	void ExtendEffectDuration(FGSActiveEffect& Effect, float AdditionalDuration);
};
