// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GSPerformanceComponent.generated.h"

UENUM(BlueprintType)
enum class EGSPerformanceType : uint8
{
	CPU		UMETA(DisplayName = "CPU"),
	GPU		UMETA(DisplayName = "GPU"),
	Memory	UMETA(DisplayName = "Memory"),
	Network	UMETA(DisplayName = "Network"),
	Audio	UMETA(DisplayName = "Audio"),
	Physics	UMETA(DisplayName = "Physics")
};

UENUM(BlueprintType)
enum class EGSPerformanceLevel : uint8
{
	Low		UMETA(DisplayName = "Low"),
	Medium	UMETA(DisplayName = "Medium"),
	High	UMETA(DisplayName = "High"),
	Ultra	UMETA(DisplayName = "Ultra"),
	Custom	UMETA(DisplayName = "Custom")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSPerformanceData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	EGSPerformanceType PerformanceType = EGSPerformanceType::CPU;

	UPROPERTY(BlueprintReadOnly)
	float CurrentValue = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float AverageValue = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float MinValue = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float MaxValue = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float TargetValue = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	bool bIsOptimal = true;

	UPROPERTY(BlueprintReadOnly)
	bool bNeedsOptimization = false;

	UPROPERTY(BlueprintReadOnly)
	FDateTime LastUpdateTime;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSPerformanceSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSPerformanceLevel PerformanceLevel = EGSPerformanceLevel::High;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TargetFPS = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxFPS = 120.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MinFPS = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TargetFrameTime = 16.67f; // 60 FPS

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxFrameTime = 33.33f; // 30 FPS

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TargetMemoryUsage = 1024.0f; // MB

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MaxMemoryUsage = 2048.0f; // MB

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableVSync = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableAdaptiveQuality = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableAutoOptimization = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnablePerformanceMonitoring = true;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSPerformanceComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSPerformanceComponent();

protected:
	virtual void BeginPlay() override;

	// Performance data
	UPROPERTY(BlueprintReadOnly, Category = "Performance System")
	TArray<FGSPerformanceData> PerformanceData;

	// Performance settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	FGSPerformanceSettings PerformanceSettings;

	// Performance monitoring
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnablePerformanceSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableCPUMonitoring = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableGPUMonitoring = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableMemoryMonitoring = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableNetworkMonitoring = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableAudioMonitoring = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnablePhysicsMonitoring = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	float PerformanceUpdateRate = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Performance System")
	float PerformanceUpdateTimer = 0.0f;

	// Performance optimization
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableAutoOptimization = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableQualityScaling = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableLODOptimization = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableCullingOptimization = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableTextureOptimization = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	bool bEnableAudioOptimization = true;

	// Performance limits
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	float CPUUsageThreshold = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	float GPUUsageThreshold = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	float MemoryUsageThreshold = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	float NetworkLatencyThreshold = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	float AudioLatencyThreshold = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Performance Settings")
	float PhysicsTimeThreshold = 16.67f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializePerformanceSystem();

	// Performance monitoring
	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void StartPerformanceMonitoring();

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void StopPerformanceMonitoring();

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void UpdatePerformanceData();

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void ResetPerformanceData();

	// Performance queries
	UFUNCTION(BlueprintCallable, Category = "Performance System")
	float GetPerformanceValue(EGSPerformanceType PerformanceType) const;

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	float GetAveragePerformanceValue(EGSPerformanceType PerformanceType) const;

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	bool IsPerformanceOptimal(EGSPerformanceType PerformanceType) const;

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	bool NeedsOptimization(EGSPerformanceType PerformanceType) const;

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	FGSPerformanceData GetPerformanceData(EGSPerformanceType PerformanceType) const;

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	TArray<FGSPerformanceData> GetAllPerformanceData() const { return PerformanceData; }

	// Performance optimization
	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void OptimizePerformance();

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void OptimizePerformanceType(EGSPerformanceType PerformanceType);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetPerformanceLevel(EGSPerformanceLevel NewLevel);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetPerformanceSettings(const FGSPerformanceSettings& NewSettings);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	FGSPerformanceSettings GetPerformanceSettings() const { return PerformanceSettings; }

	// Performance settings
	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetPerformanceEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetPerformanceTypeEnabled(EGSPerformanceType PerformanceType, bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetAutoOptimizationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetQualityScalingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetLODOptimizationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetCullingOptimizationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetTextureOptimizationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Performance System")
	void SetAudioOptimizationEnabled(bool bEnabled);

	// Performance events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerformanceChanged, EGSPerformanceType, PerformanceType, float, NewValue);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPerformanceOptimized, EGSPerformanceType, PerformanceType, float, OptimizationValue);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPerformanceLevelChanged, EGSPerformanceLevel, NewLevel);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPerformanceThresholdExceeded, EGSPerformanceType, PerformanceType);

	UPROPERTY(BlueprintAssignable, Category = "Performance System")
	FOnPerformanceChanged OnPerformanceChanged;

	UPROPERTY(BlueprintAssignable, Category = "Performance System")
	FOnPerformanceOptimized OnPerformanceOptimized;

	UPROPERTY(BlueprintAssignable, Category = "Performance System")
	FOnPerformanceLevelChanged OnPerformanceLevelChanged;

	UPROPERTY(BlueprintAssignable, Category = "Performance System")
	FOnPerformanceThresholdExceeded OnPerformanceThresholdExceeded;

private:
	// Internal functions
	void UpdatePerformance(float DeltaTime);
	void CheckPerformanceThresholds();
	void OptimizePerformanceInternal(EGSPerformanceType PerformanceType);
	void UpdatePerformanceDataInternal(EGSPerformanceType PerformanceType);
	void CalculatePerformanceAverage(EGSPerformanceType PerformanceType);
	void NotifyPerformanceChanged(EGSPerformanceType PerformanceType, float NewValue);
	void NotifyPerformanceOptimized(EGSPerformanceType PerformanceType, float OptimizationValue);
	void NotifyPerformanceLevelChanged(EGSPerformanceLevel NewLevel);
	void NotifyPerformanceThresholdExceeded(EGSPerformanceType PerformanceType);
};
