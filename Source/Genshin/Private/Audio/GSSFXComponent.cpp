// Fill out your copyright notice in the Description page of Project Settings.

#include "Audio/GSSFXComponent.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "Sound/SoundCue.h"
#include "Sound/SoundAttenuation.h"
#include "Misc/DateTime.h"

UGSFXComponent::UGSFXComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SFXUpdateTimer = 0.0f;
	bEnableSFXSystem = true;
	bEnableCombatSFX = true;
	bEnableMagicSFX = true;
	bEnableMovementSFX = true;
	bEnableEnvironmentSFX = true;
	bEnableUISFX = true;
	bEnableAmbientSFX = true;
	MasterVolume = 1.0f;
	CombatVolume = 1.0f;
	MagicVolume = 1.0f;
	MovementVolume = 1.0f;
	EnvironmentVolume = 1.0f;
	UIVolume = 1.0f;
	AmbientVolume = 1.0f;
	SFXUpdateRate = 0.1f;
	MaxActiveSFX = 20;
	MaxCombatSFX = 5;
	MaxMagicSFX = 3;
	MaxMovementSFX = 2;
	MaxEnvironmentSFX = 5;
	MaxUISFX = 3;
	MaxAmbientSFX = 2;
}

void UGSFXComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeSFXSystem();
}

void UGSFXComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableSFXSystem)
	{
		UpdateSFX(DeltaTime);
		CheckSFXCompletion();
	}
}

void UGSFXComponent::InitializeSFXSystem()
{
	// Initialize default SFX
	FGSFXData AttackSFX;
	AttackSFX.SFXName = TEXT("Attack");
	AttackSFX.SFXDescription = TEXT("Attack sound");
	AttackSFX.SFXType = EGSFXType::Combat;
	AttackSFX.SFXPriority = EGSFXPriority::Normal;
	AttackSFX.Volume = 1.0f;
	AttackSFX.Pitch = 1.0f;
	AttackSFX.FadeInTime = 0.0f;
	AttackSFX.FadeOutTime = 0.0f;
	AttackSFX.bLooping = false;
	AttackSFX.b3D = true;
	AttackSFX.bAutoPlay = false;
	AttackSFX.bCanInterrupt = true;
	AttackSFX.MaxDistance = 1000.0f;
	AvailableSFX.Add(AttackSFX);

	FGSFXData MagicSFX;
	MagicSFX.SFXName = TEXT("Magic");
	MagicSFX.SFXDescription = TEXT("Magic sound");
	MagicSFX.SFXType = EGSFXType::Magic;
	MagicSFX.SFXPriority = EGSFXPriority::High;
	MagicSFX.Volume = 1.0f;
	MagicSFX.Pitch = 1.0f;
	MagicSFX.FadeInTime = 0.0f;
	MagicSFX.FadeOutTime = 0.0f;
	MagicSFX.bLooping = false;
	MagicSFX.b3D = true;
	MagicSFX.bAutoPlay = false;
	MagicSFX.bCanInterrupt = true;
	MagicSFX.MaxDistance = 1000.0f;
	AvailableSFX.Add(MagicSFX);

	FGSFXData MovementSFX;
	MovementSFX.SFXName = TEXT("Footstep");
	MovementSFX.SFXDescription = TEXT("Footstep sound");
	MovementSFX.SFXType = EGSFXType::Movement;
	MovementSFX.SFXPriority = EGSFXPriority::Low;
	MovementSFX.Volume = 0.5f;
	MovementSFX.Pitch = 1.0f;
	MovementSFX.FadeInTime = 0.0f;
	MovementSFX.FadeOutTime = 0.0f;
	MovementSFX.bLooping = false;
	MovementSFX.b3D = true;
	MovementSFX.bAutoPlay = false;
	MovementSFX.bCanInterrupt = true;
	MovementSFX.MaxDistance = 500.0f;
	AvailableSFX.Add(MovementSFX);

	FGSFXData UISFX;
	UISFX.SFXName = TEXT("UI_Click");
	UISFX.SFXDescription = TEXT("UI click sound");
	UISFX.SFXType = EGSFXType::UI;
	UISFX.SFXPriority = EGSFXPriority::Low;
	UISFX.Volume = 0.8f;
	UISFX.Pitch = 1.0f;
	UISFX.FadeInTime = 0.0f;
	UISFX.FadeOutTime = 0.0f;
	UISFX.bLooping = false;
	UISFX.b3D = false;
	UISFX.bAutoPlay = false;
	UISFX.bCanInterrupt = true;
	UISFX.MaxDistance = 0.0f;
	AvailableSFX.Add(UISFX);

	UE_LOG(LogTemp, Warning, TEXT("SFX component initialized"));
}

void UGSFXComponent::UpdateSFX(float DeltaTime)
{
	SFXUpdateTimer += DeltaTime;
	if (SFXUpdateTimer >= SFXUpdateRate)
	{
		SFXUpdateTimer = 0.0f;
		// Update SFX logic
	}
}

void UGSFXComponent::CheckSFXCompletion()
{
	// Check if any SFX have completed
	for (int32 i = ActiveSFX.Num() - 1; i >= 0; i--)
	{
		FGSActiveSFX& SFX = ActiveSFX[i];
		if (SFX.bIsPlaying)
		{
			SFX.RemainingTime -= SFXUpdateRate;
			if (SFX.RemainingTime <= 0.0f)
			{
				// SFX completed
				NotifySFXCompleted(SFX.SFXData.SFXName);
				SFX.bIsPlaying = false;
				ActiveSFX.RemoveAt(i);
			}
		}
	}
}

bool UGSFXComponent::PlaySFX(const FString& SFXName, const FVector& Location, float Volume, float Pitch)
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Find SFX data
	FGSFXData SFXData = GetSFXData(SFXName);
	if (SFXData.SFXName.IsEmpty())
	{
		return false;
	}

	// Validate SFX
	if (!ValidateSFX(SFXData))
	{
		return false;
	}

	// Check requirements
	if (!CheckSFXRequirements(SFXData))
	{
		return false;
	}

	// Check limits
	if (!CheckSFXLimits(SFXData.SFXType))
	{
		NotifySFXLimitReached(SFXData.SFXType);
		return false;
	}

	// Execute SFX
	ExecuteSFX(SFXData, Location, Volume, Pitch);

	// Create active SFX
	FGSActiveSFX NewActiveSFX;
	NewActiveSFX.SFXData = SFXData;
	NewActiveSFX.RemainingTime = SFXData.SoundAsset ? SFXData.SoundAsset->GetDuration() : 1.0f;
	NewActiveSFX.bIsPlaying = true;
	NewActiveSFX.bIsPaused = false;
	NewActiveSFX.bIsFading = false;
	NewActiveSFX.StartTime = FDateTime::Now();
	NewActiveSFX.EndTime = FDateTime::Now() + FTimespan::FromSeconds(NewActiveSFX.RemainingTime);

	ActiveSFX.Add(NewActiveSFX);

	// Notify SFX started
	NotifySFXStarted(SFXName);

	UE_LOG(LogTemp, Warning, TEXT("SFX started: %s"), *SFXName);
	return true;
}

bool UGSFXComponent::PlaySFXByType(EGSFXType SFXType, const FVector& Location, float Volume, float Pitch)
{
	// Find SFX by type
	for (const FGSFXData& SFXData : AvailableSFX)
	{
		if (SFXData.SFXType == SFXType)
		{
			return PlaySFX(SFXData.SFXName, Location, Volume, Pitch);
		}
	}
	return false;
}

bool UGSFXComponent::StopSFX(const FString& SFXName)
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Find and stop SFX
	for (int32 i = 0; i < ActiveSFX.Num(); i++)
	{
		if (ActiveSFX[i].SFXData.SFXName == SFXName)
		{
			StopSFXInternal(SFXName);
			ActiveSFX.RemoveAt(i);
			NotifySFXStopped(SFXName);
			UE_LOG(LogTemp, Warning, TEXT("SFX stopped: %s"), *SFXName);
			return true;
		}
	}

	return false;
}

bool UGSFXComponent::StopAllSFX()
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Stop all SFX
	for (const FGSActiveSFX& SFX : ActiveSFX)
	{
		StopSFXInternal(SFX.SFXData.SFXName);
		NotifySFXStopped(SFX.SFXData.SFXName);
	}

	ActiveSFX.Empty();
	UE_LOG(LogTemp, Warning, TEXT("All SFX stopped"));
	return true;
}

bool UGSFXComponent::StopSFXByType(EGSFXType SFXType)
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Stop SFX by type
	for (int32 i = ActiveSFX.Num() - 1; i >= 0; i--)
	{
		if (ActiveSFX[i].SFXData.SFXType == SFXType)
		{
			FString SFXName = ActiveSFX[i].SFXData.SFXName;
			StopSFXInternal(SFXName);
			ActiveSFX.RemoveAt(i);
			NotifySFXStopped(SFXName);
		}
	}

	return true;
}

bool UGSFXComponent::PauseSFX(const FString& SFXName)
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Find and pause SFX
	for (FGSActiveSFX& SFX : ActiveSFX)
	{
		if (SFX.SFXData.SFXName == SFXName)
		{
			SFX.bIsPlaying = false;
			SFX.bIsPaused = true;
			NotifySFXPaused(SFXName);
			UE_LOG(LogTemp, Warning, TEXT("SFX paused: %s"), *SFXName);
			return true;
		}
	}

	return false;
}

bool UGSFXComponent::ResumeSFX(const FString& SFXName)
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Find and resume SFX
	for (FGSActiveSFX& SFX : ActiveSFX)
	{
		if (SFX.SFXData.SFXName == SFXName)
		{
			SFX.bIsPlaying = true;
			SFX.bIsPaused = false;
			NotifySFXResumed(SFXName);
			UE_LOG(LogTemp, Warning, TEXT("SFX resumed: %s"), *SFXName);
			return true;
		}
	}

	return false;
}

bool UGSFXComponent::FadeInSFX(const FString& SFXName, float FadeTime)
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Find SFX
	for (FGSActiveSFX& SFX : ActiveSFX)
	{
		if (SFX.SFXData.SFXName == SFXName)
		{
			SFX.bIsFading = true;
			// This would typically handle fade in logic
			UE_LOG(LogTemp, Warning, TEXT("SFX fade in: %s"), *SFXName);
			return true;
		}
	}

	return false;
}

bool UGSFXComponent::FadeOutSFX(const FString& SFXName, float FadeTime)
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Find SFX
	for (FGSActiveSFX& SFX : ActiveSFX)
	{
		if (SFX.SFXData.SFXName == SFXName)
		{
			SFX.bIsFading = true;
			// This would typically handle fade out logic
			UE_LOG(LogTemp, Warning, TEXT("SFX fade out: %s"), *SFXName);
			return true;
		}
	}

	return false;
}

bool UGSFXComponent::IsSFXPlaying(const FString& SFXName) const
{
	for (const FGSActiveSFX& SFX : ActiveSFX)
	{
		if (SFX.SFXData.SFXName == SFXName)
		{
			return SFX.bIsPlaying;
		}
	}
	return false;
}

bool UGSFXComponent::IsSFXPlayingByType(EGSFXType SFXType) const
{
	for (const FGSActiveSFX& SFX : ActiveSFX)
	{
		if (SFX.SFXData.SFXType == SFXType && SFX.bIsPlaying)
		{
			return true;
		}
	}
	return false;
}

bool UGSFXComponent::CanPlaySFX(const FString& SFXName) const
{
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Find SFX data
	FGSFXData SFXData = GetSFXData(SFXName);
	if (SFXData.SFXName.IsEmpty())
	{
		return false;
	}

	// Check if SFX type is enabled
	switch (SFXData.SFXType)
	{
	case EGSFXType::Combat:
		if (!bEnableCombatSFX)
		{
			return false;
		}
		break;
	case EGSFXType::Magic:
		if (!bEnableMagicSFX)
		{
			return false;
		}
		break;
	case EGSFXType::Movement:
		if (!bEnableMovementSFX)
		{
			return false;
		}
		break;
	case EGSFXType::Environment:
		if (!bEnableEnvironmentSFX)
		{
			return false;
		}
		break;
	case EGSFXType::UI:
		if (!bEnableUISFX)
		{
			return false;
		}
		break;
	case EGSFXType::Ambient:
		if (!bEnableAmbientSFX)
		{
			return false;
		}
		break;
	default:
		break;
	}

	return true;
}

int32 UGSFXComponent::GetActiveSFXCountByType(EGSFXType SFXType) const
{
	int32 Count = 0;
	for (const FGSActiveSFX& SFX : ActiveSFX)
	{
		if (SFX.SFXData.SFXType == SFXType && SFX.bIsPlaying)
		{
			Count++;
		}
	}
	return Count;
}

TArray<FGSActiveSFX> UGSFXComponent::GetActiveSFXByType(EGSFXType SFXType) const
{
	TArray<FGSActiveSFX> FoundSFX;
	for (const FGSActiveSFX& SFX : ActiveSFX)
	{
		if (SFX.SFXData.SFXType == SFXType && SFX.bIsPlaying)
		{
			FoundSFX.Add(SFX);
		}
	}
	return FoundSFX;
}

void UGSFXComponent::AddSFX(const FGSFXData& NewSFX)
{
	// Check if SFX already exists
	for (int32 i = 0; i < AvailableSFX.Num(); i++)
	{
		if (AvailableSFX[i].SFXName == NewSFX.SFXName)
		{
			AvailableSFX[i] = NewSFX;
			return;
		}
	}

	// Add new SFX
	AvailableSFX.Add(NewSFX);
}

void UGSFXComponent::RemoveSFX(const FString& SFXName)
{
	AvailableSFX.RemoveAll([SFXName](const FGSFXData& SFX) {
		return SFX.SFXName == SFXName;
	});
}

FGSFXData UGSFXComponent::GetSFXData(const FString& SFXName) const
{
	for (const FGSFXData& SFXData : AvailableSFX)
	{
		if (SFXData.SFXName == SFXName)
		{
			return SFXData;
		}
	}
	return FGSFXData();
}

void UGSFXComponent::SetMasterVolume(float Volume)
{
	MasterVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
}

void UGSFXComponent::SetSFXVolume(EGSFXType SFXType, float Volume)
{
	Volume = FMath::Clamp(Volume, 0.0f, 1.0f);
	
	switch (SFXType)
	{
	case EGSFXType::Combat:
		CombatVolume = Volume;
		break;
	case EGSFXType::Magic:
		MagicVolume = Volume;
		break;
	case EGSFXType::Movement:
		MovementVolume = Volume;
		break;
	case EGSFXType::Environment:
		EnvironmentVolume = Volume;
		break;
	case EGSFXType::UI:
		UIVolume = Volume;
		break;
	case EGSFXType::Ambient:
		AmbientVolume = Volume;
		break;
	default:
		break;
	}
}

float UGSFXComponent::GetSFXVolume(EGSFXType SFXType) const
{
	switch (SFXType)
	{
	case EGSFXType::Combat:
		return CombatVolume;
	case EGSFXType::Magic:
		return MagicVolume;
	case EGSFXType::Movement:
		return MovementVolume;
	case EGSFXType::Environment:
		return EnvironmentVolume;
	case EGSFXType::UI:
		return UIVolume;
	case EGSFXType::Ambient:
		return AmbientVolume;
	default:
		return 1.0f;
	}
}

void UGSFXComponent::SetSFXEnabled(bool bEnabled)
{
	bEnableSFXSystem = bEnabled;
	if (!bEnabled)
	{
		StopAllSFX();
	}
}

void UGSFXComponent::SetSFXTypeEnabled(EGSFXType SFXType, bool bEnabled)
{
	switch (SFXType)
	{
	case EGSFXType::Combat:
		bEnableCombatSFX = bEnabled;
		if (!bEnabled)
		{
			StopSFXByType(EGSFXType::Combat);
		}
		break;
	case EGSFXType::Magic:
		bEnableMagicSFX = bEnabled;
		if (!bEnabled)
		{
			StopSFXByType(EGSFXType::Magic);
		}
		break;
	case EGSFXType::Movement:
		bEnableMovementSFX = bEnabled;
		if (!bEnabled)
		{
			StopSFXByType(EGSFXType::Movement);
		}
		break;
	case EGSFXType::Environment:
		bEnableEnvironmentSFX = bEnabled;
		if (!bEnabled)
		{
			StopSFXByType(EGSFXType::Environment);
		}
		break;
	case EGSFXType::UI:
		bEnableUISFX = bEnabled;
		if (!bEnabled)
		{
			StopSFXByType(EGSFXType::UI);
		}
		break;
	case EGSFXType::Ambient:
		bEnableAmbientSFX = bEnabled;
		if (!bEnabled)
		{
			StopSFXByType(EGSFXType::Ambient);
		}
		break;
	default:
		break;
	}
}

void UGSFXComponent::ExecuteSFX(const FGSFXData& SFXData, const FVector& Location, float Volume, float Pitch)
{
	// Execute SFX logic based on type
	if (SFXData.SoundAsset)
	{
		// Create audio component
		UAudioComponent* AudioComponent = NewObject<UAudioComponent>(this);
		AudioComponent->SetSound(SFXData.SoundAsset);
		AudioComponent->SetWorldLocation(Location);
		AudioComponent->SetVolumeMultiplier(Volume * MasterVolume * GetSFXVolume(SFXData.SFXType));
		AudioComponent->SetPitchMultiplier(Pitch);
		AudioComponent->SetAttenuationSettings(SFXData.AttenuationSettings);
		AudioComponent->bAllowSpatialization = SFXData.b3D;
		AudioComponent->Play();
	}
	else if (SFXData.SoundCue)
	{
		// Create audio component with sound cue
		UAudioComponent* AudioComponent = NewObject<UAudioComponent>(this);
		AudioComponent->SetSound(SFXData.SoundCue);
		AudioComponent->SetWorldLocation(Location);
		AudioComponent->SetVolumeMultiplier(Volume * MasterVolume * GetSFXVolume(SFXData.SFXType));
		AudioComponent->SetPitchMultiplier(Pitch);
		AudioComponent->SetAttenuationSettings(SFXData.AttenuationSettings);
		AudioComponent->bAllowSpatialization = SFXData.b3D;
		AudioComponent->Play();
	}

	UE_LOG(LogTemp, Warning, TEXT("Executed SFX: %s"), *SFXData.SFXName);
}

void UGSFXComponent::StopSFXInternal(const FString& SFXName)
{
	// Stop SFX internally
	// This would typically stop the specific SFX components
	UE_LOG(LogTemp, Warning, TEXT("Stopped SFX internally: %s"), *SFXName);
}

bool UGSFXComponent::ValidateSFX(const FGSFXData& SFXData) const
{
	// Check if SFX is valid
	if (SFXData.SFXName.IsEmpty())
	{
		return false;
	}

	// Check if SFX system is enabled
	if (!bEnableSFXSystem)
	{
		return false;
	}

	// Check if specific SFX type is enabled
	switch (SFXData.SFXType)
	{
	case EGSFXType::Combat:
		if (!bEnableCombatSFX)
		{
			return false;
		}
		break;
	case EGSFXType::Magic:
		if (!bEnableMagicSFX)
		{
			return false;
		}
		break;
	case EGSFXType::Movement:
		if (!bEnableMovementSFX)
		{
			return false;
		}
		break;
	case EGSFXType::Environment:
		if (!bEnableEnvironmentSFX)
		{
			return false;
		}
		break;
	case EGSFXType::UI:
		if (!bEnableUISFX)
		{
			return false;
		}
		break;
	case EGSFXType::Ambient:
		if (!bEnableAmbientSFX)
		{
			return false;
		}
		break;
	default:
		break;
	}

	return true;
}

bool UGSFXComponent::CheckSFXRequirements(const FGSFXData& SFXData) const
{
	// Check required tags
	if (!SFXData.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

bool UGSFXComponent::CheckSFXLimits(EGSFXType SFXType) const
{
	// Check if SFX limits are reached
	switch (SFXType)
	{
	case EGSFXType::Combat:
		return GetActiveSFXCountByType(EGSFXType::Combat) < MaxCombatSFX;
	case EGSFXType::Magic:
		return GetActiveSFXCountByType(EGSFXType::Magic) < MaxMagicSFX;
	case EGSFXType::Movement:
		return GetActiveSFXCountByType(EGSFXType::Movement) < MaxMovementSFX;
	case EGSFXType::Environment:
		return GetActiveSFXCountByType(EGSFXType::Environment) < MaxEnvironmentSFX;
	case EGSFXType::UI:
		return GetActiveSFXCountByType(EGSFXType::UI) < MaxUISFX;
	case EGSFXType::Ambient:
		return GetActiveSFXCountByType(EGSFXType::Ambient) < MaxAmbientSFX;
	default:
		return true;
	}
}

void UGSFXComponent::NotifySFXStarted(const FString& SFXName)
{
	OnSFXStarted.Broadcast(SFXName);
}

void UGSFXComponent::NotifySFXStopped(const FString& SFXName)
{
	OnSFXStopped.Broadcast(SFXName);
}

void UGSFXComponent::NotifySFXPaused(const FString& SFXName)
{
	OnSFXPaused.Broadcast(SFXName);
}

void UGSFXComponent::NotifySFXResumed(const FString& SFXName)
{
	OnSFXResumed.Broadcast(SFXName);
}

void UGSFXComponent::NotifySFXCompleted(const FString& SFXName)
{
	OnSFXCompleted.Broadcast(SFXName);
}

void UGSFXComponent::NotifySFXLimitReached(EGSFXType SFXType)
{
	OnSFXLimitReached.Broadcast(SFXType);
}
