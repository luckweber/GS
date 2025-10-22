// Fill out your copyright notice in the Description page of Project Settings.

#include "Debug/GSDebugComponent.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

UGSDebugComponent::UGSDebugComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	DebugUpdateTimer = 0.0f;
	DebugSettings.bEnableDebugSystem = true;
	DebugSettings.bEnableDebugUI = true;
	DebugSettings.bEnableDebugLogging = true;
	DebugSettings.bEnableDebugOverlay = true;
	DebugSettings.bEnableDebugConsole = true;
	DebugSettings.bEnableDebugProfiling = true;
	DebugSettings.bEnableDebugMemoryTracking = true;
	DebugSettings.bEnableDebugPerformanceTracking = true;
	DebugSettings.MinDebugLevel = EGSDebugLevel::Info;
	DebugSettings.MaxDebugMessages = 100;
	DebugSettings.DebugUpdateRate = 0.1f;
	DebugSettings.bShowDebugInfo = true;
	DebugSettings.bShowDebugStats = true;
	DebugSettings.bShowDebugWarnings = true;
	DebugSettings.bShowDebugErrors = true;
}

void UGSDebugComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeDebugSystem();
}

void UGSDebugComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (DebugSettings.bEnableDebugSystem)
	{
		UpdateDebug(DeltaTime);
	}
}

void UGSDebugComponent::InitializeDebugSystem()
{
	// Initialize debug system
	UE_LOG(LogTemp, Warning, TEXT("Debug component initialized"));
}

void UGSDebugComponent::UpdateDebug(float DeltaTime)
{
	DebugUpdateTimer += DeltaTime;
	if (DebugUpdateTimer >= DebugSettings.DebugUpdateRate)
	{
		DebugUpdateTimer = 0.0f;
		UpdateDebugTimers(DeltaTime);
		RemoveOldDebugMessages();
	}
}

void UGSDebugComponent::UpdateDebugTimers(float DeltaTime)
{
	// Update all debug timers
	for (auto& TimerPair : DebugTimers)
	{
		TimerPair.Value += DeltaTime;
		NotifyDebugTimerChanged(TimerPair.Key);
	}
}

void UGSDebugComponent::RemoveOldDebugMessages()
{
	// Remove old debug messages if we exceed the limit
	if (DebugMessages.Num() > DebugSettings.MaxDebugMessages)
	{
		int32 MessagesToRemove = DebugMessages.Num() - DebugSettings.MaxDebugMessages;
		DebugMessages.RemoveAt(0, MessagesToRemove);
	}
}

void UGSDebugComponent::LogDebug(const FString& Message, EGSDebugType DebugType, EGSDebugLevel DebugLevel, const FString& Category, const FString& Source)
{
	if (!DebugSettings.bEnableDebugSystem || !DebugSettings.bEnableDebugLogging)
	{
		return;
	}

	// Check if debug level is high enough
	if (DebugLevel < DebugSettings.MinDebugLevel)
	{
		return;
	}

	// Create debug message
	FGSDebugMessage DebugMessage;
	DebugMessage.Message = Message;
	DebugMessage.DebugType = DebugType;
	DebugMessage.DebugLevel = DebugLevel;
	DebugMessage.Category = Category;
	DebugMessage.Source = Source;
	DebugMessage.Timestamp = FDateTime::Now();
	DebugMessage.bIsPersistent = (DebugLevel == EGSDebugLevel::Error);
	DebugMessage.DisplayDuration = 5.0f;
	DebugMessage.DisplayColor = FLinearColor::White;

	// Set display color based on debug level
	switch (DebugLevel)
	{
	case EGSDebugLevel::Error:
		DebugMessage.DisplayColor = FLinearColor::Red;
		break;
	case EGSDebugLevel::Warning:
		DebugMessage.DisplayColor = FLinearColor::Yellow;
		break;
	case EGSDebugLevel::Info:
		DebugMessage.DisplayColor = FLinearColor::White;
		break;
	case EGSDebugLevel::Verbose:
		DebugMessage.DisplayColor = FLinearColor::Green;
		break;
	case EGSDebugLevel::VeryVerbose:
		DebugMessage.DisplayColor = FLinearColor::Blue;
		break;
	default:
		break;
	}

	AddDebugMessage(DebugMessage);
}

void UGSDebugComponent::LogError(const FString& Message, EGSDebugType DebugType, const FString& Category, const FString& Source)
{
	LogDebug(Message, DebugType, EGSDebugLevel::Error, Category, Source);
}

void UGSDebugComponent::LogWarning(const FString& Message, EGSDebugType DebugType, const FString& Category, const FString& Source)
{
	LogDebug(Message, DebugType, EGSDebugLevel::Warning, Category, Source);
}

void UGSDebugComponent::LogInfo(const FString& Message, EGSDebugType DebugType, const FString& Category, const FString& Source)
{
	LogDebug(Message, DebugType, EGSDebugLevel::Info, Category, Source);
}

void UGSDebugComponent::LogVerbose(const FString& Message, EGSDebugType DebugType, const FString& Category, const FString& Source)
{
	LogDebug(Message, DebugType, EGSDebugLevel::Verbose, Category, Source);
}

void UGSDebugComponent::SetDebugStat(const FString& StatName, float Value)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	DebugStats.Add(StatName, Value);
	NotifyDebugStatChanged(StatName);
	UE_LOG(LogTemp, Warning, TEXT("Debug stat set: %s = %f"), *StatName, Value);
}

float UGSDebugComponent::GetDebugStat(const FString& StatName) const
{
	if (const float* Value = DebugStats.Find(StatName))
	{
		return *Value;
	}
	return 0.0f;
}

void UGSDebugComponent::IncrementDebugStat(const FString& StatName, float Amount)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	float CurrentValue = GetDebugStat(StatName);
	SetDebugStat(StatName, CurrentValue + Amount);
}

void UGSDebugComponent::DecrementDebugStat(const FString& StatName, float Amount)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	float CurrentValue = GetDebugStat(StatName);
	SetDebugStat(StatName, CurrentValue - Amount);
}

void UGSDebugComponent::StartDebugTimer(const FString& TimerName)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	DebugTimers.Add(TimerName, 0.0f);
	NotifyDebugTimerChanged(TimerName);
	UE_LOG(LogTemp, Warning, TEXT("Debug timer started: %s"), *TimerName);
}

void UGSDebugComponent::StopDebugTimer(const FString& TimerName)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	if (DebugTimers.Contains(TimerName))
	{
		DebugTimers.Remove(TimerName);
		NotifyDebugTimerChanged(TimerName);
		UE_LOG(LogTemp, Warning, TEXT("Debug timer stopped: %s"), *TimerName);
	}
}

float UGSDebugComponent::GetDebugTimer(const FString& TimerName) const
{
	if (const float* Value = DebugTimers.Find(TimerName))
	{
		return *Value;
	}
	return 0.0f;
}

void UGSDebugComponent::ResetDebugTimer(const FString& TimerName)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	if (DebugTimers.Contains(TimerName))
	{
		DebugTimers[TimerName] = 0.0f;
		NotifyDebugTimerChanged(TimerName);
		UE_LOG(LogTemp, Warning, TEXT("Debug timer reset: %s"), *TimerName);
	}
}

void UGSDebugComponent::SetDebugCounter(const FString& CounterName, int32 Value)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	DebugCounters.Add(CounterName, Value);
	NotifyDebugCounterChanged(CounterName);
	UE_LOG(LogTemp, Warning, TEXT("Debug counter set: %s = %d"), *CounterName, Value);
}

int32 UGSDebugComponent::GetDebugCounter(const FString& CounterName) const
{
	if (const int32* Value = DebugCounters.Find(CounterName))
	{
		return *Value;
	}
	return 0;
}

void UGSDebugComponent::IncrementDebugCounter(const FString& CounterName, int32 Amount)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	int32 CurrentValue = GetDebugCounter(CounterName);
	SetDebugCounter(CounterName, CurrentValue + Amount);
}

void UGSDebugComponent::DecrementDebugCounter(const FString& CounterName, int32 Amount)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	int32 CurrentValue = GetDebugCounter(CounterName);
	SetDebugCounter(CounterName, CurrentValue - Amount);
}

void UGSDebugComponent::SetDebugFlag(const FString& FlagName, bool Value)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	DebugFlags.Add(FlagName, Value);
	NotifyDebugFlagChanged(FlagName);
	UE_LOG(LogTemp, Warning, TEXT("Debug flag set: %s = %s"), *FlagName, Value ? TEXT("true") : TEXT("false"));
}

bool UGSDebugComponent::GetDebugFlag(const FString& FlagName) const
{
	if (const bool* Value = DebugFlags.Find(FlagName))
	{
		return *Value;
	}
	return false;
}

void UGSDebugComponent::ToggleDebugFlag(const FString& FlagName)
{
	if (!DebugSettings.bEnableDebugSystem)
	{
		return;
	}

	bool CurrentValue = GetDebugFlag(FlagName);
	SetDebugFlag(FlagName, !CurrentValue);
}

TArray<FGSDebugMessage> UGSDebugComponent::GetDebugMessagesByType(EGSDebugType DebugType) const
{
	TArray<FGSDebugMessage> FilteredMessages;
	for (const FGSDebugMessage& Message : DebugMessages)
	{
		if (Message.DebugType == DebugType)
		{
			FilteredMessages.Add(Message);
		}
	}
	return FilteredMessages;
}

TArray<FGSDebugMessage> UGSDebugComponent::GetDebugMessagesByLevel(EGSDebugLevel DebugLevel) const
{
	TArray<FGSDebugMessage> FilteredMessages;
	for (const FGSDebugMessage& Message : DebugMessages)
	{
		if (Message.DebugLevel == DebugLevel)
		{
			FilteredMessages.Add(Message);
		}
	}
	return FilteredMessages;
}

TArray<FGSDebugMessage> UGSDebugComponent::GetDebugMessagesByCategory(const FString& Category) const
{
	TArray<FGSDebugMessage> FilteredMessages;
	for (const FGSDebugMessage& Message : DebugMessages)
	{
		if (Message.Category == Category)
		{
			FilteredMessages.Add(Message);
		}
	}
	return FilteredMessages;
}

void UGSDebugComponent::ClearDebugMessages()
{
	DebugMessages.Empty();
	UE_LOG(LogTemp, Warning, TEXT("Debug messages cleared"));
}

void UGSDebugComponent::ClearDebugMessagesByType(EGSDebugType DebugType)
{
	DebugMessages.RemoveAll([DebugType](const FGSDebugMessage& Message) {
		return Message.DebugType == DebugType;
	});
	UE_LOG(LogTemp, Warning, TEXT("Debug messages cleared by type: %d"), (int32)DebugType);
}

void UGSDebugComponent::ClearDebugMessagesByLevel(EGSDebugLevel DebugLevel)
{
	DebugMessages.RemoveAll([DebugLevel](const FGSDebugMessage& Message) {
		return Message.DebugLevel == DebugLevel;
	});
	UE_LOG(LogTemp, Warning, TEXT("Debug messages cleared by level: %d"), (int32)DebugLevel);
}

void UGSDebugComponent::ClearDebugMessagesByCategory(const FString& Category)
{
	DebugMessages.RemoveAll([Category](const FGSDebugMessage& Message) {
		return Message.Category == Category;
	});
	UE_LOG(LogTemp, Warning, TEXT("Debug messages cleared by category: %s"), *Category);
}

void UGSDebugComponent::SetDebugEnabled(bool bEnabled)
{
	DebugSettings.bEnableDebugSystem = bEnabled;
	if (!bEnabled)
	{
		ClearDebugMessages();
		DebugStats.Empty();
		DebugTimers.Empty();
		DebugCounters.Empty();
		DebugFlags.Empty();
	}
}

void UGSDebugComponent::SetDebugUIEnabled(bool bEnabled)
{
	DebugSettings.bEnableDebugUI = bEnabled;
}

void UGSDebugComponent::SetDebugLoggingEnabled(bool bEnabled)
{
	DebugSettings.bEnableDebugLogging = bEnabled;
}

void UGSDebugComponent::SetDebugOverlayEnabled(bool bEnabled)
{
	DebugSettings.bEnableDebugOverlay = bEnabled;
}

void UGSDebugComponent::SetDebugConsoleEnabled(bool bEnabled)
{
	DebugSettings.bEnableDebugConsole = bEnabled;
}

void UGSDebugComponent::SetDebugProfilingEnabled(bool bEnabled)
{
	DebugSettings.bEnableDebugProfiling = bEnabled;
}

void UGSDebugComponent::SetDebugMemoryTrackingEnabled(bool bEnabled)
{
	DebugSettings.bEnableDebugMemoryTracking = bEnabled;
}

void UGSDebugComponent::SetDebugPerformanceTrackingEnabled(bool bEnabled)
{
	DebugSettings.bEnableDebugPerformanceTracking = bEnabled;
}

void UGSDebugComponent::SetMinDebugLevel(EGSDebugLevel NewLevel)
{
	DebugSettings.MinDebugLevel = NewLevel;
}

void UGSDebugComponent::SetMaxDebugMessages(int32 NewMax)
{
	DebugSettings.MaxDebugMessages = NewMax;
}

void UGSDebugComponent::SetDebugUpdateRate(float NewRate)
{
	DebugSettings.DebugUpdateRate = NewRate;
}

void UGSDebugComponent::AddDebugMessage(const FGSDebugMessage& DebugMessage)
{
	DebugMessages.Add(DebugMessage);
	NotifyDebugMessageAdded(DebugMessage);
}

void UGSDebugComponent::NotifyDebugMessageAdded(const FGSDebugMessage& DebugMessage)
{
	OnDebugMessageAdded.Broadcast(DebugMessage);
}

void UGSDebugComponent::NotifyDebugStatChanged(const FString& StatName)
{
	OnDebugStatChanged.Broadcast(StatName);
}

void UGSDebugComponent::NotifyDebugTimerChanged(const FString& TimerName)
{
	OnDebugTimerChanged.Broadcast(TimerName);
}

void UGSDebugComponent::NotifyDebugCounterChanged(const FString& CounterName)
{
	OnDebugCounterChanged.Broadcast(CounterName);
}

void UGSDebugComponent::NotifyDebugFlagChanged(const FString& FlagName)
{
	OnDebugFlagChanged.Broadcast(FlagName);
}
