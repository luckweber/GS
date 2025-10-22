// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundAttenuation.h"
#include "GameplayTagContainer.h"
#include "GSSFXComponent.generated.h"

UENUM(BlueprintType)
enum class EGSFXType : uint8
{
	Combat		UMETA(DisplayName = "Combat"),
	Magic		UMETA(DisplayName = "Magic"),
	Movement	UMETA(DisplayName = "Movement"),
	Environment	UMETA(DisplayName = "Environment"),
	UI			UMETA(DisplayName = "UI"),
	Ambient		UMETA(DisplayName = "Ambient")
};

UENUM(BlueprintType)
enum class EGSFXPriority : uint8
{
	Low		UMETA(DisplayName = "Low"),
	Normal	UMETA(DisplayName = "Normal"),
	High	UMETA(DisplayName = "High"),
	Critical	UMETA(DisplayName = "Critical")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSFXData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SFXName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SFXDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSFXType SFXType = EGSFXType::Combat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSFXPriority SFXPriority = EGSFXPriority::Normal;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USoundBase* SoundAsset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USoundCue* SoundCue;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	USoundAttenuation* AttenuationSettings;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Volume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Pitch = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float FadeInTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float FadeOutTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bLooping = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool b3D = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoPlay = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanInterrupt = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxDistance = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSActiveSFX
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FGSFXData SFXData;

	UPROPERTY(BlueprintReadOnly)
	UAudioComponent* AudioComponent;

	UPROPERTY(BlueprintReadOnly)
	float RemainingTime = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	bool bIsPlaying = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsPaused = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsFading = false;

	UPROPERTY(BlueprintReadOnly)
	FDateTime StartTime;

	UPROPERTY(BlueprintReadOnly)
	FDateTime EndTime;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSFXComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGSFXComponent();

protected:
	virtual void BeginPlay() override;

	// SFX data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX System")
	TArray<FGSFXData> AvailableSFX;

	// Active SFX
	UPROPERTY(BlueprintReadOnly, Category = "SFX System")
	TArray<FGSActiveSFX> ActiveSFX;

	// SFX settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	bool bEnableSFXSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	bool bEnableCombatSFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	bool bEnableMagicSFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	bool bEnableMovementSFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	bool bEnableEnvironmentSFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	bool bEnableUISFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	bool bEnableAmbientSFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	float MasterVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	float CombatVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	float MagicVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	float MovementVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	float EnvironmentVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	float UIVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	float AmbientVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	float SFXUpdateRate = 0.1f;

	UPROPERTY(BlueprintReadOnly, Category = "SFX System")
	float SFXUpdateTimer = 0.0f;

public:
	// SFX limits
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	int32 MaxActiveSFX = 20;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	int32 MaxCombatSFX = 5;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	int32 MaxMagicSFX = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	int32 MaxMovementSFX = 2;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	int32 MaxEnvironmentSFX = 5;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	int32 MaxUISFX = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SFX Settings")
	int32 MaxAmbientSFX = 2;	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializeSFXSystem();

	// SFX management
	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool PlaySFX(const FString& SFXName, const FVector& Location = FVector::ZeroVector, float Volume = 1.0f, float Pitch = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool PlaySFXByType(EGSFXType SFXType, const FVector& Location = FVector::ZeroVector, float Volume = 1.0f, float Pitch = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool StopSFX(const FString& SFXName);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool StopAllSFX();

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool StopSFXByType(EGSFXType SFXType);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool PauseSFX(const FString& SFXName);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool ResumeSFX(const FString& SFXName);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool FadeInSFX(const FString& SFXName, float FadeTime = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool FadeOutSFX(const FString& SFXName, float FadeTime = 1.0f);

	// SFX queries
	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool IsSFXPlaying(const FString& SFXName) const;

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool IsSFXPlayingByType(EGSFXType SFXType) const;

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	bool CanPlaySFX(const FString& SFXName) const;

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	int32 GetActiveSFXCount() const { return ActiveSFX.Num(); }

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	int32 GetActiveSFXCountByType(EGSFXType SFXType) const;

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	TArray<FGSActiveSFX> GetActiveSFX() const { return ActiveSFX; }

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	TArray<FGSActiveSFX> GetActiveSFXByType(EGSFXType SFXType) const;

	// SFX data management
	UFUNCTION(BlueprintCallable, Category = "SFX System")
	void AddSFX(const FGSFXData& NewSFX);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	void RemoveSFX(const FString& SFXName);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	FGSFXData GetSFXData(const FString& SFXName) const;

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	TArray<FGSFXData> GetAvailableSFX() const { return AvailableSFX; }

	// Volume management
	UFUNCTION(BlueprintCallable, Category = "SFX System")
	void SetMasterVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	void SetSFXVolume(EGSFXType SFXType, float Volume);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	float GetMasterVolume() const { return MasterVolume; }

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	float GetSFXVolume(EGSFXType SFXType) const;

	// SFX settings
	UFUNCTION(BlueprintCallable, Category = "SFX System")
	void SetSFXEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "SFX System")
	void SetSFXTypeEnabled(EGSFXType SFXType, bool bEnabled);

	// SFX events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSFXStarted, const FString&, SFXName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSFXStopped, const FString&, SFXName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSFXPaused, const FString&, SFXName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSFXResumed, const FString&, SFXName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSFXCompleted, const FString&, SFXName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSFXLimitReached, EGSFXType, SFXType);

	UPROPERTY(BlueprintAssignable, Category = "SFX System")
	FOnSFXStarted OnSFXStarted;

	UPROPERTY(BlueprintAssignable, Category = "SFX System")
	FOnSFXStopped OnSFXStopped;

	UPROPERTY(BlueprintAssignable, Category = "SFX System")
	FOnSFXPaused OnSFXPaused;

	UPROPERTY(BlueprintAssignable, Category = "SFX System")
	FOnSFXResumed OnSFXResumed;

	UPROPERTY(BlueprintAssignable, Category = "SFX System")
	FOnSFXCompleted OnSFXCompleted;

	UPROPERTY(BlueprintAssignable, Category = "SFX System")
	FOnSFXLimitReached OnSFXLimitReached;

private:
	// Internal functions
	void UpdateSFX(float DeltaTime);
	void CheckSFXCompletion();
	void ExecuteSFX(const FGSFXData& SFXData, const FVector& Location, float Volume, float Pitch);
	void StopSFXInternal(const FString& SFXName);
	bool ValidateSFX(const FGSFXData& SFXData) const;
	bool CheckSFXRequirements(const FGSFXData& SFXData) const;
	bool CheckSFXLimits(EGSFXType SFXType) const;
	void NotifySFXStarted(const FString& SFXName);
	void NotifySFXStopped(const FString& SFXName);
	void NotifySFXPaused(const FString& SFXName);
	void NotifySFXResumed(const FString& SFXName);
	void NotifySFXCompleted(const FString& SFXName);
	void NotifySFXLimitReached(EGSFXType SFXType);
};
