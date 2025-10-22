// Fill out your copyright notice in the Description page of Project Settings.

#include "Quest/GSQuestSystem.h"
#include "Engine/World.h"

UGSQuestData::UGSQuestData()
{
	QuestID = TEXT("Unknown");
	QuestName = TEXT("Unknown Quest");
	QuestDescription = TEXT("A mysterious quest");
	QuestType = EGSQuestType::Side;
	QuestLevel = 1;
	RequiredAdventureRank = 1;
	QuestLocation = FVector::ZeroVector;
	QuestRegion = TEXT("Unknown");
}

AGSQuestSystem::AGSQuestSystem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGSQuestSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSQuestSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSQuestSystem::StartQuest(UGSQuestData* QuestData)
{
	if (!QuestData)
	{
		return false;
	}

	// Check if quest can be started
	if (!CanStartQuest(QuestData))
	{
		return false;
	}

	// Check if quest is already active
	if (IsQuestActive(QuestData->QuestID))
	{
		return false;
	}

	// Add quest to active quests
	ActiveQuests.Add(QuestData);

	// Initialize quest progress
	FGSQuestObjectives InitialObjectivesData;
	InitialObjectivesData.Objectives = QuestData->Objectives;
	for (FGSQuestObjective& Objective : InitialObjectivesData.Objectives)
	{
		Objective.CurrentProgress = 0;
		Objective.bIsCompleted = false;
	}
	QuestProgress.Add(QuestData->QuestID, InitialObjectivesData);

	// Broadcast quest started event
	OnQuestStarted.Broadcast(QuestData);

	return true;
}

bool AGSQuestSystem::CompleteQuest(const FString& QuestID)
{
	// Find quest data
	UGSQuestData* QuestData = GetQuestByID(QuestID);
	if (!QuestData)
	{
		return false;
	}

	// Check if quest is active
	if (!IsQuestActive(QuestID))
	{
		return false;
	}

	// Check if all objectives are completed
	if (!AreAllObjectivesCompleted(QuestID))
	{
		return false;
	}

	// Remove from active quests
	ActiveQuests.RemoveAll([QuestID](UGSQuestData* Quest) { return Quest->QuestID == QuestID; });

	// Add to completed quests
	CompletedQuests.Add(QuestID);

	// Give rewards
	GiveQuestRewards(QuestData->Rewards);

	// Remove from quest progress
	QuestProgress.Remove(QuestID);

	// Broadcast quest completed event
	OnQuestCompleted.Broadcast(QuestData);

	return true;
}

bool AGSQuestSystem::FailQuest(const FString& QuestID)
{
	// Find quest data
	UGSQuestData* QuestData = GetQuestByID(QuestID);
	if (!QuestData)
	{
		return false;
	}

	// Check if quest is active
	if (!IsQuestActive(QuestID))
	{
		return false;
	}

	// Remove from active quests
	ActiveQuests.RemoveAll([QuestID](UGSQuestData* Quest) { return Quest->QuestID == QuestID; });

	// Add to failed quests
	FailedQuests.Add(QuestID);

	// Remove from quest progress
	QuestProgress.Remove(QuestID);

	// Broadcast quest failed event
	OnQuestFailed.Broadcast(QuestData);

	return true;
}

bool AGSQuestSystem::UpdateQuestObjective(const FString& QuestID, const FString& ObjectiveID, int32 Progress)
{
	// Check if quest is active
	if (!IsQuestActive(QuestID))
	{
		return false;
	}

	// Get quest progress
	FGSQuestObjectives* QuestObjectivesData = QuestProgress.Find(QuestID);
	if (!QuestObjectivesData)
	{
		return false;
	}

	// Find and update objective
	for (FGSQuestObjective& Objective : QuestObjectivesData->Objectives)
	{
		if (Objective.ObjectiveID == ObjectiveID)
		{
			Objective.CurrentProgress = FMath::Min(Objective.CurrentProgress + Progress, Objective.RequiredProgress);
			Objective.bIsCompleted = (Objective.CurrentProgress >= Objective.RequiredProgress);

			// Broadcast objective updated event
			UGSQuestData* QuestData = GetQuestByID(QuestID);
			if (QuestData)
			{
				OnQuestObjectiveUpdated.Broadcast(QuestData, ObjectiveID, Objective.CurrentProgress);
			}

			return true;
		}
	}

	return false;
}

bool AGSQuestSystem::IsQuestCompleted(const FString& QuestID) const
{
	return CompletedQuests.Contains(QuestID);
}

bool AGSQuestSystem::IsQuestActive(const FString& QuestID) const
{
	return ActiveQuests.ContainsByPredicate([QuestID](UGSQuestData* Quest) { return Quest->QuestID == QuestID; });
}

EGSQuestStatus AGSQuestSystem::GetQuestStatus(const FString& QuestID) const
{
	if (IsQuestCompleted(QuestID))
	{
		return EGSQuestStatus::Completed;
	}
	else if (IsQuestActive(QuestID))
	{
		return EGSQuestStatus::InProgress;
	}
	else if (FailedQuests.Contains(QuestID))
	{
		return EGSQuestStatus::Failed;
	}
	else
	{
		return EGSQuestStatus::NotStarted;
	}
}

bool AGSQuestSystem::CanStartQuest(UGSQuestData* QuestData) const
{
	if (!QuestData)
	{
		return false;
	}

	// Check prerequisite quests
	for (const FString& PrereqQuestID : QuestData->PrerequisiteQuests)
	{
		if (!IsQuestCompleted(PrereqQuestID))
		{
			return false;
		}
	}

	// Check adventure rank requirement
	// This would typically check the player's adventure rank
	// For now, we'll assume it's always met

	return true;
}

UGSQuestData* AGSQuestSystem::GetQuestByID(const FString& QuestID) const
{
	for (UGSQuestData* Quest : ActiveQuests)
	{
		if (Quest && Quest->QuestID == QuestID)
		{
			return Quest;
		}
	}
	return nullptr;
}

void AGSQuestSystem::UpdateQuestProgress(const FString& QuestID, const FString& ObjectiveID, int32 Progress)
{
	UpdateQuestObjective(QuestID, ObjectiveID, Progress);
}

bool AGSQuestSystem::AreAllObjectivesCompleted(const FString& QuestID) const
{
	const FGSQuestObjectives* QuestObjectivesData = QuestProgress.Find(QuestID);
	if (!QuestObjectivesData)
	{
		return false;
	}

	for (const FGSQuestObjective& Objective : QuestObjectivesData->Objectives)
	{
		if (!Objective.bIsCompleted)
		{
			return false;
		}
	}

	return true;
}

void AGSQuestSystem::GiveQuestRewards(const FGSQuestReward& Rewards)
{
	// This would typically give the rewards to the player
	// For now, we'll just log them
	UE_LOG(LogTemp, Warning, TEXT("Quest Rewards: %d EXP, %d Mora, %d Primogems"), 
		Rewards.Experience, Rewards.Mora, Rewards.Primogems);
}
