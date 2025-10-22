// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSAnalyticsSystem.generated.h"

UENUM(BlueprintType)
enum class EGSAnalyticsEventType : uint8
{
	PlayerAction		UMETA(DisplayName = "Player Action"),
	GameplayEvent		UMETA(DisplayName = "Gameplay Event"),
	PerformanceEvent	UMETA(DisplayName = "Performance Event"),
	ErrorEvent			UMETA(DisplayName = "Error Event"),
	CustomEvent			UMETA(DisplayName = "Custom Event")
};

UENUM(BlueprintType)
enum class EGSAnalyticsEventLevel : uint8
{
	Debug		UMETA(DisplayName = "Debug"),
	Info		UMETA(DisplayName = "Info"),
	Warning		UMETA(DisplayName = "Warning"),
	Error		UMETA(DisplayName = "Error"),
	Critical	UMETA(DisplayName = "Critical")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAnalyticsEvent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EventID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EventName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAnalyticsEventType EventType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAnalyticsEventLevel EventLevel;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EventDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TMap<FString, FString> EventData;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime Timestamp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SessionID;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAnalyticsMetric
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString MetricName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MetricValue = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString MetricUnit;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime Timestamp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SessionID;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAnalyticsSession
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SessionID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PlayerID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime StartTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime EndTime;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SessionDuration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 EventCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 ErrorCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString GameVersion;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Platform;
};

UCLASS()
class GENSHIN_API AGSAnalyticsSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSAnalyticsSystem();

protected:
	virtual void BeginPlay() override;

	// Analytics settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	bool bAnalyticsEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	bool bAutoSendEvents = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	float SendInterval = 30.0f; // 30 seconds

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	int32 MaxEventsPerBatch = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	bool bIncludePlayerData = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	bool bIncludePerformanceData = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	bool bIncludeErrorData = true;

	// Current session
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	FGSAnalyticsSession CurrentSession;

	// Event queue
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TArray<FGSAnalyticsEvent> EventQueue;

	// Metric queue
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TArray<FGSAnalyticsMetric> MetricQueue;

	// Analytics data
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TMap<FString, float> PerformanceMetrics;

	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TMap<FString, int32> EventCounts;

	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	TMap<FString, int32> ErrorCounts;

	// Analytics settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	FString AnalyticsEndpoint = TEXT("https://analytics.genshin.com/api/events");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	FString APIKey = TEXT("");

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	bool bUseHTTPS = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Analytics System")
	int32 TimeoutSeconds = 30;

	// Analytics state
	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	bool bIsConnected = false;

	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	float LastSendTime = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	int32 TotalEventsSent = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Analytics System")
	int32 TotalErrorsSent = 0;

public:	
	virtual void Tick(float DeltaTime) override;

	// Start analytics session
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void StartSession(const FString& PlayerID);

	// End analytics session
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void EndSession();

	// Log event
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogEvent(const FString& EventName, EGSAnalyticsEventType EventType, EGSAnalyticsEventLevel EventLevel, const FString& Description = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogEventWithData(const FString& EventName, EGSAnalyticsEventType EventType, EGSAnalyticsEventLevel EventLevel, const FString& Description, const TMap<FString, FString>& EventData);

	// Log player action
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogPlayerAction(const FString& ActionName, const FString& Description = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogPlayerActionWithData(const FString& ActionName, const FString& Description, const TMap<FString, FString>& ActionData);

	// Log gameplay event
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogGameplayEvent(const FString& EventName, const FString& Description = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogGameplayEventWithData(const FString& EventName, const FString& Description, const TMap<FString, FString>& EventData);

	// Log performance event
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogPerformanceEvent(const FString& EventName, float Value, const FString& Unit = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogPerformanceEventWithData(const FString& EventName, float Value, const FString& Unit, const TMap<FString, FString>& EventData);

	// Log error event
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogErrorEvent(const FString& ErrorName, const FString& ErrorDescription, const FString& ErrorCode = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogErrorEventWithData(const FString& ErrorName, const FString& ErrorDescription, const FString& ErrorCode, const TMap<FString, FString>& ErrorData);

	// Log custom event
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogCustomEvent(const FString& EventName, const FString& Description = TEXT(""));

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogCustomEventWithData(const FString& EventName, const FString& Description, const TMap<FString, FString>& EventData);

	// Log metric
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogMetric(const FString& MetricName, float Value, const FString& Unit = TEXT(""));

	// Log performance metric
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void LogPerformanceMetric(const FString& MetricName, float Value, const FString& Unit = TEXT(""));

	// Send events
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SendEvents();

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SendMetrics();

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SendAllData();

	// Get analytics data
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	TArray<FGSAnalyticsEvent> GetEventQueue() const { return EventQueue; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	TArray<FGSAnalyticsMetric> GetMetricQueue() const { return MetricQueue; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	FGSAnalyticsSession GetCurrentSession() const { return CurrentSession; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	TMap<FString, float> GetPerformanceMetrics() const { return PerformanceMetrics; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	TMap<FString, int32> GetEventCounts() const { return EventCounts; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	TMap<FString, int32> GetErrorCounts() const { return ErrorCounts; }

	// Get analytics statistics
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	int32 GetTotalEventsSent() const { return TotalEventsSent; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	int32 GetTotalErrorsSent() const { return TotalErrorsSent; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	int32 GetEventQueueSize() const { return EventQueue.Num(); }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	int32 GetMetricQueueSize() const { return MetricQueue.Num(); }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	float GetSessionDuration() const;

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	int32 GetEventCount() const { return CurrentSession.EventCount; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	int32 GetErrorCount() const { return CurrentSession.ErrorCount; }

	// Analytics settings
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAnalyticsEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	bool IsAnalyticsEnabled() const { return bAnalyticsEnabled; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAutoSendEvents(bool bAutoSend);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	bool IsAutoSendEnabled() const { return bAutoSendEvents; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetSendInterval(float Interval);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	float GetSendInterval() const { return SendInterval; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetMaxEventsPerBatch(int32 MaxEvents);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	int32 GetMaxEventsPerBatch() const { return MaxEventsPerBatch; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAnalyticsEndpoint(const FString& Endpoint);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	FString GetAnalyticsEndpoint() const { return AnalyticsEndpoint; }

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void SetAPIKey(const FString& Key);

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	FString GetAPIKey() const { return APIKey; }

	// Clear analytics data
	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void ClearEventQueue();

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void ClearMetricQueue();

	UFUNCTION(BlueprintCallable, Category = "Analytics System")
	void ClearAllData();

	// Analytics events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEventLogged, const FString&, EventName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMetricLogged, const FString&, MetricName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEventsSent, int32, EventCount);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMetricsSent, int32, MetricCount);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionStarted, const FString&, SessionID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSessionEnded, const FString&, SessionID);

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnEventLogged OnEventLogged;

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnMetricLogged OnMetricLogged;

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnEventsSent OnEventsSent;

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnMetricsSent OnMetricsSent;

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnSessionStarted OnSessionStarted;

	UPROPERTY(BlueprintAssignable, Category = "Analytics System")
	FOnSessionEnded OnSessionEnded;
};
