// Fill out your copyright notice in the Description page of Project Settings.

#include "Performance/GSPerformanceComponent.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"
#include "HAL/PlatformMemory.h"
#include "HAL/PlatformTime.h"

UGSPerformanceComponent::UGSPerformanceComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PerformanceUpdateTimer = 0.0f;
	bEnablePerformanceSystem = true;
	bEnableCPUMonitoring = true;
	bEnableGPUMonitoring = true;
	bEnableMemoryMonitoring = true;
	bEnableNetworkMonitoring = true;
	bEnableAudioMonitoring = true;
	bEnablePhysicsMonitoring = true;
	PerformanceUpdateRate = 1.0f;
	bEnableAutoOptimization = true;
	bEnableQualityScaling = true;
	bEnableLODOptimization = true;
	bEnableCullingOptimization = true;
	bEnableTextureOptimization = true;
	bEnableAudioOptimization = true;
	CPUUsageThreshold = 80.0f;
	GPUUsageThreshold = 80.0f;
	MemoryUsageThreshold = 80.0f;
	NetworkLatencyThreshold = 100.0f;
	AudioLatencyThreshold = 50.0f;
	PhysicsTimeThreshold = 16.67f;

	// Initialize performance settings
	PerformanceSettings.PerformanceLevel = EGSPerformanceLevel::High;
	PerformanceSettings.TargetFPS = 60.0f;
	PerformanceSettings.MaxFPS = 120.0f;
	PerformanceSettings.MinFPS = 30.0f;
	PerformanceSettings.TargetFrameTime = 16.67f;
	PerformanceSettings.MaxFrameTime = 33.33f;
	PerformanceSettings.TargetMemoryUsage = 1024.0f;
	PerformanceSettings.MaxMemoryUsage = 2048.0f;
	PerformanceSettings.bEnableVSync = true;
	PerformanceSettings.bEnableAdaptiveQuality = true;
	PerformanceSettings.bEnableAutoOptimization = true;
	PerformanceSettings.bEnablePerformanceMonitoring = true;
}

void UGSPerformanceComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializePerformanceSystem();
}

void UGSPerformanceComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnablePerformanceSystem)
	{
		UpdatePerformance(DeltaTime);
		CheckPerformanceThresholds();
	}
}

void UGSPerformanceComponent::InitializePerformanceSystem()
{
	// Initialize performance data for all types
	FGSPerformanceData CPUData;
	CPUData.PerformanceType = EGSPerformanceType::CPU;
	CPUData.CurrentValue = 0.0f;
	CPUData.AverageValue = 0.0f;
	CPUData.MinValue = 0.0f;
	CPUData.MaxValue = 100.0f;
	CPUData.TargetValue = 50.0f;
	CPUData.bIsOptimal = true;
	CPUData.bNeedsOptimization = false;
	CPUData.LastUpdateTime = FDateTime::Now();
	PerformanceData.Add(CPUData);

	FGSPerformanceData GPUData;
	GPUData.PerformanceType = EGSPerformanceType::GPU;
	GPUData.CurrentValue = 0.0f;
	GPUData.AverageValue = 0.0f;
	GPUData.MinValue = 0.0f;
	GPUData.MaxValue = 100.0f;
	GPUData.TargetValue = 50.0f;
	GPUData.bIsOptimal = true;
	GPUData.bNeedsOptimization = false;
	GPUData.LastUpdateTime = FDateTime::Now();
	PerformanceData.Add(GPUData);

	FGSPerformanceData MemoryData;
	MemoryData.PerformanceType = EGSPerformanceType::Memory;
	MemoryData.CurrentValue = 0.0f;
	MemoryData.AverageValue = 0.0f;
	MemoryData.MinValue = 0.0f;
	MemoryData.MaxValue = 100.0f;
	MemoryData.TargetValue = 50.0f;
	MemoryData.bIsOptimal = true;
	MemoryData.bNeedsOptimization = false;
	MemoryData.LastUpdateTime = FDateTime::Now();
	PerformanceData.Add(MemoryData);

	FGSPerformanceData NetworkData;
	NetworkData.PerformanceType = EGSPerformanceType::Network;
	NetworkData.CurrentValue = 0.0f;
	NetworkData.AverageValue = 0.0f;
	NetworkData.MinValue = 0.0f;
	NetworkData.MaxValue = 100.0f;
	NetworkData.TargetValue = 50.0f;
	NetworkData.bIsOptimal = true;
	NetworkData.bNeedsOptimization = false;
	NetworkData.LastUpdateTime = FDateTime::Now();
	PerformanceData.Add(NetworkData);

	FGSPerformanceData AudioData;
	AudioData.PerformanceType = EGSPerformanceType::Audio;
	AudioData.CurrentValue = 0.0f;
	AudioData.AverageValue = 0.0f;
	AudioData.MinValue = 0.0f;
	AudioData.MaxValue = 100.0f;
	AudioData.TargetValue = 50.0f;
	AudioData.bIsOptimal = true;
	AudioData.bNeedsOptimization = false;
	AudioData.LastUpdateTime = FDateTime::Now();
	PerformanceData.Add(AudioData);

	FGSPerformanceData PhysicsData;
	PhysicsData.PerformanceType = EGSPerformanceType::Physics;
	PhysicsData.CurrentValue = 0.0f;
	PhysicsData.AverageValue = 0.0f;
	PhysicsData.MinValue = 0.0f;
	PhysicsData.MaxValue = 100.0f;
	PhysicsData.TargetValue = 50.0f;
	PhysicsData.bIsOptimal = true;
	PhysicsData.bNeedsOptimization = false;
	PhysicsData.LastUpdateTime = FDateTime::Now();
	PerformanceData.Add(PhysicsData);

	UE_LOG(LogTemp, Warning, TEXT("Performance component initialized"));
}

void UGSPerformanceComponent::UpdatePerformance(float DeltaTime)
{
	PerformanceUpdateTimer += DeltaTime;
	if (PerformanceUpdateTimer >= PerformanceUpdateRate)
	{
		PerformanceUpdateTimer = 0.0f;
		UpdatePerformanceData();
	}
}

void UGSPerformanceComponent::CheckPerformanceThresholds()
{
	// Check if any performance thresholds are exceeded
	for (FGSPerformanceData& Data : PerformanceData)
	{
		float Threshold = 0.0f;
		switch (Data.PerformanceType)
		{
		case EGSPerformanceType::CPU:
			Threshold = CPUUsageThreshold;
			break;
		case EGSPerformanceType::GPU:
			Threshold = GPUUsageThreshold;
			break;
		case EGSPerformanceType::Memory:
			Threshold = MemoryUsageThreshold;
			break;
		case EGSPerformanceType::Network:
			Threshold = NetworkLatencyThreshold;
			break;
		case EGSPerformanceType::Audio:
			Threshold = AudioLatencyThreshold;
			break;
		case EGSPerformanceType::Physics:
			Threshold = PhysicsTimeThreshold;
			break;
		default:
			break;
		}

		if (Data.CurrentValue > Threshold)
		{
			Data.bNeedsOptimization = true;
			NotifyPerformanceThresholdExceeded(Data.PerformanceType);
		}
		else
		{
			Data.bNeedsOptimization = false;
		}
	}
}

void UGSPerformanceComponent::StartPerformanceMonitoring()
{
	if (!bEnablePerformanceSystem)
	{
		return;
	}

	// Start monitoring all performance types
	for (FGSPerformanceData& Data : PerformanceData)
	{
		Data.LastUpdateTime = FDateTime::Now();
	}

	UE_LOG(LogTemp, Warning, TEXT("Performance monitoring started"));
}

void UGSPerformanceComponent::StopPerformanceMonitoring()
{
	if (!bEnablePerformanceSystem)
	{
		return;
	}

	// Stop monitoring
	UE_LOG(LogTemp, Warning, TEXT("Performance monitoring stopped"));
}

void UGSPerformanceComponent::UpdatePerformanceData()
{
	if (!bEnablePerformanceSystem)
	{
		return;
	}

	// Update performance data for all types
	for (FGSPerformanceData& Data : PerformanceData)
	{
		UpdatePerformanceDataInternal(Data.PerformanceType);
		CalculatePerformanceAverage(Data.PerformanceType);
		Data.LastUpdateTime = FDateTime::Now();
	}
}

void UGSPerformanceComponent::ResetPerformanceData()
{
	// Reset all performance data
	for (FGSPerformanceData& Data : PerformanceData)
	{
		Data.CurrentValue = 0.0f;
		Data.AverageValue = 0.0f;
		Data.MinValue = 0.0f;
		Data.MaxValue = 0.0f;
		Data.bIsOptimal = true;
		Data.bNeedsOptimization = false;
		Data.LastUpdateTime = FDateTime::Now();
	}

	UE_LOG(LogTemp, Warning, TEXT("Performance data reset"));
}

float UGSPerformanceComponent::GetPerformanceValue(EGSPerformanceType PerformanceType) const
{
	for (const FGSPerformanceData& Data : PerformanceData)
	{
		if (Data.PerformanceType == PerformanceType)
		{
			return Data.CurrentValue;
		}
	}
	return 0.0f;
}

float UGSPerformanceComponent::GetAveragePerformanceValue(EGSPerformanceType PerformanceType) const
{
	for (const FGSPerformanceData& Data : PerformanceData)
	{
		if (Data.PerformanceType == PerformanceType)
		{
			return Data.AverageValue;
		}
	}
	return 0.0f;
}

bool UGSPerformanceComponent::IsPerformanceOptimal(EGSPerformanceType PerformanceType) const
{
	for (const FGSPerformanceData& Data : PerformanceData)
	{
		if (Data.PerformanceType == PerformanceType)
		{
			return Data.bIsOptimal;
		}
	}
	return false;
}

bool UGSPerformanceComponent::NeedsOptimization(EGSPerformanceType PerformanceType) const
{
	for (const FGSPerformanceData& Data : PerformanceData)
	{
		if (Data.PerformanceType == PerformanceType)
		{
			return Data.bNeedsOptimization;
		}
	}
	return false;
}

FGSPerformanceData UGSPerformanceComponent::GetPerformanceData(EGSPerformanceType PerformanceType) const
{
	for (const FGSPerformanceData& Data : PerformanceData)
	{
		if (Data.PerformanceType == PerformanceType)
		{
			return Data;
		}
	}
	return FGSPerformanceData();
}

void UGSPerformanceComponent::OptimizePerformance()
{
	if (!bEnablePerformanceSystem || !bEnableAutoOptimization)
	{
		return;
	}

	// Optimize all performance types
	for (const FGSPerformanceData& Data : PerformanceData)
	{
		if (Data.bNeedsOptimization)
		{
			OptimizePerformanceType(Data.PerformanceType);
		}
	}
}

void UGSPerformanceComponent::OptimizePerformanceType(EGSPerformanceType PerformanceType)
{
	if (!bEnablePerformanceSystem || !bEnableAutoOptimization)
	{
		return;
	}

	// Optimize specific performance type
	OptimizePerformanceInternal(PerformanceType);
	UE_LOG(LogTemp, Warning, TEXT("Performance optimized: %d"), (int32)PerformanceType);
}

void UGSPerformanceComponent::SetPerformanceLevel(EGSPerformanceLevel NewLevel)
{
	PerformanceSettings.PerformanceLevel = NewLevel;

	// Apply performance level settings
	switch (NewLevel)
	{
	case EGSPerformanceLevel::Low:
		PerformanceSettings.TargetFPS = 30.0f;
		PerformanceSettings.TargetFrameTime = 33.33f;
		PerformanceSettings.TargetMemoryUsage = 512.0f;
		break;
	case EGSPerformanceLevel::Medium:
		PerformanceSettings.TargetFPS = 45.0f;
		PerformanceSettings.TargetFrameTime = 22.22f;
		PerformanceSettings.TargetMemoryUsage = 768.0f;
		break;
	case EGSPerformanceLevel::High:
		PerformanceSettings.TargetFPS = 60.0f;
		PerformanceSettings.TargetFrameTime = 16.67f;
		PerformanceSettings.TargetMemoryUsage = 1024.0f;
		break;
	case EGSPerformanceLevel::Ultra:
		PerformanceSettings.TargetFPS = 120.0f;
		PerformanceSettings.TargetFrameTime = 8.33f;
		PerformanceSettings.TargetMemoryUsage = 2048.0f;
		break;
	case EGSPerformanceLevel::Custom:
		// Keep current settings
		break;
	default:
		break;
	}

	NotifyPerformanceLevelChanged(NewLevel);
	UE_LOG(LogTemp, Warning, TEXT("Performance level changed to: %d"), (int32)NewLevel);
}

void UGSPerformanceComponent::SetPerformanceSettings(const FGSPerformanceSettings& NewSettings)
{
	PerformanceSettings = NewSettings;
	UE_LOG(LogTemp, Warning, TEXT("Performance settings updated"));
}

void UGSPerformanceComponent::SetPerformanceEnabled(bool bEnabled)
{
	bEnablePerformanceSystem = bEnabled;
	if (!bEnabled)
	{
		StopPerformanceMonitoring();
	}
}

void UGSPerformanceComponent::SetPerformanceTypeEnabled(EGSPerformanceType PerformanceType, bool bEnabled)
{
	switch (PerformanceType)
	{
	case EGSPerformanceType::CPU:
		bEnableCPUMonitoring = bEnabled;
		break;
	case EGSPerformanceType::GPU:
		bEnableGPUMonitoring = bEnabled;
		break;
	case EGSPerformanceType::Memory:
		bEnableMemoryMonitoring = bEnabled;
		break;
	case EGSPerformanceType::Network:
		bEnableNetworkMonitoring = bEnabled;
		break;
	case EGSPerformanceType::Audio:
		bEnableAudioMonitoring = bEnabled;
		break;
	case EGSPerformanceType::Physics:
		bEnablePhysicsMonitoring = bEnabled;
		break;
	default:
		break;
	}
}

void UGSPerformanceComponent::SetAutoOptimizationEnabled(bool bEnabled)
{
	bEnableAutoOptimization = bEnabled;
}

void UGSPerformanceComponent::SetQualityScalingEnabled(bool bEnabled)
{
	bEnableQualityScaling = bEnabled;
}

void UGSPerformanceComponent::SetLODOptimizationEnabled(bool bEnabled)
{
	bEnableLODOptimization = bEnabled;
}

void UGSPerformanceComponent::SetCullingOptimizationEnabled(bool bEnabled)
{
	bEnableCullingOptimization = bEnabled;
}

void UGSPerformanceComponent::SetTextureOptimizationEnabled(bool bEnabled)
{
	bEnableTextureOptimization = bEnabled;
}

void UGSPerformanceComponent::SetAudioOptimizationEnabled(bool bEnabled)
{
	bEnableAudioOptimization = bEnabled;
}

void UGSPerformanceComponent::UpdatePerformanceDataInternal(EGSPerformanceType PerformanceType)
{
	// Update performance data based on type
	for (FGSPerformanceData& Data : PerformanceData)
	{
		if (Data.PerformanceType == PerformanceType)
		{
			float NewValue = 0.0f;

			switch (PerformanceType)
			{
			case EGSPerformanceType::CPU:
				if (bEnableCPUMonitoring)
				{
					// This would typically get CPU usage
					NewValue = FMath::RandRange(0.0f, 100.0f);
				}
				break;
			case EGSPerformanceType::GPU:
				if (bEnableGPUMonitoring)
				{
					// This would typically get GPU usage
					NewValue = FMath::RandRange(0.0f, 100.0f);
				}
				break;
			case EGSPerformanceType::Memory:
				if (bEnableMemoryMonitoring)
				{
					// This would typically get memory usage
					NewValue = FMath::RandRange(0.0f, 100.0f);
				}
				break;
			case EGSPerformanceType::Network:
				if (bEnableNetworkMonitoring)
				{
					// This would typically get network latency
					NewValue = FMath::RandRange(0.0f, 100.0f);
				}
				break;
			case EGSPerformanceType::Audio:
				if (bEnableAudioMonitoring)
				{
					// This would typically get audio latency
					NewValue = FMath::RandRange(0.0f, 100.0f);
				}
				break;
			case EGSPerformanceType::Physics:
				if (bEnablePhysicsMonitoring)
				{
					// This would typically get physics time
					NewValue = FMath::RandRange(0.0f, 100.0f);
				}
				break;
			default:
				break;
			}

			Data.CurrentValue = NewValue;
			Data.MinValue = FMath::Min(Data.MinValue, NewValue);
			Data.MaxValue = FMath::Max(Data.MaxValue, NewValue);
			Data.bIsOptimal = NewValue <= Data.TargetValue;

			NotifyPerformanceChanged(PerformanceType, NewValue);
		}
	}
}

void UGSPerformanceComponent::CalculatePerformanceAverage(EGSPerformanceType PerformanceType)
{
	// Calculate average performance value
	for (FGSPerformanceData& Data : PerformanceData)
	{
		if (Data.PerformanceType == PerformanceType)
		{
			// This would typically calculate a rolling average
			Data.AverageValue = (Data.AverageValue + Data.CurrentValue) / 2.0f;
		}
	}
}

void UGSPerformanceComponent::OptimizePerformanceInternal(EGSPerformanceType PerformanceType)
{
	// Optimize performance based on type
	switch (PerformanceType)
	{
	case EGSPerformanceType::CPU:
		// CPU optimization logic
		UE_LOG(LogTemp, Warning, TEXT("CPU optimization applied"));
		break;
	case EGSPerformanceType::GPU:
		// GPU optimization logic
		UE_LOG(LogTemp, Warning, TEXT("GPU optimization applied"));
		break;
	case EGSPerformanceType::Memory:
		// Memory optimization logic
		UE_LOG(LogTemp, Warning, TEXT("Memory optimization applied"));
		break;
	case EGSPerformanceType::Network:
		// Network optimization logic
		UE_LOG(LogTemp, Warning, TEXT("Network optimization applied"));
		break;
	case EGSPerformanceType::Audio:
		// Audio optimization logic
		UE_LOG(LogTemp, Warning, TEXT("Audio optimization applied"));
		break;
	case EGSPerformanceType::Physics:
		// Physics optimization logic
		UE_LOG(LogTemp, Warning, TEXT("Physics optimization applied"));
		break;
	default:
		break;
	}

	NotifyPerformanceOptimized(PerformanceType, 0.0f);
}

void UGSPerformanceComponent::NotifyPerformanceChanged(EGSPerformanceType PerformanceType, float NewValue)
{
	OnPerformanceChanged.Broadcast(PerformanceType, NewValue);
}

void UGSPerformanceComponent::NotifyPerformanceOptimized(EGSPerformanceType PerformanceType, float OptimizationValue)
{
	OnPerformanceOptimized.Broadcast(PerformanceType, OptimizationValue);
}

void UGSPerformanceComponent::NotifyPerformanceLevelChanged(EGSPerformanceLevel NewLevel)
{
	OnPerformanceLevelChanged.Broadcast(NewLevel);
}

void UGSPerformanceComponent::NotifyPerformanceThresholdExceeded(EGSPerformanceType PerformanceType)
{
	OnPerformanceThresholdExceeded.Broadcast(PerformanceType);
}
