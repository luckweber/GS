// Fill out your copyright notice in the Description page of Project Settings.

#include "Analytics/GSAnalyticsSystem.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Dom/JsonObject.h"

AGSAnalyticsSystem::AGSAnalyticsSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	bAnalyticsEnabled = true;
	bAutoSendEvents = true;
	SendInterval = 30.0f;
	MaxEventsPerBatch = 100;
	bIncludePlayerData = true;
	bIncludePerformanceData = true;
	bIncludeErrorData = true;
	AnalyticsEndpoint = TEXT("https://analytics.genshin.com/api/events");
	APIKey = TEXT("");
	bUseHTTPS = true;
	TimeoutSeconds = 30;
	bIsConnected = false;
	LastSendTime = 0.0f;
	TotalEventsSent = 0;
	TotalErrorsSent = 0;
}

void AGSAnalyticsSystem::BeginPlay()
{
	Super::BeginPlay();
	
	// Start analytics session
	StartSession(TEXT("Player"));
}

void AGSAnalyticsSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Auto send events if enabled
	if (bAutoSendEvents && bAnalyticsEnabled)
	{
		LastSendTime += DeltaTime;
		if (LastSendTime >= SendInterval)
		{
			SendAllData();
			LastSendTime = 0.0f;
		}
	}
}

void AGSAnalyticsSystem::StartSession(const FString& PlayerID)
{
	// Create new session
	CurrentSession.SessionID = FString::Printf(TEXT("Session_%d"), FDateTime::Now().ToUnixTimestamp());
	CurrentSession.PlayerID = PlayerID;
	CurrentSession.StartTime = FDateTime::Now();
	CurrentSession.EndTime = FDateTime::Now();
	CurrentSession.SessionDuration = 0.0f;
	CurrentSession.EventCount = 0;
	CurrentSession.ErrorCount = 0;
	CurrentSession.GameVersion = TEXT("1.0.0");
	CurrentSession.Platform = TEXT("Windows");

	// Clear previous data
	EventQueue.Empty();
	MetricQueue.Empty();
	PerformanceMetrics.Empty();
	EventCounts.Empty();
	ErrorCounts.Empty();

	// Broadcast session started event
	OnSessionStarted.Broadcast(CurrentSession.SessionID);

	UE_LOG(LogTemp, Warning, TEXT("Analytics session started: %s"), *CurrentSession.SessionID);
}

void AGSAnalyticsSystem::EndSession()
{
	// Update session end time
	CurrentSession.EndTime = FDateTime::Now();
	CurrentSession.SessionDuration = (CurrentSession.EndTime - CurrentSession.StartTime).GetTotalSeconds();

	// Send remaining data
	if (bAnalyticsEnabled)
	{
		SendAllData();
	}

	// Broadcast session ended event
	OnSessionEnded.Broadcast(CurrentSession.SessionID);

	UE_LOG(LogTemp, Warning, TEXT("Analytics session ended: %s"), *CurrentSession.SessionID);
}

void AGSAnalyticsSystem::LogEvent(const FString& EventName, EGSAnalyticsEventType EventType, EGSAnalyticsEventLevel EventLevel, const FString& Description)
{
	LogEventWithData(EventName, EventType, EventLevel, Description, TMap<FString, FString>());
}

void AGSAnalyticsSystem::LogEventWithData(const FString& EventName, EGSAnalyticsEventType EventType, EGSAnalyticsEventLevel EventLevel, const FString& Description, const TMap<FString, FString>& EventData)
{
	if (!bAnalyticsEnabled)
	{
		return;
	}

	// Create event
	FGSAnalyticsEvent Event;
	Event.EventID = FString::Printf(TEXT("Event_%d"), FDateTime::Now().ToUnixTimestamp());
	Event.EventName = EventName;
	Event.EventType = EventType;
	Event.EventLevel = EventLevel;
	Event.EventDescription = Description;
	Event.EventData = EventData;
	Event.Timestamp = FDateTime::Now();
	Event.PlayerID = CurrentSession.PlayerID;
	Event.SessionID = CurrentSession.SessionID;

	// Add to event queue
	EventQueue.Add(Event);

	// Update session data
	CurrentSession.EventCount++;
	EventCounts.Add(EventName, EventCounts.FindRef(EventName) + 1);

	// Update error count if error level
	if (EventLevel == EGSAnalyticsEventLevel::Error || EventLevel == EGSAnalyticsEventLevel::Critical)
	{
		CurrentSession.ErrorCount++;
		ErrorCounts.Add(EventName, ErrorCounts.FindRef(EventName) + 1);
	}

	// Broadcast event logged
	OnEventLogged.Broadcast(EventName);

	UE_LOG(LogTemp, Warning, TEXT("Analytics event logged: %s"), *EventName);
}

void AGSAnalyticsSystem::LogPlayerAction(const FString& ActionName, const FString& Description)
{
	LogEvent(ActionName, EGSAnalyticsEventType::PlayerAction, EGSAnalyticsEventLevel::Info, Description);
}

void AGSAnalyticsSystem::LogPlayerActionWithData(const FString& ActionName, const FString& Description, const TMap<FString, FString>& ActionData)
{
	LogEventWithData(ActionName, EGSAnalyticsEventType::PlayerAction, EGSAnalyticsEventLevel::Info, Description, ActionData);
}

void AGSAnalyticsSystem::LogGameplayEvent(const FString& EventName, const FString& Description)
{
	LogEvent(EventName, EGSAnalyticsEventType::GameplayEvent, EGSAnalyticsEventLevel::Info, Description);
}

void AGSAnalyticsSystem::LogGameplayEventWithData(const FString& EventName, const FString& Description, const TMap<FString, FString>& EventData)
{
	LogEventWithData(EventName, EGSAnalyticsEventType::GameplayEvent, EGSAnalyticsEventLevel::Info, Description, EventData);
}

void AGSAnalyticsSystem::LogPerformanceEvent(const FString& EventName, float Value, const FString& Unit)
{
	LogPerformanceEventWithData(EventName, Value, Unit, TMap<FString, FString>());
}

void AGSAnalyticsSystem::LogPerformanceEventWithData(const FString& EventName, float Value, const FString& Unit, const TMap<FString, FString>& EventData)
{
	// Add performance data
	TMap<FString, FString> PerformanceData = EventData;
	PerformanceData.Add(TEXT("Value"), FString::Printf(TEXT("%.2f"), Value));
	PerformanceData.Add(TEXT("Unit"), Unit);

	LogEventWithData(EventName, EGSAnalyticsEventType::PerformanceEvent, EGSAnalyticsEventLevel::Info, TEXT("Performance Event"), PerformanceData);

	// Update performance metrics
	PerformanceMetrics.Add(EventName, Value);
}

void AGSAnalyticsSystem::LogErrorEvent(const FString& ErrorName, const FString& ErrorDescription, const FString& ErrorCode)
{
	LogErrorEventWithData(ErrorName, ErrorDescription, ErrorCode, TMap<FString, FString>());
}

void AGSAnalyticsSystem::LogErrorEventWithData(const FString& ErrorName, const FString& ErrorDescription, const FString& ErrorCode, const TMap<FString, FString>& ErrorData)
{
	// Add error data
	TMap<FString, FString> FullErrorData = ErrorData;
	FullErrorData.Add(TEXT("ErrorCode"), ErrorCode);
	FullErrorData.Add(TEXT("ErrorDescription"), ErrorDescription);

	LogEventWithData(ErrorName, EGSAnalyticsEventType::ErrorEvent, EGSAnalyticsEventLevel::Error, ErrorDescription, FullErrorData);
}

void AGSAnalyticsSystem::LogCustomEvent(const FString& EventName, const FString& Description)
{
	LogEvent(EventName, EGSAnalyticsEventType::CustomEvent, EGSAnalyticsEventLevel::Info, Description);
}

void AGSAnalyticsSystem::LogCustomEventWithData(const FString& EventName, const FString& Description, const TMap<FString, FString>& EventData)
{
	LogEventWithData(EventName, EGSAnalyticsEventType::CustomEvent, EGSAnalyticsEventLevel::Info, Description, EventData);
}

void AGSAnalyticsSystem::LogMetric(const FString& MetricName, float Value, const FString& Unit)
{
	if (!bAnalyticsEnabled)
	{
		return;
	}

	// Create metric
	FGSAnalyticsMetric Metric;
	Metric.MetricName = MetricName;
	Metric.MetricValue = Value;
	Metric.MetricUnit = Unit;
	Metric.Timestamp = FDateTime::Now();
	Metric.PlayerID = CurrentSession.PlayerID;
	Metric.SessionID = CurrentSession.SessionID;

	// Add to metric queue
	MetricQueue.Add(Metric);

	// Update performance metrics
	PerformanceMetrics.Add(MetricName, Value);

	// Broadcast metric logged
	OnMetricLogged.Broadcast(MetricName);

	UE_LOG(LogTemp, Warning, TEXT("Analytics metric logged: %s = %.2f %s"), *MetricName, Value, *Unit);
}

void AGSAnalyticsSystem::LogPerformanceMetric(const FString& MetricName, float Value, const FString& Unit)
{
	LogMetric(MetricName, Value, Unit);
}

void AGSAnalyticsSystem::SendEvents()
{
	if (!bAnalyticsEnabled || EventQueue.Num() == 0)
	{
		return;
	}

	// Create JSON object for events
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
	
	// Add session data
	JsonObject->SetStringField(TEXT("SessionID"), CurrentSession.SessionID);
	JsonObject->SetStringField(TEXT("PlayerID"), CurrentSession.PlayerID);
	JsonObject->SetStringField(TEXT("Timestamp"), FDateTime::Now().ToString());
	
	// Add events array
	TArray<TSharedPtr<FJsonValue>> EventsArray;
	for (const FGSAnalyticsEvent& Event : EventQueue)
	{
		TSharedPtr<FJsonObject> EventObj = MakeShareable(new FJsonObject);
		EventObj->SetStringField(TEXT("EventID"), Event.EventID);
		EventObj->SetStringField(TEXT("EventName"), Event.EventName);
		EventObj->SetNumberField(TEXT("EventType"), static_cast<int32>(Event.EventType));
		EventObj->SetNumberField(TEXT("EventLevel"), static_cast<int32>(Event.EventLevel));
		EventObj->SetStringField(TEXT("EventDescription"), Event.EventDescription);
		EventObj->SetStringField(TEXT("Timestamp"), Event.Timestamp.ToString());
		EventObj->SetStringField(TEXT("PlayerID"), Event.PlayerID);
		EventObj->SetStringField(TEXT("SessionID"), Event.SessionID);
		
		// Add event data
		TSharedPtr<FJsonObject> EventDataObj = MakeShareable(new FJsonObject);
		for (const auto& DataPair : Event.EventData)
		{
			EventDataObj->SetStringField(DataPair.Key, DataPair.Value);
		}
		EventObj->SetObjectField(TEXT("EventData"), EventDataObj);
		
		EventsArray.Add(MakeShareable(new FJsonValueObject(EventObj)));
	}
	JsonObject->SetArrayField(TEXT("Events"), EventsArray);

	// Convert to string
	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

	// Send to analytics endpoint
	// This would typically send HTTP request to analytics endpoint
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Sending %d events to analytics"), EventQueue.Num());

	// Update statistics
	TotalEventsSent += EventQueue.Num();

	// Clear event queue
	EventQueue.Empty();

	// Broadcast events sent
	OnEventsSent.Broadcast(EventQueue.Num());
}

void AGSAnalyticsSystem::SendMetrics()
{
	if (!bAnalyticsEnabled || MetricQueue.Num() == 0)
	{
		return;
	}

	// Create JSON object for metrics
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
	
	// Add session data
	JsonObject->SetStringField(TEXT("SessionID"), CurrentSession.SessionID);
	JsonObject->SetStringField(TEXT("PlayerID"), CurrentSession.PlayerID);
	JsonObject->SetStringField(TEXT("Timestamp"), FDateTime::Now().ToString());
	
	// Add metrics array
	TArray<TSharedPtr<FJsonValue>> MetricsArray;
	for (const FGSAnalyticsMetric& Metric : MetricQueue)
	{
		TSharedPtr<FJsonObject> MetricObj = MakeShareable(new FJsonObject);
		MetricObj->SetStringField(TEXT("MetricName"), Metric.MetricName);
		MetricObj->SetNumberField(TEXT("MetricValue"), Metric.MetricValue);
		MetricObj->SetStringField(TEXT("MetricUnit"), Metric.MetricUnit);
		MetricObj->SetStringField(TEXT("Timestamp"), Metric.Timestamp.ToString());
		MetricObj->SetStringField(TEXT("PlayerID"), Metric.PlayerID);
		MetricObj->SetStringField(TEXT("SessionID"), Metric.SessionID);
		
		MetricsArray.Add(MakeShareable(new FJsonValueObject(MetricObj)));
	}
	JsonObject->SetArrayField(TEXT("Metrics"), MetricsArray);

	// Convert to string
	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);

	// Send to analytics endpoint
	// This would typically send HTTP request to analytics endpoint
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Sending %d metrics to analytics"), MetricQueue.Num());

	// Clear metric queue
	MetricQueue.Empty();

	// Broadcast metrics sent
	OnMetricsSent.Broadcast(MetricQueue.Num());
}

void AGSAnalyticsSystem::SendAllData()
{
	SendEvents();
	SendMetrics();
}

float AGSAnalyticsSystem::GetSessionDuration() const
{
	if (CurrentSession.StartTime == FDateTime(0))
	{
		return 0.0f;
	}

	FDateTime EndTime = CurrentSession.EndTime == FDateTime(0) ? FDateTime::Now() : CurrentSession.EndTime;
	return (EndTime - CurrentSession.StartTime).GetTotalSeconds();
}

void AGSAnalyticsSystem::SetAnalyticsEnabled(bool bEnabled)
{
	bAnalyticsEnabled = bEnabled;
}

void AGSAnalyticsSystem::SetAutoSendEvents(bool bAutoSend)
{
	bAutoSendEvents = bAutoSend;
}

void AGSAnalyticsSystem::SetSendInterval(float Interval)
{
	SendInterval = FMath::Max(1.0f, Interval);
}

void AGSAnalyticsSystem::SetMaxEventsPerBatch(int32 MaxEvents)
{
	MaxEventsPerBatch = FMath::Max(1, MaxEvents);
}

void AGSAnalyticsSystem::SetAnalyticsEndpoint(const FString& Endpoint)
{
	AnalyticsEndpoint = Endpoint;
}

void AGSAnalyticsSystem::SetAPIKey(const FString& Key)
{
	APIKey = Key;
}

void AGSAnalyticsSystem::ClearEventQueue()
{
	EventQueue.Empty();
}

void AGSAnalyticsSystem::ClearMetricQueue()
{
	MetricQueue.Empty();
}

void AGSAnalyticsSystem::ClearAllData()
{
	ClearEventQueue();
	ClearMetricQueue();
	PerformanceMetrics.Empty();
	EventCounts.Empty();
	ErrorCounts.Empty();
}
