// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/GSQuestLogWidget.h"
#include "Character/GSPlayerCharacter.h"
#include "Quest/GSQuestSystem.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Engine/World.h"

UGSQuestLogWidget::UGSQuestLogWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	UpdateInterval = 1.0f;
	LastUpdateTime = 0.0f;
	SelectedQuest = nullptr;
}

void UGSQuestLogWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UGSQuestLogWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// Update UI periodically
	LastUpdateTime += InDeltaTime;
	if (LastUpdateTime >= UpdateInterval)
	{
		UpdateAllUI();
		LastUpdateTime = 0.0f;
	}
}

void UGSQuestLogWidget::InitializeWidget(AGSPlayerCharacter* Character)
{
	PlayerCharacter = Character;
	
	if (PlayerCharacter)
	{
		QuestSystem = PlayerCharacter->GetQuestSystem();
	}
	
	UpdateAllUI();
}

void UGSQuestLogWidget::UpdateQuestList()
{
	if (!QuestList || !QuestSystem)
	{
		return;
	}

	// Clear existing widgets
	QuestList->ClearChildren();
	QuestEntryWidgets.Empty();

	// Get active quests
	TArray<UGSQuestData*> ActiveQuests = QuestSystem->GetActiveQuests();

	// Create quest entry widgets
	for (UGSQuestData* QuestData : ActiveQuests)
	{
		if (QuestData)
		{
			UUserWidget* QuestEntryWidget = CreateQuestEntryWidget(QuestData);
			
			if (QuestEntryWidget)
			{
				QuestList->AddChild(QuestEntryWidget);
				QuestEntryWidgets.Add(QuestEntryWidget);
			}
		}
	}
}

void UGSQuestLogWidget::UpdateQuestDetails(UGSQuestData* QuestData)
{
	if (!QuestData)
	{
		return;
	}

	SelectedQuest = QuestData;

	if (QuestNameText)
	{
		QuestNameText->SetText(FText::FromString(QuestData->QuestName));
	}

	if (QuestDescriptionText)
	{
		QuestDescriptionText->SetText(FText::FromString(QuestData->QuestDescription));
	}

	if (QuestObjectivesText)
	{
		FString ObjectivesText = TEXT("Objectives:\n");
		for (const FGSQuestObjective& Objective : QuestData->Objectives)
		{
			FString StatusText = Objective.bIsCompleted ? TEXT("✓") : TEXT("○");
			ObjectivesText += FString::Printf(TEXT("%s %s (%d/%d)\n"), 
				*StatusText, 
				*Objective.ObjectiveDescription, 
				Objective.CurrentProgress, 
				Objective.RequiredProgress);
		}
		QuestObjectivesText->SetText(FText::FromString(ObjectivesText));
	}

	if (QuestRewardsText)
	{
		FString RewardsText = TEXT("Rewards:\n");
		if (QuestData->Rewards.Experience > 0)
		{
			RewardsText += FString::Printf(TEXT("Experience: %d\n"), QuestData->Rewards.Experience);
		}
		if (QuestData->Rewards.Mora > 0)
		{
			RewardsText += FString::Printf(TEXT("Mora: %d\n"), QuestData->Rewards.Mora);
		}
		if (QuestData->Rewards.Primogems > 0)
		{
			RewardsText += FString::Printf(TEXT("Primogems: %d\n"), QuestData->Rewards.Primogems);
		}
		QuestRewardsText->SetText(FText::FromString(RewardsText));
	}
}

void UGSQuestLogWidget::UpdateAllUI()
{
	UpdateQuestList();
	
	if (SelectedQuest)
	{
		UpdateQuestDetails(SelectedQuest);
	}
}

UUserWidget* UGSQuestLogWidget::CreateQuestEntryWidget(UGSQuestData* QuestData)
{
	// This would typically create a custom quest entry widget
	// For now, we'll just return nullptr as this would be implemented in Blueprint
	return nullptr;
}

void UGSQuestLogWidget::OnQuestEntryClicked(UGSQuestData* QuestData)
{
	if (QuestData)
	{
		UpdateQuestDetails(QuestData);
		UE_LOG(LogTemp, Warning, TEXT("Clicked quest: %s"), *QuestData->QuestName);
	}
}

void UGSQuestLogWidget::OnQuestEntryHovered(UGSQuestData* QuestData)
{
	if (QuestData)
	{
		UE_LOG(LogTemp, Warning, TEXT("Hovered quest: %s"), *QuestData->QuestName);
	}
}

void UGSQuestLogWidget::OnQuestEntryUnhovered(UGSQuestData* QuestData)
{
	// Handle unhovered event
	UE_LOG(LogTemp, Warning, TEXT("Unhovered quest: %s"), QuestData ? *QuestData->QuestName : TEXT("Unknown"));
}

FString UGSQuestLogWidget::GetQuestStatusText(EGSQuestStatus Status) const
{
	switch (Status)
	{
	case EGSQuestStatus::NotStarted:
		return TEXT("Not Started");
	case EGSQuestStatus::InProgress:
		return TEXT("In Progress");
	case EGSQuestStatus::Completed:
		return TEXT("Completed");
	case EGSQuestStatus::Failed:
		return TEXT("Failed");
	default:
		return TEXT("Unknown");
	}
}

FString UGSQuestLogWidget::GetQuestTypeText(EGSQuestType Type) const
{
	switch (Type)
	{
	case EGSQuestType::Main:
		return TEXT("Main Quest");
	case EGSQuestType::Side:
		return TEXT("Side Quest");
	case EGSQuestType::Daily:
		return TEXT("Daily Quest");
	case EGSQuestType::Event:
		return TEXT("Event Quest");
	case EGSQuestType::World:
		return TEXT("World Quest");
	default:
		return TEXT("Unknown");
	}
}
