// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GSDebugComponent.generated.h"

UENUM(BlueprintType)
enum class EGSDebugType : uint8
{
	General		UMETA(DisplayName = "General"),
	Combat		UMETA(DisplayName = "Combat"),
	Performance	UMETA(DisplayName = "Performance"),
	Network		UMETA(DisplayName = "Network"),
	AI			UMETA(DisplayName = "AI"),
	Physics		UMETA(DisplayName = "Physics"),
	Audio		UMETA(DisplayName = "Audio"),
	UI			UMETA(DisplayName = "UI")
};

UENUM(BlueprintType)
enum class EGSDebugLevel : uint8
{
	None		UMETA(DisplayName = "None"),
	Error		UMETA(DisplayName = "Error"),
	Warning		UMETA(DisplayName = "Warning"),
	Info		UMETA(DisplayName = "Info"),
	Verbose		UMETA(DisplayName = "Verbose"),
	VeryVerbose	UMETA(DisplayName = "Very Verbose")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSDebugMessage
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString Message;

	UPROPERTY(BlueprintReadOnly)
	EGSDebugType DebugType = EGSDebugType::General;

	UPROPERTY(BlueprintReadOnly)
	EGSDebugLevel DebugLevel = EGSDebugLevel::Info;

	UPROPERTY(BlueprintReadOnly)
	FString Category;

	UPROPERTY(BlueprintReadOnly)
	FString Source;

	UPROPERTY(BlueprintReadOnly)
	FDateTime Timestamp;

	UPROPERTY(BlueprintReadOnly)
	bool bIsPersistent = false;

	UPROPERTY(BlueprintReadOnly)
	float DisplayDuration = 5.0f;

	UPROPERTY(BlueprintReadOnly)
	FLinearColor DisplayColor = FLinearColor::White;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSDebugSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugUI = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugLogging = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugOverlay = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugConsole = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugProfiling = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugMemoryTracking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugPerformanceTracking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSDebugLevel MinDebugLevel = EGSDebugLevel::Info;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxDebugMessages = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DebugUpdateRate = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowDebugInfo = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowDebugStats = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowDebugWarnings = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowDebugErrors = true;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSDebugComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSDebugComponent();

protected:
	virtual void BeginPlay() override;

	// Debug settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Debug Settings")
	FGSDebugSettings DebugSettings;

	// Debug messages
	UPROPERTY(BlueprintReadOnly, Category = "Debug System")
	TArray<FGSDebugMessage> DebugMessages;

	// Debug stats
	UPROPERTY(BlueprintReadOnly, Category = "Debug System")
	TMap<FString, float> DebugStats;

	// Debug timers
	UPROPERTY(BlueprintReadOnly, Category = "Debug System")
	TMap<FString, float> DebugTimers;

	// Debug counters
	UPROPERTY(BlueprintReadOnly, Category = "Debug System")
	TMap<FString, int32> DebugCounters;

	// Debug flags
	UPROPERTY(BlueprintReadOnly, Category = "Debug System")
	TMap<FString, bool> DebugFlags;

	// Debug update timer
	UPROPERTY(BlueprintReadOnly, Category = "Debug System")
	float DebugUpdateTimer = 0.0f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializeDebugSystem();

	// Debug logging
	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void LogDebug(const FString& Message, EGSDebugType DebugType = EGSDebugType::General, EGSDebugLevel DebugLevel = EGSDebugLevel::Info, const FString& Category = TEXT(""), const FString& Source = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void LogError(const FString& Message, EGSDebugType DebugType = EGSDebugType::General, const FString& Category = TEXT(""), const FString& Source = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void LogWarning(const FString& Message, EGSDebugType DebugType = EGSDebugType::General, const FString& Category = TEXT(""), const FString& Source = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void LogInfo(const FString& Message, EGSDebugType DebugType = EGSDebugType::General, const FString& Category = TEXT(""), const FString& Source = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void LogVerbose(const FString& Message, EGSDebugType DebugType = EGSDebugType::General, const FString& Category = TEXT(""), const FString& Source = TEXT(""));

	// Debug stats
	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugStat(const FString& StatName, float Value);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	float GetDebugStat(const FString& StatName) const;

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void IncrementDebugStat(const FString& StatName, float Amount = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void DecrementDebugStat(const FString& StatName, float Amount = 1.0f);

	// Debug timers
	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void StartDebugTimer(const FString& TimerName);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void StopDebugTimer(const FString& TimerName);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	float GetDebugTimer(const FString& TimerName) const;

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void ResetDebugTimer(const FString& TimerName);

	// Debug counters
	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugCounter(const FString& CounterName, int32 Value);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	int32 GetDebugCounter(const FString& CounterName) const;

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void IncrementDebugCounter(const FString& CounterName, int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void DecrementDebugCounter(const FString& CounterName, int32 Amount = 1);

	// Debug flags
	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugFlag(const FString& FlagName, bool Value);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	bool GetDebugFlag(const FString& FlagName) const;

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void ToggleDebugFlag(const FString& FlagName);

	// Debug queries
	UFUNCTION(BlueprintCallable, Category = "Debug System")
	TArray<FGSDebugMessage> GetDebugMessages() const { return DebugMessages; }

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	TArray<FGSDebugMessage> GetDebugMessagesByType(EGSDebugType DebugType) const;

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	TArray<FGSDebugMessage> GetDebugMessagesByLevel(EGSDebugLevel DebugLevel) const;

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	TArray<FGSDebugMessage> GetDebugMessagesByCategory(const FString& Category) const;

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void ClearDebugMessages();

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void ClearDebugMessagesByType(EGSDebugType DebugType);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void ClearDebugMessagesByLevel(EGSDebugLevel DebugLevel);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void ClearDebugMessagesByCategory(const FString& Category);

	// Debug settings
	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugUIEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugLoggingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugOverlayEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugConsoleEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugProfilingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugMemoryTrackingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugPerformanceTrackingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetMinDebugLevel(EGSDebugLevel NewLevel);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetMaxDebugMessages(int32 NewMax);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	void SetDebugUpdateRate(float NewRate);

	UFUNCTION(BlueprintCallable, Category = "Debug System")
	FGSDebugSettings GetDebugSettings() const { return DebugSettings; }

	// Debug events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDebugMessageAdded, const FGSDebugMessage&, DebugMessage);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDebugStatChanged, const FString&, StatName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDebugTimerChanged, const FString&, TimerName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDebugCounterChanged, const FString&, CounterName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDebugFlagChanged, const FString&, FlagName);

	UPROPERTY(BlueprintAssignable, Category = "Debug System")
	FOnDebugMessageAdded OnDebugMessageAdded;

	UPROPERTY(BlueprintAssignable, Category = "Debug System")
	FOnDebugStatChanged OnDebugStatChanged;

	UPROPERTY(BlueprintAssignable, Category = "Debug System")
	FOnDebugTimerChanged OnDebugTimerChanged;

	UPROPERTY(BlueprintAssignable, Category = "Debug System")
	FOnDebugCounterChanged OnDebugCounterChanged;

	UPROPERTY(BlueprintAssignable, Category = "Debug System")
	FOnDebugFlagChanged OnDebugFlagChanged;

private:
	// Internal functions
	void UpdateDebug(float DeltaTime);
	void AddDebugMessage(const FGSDebugMessage& DebugMessage);
	void RemoveOldDebugMessages();
	void UpdateDebugTimers(float DeltaTime);
	void NotifyDebugMessageAdded(const FGSDebugMessage& DebugMessage);
	void NotifyDebugStatChanged(const FString& StatName);
	void NotifyDebugTimerChanged(const FString& TimerName);
	void NotifyDebugCounterChanged(const FString& CounterName);
	void NotifyDebugFlagChanged(const FString& FlagName);
};
