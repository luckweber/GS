// Fill out your copyright notice in the Description page of Project Settings.

#include "Analytics/GSAnalyticsComponent.h"

#include "Analytics/GSAnalyticsSystem.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"
#include "Misc/Guid.h"

UGSAnalyticsComponent::UGSAnalyticsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	AnalyticsUpdateTimer = 0.0f;
	DataTransmissionTimer = 0.0f;
	AnalyticsSettings.bEnableAnalyticsSystem = true;
	AnalyticsSettings.bEnableEventTracking = true;
	AnalyticsSettings.bEnableSessionTracking = true;
	AnalyticsSettings.bEnablePerformanceTracking = true;
	AnalyticsSettings.bEnableErrorTracking = true;
	AnalyticsSettings.bEnableUserTracking = true;
	AnalyticsSettings.bEnableCustomTracking = true;
	AnalyticsSettings.bEnableDataPersistence = true;
	AnalyticsSettings.bEnableDataTransmission = true;
	AnalyticsSettings.AnalyticsUpdateRate = 1.0f;
	AnalyticsSettings.MaxEventsPerSession = 1000;
	AnalyticsSettings.MaxEventsInMemory = 100;
	AnalyticsSettings.DataTransmissionInterval = 30.0f;
	AnalyticsSettings.bEnableDebugMode = false;
}

void UGSAnalyticsComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeAnalyticsSystem();
}

void UGSAnalyticsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (AnalyticsSettings.bEnableAnalyticsSystem)
	{
		UpdateAnalytics(DeltaTime);
		UpdateAnalyticsSession(DeltaTime);
		UpdateDataTransmission(DeltaTime);
	}
}

void UGSAnalyticsComponent::InitializeAnalyticsSystem()
{
	// Initialize analytics system
	UE_LOG(LogTemp, Warning, TEXT("Analytics component initialized"));
}

void UGSAnalyticsComponent::UpdateAnalytics(float DeltaTime)
{
	AnalyticsUpdateTimer += DeltaTime;
	if (AnalyticsUpdateTimer >= AnalyticsSettings.AnalyticsUpdateRate)
	{
		AnalyticsUpdateTimer = 0.0f;
		RemoveOldAnalyticsEvents();
	}
}

void UGSAnalyticsComponent::UpdateAnalyticsSession(float DeltaTime)
{
	if (CurrentSession.bIsActive)
	{
		CurrentSession.SessionDuration += DeltaTime;
	}
}

void UGSAnalyticsComponent::UpdateDataTransmission(float DeltaTime)
{
	if (AnalyticsSettings.bEnableDataTransmission)
	{
		DataTransmissionTimer += DeltaTime;
		if (DataTransmissionTimer >= AnalyticsSettings.DataTransmissionInterval)
		{
			DataTransmissionTimer = 0.0f;
			TransmitAnalyticsData();
		}
	}
}

void UGSAnalyticsComponent::TransmitAnalyticsData()
{
	if (!AnalyticsSettings.bEnableDataTransmission)
	{
		return;
	}

	// Transmit analytics data
	TArray<FGSAnalyticsComponentEvent> EventsToTransmit = AnalyticsEvents;
	NotifyAnalyticsDataTransmitted(EventsToTransmit);

	// Clear transmitted events
	AnalyticsEvents.Empty();
	UE_LOG(LogTemp, Warning, TEXT("Analytics data transmitted: %d events"), EventsToTransmit.Num());
}

void UGSAnalyticsComponent::RemoveOldAnalyticsEvents()
{
	// Remove old analytics events if we exceed the limit
	if (AnalyticsEvents.Num() > AnalyticsSettings.MaxEventsInMemory)
	{
		int32 EventsToRemove = AnalyticsEvents.Num() - AnalyticsSettings.MaxEventsInMemory;
		AnalyticsEvents.RemoveAt(0, EventsToRemove);
	}
}

void UGSAnalyticsComponent::StartAnalyticsSession(const FString& UserID)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem || !AnalyticsSettings.bEnableSessionTracking)
	{
		return;
	}

	// End current session if active
	if (CurrentSession.bIsActive)
	{
		EndAnalyticsSession();
	}

	// Start new session
	CurrentSession.SessionID = FGuid::NewGuid().ToString();
	CurrentSession.UserID = UserID.IsEmpty() ? TEXT("Anonymous") : UserID;
	CurrentSession.StartTime = FDateTime::Now();
	CurrentSession.EndTime = FDateTime::Now();
	CurrentSession.SessionDuration = 0.0f;
	CurrentSession.EventCount = 0;
	CurrentSession.ErrorCount = 0;
	CurrentSession.bIsActive = true;
	CurrentSession.SessionData.Empty();
	CurrentSession.SessionMetrics.Empty();
	CurrentSession.SessionCounters.Empty();

	NotifyAnalyticsSessionStarted(CurrentSession);
	UE_LOG(LogTemp, Warning, TEXT("Analytics session started: %s"), *CurrentSession.SessionID);
}

void UGSAnalyticsComponent::EndAnalyticsSession()
{
	if (!CurrentSession.bIsActive)
	{
		return;
	}

	// End current session
	CurrentSession.EndTime = FDateTime::Now();
	CurrentSession.SessionDuration = (CurrentSession.EndTime - CurrentSession.StartTime).GetTotalSeconds();
	CurrentSession.bIsActive = false;

	NotifyAnalyticsSessionEnded(CurrentSession);
	UE_LOG(LogTemp, Warning, TEXT("Analytics session ended: %s (Duration: %.2f seconds)"), *CurrentSession.SessionID, CurrentSession.SessionDuration);
}

void UGSAnalyticsComponent::PauseAnalyticsSession()
{
	if (!CurrentSession.bIsActive)
	{
		return;
	}

	// Pause session
	CurrentSession.bIsActive = false;
	UE_LOG(LogTemp, Warning, TEXT("Analytics session paused: %s"), *CurrentSession.SessionID);
}

void UGSAnalyticsComponent::ResumeAnalyticsSession()
{
	if (CurrentSession.SessionID.IsEmpty())
	{
		return;
	}

	// Resume session
	CurrentSession.bIsActive = true;
	UE_LOG(LogTemp, Warning, TEXT("Analytics session resumed: %s"), *CurrentSession.SessionID);
}

void UGSAnalyticsComponent::TrackEvent(const FString& EventName, EGSAnalyticsType EventType, EGSAnalyticsPriority EventPriority, const FString& EventDescription)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem || !AnalyticsSettings.bEnableEventTracking)
	{
		return;
	}

	// Create analytics event
	FGSAnalyticsComponentEvent AnalyticsEvent;
	AnalyticsEvent.EventName = EventName;
	AnalyticsEvent.EventDescription = EventDescription;
	AnalyticsEvent.EventType = EventType;
	AnalyticsEvent.EventPriority = EventPriority;
	AnalyticsEvent.EventData.Empty();
	AnalyticsEvent.EventMetrics.Empty();
	AnalyticsEvent.EventCounters.Empty();
	AnalyticsEvent.Timestamp = FDateTime::Now();
	AnalyticsEvent.SessionID = CurrentSession.SessionID;
	AnalyticsEvent.UserID = CurrentSession.UserID;
	AnalyticsEvent.bIsPersistent = (EventPriority == EGSAnalyticsPriority::Critical);
	AnalyticsEvent.bIsSent = false;

	AddAnalyticsEvent(AnalyticsEvent);
}

void UGSAnalyticsComponent::TrackEventWithData(const FString& EventName, const TMap<FString, FString>& EventData, EGSAnalyticsType EventType, EGSAnalyticsPriority EventPriority, const FString& EventDescription)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem || !AnalyticsSettings.bEnableEventTracking)
	{
		return;
	}

	// Create analytics event with data
	FGSAnalyticsComponentEvent AnalyticsEvent;
	AnalyticsEvent.EventName = EventName;
	AnalyticsEvent.EventDescription = EventDescription;
	AnalyticsEvent.EventType = EventType;
	AnalyticsEvent.EventPriority = EventPriority;
	AnalyticsEvent.EventData = EventData;
	AnalyticsEvent.EventMetrics.Empty();
	AnalyticsEvent.EventCounters.Empty();
	AnalyticsEvent.Timestamp = FDateTime::Now();
	AnalyticsEvent.SessionID = CurrentSession.SessionID;
	AnalyticsEvent.UserID = CurrentSession.UserID;
	AnalyticsEvent.bIsPersistent = (EventPriority == EGSAnalyticsPriority::Critical);
	AnalyticsEvent.bIsSent = false;

	AddAnalyticsEvent(AnalyticsEvent);
}

void UGSAnalyticsComponent::TrackEventWithMetrics(const FString& EventName, const TMap<FString, float>& EventMetrics, EGSAnalyticsType EventType, EGSAnalyticsPriority EventPriority, const FString& EventDescription)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem || !AnalyticsSettings.bEnableEventTracking)
	{
		return;
	}

	// Create analytics event with metrics
	FGSAnalyticsComponentEvent AnalyticsEvent;
	AnalyticsEvent.EventName = EventName;
	AnalyticsEvent.EventDescription = EventDescription;
	AnalyticsEvent.EventType = EventType;
	AnalyticsEvent.EventPriority = EventPriority;
	AnalyticsEvent.EventData.Empty();
	AnalyticsEvent.EventMetrics = EventMetrics;
	AnalyticsEvent.EventCounters.Empty();
	AnalyticsEvent.Timestamp = FDateTime::Now();
	AnalyticsEvent.SessionID = CurrentSession.SessionID;
	AnalyticsEvent.UserID = CurrentSession.UserID;
	AnalyticsEvent.bIsPersistent = (EventPriority == EGSAnalyticsPriority::Critical);
	AnalyticsEvent.bIsSent = false;

	AddAnalyticsEvent(AnalyticsEvent);
}

void UGSAnalyticsComponent::TrackEventWithCounters(const FString& EventName, const TMap<FString, int32>& EventCounters, EGSAnalyticsType EventType, EGSAnalyticsPriority EventPriority, const FString& EventDescription)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem || !AnalyticsSettings.bEnableEventTracking)
	{
		return;
	}

	// Create analytics event with counters
	FGSAnalyticsComponentEvent AnalyticsEvent;
	AnalyticsEvent.EventName = EventName;
	AnalyticsEvent.EventDescription = EventDescription;
	AnalyticsEvent.EventType = EventType;
	AnalyticsEvent.EventPriority = EventPriority;
	AnalyticsEvent.EventData.Empty();
	AnalyticsEvent.EventMetrics.Empty();
	AnalyticsEvent.EventCounters = EventCounters;
	AnalyticsEvent.Timestamp = FDateTime::Now();
	AnalyticsEvent.SessionID = CurrentSession.SessionID;
	AnalyticsEvent.UserID = CurrentSession.UserID;
	AnalyticsEvent.bIsPersistent = (EventPriority == EGSAnalyticsPriority::Critical);
	AnalyticsEvent.bIsSent = false;

	AddAnalyticsEvent(AnalyticsEvent);
}

void UGSAnalyticsComponent::SetAnalyticsMetric(const FString& MetricName, float Value)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	AnalyticsMetrics.Add(MetricName, Value);
	UE_LOG(LogTemp, Warning, TEXT("Analytics metric set: %s = %f"), *MetricName, Value);
}

float UGSAnalyticsComponent::GetAnalyticsMetric(const FString& MetricName) const
{
	if (const float* Value = AnalyticsMetrics.Find(MetricName))
	{
		return *Value;
	}
	return 0.0f;
}

void UGSAnalyticsComponent::IncrementAnalyticsMetric(const FString& MetricName, float Amount)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	float CurrentValue = GetAnalyticsMetric(MetricName);
	SetAnalyticsMetric(MetricName, CurrentValue + Amount);
}

void UGSAnalyticsComponent::DecrementAnalyticsMetric(const FString& MetricName, float Amount)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	float CurrentValue = GetAnalyticsMetric(MetricName);
	SetAnalyticsMetric(MetricName, CurrentValue - Amount);
}

void UGSAnalyticsComponent::SetAnalyticsCounter(const FString& CounterName, int32 Value)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	AnalyticsCounters.Add(CounterName, Value);
	UE_LOG(LogTemp, Warning, TEXT("Analytics counter set: %s = %d"), *CounterName, Value);
}

int32 UGSAnalyticsComponent::GetAnalyticsCounter(const FString& CounterName) const
{
	if (const int32* Value = AnalyticsCounters.Find(CounterName))
	{
		return *Value;
	}
	return 0;
}

void UGSAnalyticsComponent::IncrementAnalyticsCounter(const FString& CounterName, int32 Amount)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	int32 CurrentValue = GetAnalyticsCounter(CounterName);
	SetAnalyticsCounter(CounterName, CurrentValue + Amount);
}

void UGSAnalyticsComponent::DecrementAnalyticsCounter(const FString& CounterName, int32 Amount)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	int32 CurrentValue = GetAnalyticsCounter(CounterName);
	SetAnalyticsCounter(CounterName, CurrentValue - Amount);
}

void UGSAnalyticsComponent::SetAnalyticsData(const FString& DataName, const FString& Value)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	AnalyticsData.Add(DataName, Value);
	UE_LOG(LogTemp, Warning, TEXT("Analytics data set: %s = %s"), *DataName, *Value);
}

FString UGSAnalyticsComponent::GetAnalyticsData(const FString& DataName) const
{
	if (const FString* Value = AnalyticsData.Find(DataName))
	{
		return *Value;
	}
	return TEXT("");
}

void UGSAnalyticsComponent::StartAnalyticsTimer(const FString& TimerName)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	AnalyticsTimers.Add(TimerName, 0.0f);
	UE_LOG(LogTemp, Warning, TEXT("Analytics timer started: %s"), *TimerName);
}

void UGSAnalyticsComponent::StopAnalyticsTimer(const FString& TimerName)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	if (AnalyticsTimers.Contains(TimerName))
	{
		AnalyticsTimers.Remove(TimerName);
		UE_LOG(LogTemp, Warning, TEXT("Analytics timer stopped: %s"), *TimerName);
	}
}

float UGSAnalyticsComponent::GetAnalyticsTimer(const FString& TimerName) const
{
	if (const float* Value = AnalyticsTimers.Find(TimerName))
	{
		return *Value;
	}
	return 0.0f;
}

void UGSAnalyticsComponent::ResetAnalyticsTimer(const FString& TimerName)
{
	if (!AnalyticsSettings.bEnableAnalyticsSystem)
	{
		return;
	}

	if (AnalyticsTimers.Contains(TimerName))
	{
		AnalyticsTimers[TimerName] = 0.0f;
		UE_LOG(LogTemp, Warning, TEXT("Analytics timer reset: %s"), *TimerName);
	}
}

TArray<FGSAnalyticsComponentEvent> UGSAnalyticsComponent::GetAnalyticsEventsByType(EGSAnalyticsType EventType) const
{
	TArray<FGSAnalyticsComponentEvent> FilteredEvents;
	for (const FGSAnalyticsComponentEvent& Event : AnalyticsEvents)
	{
		if (Event.EventType == EventType)
		{
			FilteredEvents.Add(Event);
		}
	}
	return FilteredEvents;
}

TArray<FGSAnalyticsComponentEvent> UGSAnalyticsComponent::GetAnalyticsEventsByPriority(EGSAnalyticsPriority EventPriority) const
{
	TArray<FGSAnalyticsComponentEvent> FilteredEvents;
	for (const FGSAnalyticsComponentEvent& Event : AnalyticsEvents)
	{
		if (Event.EventPriority == EventPriority)
		{
			FilteredEvents.Add(Event);
		}
	}
	return FilteredEvents;
}

void UGSAnalyticsComponent::ClearAnalyticsEvents()
{
	AnalyticsEvents.Empty();
	UE_LOG(LogTemp, Warning, TEXT("Analytics events cleared"));
}

void UGSAnalyticsComponent::ClearAnalyticsEventsByType(EGSAnalyticsType EventType)
{
	AnalyticsEvents.RemoveAll([EventType](const FGSAnalyticsComponentEvent& Event) {
		return Event.EventType == EventType;
	});
	UE_LOG(LogTemp, Warning, TEXT("Analytics events cleared by type: %d"), (int32)EventType);
}

void UGSAnalyticsComponent::ClearAnalyticsEventsByPriority(EGSAnalyticsPriority EventPriority)
{
	AnalyticsEvents.RemoveAll([EventPriority](const FGSAnalyticsComponentEvent& Event) {
		return Event.EventPriority == EventPriority;
	});
	UE_LOG(LogTemp, Warning, TEXT("Analytics events cleared by priority: %d"), (int32)EventPriority);
}

void UGSAnalyticsComponent::SetAnalyticsEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnableAnalyticsSystem = bEnabled;
	if (!bEnabled)
	{
		EndAnalyticsSession();
		ClearAnalyticsEvents();
		AnalyticsMetrics.Empty();
		AnalyticsCounters.Empty();
		AnalyticsData.Empty();
		AnalyticsTimers.Empty();
	}
}

void UGSAnalyticsComponent::SetEventTrackingEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnableEventTracking = bEnabled;
}

void UGSAnalyticsComponent::SetSessionTrackingEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnableSessionTracking = bEnabled;
}

void UGSAnalyticsComponent::SetPerformanceTrackingEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnablePerformanceTracking = bEnabled;
}

void UGSAnalyticsComponent::SetErrorTrackingEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnableErrorTracking = bEnabled;
}

void UGSAnalyticsComponent::SetUserTrackingEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnableUserTracking = bEnabled;
}

void UGSAnalyticsComponent::SetCustomTrackingEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnableCustomTracking = bEnabled;
}

void UGSAnalyticsComponent::SetDataPersistenceEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnableDataPersistence = bEnabled;
}

void UGSAnalyticsComponent::SetDataTransmissionEnabled(bool bEnabled)
{
	AnalyticsSettings.bEnableDataTransmission = bEnabled;
}

void UGSAnalyticsComponent::SetAnalyticsSettings(const FGSAnalyticsSettings& NewSettings)
{
	AnalyticsSettings = NewSettings;
	UE_LOG(LogTemp, Warning, TEXT("Analytics settings updated"));
}

void UGSAnalyticsComponent::AddAnalyticsEvent(const FGSAnalyticsComponentEvent& AnalyticsEvent)
{
	AnalyticsEvents.Add(AnalyticsEvent);
	CurrentSession.EventCount++;

	// Update session counters
	if (AnalyticsEvent.EventType == EGSAnalyticsType::Error)
	{
		CurrentSession.ErrorCount++;
	}

	NotifyAnalyticsEventTracked(AnalyticsEvent);
	UE_LOG(LogTemp, Warning, TEXT("Analytics event tracked: %s"), *AnalyticsEvent.EventName);
}

void UGSAnalyticsComponent::NotifyAnalyticsEventTracked(const FGSAnalyticsComponentEvent& AnalyticsEvent)
{
	OnAnalyticsEventTracked.Broadcast(AnalyticsEvent);
}

void UGSAnalyticsComponent::NotifyAnalyticsSessionStarted(const FGSAnalyticsComponentSession& AnalyticsSession)
{
	OnAnalyticsSessionStarted.Broadcast(AnalyticsSession);
}

void UGSAnalyticsComponent::NotifyAnalyticsSessionEnded(const FGSAnalyticsComponentSession& AnalyticsSession)
{
	OnAnalyticsSessionEnded.Broadcast(AnalyticsSession);
}

void UGSAnalyticsComponent::NotifyAnalyticsDataTransmitted(const TArray<FGSAnalyticsComponentEvent>& InAnalyticsEvents)
{
	OnAnalyticsDataTransmitted.Broadcast(InAnalyticsEvents);
}
