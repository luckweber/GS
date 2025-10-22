// Fill out your copyright notice in the Description page of Project Settings.

#include "Events/GSEventSystem.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

UGSEventData::UGSEventData()
{
	EventID = TEXT("Unknown");
	EventName = TEXT("Unknown Event");
	EventDescription = TEXT("A mysterious event");
	EventType = EGSEventType::StoryEvent;
	EventCategory = TEXT("General");
	StartDate = FDateTime::Now();
	EndDate = FDateTime::Now() + FTimespan::FromDays(7);
	bIsRecurring = false;
	RecurrenceDays = 0;
	RequiredAdventureRank = 1;
}

AGSEventSystem::AGSEventSystem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGSEventSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSEventSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update event status periodically
	UpdateEventStatus();
}

bool AGSEventSystem::StartEvent(UGSEventData* EventData)
{
	if (!EventData)
	{
		return false;
	}

	// Check if event should start
	if (!ShouldEventStart(EventData))
	{
		return false;
	}

	// Check if event is already active
	if (IsEventActive(EventData->EventID))
	{
		return false;
	}

	// Add to active events
	ActiveEvents.Add(EventData);
	EventStatus.Add(EventData->EventID, EGSEventStatus::Active);

	// Initialize event progress
	FGSEventObjectives EventObjectives;
	EventObjectives.Objectives = EventData->Objectives;
	EventProgress.Add(EventData->EventID, EventObjectives);

	// Broadcast event started
	OnEventStarted.Broadcast(EventData);

	return true;
}

bool AGSEventSystem::CompleteEvent(UGSEventData* EventData)
{
	if (!EventData)
	{
		return false;
	}

	// Check if event is active
	if (!IsEventActive(EventData->EventID))
	{
		return false;
	}

	// Check if all objectives are completed
	FGSEventObjectives* EventObjectives = EventProgress.Find(EventData->EventID);
	if (EventObjectives)
	{
		for (const FGSEventObjective& Objective : EventObjectives->Objectives)
		{
			if (!Objective.bIsCompleted)
			{
				return false;
			}
		}
	}

	// Remove from active events
	ActiveEvents.Remove(EventData);
	EventStatus.Add(EventData->EventID, EGSEventStatus::Completed);

	// Add to completed events
	CompletedEvents.Add(EventData->EventID);

	// Give completion rewards
	for (const FGSEventReward& Reward : EventData->CompletionRewards)
	{
		// This would typically give rewards to player
		UE_LOG(LogTemp, Warning, TEXT("Event reward: %s x%d"), *Reward.RewardName, Reward.Quantity);
	}

	// Broadcast event completed
	OnEventCompleted.Broadcast(EventData);

	return true;
}

bool AGSEventSystem::UpdateEventObjective(const FString& EventID, const FString& ObjectiveID, int32 Progress)
{
	// Check if event is active
	if (!IsEventActive(EventID))
	{
		return false;
	}

	// Get event progress
	FGSEventObjectives* EventObjectives = EventProgress.Find(EventID);
	if (!EventObjectives)
	{
		return false;
	}

	// Find and update objective
	for (FGSEventObjective& Objective : EventObjectives->Objectives)
	{
		if (Objective.ObjectiveID == ObjectiveID)
		{
			Objective.CurrentProgress = FMath::Min(Objective.CurrentProgress + Progress, Objective.RequiredProgress);
			Objective.bIsCompleted = (Objective.CurrentProgress >= Objective.RequiredProgress);
			return true;
		}
	}

	return false;
}

bool AGSEventSystem::ClaimEventReward(const FString& EventID, const FString& RewardID)
{
	// Check if event is active
	if (!IsEventActive(EventID))
	{
		return false;
	}

	// Get event progress
	FGSEventObjectives* EventObjectives = EventProgress.Find(EventID);
	if (!EventObjectives)
	{
		return false;
	}

	// Find and claim reward
	for (FGSEventObjective& Objective : EventObjectives->Objectives)
	{
		for (FGSEventReward& Reward : Objective.Rewards)
		{
			if (Reward.RewardID == RewardID && !Reward.bIsClaimed)
			{
				Reward.bIsClaimed = true;
				// This would typically give reward to player
				UE_LOG(LogTemp, Warning, TEXT("Event reward claimed: %s"), *Reward.RewardName);
				return true;
			}
		}
	}

	return false;
}

EGSEventStatus AGSEventSystem::GetEventStatus(const FString& EventID) const
{
	const EGSEventStatus* Status = EventStatus.Find(EventID);
	return Status ? *Status : EGSEventStatus::NotStarted;
}

bool AGSEventSystem::IsEventActive(const FString& EventID) const
{
	return ActiveEvents.ContainsByPredicate([EventID](UGSEventData* Event) { return Event && Event->EventID == EventID; });
}

bool AGSEventSystem::IsEventCompleted(const FString& EventID) const
{
	return CompletedEvents.Contains(EventID);
}

TArray<UGSEventData*> AGSEventSystem::GetEventsByType(EGSEventType EventType) const
{
	TArray<UGSEventData*> EventsOfType;
	for (UGSEventData* Event : AvailableEvents)
	{
		if (Event && Event->EventType == EventType)
		{
			EventsOfType.Add(Event);
		}
	}
	return EventsOfType;
}

TArray<UGSEventData*> AGSEventSystem::GetEventsByCategory(const FString& Category) const
{
	TArray<UGSEventData*> EventsOfCategory;
	for (UGSEventData* Event : AvailableEvents)
	{
		if (Event && Event->EventCategory == Category)
		{
			EventsOfCategory.Add(Event);
		}
	}
	return EventsOfCategory;
}

void AGSEventSystem::AddEvent(UGSEventData* EventData)
{
	if (EventData && !AvailableEvents.Contains(EventData))
	{
		AvailableEvents.Add(EventData);
	}
}

bool AGSEventSystem::RemoveEvent(UGSEventData* EventData)
{
	if (EventData && AvailableEvents.Contains(EventData))
	{
		AvailableEvents.Remove(EventData);
		ActiveEvents.Remove(EventData);
		EventStatus.Remove(EventData->EventID);
		EventProgress.Remove(EventData->EventID);
		return true;
	}
	return false;
}

void AGSEventSystem::UpdateEventStatus()
{
	FDateTime CurrentTime = FDateTime::Now();

	// Check for events that should start
	for (UGSEventData* Event : AvailableEvents)
	{
		if (Event && ShouldEventStart(Event) && !IsEventActive(Event->EventID))
		{
			StartEvent(Event);
		}
	}

	// Check for events that should end
	for (UGSEventData* Event : ActiveEvents)
	{
		if (Event && ShouldEventEnd(Event))
		{
			EventStatus.Add(Event->EventID, EGSEventStatus::Expired);
			ActiveEvents.Remove(Event);
			OnEventExpired.Broadcast(Event);
		}
	}
}

bool AGSEventSystem::ShouldEventStart(UGSEventData* EventData) const
{
	if (!EventData)
	{
		return false;
	}

	FDateTime CurrentTime = FDateTime::Now();
	return CurrentTime >= EventData->StartDate && CurrentTime < EventData->EndDate;
}

bool AGSEventSystem::ShouldEventEnd(UGSEventData* EventData) const
{
	if (!EventData)
	{
		return false;
	}

	FDateTime CurrentTime = FDateTime::Now();
	return CurrentTime >= EventData->EndDate;
}

TArray<FGSEventObjective> AGSEventSystem::GetEventProgress(const FString& EventID) const
{
	const FGSEventObjectives* EventObjectives = EventProgress.Find(EventID);
	if (EventObjectives)
	{
		return EventObjectives->Objectives;
	}
	return TArray<FGSEventObjective>();
}

TArray<FGSEventReward> AGSEventSystem::GetEventRewards(const FString& EventID) const
{
	TArray<FGSEventReward> AllRewards;
	
	const FGSEventObjectives* EventObjectives = EventProgress.Find(EventID);
	if (EventObjectives)
	{
		for (const FGSEventObjective& Objective : EventObjectives->Objectives)
		{
			AllRewards.Append(Objective.Rewards);
		}
	}
	
	return AllRewards;
}
