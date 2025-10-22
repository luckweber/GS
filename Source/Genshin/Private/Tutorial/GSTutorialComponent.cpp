// Fill out your copyright notice in the Description page of Project Settings.

#include "Tutorial/GSTutorialComponent.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

UGSTutorialComponent::UGSTutorialComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	TutorialUpdateTimer = 0.0f;
	bEnableTutorialSystem = true;
	bEnableAutoTutorials = true;
	bEnableTutorialHints = true;
	bEnableTutorialUI = true;
	TutorialUpdateRate = 0.1f;
	MaxActiveTutorials = 3;
	MaxTutorialSteps = 20;
}

void UGSTutorialComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeTutorialSystem();
}

void UGSTutorialComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableTutorialSystem)
	{
		UpdateTutorials(DeltaTime);
		UpdateTutorialProgress(DeltaTime);
		CheckTutorialCompletion();
		CheckTutorialRequirements();
	}
}

void UGSTutorialComponent::InitializeTutorialSystem()
{
	// Initialize default tutorials
	FGSTutorialData BasicTutorial;
	BasicTutorial.TutorialName = TEXT("Basic Movement");
	BasicTutorial.TutorialDescription = TEXT("Learn basic movement controls");
	BasicTutorial.TutorialType = EGSTutorialType::Movement;
	BasicTutorial.TutorialState = EGSTutorialState::NotStarted;
	BasicTutorial.CurrentStepIndex = 0;
	BasicTutorial.TutorialDuration = 60.0f;
	BasicTutorial.bIsRequired = true;
	BasicTutorial.bCanSkip = false;
	BasicTutorial.bAutoStart = true;

	// Add tutorial steps
	FGSTutorialStep Step1;
	Step1.StepName = TEXT("Move Forward");
	Step1.StepDescription = TEXT("Use W key to move forward");
	Step1.StepInstructions = TEXT("Press and hold W to move forward");
	Step1.StepType = EGSTutorialType::Movement;
	Step1.StepDuration = 5.0f;
	Step1.bIsRequired = true;
	Step1.bCanSkip = false;
	Step1.bAutoComplete = false;
	BasicTutorial.TutorialSteps.Add(Step1);

	FGSTutorialStep Step2;
	Step2.StepName = TEXT("Move Backward");
	Step2.StepDescription = TEXT("Use S key to move backward");
	Step2.StepInstructions = TEXT("Press and hold S to move backward");
	Step2.StepType = EGSTutorialType::Movement;
	Step2.StepDuration = 5.0f;
	Step2.bIsRequired = true;
	Step2.bCanSkip = false;
	Step2.bAutoComplete = false;
	BasicTutorial.TutorialSteps.Add(Step2);

	FGSTutorialStep Step3;
	Step3.StepName = TEXT("Turn Left/Right");
	Step3.StepDescription = TEXT("Use mouse to turn left and right");
	Step3.StepInstructions = TEXT("Move mouse left and right to turn");
	Step3.StepType = EGSTutorialType::Movement;
	Step3.StepDuration = 5.0f;
	Step3.bIsRequired = true;
	Step3.bCanSkip = false;
	Step3.bAutoComplete = false;
	BasicTutorial.TutorialSteps.Add(Step3);

	AvailableTutorials.Add(BasicTutorial);

	// Combat Tutorial
	FGSTutorialData CombatTutorial;
	CombatTutorial.TutorialName = TEXT("Basic Combat");
	CombatTutorial.TutorialDescription = TEXT("Learn basic combat mechanics");
	CombatTutorial.TutorialType = EGSTutorialType::Combat;
	CombatTutorial.TutorialState = EGSTutorialState::NotStarted;
	CombatTutorial.CurrentStepIndex = 0;
	CombatTutorial.TutorialDuration = 120.0f;
	CombatTutorial.bIsRequired = true;
	CombatTutorial.bCanSkip = false;
	CombatTutorial.bAutoStart = false;

	// Add combat tutorial steps
	FGSTutorialStep CombatStep1;
	CombatStep1.StepName = TEXT("Basic Attack");
	CombatStep1.StepDescription = TEXT("Use left mouse button to attack");
	CombatStep1.StepInstructions = TEXT("Click left mouse button to perform basic attack");
	CombatStep1.StepType = EGSTutorialType::Combat;
	CombatStep1.StepDuration = 10.0f;
	CombatStep1.bIsRequired = true;
	CombatStep1.bCanSkip = false;
	CombatStep1.bAutoComplete = false;
	CombatTutorial.TutorialSteps.Add(CombatStep1);

	FGSTutorialStep CombatStep2;
	CombatStep2.StepName = TEXT("Elemental Skill");
	CombatStep2.StepDescription = TEXT("Use E key to cast elemental skill");
	CombatStep2.StepInstructions = TEXT("Press E key to cast elemental skill");
	CombatStep2.StepType = EGSTutorialType::Combat;
	CombatStep2.StepDuration = 10.0f;
	CombatStep2.bIsRequired = true;
	CombatStep2.bCanSkip = false;
	CombatStep2.bAutoComplete = false;
	CombatTutorial.TutorialSteps.Add(CombatStep2);

	FGSTutorialStep CombatStep3;
	CombatStep3.StepName = TEXT("Elemental Burst");
	CombatStep3.StepDescription = TEXT("Use Q key to cast elemental burst");
	CombatStep3.StepInstructions = TEXT("Press Q key to cast elemental burst");
	CombatStep3.StepType = EGSTutorialType::Combat;
	CombatStep3.StepDuration = 10.0f;
	CombatStep3.bIsRequired = true;
	CombatStep3.bCanSkip = false;
	CombatStep3.bAutoComplete = false;
	CombatTutorial.TutorialSteps.Add(CombatStep3);

	AvailableTutorials.Add(CombatTutorial);

	UE_LOG(LogTemp, Warning, TEXT("Tutorial component initialized"));
}

void UGSTutorialComponent::UpdateTutorials(float DeltaTime)
{
	TutorialUpdateTimer += DeltaTime;
	if (TutorialUpdateTimer >= TutorialUpdateRate)
	{
		TutorialUpdateTimer = 0.0f;
		// Update tutorial logic
	}
}

void UGSTutorialComponent::UpdateTutorialProgress(float DeltaTime)
{
	// Update tutorial progress
	for (FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialState == EGSTutorialState::InProgress)
		{
			// Update time spent
			// This would typically update the tutorial progress
		}
	}
}

void UGSTutorialComponent::CheckTutorialCompletion()
{
	// Check if any tutorials have completed
	for (int32 i = ActiveTutorials.Num() - 1; i >= 0; i--)
	{
		FGSTutorialData& Tutorial = ActiveTutorials[i];
		if (Tutorial.TutorialState == EGSTutorialState::InProgress)
		{
			// Check if all steps are completed
			bool bAllStepsCompleted = true;
			for (const FGSTutorialStep& Step : Tutorial.TutorialSteps)
			{
				if (!Step.bAutoComplete)
				{
					// This would typically check if step is completed
					// For now, assume all steps are completed
				}
			}

			if (bAllStepsCompleted)
			{
				CompleteTutorial(Tutorial.TutorialName);
			}
		}
	}
}

void UGSTutorialComponent::CheckTutorialRequirements()
{
	// Check if any tutorials can be started
	for (const FGSTutorialData& Tutorial : AvailableTutorials)
	{
		if (Tutorial.TutorialState == EGSTutorialState::NotStarted && Tutorial.bAutoStart)
		{
			if (CanStartTutorial(Tutorial.TutorialName))
			{
				StartTutorial(Tutorial.TutorialName);
			}
		}
	}
}

bool UGSTutorialComponent::StartTutorial(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find tutorial data
	FGSTutorialData TutorialData = GetTutorialData(TutorialName);
	if (TutorialData.TutorialName.IsEmpty())
	{
		return false;
	}

	// Check if tutorial can be started
	if (!CanStartTutorial(TutorialName))
	{
		return false;
	}

	// Validate tutorial
	if (!ValidateTutorial(TutorialData))
	{
		return false;
	}

	// Check requirements
	if (!CheckTutorialRequirements(TutorialData))
	{
		return false;
	}

	// Check if tutorial is already active
	if (IsTutorialActive(TutorialName))
	{
		return false;
	}

	// Check limits
	if (ActiveTutorials.Num() >= MaxActiveTutorials)
	{
		return false;
	}

	// Start tutorial
	TutorialData.TutorialState = EGSTutorialState::InProgress;
	TutorialData.CurrentStepIndex = 0;
	ActiveTutorials.Add(TutorialData);

	// Create tutorial progress
	FGSTutorialProgress Progress;
	Progress.TutorialName = TutorialName;
	Progress.TutorialState = EGSTutorialState::InProgress;
	Progress.CurrentStepIndex = 0;
	Progress.CompletedSteps = 0;
	Progress.TotalSteps = TutorialData.TutorialSteps.Num();
	Progress.ProgressPercentage = 0.0f;
	Progress.TimeSpent = 0.0f;
	Progress.StartTime = FDateTime::Now();
	Progress.EndTime = FDateTime::Now();
	TutorialProgress.Add(Progress);

	// Execute first step
	ExecuteTutorialStep(TutorialName, 0);

	// Notify tutorial started
	NotifyTutorialStarted(TutorialName);

	UE_LOG(LogTemp, Warning, TEXT("Tutorial started: %s"), *TutorialName);
	return true;
}

bool UGSTutorialComponent::StopTutorial(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find and stop tutorial
	for (int32 i = 0; i < ActiveTutorials.Num(); i++)
	{
		if (ActiveTutorials[i].TutorialName == TutorialName)
		{
			ActiveTutorials[i].TutorialState = EGSTutorialState::NotStarted;
			ActiveTutorials.RemoveAt(i);
			NotifyTutorialStopped(TutorialName);
			UE_LOG(LogTemp, Warning, TEXT("Tutorial stopped: %s"), *TutorialName);
			return true;
		}
	}

	return false;
}

bool UGSTutorialComponent::PauseTutorial(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find and pause tutorial
	for (FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			Tutorial.TutorialState = EGSTutorialState::InProgress; // This would be paused state
			NotifyTutorialPaused(TutorialName);
			UE_LOG(LogTemp, Warning, TEXT("Tutorial paused: %s"), *TutorialName);
			return true;
		}
	}

	return false;
}

bool UGSTutorialComponent::ResumeTutorial(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find and resume tutorial
	for (FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			Tutorial.TutorialState = EGSTutorialState::InProgress;
			NotifyTutorialResumed(TutorialName);
			UE_LOG(LogTemp, Warning, TEXT("Tutorial resumed: %s"), *TutorialName);
			return true;
		}
	}

	return false;
}

bool UGSTutorialComponent::SkipTutorial(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find tutorial data
	FGSTutorialData TutorialData = GetTutorialData(TutorialName);
	if (TutorialData.TutorialName.IsEmpty())
	{
		return false;
	}

	// Check if tutorial can be skipped
	if (!TutorialData.bCanSkip)
	{
		return false;
	}

	// Find and skip tutorial
	for (int32 i = 0; i < ActiveTutorials.Num(); i++)
	{
		if (ActiveTutorials[i].TutorialName == TutorialName)
		{
			ActiveTutorials[i].TutorialState = EGSTutorialState::Skipped;
			ActiveTutorials.RemoveAt(i);
			NotifyTutorialSkipped(TutorialName);
			UE_LOG(LogTemp, Warning, TEXT("Tutorial skipped: %s"), *TutorialName);
			return true;
		}
	}

	return false;
}

bool UGSTutorialComponent::CompleteTutorial(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find and complete tutorial
	for (int32 i = 0; i < ActiveTutorials.Num(); i++)
	{
		if (ActiveTutorials[i].TutorialName == TutorialName)
		{
			ActiveTutorials[i].TutorialState = EGSTutorialState::Completed;
			ActiveTutorials.RemoveAt(i);
			NotifyTutorialCompleted(TutorialName);
			UE_LOG(LogTemp, Warning, TEXT("Tutorial completed: %s"), *TutorialName);
			return true;
		}
	}

	return false;
}

bool UGSTutorialComponent::FailTutorial(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find and fail tutorial
	for (int32 i = 0; i < ActiveTutorials.Num(); i++)
	{
		if (ActiveTutorials[i].TutorialName == TutorialName)
		{
			ActiveTutorials[i].TutorialState = EGSTutorialState::Failed;
			ActiveTutorials.RemoveAt(i);
			NotifyTutorialFailed(TutorialName);
			UE_LOG(LogTemp, Warning, TEXT("Tutorial failed: %s"), *TutorialName);
			return true;
		}
	}

	return false;
}

bool UGSTutorialComponent::NextStep(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find tutorial
	for (FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			if (Tutorial.CurrentStepIndex < Tutorial.TutorialSteps.Num() - 1)
			{
				Tutorial.CurrentStepIndex++;
				ExecuteTutorialStep(TutorialName, Tutorial.CurrentStepIndex);
				NotifyTutorialStepChanged(TutorialName, Tutorial.CurrentStepIndex);
				UE_LOG(LogTemp, Warning, TEXT("Tutorial step changed: %s to step %d"), *TutorialName, Tutorial.CurrentStepIndex);
				return true;
			}
		}
	}

	return false;
}

bool UGSTutorialComponent::PreviousStep(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find tutorial
	for (FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			if (Tutorial.CurrentStepIndex > 0)
			{
				Tutorial.CurrentStepIndex--;
				ExecuteTutorialStep(TutorialName, Tutorial.CurrentStepIndex);
				NotifyTutorialStepChanged(TutorialName, Tutorial.CurrentStepIndex);
				UE_LOG(LogTemp, Warning, TEXT("Tutorial step changed: %s to step %d"), *TutorialName, Tutorial.CurrentStepIndex);
				return true;
			}
		}
	}

	return false;
}

bool UGSTutorialComponent::GoToStep(const FString& TutorialName, int32 StepIndex)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find tutorial
	for (FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			if (StepIndex >= 0 && StepIndex < Tutorial.TutorialSteps.Num())
			{
				Tutorial.CurrentStepIndex = StepIndex;
				ExecuteTutorialStep(TutorialName, Tutorial.CurrentStepIndex);
				NotifyTutorialStepChanged(TutorialName, Tutorial.CurrentStepIndex);
				UE_LOG(LogTemp, Warning, TEXT("Tutorial step changed: %s to step %d"), *TutorialName, Tutorial.CurrentStepIndex);
				return true;
			}
		}
	}

	return false;
}

bool UGSTutorialComponent::CompleteCurrentStep(const FString& TutorialName)
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find tutorial
	for (FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			CompleteTutorialStep(TutorialName, Tutorial.CurrentStepIndex);
			return true;
		}
	}

	return false;
}

bool UGSTutorialComponent::IsTutorialActive(const FString& TutorialName) const
{
	for (const FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			return Tutorial.TutorialState == EGSTutorialState::InProgress;
		}
	}
	return false;
}

bool UGSTutorialComponent::IsTutorialCompleted(const FString& TutorialName) const
{
	for (const FGSTutorialData& Tutorial : AvailableTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			return Tutorial.TutorialState == EGSTutorialState::Completed;
		}
	}
	return false;
}

bool UGSTutorialComponent::CanStartTutorial(const FString& TutorialName) const
{
	if (!bEnableTutorialSystem)
	{
		return false;
	}

	// Find tutorial data
	FGSTutorialData TutorialData = GetTutorialData(TutorialName);
	if (TutorialData.TutorialName.IsEmpty())
	{
		return false;
	}

	// Check if tutorial is already active
	if (IsTutorialActive(TutorialName))
	{
		return false;
	}

	// Check if tutorial is already completed
	if (IsTutorialCompleted(TutorialName))
	{
		return false;
	}

	// Check limits
	if (ActiveTutorials.Num() >= MaxActiveTutorials)
	{
		return false;
	}

	return true;
}

EGSTutorialState UGSTutorialComponent::GetTutorialState(const FString& TutorialName) const
{
	for (const FGSTutorialData& Tutorial : AvailableTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			return Tutorial.TutorialState;
		}
	}
	return EGSTutorialState::NotStarted;
}

int32 UGSTutorialComponent::GetCurrentStepIndex(const FString& TutorialName) const
{
	for (const FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			return Tutorial.CurrentStepIndex;
		}
	}
	return 0;
}

FGSTutorialStep UGSTutorialComponent::GetCurrentStep(const FString& TutorialName) const
{
	for (const FGSTutorialData& Tutorial : ActiveTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			if (Tutorial.CurrentStepIndex >= 0 && Tutorial.CurrentStepIndex < Tutorial.TutorialSteps.Num())
			{
				return Tutorial.TutorialSteps[Tutorial.CurrentStepIndex];
			}
		}
	}
	return FGSTutorialStep();
}

FGSTutorialProgress UGSTutorialComponent::GetTutorialProgress(const FString& TutorialName) const
{
	for (const FGSTutorialProgress& Progress : TutorialProgress)
	{
		if (Progress.TutorialName == TutorialName)
		{
			return Progress;
		}
	}
	return FGSTutorialProgress();
}

void UGSTutorialComponent::AddTutorial(const FGSTutorialData& NewTutorial)
{
	// Check if tutorial already exists
	for (int32 i = 0; i < AvailableTutorials.Num(); i++)
	{
		if (AvailableTutorials[i].TutorialName == NewTutorial.TutorialName)
		{
			AvailableTutorials[i] = NewTutorial;
			return;
		}
	}

	// Add new tutorial
	AvailableTutorials.Add(NewTutorial);
}

void UGSTutorialComponent::RemoveTutorial(const FString& TutorialName)
{
	AvailableTutorials.RemoveAll([TutorialName](const FGSTutorialData& Tutorial) {
		return Tutorial.TutorialName == TutorialName;
	});
}

FGSTutorialData UGSTutorialComponent::GetTutorialData(const FString& TutorialName) const
{
	for (const FGSTutorialData& Tutorial : AvailableTutorials)
	{
		if (Tutorial.TutorialName == TutorialName)
		{
			return Tutorial;
		}
	}
	return FGSTutorialData();
}

void UGSTutorialComponent::SetTutorialEnabled(bool bEnabled)
{
	bEnableTutorialSystem = bEnabled;
	if (!bEnabled)
	{
		// Stop all active tutorials
		for (const FGSTutorialData& Tutorial : ActiveTutorials)
		{
			StopTutorial(Tutorial.TutorialName);
		}
	}
}

void UGSTutorialComponent::SetAutoTutorialsEnabled(bool bEnabled)
{
	bEnableAutoTutorials = bEnabled;
}

void UGSTutorialComponent::SetTutorialHintsEnabled(bool bEnabled)
{
	bEnableTutorialHints = bEnabled;
}

void UGSTutorialComponent::SetTutorialUIEnabled(bool bEnabled)
{
	bEnableTutorialUI = bEnabled;
}

void UGSTutorialComponent::ExecuteTutorialStep(const FString& TutorialName, int32 StepIndex)
{
	// Execute tutorial step logic
	// This would typically show UI, play sounds, etc.
	UE_LOG(LogTemp, Warning, TEXT("Executing tutorial step: %s step %d"), *TutorialName, StepIndex);
}

void UGSTutorialComponent::CompleteTutorialStep(const FString& TutorialName, int32 StepIndex)
{
	// Complete tutorial step logic
	// This would typically hide UI, play completion sounds, etc.
	UE_LOG(LogTemp, Warning, TEXT("Completing tutorial step: %s step %d"), *TutorialName, StepIndex);
}

bool UGSTutorialComponent::ValidateTutorial(const FGSTutorialData& TutorialData) const
{
	// Check if tutorial is valid
	if (TutorialData.TutorialName.IsEmpty())
	{
		return false;
	}

	// Check if tutorial has steps
	if (TutorialData.TutorialSteps.Num() == 0)
	{
		return false;
	}

	// Check if tutorial duration is valid
	if (TutorialData.TutorialDuration <= 0.0f)
	{
		return false;
	}

	// Check if tutorial steps are valid
	for (const FGSTutorialStep& Step : TutorialData.TutorialSteps)
	{
		if (Step.StepName.IsEmpty())
		{
			return false;
		}
	}

	return true;
}

bool UGSTutorialComponent::CheckTutorialRequirements(const FGSTutorialData& TutorialData) const
{
	// Check required tags
	if (!TutorialData.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

void UGSTutorialComponent::NotifyTutorialStarted(const FString& TutorialName)
{
	OnTutorialStarted.Broadcast(TutorialName);
}

void UGSTutorialComponent::NotifyTutorialStopped(const FString& TutorialName)
{
	OnTutorialStopped.Broadcast(TutorialName);
}

void UGSTutorialComponent::NotifyTutorialPaused(const FString& TutorialName)
{
	OnTutorialPaused.Broadcast(TutorialName);
}

void UGSTutorialComponent::NotifyTutorialResumed(const FString& TutorialName)
{
	OnTutorialResumed.Broadcast(TutorialName);
}

void UGSTutorialComponent::NotifyTutorialSkipped(const FString& TutorialName)
{
	OnTutorialSkipped.Broadcast(TutorialName);
}

void UGSTutorialComponent::NotifyTutorialCompleted(const FString& TutorialName)
{
	OnTutorialCompleted.Broadcast(TutorialName);
}

void UGSTutorialComponent::NotifyTutorialFailed(const FString& TutorialName)
{
	OnTutorialFailed.Broadcast(TutorialName);
}

void UGSTutorialComponent::NotifyTutorialStepChanged(const FString& TutorialName, int32 NewStepIndex)
{
	OnTutorialStepChanged.Broadcast(TutorialName, NewStepIndex);
}

void UGSTutorialComponent::NotifyTutorialProgressChanged(const FString& TutorialName, float NewProgress)
{
	OnTutorialProgressChanged.Broadcast(TutorialName, NewProgress);
}
