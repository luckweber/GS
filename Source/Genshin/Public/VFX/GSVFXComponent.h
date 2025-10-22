// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "Particles/ParticleSystem.h"
#include "Components/DecalComponent.h"
#include "Materials/MaterialInterface.h"
#include "GSVFXComponent.generated.h"

UENUM(BlueprintType)
enum class EGSVFXType : uint8
{
	Particle	UMETA(DisplayName = "Particle"),
	Niagara		UMETA(DisplayName = "Niagara"),
	Decal		UMETA(DisplayName = "Decal"),
	Mesh		UMETA(DisplayName = "Mesh"),
	Light		UMETA(DisplayName = "Light"),
	Sound		UMETA(DisplayName = "Sound")
};

UENUM(BlueprintType)
enum class EGSVFXCategory : uint8
{
	Combat		UMETA(DisplayName = "Combat"),
	Magic		UMETA(DisplayName = "Magic"),
	Elemental	UMETA(DisplayName = "Elemental"),
	Environment	UMETA(DisplayName = "Environment"),
	UI			UMETA(DisplayName = "UI"),
	Debug		UMETA(DisplayName = "Debug")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSVFXData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString VFXName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString VFXDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSVFXType VFXType = EGSVFXType::Particle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSVFXCategory VFXCategory = EGSVFXCategory::Combat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UParticleSystem* ParticleSystem;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UNiagaraSystem* NiagaraSystem;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UMaterialInterface* DecalMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UStaticMesh* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UMaterialInterface* MeshMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Duration = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Scale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector Offset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FRotator Rotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAttachToActor = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bFollowActor = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoDestroy = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bLooping = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSActiveVFX
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FGSVFXData VFXData;

	UPROPERTY(BlueprintReadOnly)
	UParticleSystemComponent* ParticleComponent;

	UPROPERTY(BlueprintReadOnly)
	UNiagaraComponent* NiagaraComponent;

	UPROPERTY(BlueprintReadOnly)
	UDecalComponent* DecalComponent;

	UPROPERTY(BlueprintReadOnly)
	UStaticMeshComponent* MeshComponent;

	UPROPERTY(BlueprintReadOnly)
	class UPointLightComponent* LightComponent;

	UPROPERTY(BlueprintReadOnly)
	class UAudioComponent* AudioComponent;

	UPROPERTY(BlueprintReadOnly)
	float RemainingTime = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	bool bIsActive = false;

	UPROPERTY(BlueprintReadOnly)
	FDateTime StartTime;

	UPROPERTY(BlueprintReadOnly)
	FDateTime EndTime;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSVFXComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSVFXComponent();

protected:
	virtual void BeginPlay() override;

	// VFX data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX System")
	TArray<FGSVFXData> AvailableVFX;

	// Active VFX
	UPROPERTY(BlueprintReadOnly, Category = "VFX System")
	TArray<FGSActiveVFX> ActiveVFX;

	// VFX settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	bool bEnableVFXSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	bool bEnableParticleVFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	bool bEnableNiagaraVFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	bool bEnableDecalVFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	bool bEnableMeshVFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	bool bEnableLightVFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	bool bEnableAudioVFX = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	float VFXUpdateRate = 0.1f;

	UPROPERTY(BlueprintReadOnly, Category = "VFX System")
	float VFXUpdateTimer = 0.0f;

	// VFX limits
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	int32 MaxActiveVFX = 50;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	int32 MaxParticleVFX = 20;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	int32 MaxNiagaraVFX = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	int32 MaxDecalVFX = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "VFX Settings")
	int32 MaxMeshVFX = 10;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializeVFXSystem();

	// VFX management
	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool PlayVFX(const FString& VFXName, const FVector& Location = FVector::ZeroVector, const FRotator& Rotation = FRotator::ZeroRotator);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool PlayVFXByCategory(EGSVFXCategory VFXCategory, const FVector& Location = FVector::ZeroVector, const FRotator& Rotation = FRotator::ZeroRotator);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool PlayVFXByType(EGSVFXType VFXType, const FVector& Location = FVector::ZeroVector, const FRotator& Rotation = FRotator::ZeroRotator);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool StopVFX(const FString& VFXName);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool StopAllVFX();

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool StopVFXByCategory(EGSVFXCategory VFXCategory);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool StopVFXByType(EGSVFXType VFXType);

	// VFX queries
	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool IsVFXPlaying(const FString& VFXName) const;

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool IsVFXPlayingByCategory(EGSVFXCategory VFXCategory) const;

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	bool IsVFXPlayingByType(EGSVFXType VFXType) const;

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	int32 GetActiveVFXCount() const { return ActiveVFX.Num(); }

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	int32 GetActiveVFXCountByCategory(EGSVFXCategory VFXCategory) const;

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	int32 GetActiveVFXCountByType(EGSVFXType VFXType) const;

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	TArray<FGSActiveVFX> GetActiveVFX() const { return ActiveVFX; }

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	TArray<FGSActiveVFX> GetActiveVFXByCategory(EGSVFXCategory VFXCategory) const;

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	TArray<FGSActiveVFX> GetActiveVFXByType(EGSVFXType VFXType) const;

	// VFX data management
	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void AddVFX(const FGSVFXData& NewVFX);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void RemoveVFX(const FString& VFXName);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	FGSVFXData GetVFXData(const FString& VFXName) const;

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	TArray<FGSVFXData> GetAvailableVFX() const { return AvailableVFX; }

	// VFX settings
	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void SetVFXEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void SetParticleVFXEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void SetNiagaraVFXEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void SetDecalVFXEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void SetMeshVFXEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void SetLightVFXEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "VFX System")
	void SetAudioVFXEnabled(bool bEnabled);

	// VFX events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVFXStarted, const FString&, VFXName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVFXStopped, const FString&, VFXName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVFXCompleted, const FString&, VFXName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnVFXLimitReached, EGSVFXType, VFXType);

	UPROPERTY(BlueprintAssignable, Category = "VFX System")
	FOnVFXStarted OnVFXStarted;

	UPROPERTY(BlueprintAssignable, Category = "VFX System")
	FOnVFXStopped OnVFXStopped;

	UPROPERTY(BlueprintAssignable, Category = "VFX System")
	FOnVFXCompleted OnVFXCompleted;

	UPROPERTY(BlueprintAssignable, Category = "VFX System")
	FOnVFXLimitReached OnVFXLimitReached;

private:
	// Internal functions
	void UpdateVFX(float DeltaTime);
	void CheckVFXCompletion();
	void ExecuteVFX(const FGSVFXData& VFXData, const FVector& Location, const FRotator& Rotation);
	void StopVFXInternal(const FString& VFXName);
	bool ValidateVFX(const FGSVFXData& VFXData) const;
	bool CheckVFXRequirements(const FGSVFXData& VFXData) const;
	bool CheckVFXLimits(EGSVFXType VFXType) const;
	void NotifyVFXStarted(const FString& VFXName);
	void NotifyVFXStopped(const FString& VFXName);
	void NotifyVFXCompleted(const FString& VFXName);
	void NotifyVFXLimitReached(EGSVFXType VFXType);
};
