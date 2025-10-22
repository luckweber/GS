// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GSAnalyticsComponent.generated.h"

UENUM(BlueprintType)
enum class EGSAnalyticsType : uint8
{
	Gameplay	UMETA(DisplayName = "Gameplay"),
	Performance	UMETA(DisplayName = "Performance"),
	User		UMETA(DisplayName = "User"),
	Error		UMETA(DisplayName = "Error"),
	Custom		UMETA(DisplayName = "Custom")
};

UENUM(BlueprintType)
enum class EGSAnalyticsPriority : uint8
{
	Low		UMETA(DisplayName = "Low"),
	Normal	UMETA(DisplayName = "Normal"),
	High	UMETA(DisplayName = "High"),
	Critical	UMETA(DisplayName = "Critical")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAnalyticsComponentEvent
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString EventName;

	UPROPERTY(BlueprintReadOnly)
	FString EventDescription;

	UPROPERTY(BlueprintReadOnly)
	EGSAnalyticsType EventType = EGSAnalyticsType::Gameplay;

	UPROPERTY(BlueprintReadOnly)
	EGSAnalyticsPriority EventPriority = EGSAnalyticsPriority::Normal;

	UPROPERTY(BlueprintReadOnly)
	TMap<FString, FString> EventData;

	UPROPERTY(BlueprintReadOnly)
	TMap<FString, float> EventMetrics;

	UPROPERTY(BlueprintReadOnly)
	TMap<FString, int32> EventCounters;

	UPROPERTY(BlueprintReadOnly)
	FDateTime Timestamp;

	UPROPERTY(BlueprintReadOnly)
	FString SessionID;

	UPROPERTY(BlueprintReadOnly)
	FString UserID;

	UPROPERTY(BlueprintReadOnly)
	bool bIsPersistent = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsSent = false;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAnalyticsComponentSession
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString SessionID;

	UPROPERTY(BlueprintReadOnly)
	FString UserID;

	UPROPERTY(BlueprintReadOnly)
	FDateTime StartTime;

	UPROPERTY(BlueprintReadOnly)
	FDateTime EndTime;

	UPROPERTY(BlueprintReadOnly)
	float SessionDuration = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	int32 EventCount = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 ErrorCount = 0;

	UPROPERTY(BlueprintReadOnly)
	bool bIsActive = false;

	UPROPERTY(BlueprintReadOnly)
	TMap<FString, FString> SessionData;

	UPROPERTY(BlueprintReadOnly)
	TMap<FString, float> SessionMetrics;

	UPROPERTY(BlueprintReadOnly)
	TMap<FString, int32> SessionCounters;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAnalyticsSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableAnalyticsSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableEventTracking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableSessionTracking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnablePerformanceTracking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableErrorTracking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableUserTracking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableCustomTracking = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDataPersistence = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDataTransmission = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AnalyticsUpdateRate = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxEventsPerSession = 1000;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxEventsInMemory = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DataTransmissionInterval = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableDebugMode = false;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSAnalyticsComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSAnalyticsComponent();

protected:
	virtual void BeginPlay() override;

	// Analytics settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics Settings")
	FGSAnalyticsSettings AnalyticsSettings;

	// Current session
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	FGSAnalyticsComponentSession CurrentSession;

	// Analytics events
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TArray<FGSAnalyticsComponentEvent> AnalyticsEvents;

	// Analytics data
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TMap<FString, float> AnalyticsMetrics;

	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TMap<FString, int32> AnalyticsCounters;

	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TMap<FString, FString> AnalyticsData;

	// Analytics timers
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TMap<FString, float> AnalyticsTimers;

	// Analytics update timer
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	float AnalyticsUpdateTimer = 0.0f;

	// Data transmission timer
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	float DataTransmissionTimer = 0.0f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Session management
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void StartAnalyticsSession(const FString& UserID = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void EndAnalyticsSession();

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void PauseAnalyticsSession();

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void ResumeAnalyticsSession();

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	bool IsAnalyticsSessionActive() const { return CurrentSession.bIsActive; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	FGSAnalyticsComponentSession GetCurrentSession() const { return CurrentSession; }

	// Event tracking
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void TrackEvent(const FString& EventName, EGSAnalyticsType EventType = EGSAnalyticsType::Gameplay, EGSAnalyticsPriority EventPriority = EGSAnalyticsPriority::Normal, const FString& EventDescription = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void TrackEventWithData(const FString& EventName, const TMap<FString, FString>& EventData, EGSAnalyticsType EventType = EGSAnalyticsType::Gameplay, EGSAnalyticsPriority EventPriority = EGSAnalyticsPriority::Normal, const FString& EventDescription = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void TrackEventWithMetrics(const FString& EventName, const TMap<FString, float>& EventMetrics, EGSAnalyticsType EventType = EGSAnalyticsType::Gameplay, EGSAnalyticsPriority EventPriority = EGSAnalyticsPriority::Normal, const FString& EventDescription = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void TrackEventWithCounters(const FString& EventName, const TMap<FString, int32>& EventCounters, EGSAnalyticsType EventType = EGSAnalyticsType::Gameplay, EGSAnalyticsPriority EventPriority = EGSAnalyticsPriority::Normal, const FString& EventDescription = TEXT(""));

	// Metrics tracking
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAnalyticsMetric(const FString& MetricName, float Value);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	float GetAnalyticsMetric(const FString& MetricName) const;

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void IncrementAnalyticsMetric(const FString& MetricName, float Amount = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void DecrementAnalyticsMetric(const FString& MetricName, float Amount = 1.0f);

	// Counter tracking
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAnalyticsCounter(const FString& CounterName, int32 Value);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	int32 GetAnalyticsCounter(const FString& CounterName) const;

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void IncrementAnalyticsCounter(const FString& CounterName, int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void DecrementAnalyticsCounter(const FString& CounterName, int32 Amount = 1);

	// Data tracking
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAnalyticsData(const FString& DataName, const FString& Value);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	FString GetAnalyticsData(const FString& DataName) const;

	// Timer tracking
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void StartAnalyticsTimer(const FString& TimerName);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void StopAnalyticsTimer(const FString& TimerName);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	float GetAnalyticsTimer(const FString& TimerName) const;

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void ResetAnalyticsTimer(const FString& TimerName);

	// Analytics queries
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	TArray<FGSAnalyticsComponentEvent> GetAnalyticsEvents() const { return AnalyticsEvents; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	TArray<FGSAnalyticsComponentEvent> GetAnalyticsEventsByType(EGSAnalyticsType EventType) const;

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	TArray<FGSAnalyticsComponentEvent> GetAnalyticsEventsByPriority(EGSAnalyticsPriority EventPriority) const;

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void ClearAnalyticsEvents();

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void ClearAnalyticsEventsByType(EGSAnalyticsType EventType);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void ClearAnalyticsEventsByPriority(EGSAnalyticsPriority EventPriority);

	// Analytics settings
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAnalyticsEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetEventTrackingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetSessionTrackingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetPerformanceTrackingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetErrorTrackingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetUserTrackingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetCustomTrackingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetDataPersistenceEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetDataTransmissionEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAnalyticsSettings(const FGSAnalyticsSettings& NewSettings);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	FGSAnalyticsSettings GetAnalyticsSettings() const { return AnalyticsSettings; }

	// Analytics events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnalyticsEventTracked, const FGSAnalyticsComponentEvent&, AnalyticsEvent);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnalyticsSessionStarted, const FGSAnalyticsComponentSession&, AnalyticsSession);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnalyticsSessionEnded, const FGSAnalyticsComponentSession&, AnalyticsSession);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnalyticsDataTransmitted, const TArray<FGSAnalyticsComponentEvent>&, AnalyticsEvents);

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnAnalyticsEventTracked OnAnalyticsEventTracked;

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnAnalyticsSessionStarted OnAnalyticsSessionStarted;

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnAnalyticsSessionEnded OnAnalyticsSessionEnded;

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnAnalyticsDataTransmitted OnAnalyticsDataTransmitted;

private:
	// Internal functions
	void InitializeAnalyticsSystem();
	void UpdateAnalytics(float DeltaTime);
	void UpdateAnalyticsSession(float DeltaTime);
	void UpdateDataTransmission(float DeltaTime);
	void TransmitAnalyticsData();
	void AddAnalyticsEvent(const FGSAnalyticsComponentEvent& AnalyticsEvent);
	void RemoveOldAnalyticsEvents();
	void NotifyAnalyticsEventTracked(const FGSAnalyticsComponentEvent& AnalyticsEvent);
	void NotifyAnalyticsSessionStarted(const FGSAnalyticsComponentSession& AnalyticsSession);
	void NotifyAnalyticsSessionEnded(const FGSAnalyticsComponentSession& AnalyticsSession);
	void NotifyAnalyticsDataTransmitted(const TArray<FGSAnalyticsComponentEvent>& InAnalyticsEvents);
};
