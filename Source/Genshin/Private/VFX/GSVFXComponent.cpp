// Fill out your copyright notice in the Description page of Project Settings.

#include "VFX/GSVFXComponent.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/AudioComponent.h"
#include "Misc/DateTime.h"

UGSVFXComponent::UGSVFXComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	VFXUpdateTimer = 0.0f;
	bEnableVFXSystem = true;
	bEnableParticleVFX = true;
	bEnableNiagaraVFX = true;
	bEnableDecalVFX = true;
	bEnableMeshVFX = true;
	bEnableLightVFX = true;
	bEnableAudioVFX = true;
	VFXUpdateRate = 0.1f;
	MaxActiveVFX = 50;
	MaxParticleVFX = 20;
	MaxNiagaraVFX = 10;
	MaxDecalVFX = 10;
	MaxMeshVFX = 10;
}

void UGSVFXComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeVFXSystem();
}

void UGSVFXComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableVFXSystem)
	{
		UpdateVFX(DeltaTime);
		CheckVFXCompletion();
	}
}

void UGSVFXComponent::InitializeVFXSystem()
{
	// Initialize default VFX
	FGSVFXData ExplosionVFX;
	ExplosionVFX.VFXName = TEXT("Explosion");
	ExplosionVFX.VFXDescription = TEXT("Explosion effect");
	ExplosionVFX.VFXType = EGSVFXType::Particle;
	ExplosionVFX.VFXCategory = EGSVFXCategory::Combat;
	ExplosionVFX.Duration = 2.0f;
	ExplosionVFX.Scale = 1.0f;
	ExplosionVFX.Offset = FVector::ZeroVector;
	ExplosionVFX.Rotation = FRotator::ZeroRotator;
	ExplosionVFX.bAttachToActor = false;
	ExplosionVFX.bFollowActor = false;
	ExplosionVFX.bAutoDestroy = true;
	ExplosionVFX.bLooping = false;
	AvailableVFX.Add(ExplosionVFX);

	FGSVFXData FireVFX;
	FireVFX.VFXName = TEXT("Fire");
	FireVFX.VFXDescription = TEXT("Fire effect");
	FireVFX.VFXType = EGSVFXType::Niagara;
	FireVFX.VFXCategory = EGSVFXCategory::Elemental;
	FireVFX.Duration = 5.0f;
	FireVFX.Scale = 1.0f;
	FireVFX.Offset = FVector::ZeroVector;
	FireVFX.Rotation = FRotator::ZeroRotator;
	FireVFX.bAttachToActor = true;
	FireVFX.bFollowActor = true;
	FireVFX.bAutoDestroy = true;
	FireVFX.bLooping = true;
	AvailableVFX.Add(FireVFX);

	FGSVFXData ImpactVFX;
	ImpactVFX.VFXName = TEXT("Impact");
	ImpactVFX.VFXDescription = TEXT("Impact decal");
	ImpactVFX.VFXType = EGSVFXType::Decal;
	ImpactVFX.VFXCategory = EGSVFXCategory::Combat;
	ImpactVFX.Duration = 10.0f;
	ImpactVFX.Scale = 1.0f;
	ImpactVFX.Offset = FVector::ZeroVector;
	ImpactVFX.Rotation = FRotator::ZeroRotator;
	ImpactVFX.bAttachToActor = false;
	ImpactVFX.bFollowActor = false;
	ImpactVFX.bAutoDestroy = true;
	ImpactVFX.bLooping = false;
	AvailableVFX.Add(ImpactVFX);

	UE_LOG(LogTemp, Warning, TEXT("VFX component initialized"));
}

void UGSVFXComponent::UpdateVFX(float DeltaTime)
{
	VFXUpdateTimer += DeltaTime;
	if (VFXUpdateTimer >= VFXUpdateRate)
	{
		VFXUpdateTimer = 0.0f;
		// Update VFX logic
	}
}

void UGSVFXComponent::CheckVFXCompletion()
{
	// Check if any VFX have completed
	for (int32 i = ActiveVFX.Num() - 1; i >= 0; i--)
	{
		FGSActiveVFX& VFX = ActiveVFX[i];
		if (VFX.bIsActive)
		{
			VFX.RemainingTime -= VFXUpdateRate;
			if (VFX.RemainingTime <= 0.0f)
			{
				// VFX completed
				NotifyVFXCompleted(VFX.VFXData.VFXName);
				VFX.bIsActive = false;
				ActiveVFX.RemoveAt(i);
			}
		}
	}
}

bool UGSVFXComponent::PlayVFX(const FString& VFXName, const FVector& Location, const FRotator& Rotation)
{
	if (!bEnableVFXSystem)
	{
		return false;
	}

	// Find VFX data
	FGSVFXData VFXData = GetVFXData(VFXName);
	if (VFXData.VFXName.IsEmpty())
	{
		return false;
	}

	// Validate VFX
	if (!ValidateVFX(VFXData))
	{
		return false;
	}

	// Check requirements
	if (!CheckVFXRequirements(VFXData))
	{
		return false;
	}

	// Check limits
	if (!CheckVFXLimits(VFXData.VFXType))
	{
		NotifyVFXLimitReached(VFXData.VFXType);
		return false;
	}

	// Execute VFX
	ExecuteVFX(VFXData, Location, Rotation);

	// Create active VFX
	FGSActiveVFX NewActiveVFX;
	NewActiveVFX.VFXData = VFXData;
	NewActiveVFX.RemainingTime = VFXData.Duration;
	NewActiveVFX.bIsActive = true;
	NewActiveVFX.StartTime = FDateTime::Now();
	NewActiveVFX.EndTime = FDateTime::Now() + FTimespan::FromSeconds(VFXData.Duration);

	ActiveVFX.Add(NewActiveVFX);

	// Notify VFX started
	NotifyVFXStarted(VFXName);

	UE_LOG(LogTemp, Warning, TEXT("VFX started: %s"), *VFXName);
	return true;
}

bool UGSVFXComponent::PlayVFXByCategory(EGSVFXCategory VFXCategory, const FVector& Location, const FRotator& Rotation)
{
	// Find VFX by category
	for (const FGSVFXData& VFXData : AvailableVFX)
	{
		if (VFXData.VFXCategory == VFXCategory)
		{
			return PlayVFX(VFXData.VFXName, Location, Rotation);
		}
	}
	return false;
}

bool UGSVFXComponent::PlayVFXByType(EGSVFXType VFXType, const FVector& Location, const FRotator& Rotation)
{
	// Find VFX by type
	for (const FGSVFXData& VFXData : AvailableVFX)
	{
		if (VFXData.VFXType == VFXType)
		{
			return PlayVFX(VFXData.VFXName, Location, Rotation);
		}
	}
	return false;
}

bool UGSVFXComponent::StopVFX(const FString& VFXName)
{
	if (!bEnableVFXSystem)
	{
		return false;
	}

	// Find and stop VFX
	for (int32 i = 0; i < ActiveVFX.Num(); i++)
	{
		if (ActiveVFX[i].VFXData.VFXName == VFXName)
		{
			StopVFXInternal(VFXName);
			ActiveVFX.RemoveAt(i);
			NotifyVFXStopped(VFXName);
			UE_LOG(LogTemp, Warning, TEXT("VFX stopped: %s"), *VFXName);
			return true;
		}
	}

	return false;
}

bool UGSVFXComponent::StopAllVFX()
{
	if (!bEnableVFXSystem)
	{
		return false;
	}

	// Stop all VFX
	for (const FGSActiveVFX& VFX : ActiveVFX)
	{
		StopVFXInternal(VFX.VFXData.VFXName);
		NotifyVFXStopped(VFX.VFXData.VFXName);
	}

	ActiveVFX.Empty();
	UE_LOG(LogTemp, Warning, TEXT("All VFX stopped"));
	return true;
}

bool UGSVFXComponent::StopVFXByCategory(EGSVFXCategory VFXCategory)
{
	if (!bEnableVFXSystem)
	{
		return false;
	}

	// Stop VFX by category
	for (int32 i = ActiveVFX.Num() - 1; i >= 0; i--)
	{
		if (ActiveVFX[i].VFXData.VFXCategory == VFXCategory)
		{
			FString VFXName = ActiveVFX[i].VFXData.VFXName;
			StopVFXInternal(VFXName);
			ActiveVFX.RemoveAt(i);
			NotifyVFXStopped(VFXName);
		}
	}

	return true;
}

bool UGSVFXComponent::StopVFXByType(EGSVFXType VFXType)
{
	if (!bEnableVFXSystem)
	{
		return false;
	}

	// Stop VFX by type
	for (int32 i = ActiveVFX.Num() - 1; i >= 0; i--)
	{
		if (ActiveVFX[i].VFXData.VFXType == VFXType)
		{
			FString VFXName = ActiveVFX[i].VFXData.VFXName;
			StopVFXInternal(VFXName);
			ActiveVFX.RemoveAt(i);
			NotifyVFXStopped(VFXName);
		}
	}

	return true;
}

bool UGSVFXComponent::IsVFXPlaying(const FString& VFXName) const
{
	for (const FGSActiveVFX& VFX : ActiveVFX)
	{
		if (VFX.VFXData.VFXName == VFXName)
		{
			return VFX.bIsActive;
		}
	}
	return false;
}

bool UGSVFXComponent::IsVFXPlayingByCategory(EGSVFXCategory VFXCategory) const
{
	for (const FGSActiveVFX& VFX : ActiveVFX)
	{
		if (VFX.VFXData.VFXCategory == VFXCategory && VFX.bIsActive)
		{
			return true;
		}
	}
	return false;
}

bool UGSVFXComponent::IsVFXPlayingByType(EGSVFXType VFXType) const
{
	for (const FGSActiveVFX& VFX : ActiveVFX)
	{
		if (VFX.VFXData.VFXType == VFXType && VFX.bIsActive)
		{
			return true;
		}
	}
	return false;
}

int32 UGSVFXComponent::GetActiveVFXCountByCategory(EGSVFXCategory VFXCategory) const
{
	int32 Count = 0;
	for (const FGSActiveVFX& VFX : ActiveVFX)
	{
		if (VFX.VFXData.VFXCategory == VFXCategory && VFX.bIsActive)
		{
			Count++;
		}
	}
	return Count;
}

int32 UGSVFXComponent::GetActiveVFXCountByType(EGSVFXType VFXType) const
{
	int32 Count = 0;
	for (const FGSActiveVFX& VFX : ActiveVFX)
	{
		if (VFX.VFXData.VFXType == VFXType && VFX.bIsActive)
		{
			Count++;
		}
	}
	return Count;
}

TArray<FGSActiveVFX> UGSVFXComponent::GetActiveVFXByCategory(EGSVFXCategory VFXCategory) const
{
	TArray<FGSActiveVFX> FoundVFX;
	for (const FGSActiveVFX& VFX : ActiveVFX)
	{
		if (VFX.VFXData.VFXCategory == VFXCategory && VFX.bIsActive)
		{
			FoundVFX.Add(VFX);
		}
	}
	return FoundVFX;
}

TArray<FGSActiveVFX> UGSVFXComponent::GetActiveVFXByType(EGSVFXType VFXType) const
{
	TArray<FGSActiveVFX> FoundVFX;
	for (const FGSActiveVFX& VFX : ActiveVFX)
	{
		if (VFX.VFXData.VFXType == VFXType && VFX.bIsActive)
		{
			FoundVFX.Add(VFX);
		}
	}
	return FoundVFX;
}

void UGSVFXComponent::AddVFX(const FGSVFXData& NewVFX)
{
	// Check if VFX already exists
	for (int32 i = 0; i < AvailableVFX.Num(); i++)
	{
		if (AvailableVFX[i].VFXName == NewVFX.VFXName)
		{
			AvailableVFX[i] = NewVFX;
			return;
		}
	}

	// Add new VFX
	AvailableVFX.Add(NewVFX);
}

void UGSVFXComponent::RemoveVFX(const FString& VFXName)
{
	AvailableVFX.RemoveAll([VFXName](const FGSVFXData& VFX) {
		return VFX.VFXName == VFXName;
	});
}

FGSVFXData UGSVFXComponent::GetVFXData(const FString& VFXName) const
{
	for (const FGSVFXData& VFXData : AvailableVFX)
	{
		if (VFXData.VFXName == VFXName)
		{
			return VFXData;
		}
	}
	return FGSVFXData();
}

void UGSVFXComponent::SetVFXEnabled(bool bEnabled)
{
	bEnableVFXSystem = bEnabled;
	if (!bEnabled)
	{
		StopAllVFX();
	}
}

void UGSVFXComponent::SetParticleVFXEnabled(bool bEnabled)
{
	bEnableParticleVFX = bEnabled;
	if (!bEnabled)
	{
		StopVFXByType(EGSVFXType::Particle);
	}
}

void UGSVFXComponent::SetNiagaraVFXEnabled(bool bEnabled)
{
	bEnableNiagaraVFX = bEnabled;
	if (!bEnabled)
	{
		StopVFXByType(EGSVFXType::Niagara);
	}
}

void UGSVFXComponent::SetDecalVFXEnabled(bool bEnabled)
{
	bEnableDecalVFX = bEnabled;
	if (!bEnabled)
	{
		StopVFXByType(EGSVFXType::Decal);
	}
}

void UGSVFXComponent::SetMeshVFXEnabled(bool bEnabled)
{
	bEnableMeshVFX = bEnabled;
	if (!bEnabled)
	{
		StopVFXByType(EGSVFXType::Mesh);
	}
}

void UGSVFXComponent::SetLightVFXEnabled(bool bEnabled)
{
	bEnableLightVFX = bEnabled;
	if (!bEnabled)
	{
		StopVFXByType(EGSVFXType::Light);
	}
}

void UGSVFXComponent::SetAudioVFXEnabled(bool bEnabled)
{
	bEnableAudioVFX = bEnabled;
	if (!bEnabled)
	{
		StopVFXByType(EGSVFXType::Sound);
	}
}

void UGSVFXComponent::ExecuteVFX(const FGSVFXData& VFXData, const FVector& Location, const FRotator& Rotation)
{
	// Execute VFX logic based on type
	switch (VFXData.VFXType)
	{
	case EGSVFXType::Particle:
		if (bEnableParticleVFX && VFXData.ParticleSystem)
		{
			// Create particle system component
			UParticleSystemComponent* ParticleComponent = NewObject<UParticleSystemComponent>(this);
			ParticleComponent->SetTemplate(VFXData.ParticleSystem);
			ParticleComponent->SetWorldLocation(Location + VFXData.Offset);
			ParticleComponent->SetWorldRotation(Rotation + VFXData.Rotation);
			ParticleComponent->SetWorldScale3D(FVector(VFXData.Scale));
			ParticleComponent->Activate();
		}
		break;

	case EGSVFXType::Niagara:
		if (bEnableNiagaraVFX && VFXData.NiagaraSystem)
		{
			// Create Niagara component
			UNiagaraComponent* NiagaraComponent = NewObject<UNiagaraComponent>(this);
			NiagaraComponent->SetAsset(VFXData.NiagaraSystem);
			NiagaraComponent->SetWorldLocation(Location + VFXData.Offset);
			NiagaraComponent->SetWorldRotation(Rotation + VFXData.Rotation);
			NiagaraComponent->SetWorldScale3D(FVector(VFXData.Scale));
			NiagaraComponent->Activate();
		}
		break;

	case EGSVFXType::Decal:
		if (bEnableDecalVFX && VFXData.DecalMaterial)
		{
			// Create decal component
			UDecalComponent* DecalComponent = NewObject<UDecalComponent>(this);
			DecalComponent->SetDecalMaterial(VFXData.DecalMaterial);
			DecalComponent->SetWorldLocation(Location + VFXData.Offset);
			DecalComponent->SetWorldRotation(Rotation + VFXData.Rotation);
			DecalComponent->SetWorldScale3D(FVector(VFXData.Scale));
			DecalComponent->Activate();
		}
		break;

	case EGSVFXType::Mesh:
		if (bEnableMeshVFX && VFXData.Mesh)
		{
			// Create mesh component
			UStaticMeshComponent* MeshComponent = NewObject<UStaticMeshComponent>(this);
			MeshComponent->SetStaticMesh(VFXData.Mesh);
			MeshComponent->SetWorldLocation(Location + VFXData.Offset);
			MeshComponent->SetWorldRotation(Rotation + VFXData.Rotation);
			MeshComponent->SetWorldScale3D(FVector(VFXData.Scale));
			if (VFXData.MeshMaterial)
			{
				MeshComponent->SetMaterial(0, VFXData.MeshMaterial);
			}
			MeshComponent->Activate();
		}
		break;

	case EGSVFXType::Light:
		if (bEnableLightVFX)
		{
			// Create light component
			UPointLightComponent* LightComponent = NewObject<UPointLightComponent>(this);
			LightComponent->SetWorldLocation(Location + VFXData.Offset);
			LightComponent->SetWorldRotation(Rotation + VFXData.Rotation);
			LightComponent->SetIntensity(1000.0f);
			LightComponent->SetLightColor(FLinearColor::Red);
			LightComponent->Activate();
		}
		break;

	case EGSVFXType::Sound:
		if (bEnableAudioVFX)
		{
			// Create audio component
			UAudioComponent* AudioComponent = NewObject<UAudioComponent>(this);
			AudioComponent->SetWorldLocation(Location + VFXData.Offset);
			AudioComponent->Play();
		}
		break;

	default:
		break;
	}

	UE_LOG(LogTemp, Warning, TEXT("Executed VFX: %s"), *VFXData.VFXName);
}

void UGSVFXComponent::StopVFXInternal(const FString& VFXName)
{
	// Stop VFX internally
	// This would typically stop the specific VFX components
	UE_LOG(LogTemp, Warning, TEXT("Stopped VFX internally: %s"), *VFXName);
}

bool UGSVFXComponent::ValidateVFX(const FGSVFXData& VFXData) const
{
	// Check if VFX is valid
	if (VFXData.VFXName.IsEmpty())
	{
		return false;
	}

	// Check if VFX system is enabled
	if (!bEnableVFXSystem)
	{
		return false;
	}

	// Check if specific VFX type is enabled
	switch (VFXData.VFXType)
	{
	case EGSVFXType::Particle:
		if (!bEnableParticleVFX)
		{
			return false;
		}
		break;
	case EGSVFXType::Niagara:
		if (!bEnableNiagaraVFX)
		{
			return false;
		}
		break;
	case EGSVFXType::Decal:
		if (!bEnableDecalVFX)
		{
			return false;
		}
		break;
	case EGSVFXType::Mesh:
		if (!bEnableMeshVFX)
		{
			return false;
		}
		break;
	case EGSVFXType::Light:
		if (!bEnableLightVFX)
		{
			return false;
		}
		break;
	case EGSVFXType::Sound:
		if (!bEnableAudioVFX)
		{
			return false;
		}
		break;
	default:
		break;
	}

	return true;
}

bool UGSVFXComponent::CheckVFXRequirements(const FGSVFXData& VFXData) const
{
	// Check required tags
	if (!VFXData.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

bool UGSVFXComponent::CheckVFXLimits(EGSVFXType VFXType) const
{
	// Check if VFX limits are reached
	switch (VFXType)
	{
	case EGSVFXType::Particle:
		return GetActiveVFXCountByType(EGSVFXType::Particle) < MaxParticleVFX;
	case EGSVFXType::Niagara:
		return GetActiveVFXCountByType(EGSVFXType::Niagara) < MaxNiagaraVFX;
	case EGSVFXType::Decal:
		return GetActiveVFXCountByType(EGSVFXType::Decal) < MaxDecalVFX;
	case EGSVFXType::Mesh:
		return GetActiveVFXCountByType(EGSVFXType::Mesh) < MaxMeshVFX;
	default:
		return true;
	}
}

void UGSVFXComponent::NotifyVFXStarted(const FString& VFXName)
{
	OnVFXStarted.Broadcast(VFXName);
}

void UGSVFXComponent::NotifyVFXStopped(const FString& VFXName)
{
	OnVFXStopped.Broadcast(VFXName);
}

void UGSVFXComponent::NotifyVFXCompleted(const FString& VFXName)
{
	OnVFXCompleted.Broadcast(VFXName);
}

void UGSVFXComponent::NotifyVFXLimitReached(EGSVFXType VFXType)
{
	OnVFXLimitReached.Broadcast(VFXType);
}
