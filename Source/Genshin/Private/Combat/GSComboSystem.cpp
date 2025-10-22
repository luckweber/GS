// Fill out your copyright notice in the Description page of Project Settings.

#include "Combat/GSComboSystem.h"
#include "GameplayTagsModule.h"
#include "Combat/GSCombatComponent.h"
#include "Engine/World.h"

AGSComboSystem::AGSComboSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	ComboState = EGSComboState::Idle;
	CurrentComboCount = 0;
	CurrentStepIndex = 0;
	ComboTimer = 0.0f;
	StepTimer = 0.0f;
	ComboDamageMultiplier = 1.0f;
	DefaultComboWindow = 2.0f;
	DefaultComboResetTime = 5.0f;
	DefaultMaxComboCount = 10;
	DefaultComboDamageBonus = 0.1f;
	bEnableComboSystem = true;
	bEnableComboTiming = true;
	bEnableComboDamage = true;
	bEnableComboVisuals = true;
}

void AGSComboSystem::BeginPlay()
{
	Super::BeginPlay();
	InitializeComboSystem();
}

void AGSComboSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bEnableComboSystem)
	{
		UpdateComboTimer(DeltaTime);
		UpdateStepTimer(DeltaTime);
		CheckComboTimeout();
		CheckStepTimeout();
	}
}

void AGSComboSystem::InitializeComboSystem()
{
	// Initialize default combo data
	FGSComboData DefaultCombo;
	DefaultCombo.ComboName = TEXT("DefaultCombo");
	DefaultCombo.ComboDescription = TEXT("Default combo chain");
	DefaultCombo.ComboType = EGSComboType::Normal;
	DefaultCombo.ComboWindow = DefaultComboWindow;
	DefaultCombo.ComboResetTime = DefaultComboResetTime;
	DefaultCombo.MaxComboCount = DefaultMaxComboCount;
	DefaultCombo.ComboDamageBonus = DefaultComboDamageBonus;
	DefaultCombo.bCanExtendCombo = true;
	DefaultCombo.bCanResetCombo = true;
	ComboData.Add(DefaultCombo);

	UE_LOG(LogTemp, Warning, TEXT("Combo system initialized"));
}

void AGSComboSystem::UpdateComboTimer(float DeltaTime)
{
	if (ComboState == EGSComboState::Active)
	{
		ComboTimer += DeltaTime;
	}
}

void AGSComboSystem::UpdateStepTimer(float DeltaTime)
{
	if (ComboState == EGSComboState::Executing)
	{
		StepTimer += DeltaTime;
	}
}

void AGSComboSystem::CheckComboTimeout()
{
	if (ComboState == EGSComboState::Active && ComboTimer >= CurrentCombo.ComboWindow)
	{
		ResetCombo();
	}
}

void AGSComboSystem::CheckStepTimeout()
{
	if (ComboState == EGSComboState::Executing && StepTimer >= CurrentStep.TimingWindow)
	{
		// Step timeout - can still continue combo if within window
		if (ComboTimer < CurrentCombo.ComboWindow)
		{
			// Continue to next step or reset
			CurrentStepIndex++;
			if (CurrentStepIndex >= CurrentChain.ComboSteps.Num())
			{
				// Combo completed
				OnComboCompleted.Broadcast(CurrentCombo.ComboName);
				ResetCombo();
			}
		}
		else
		{
			ResetCombo();
		}
	}
}

void AGSComboSystem::CalculateComboDamageMultiplier()
{
	if (bEnableComboDamage)
	{
		ComboDamageMultiplier = 1.0f + (CurrentComboCount * CurrentCombo.ComboDamageBonus);
	}
}

bool AGSComboSystem::StartCombo(const FString& ComboName)
{
	if (!bEnableComboSystem)
	{
		return false;
	}

	// Check if combo is valid
	if (!IsComboValid(ComboName))
	{
		return false;
	}

	// Check if can start combo
	if (!CanStartCombo(ComboName))
	{
		return false;
	}

	// Get combo data
	CurrentCombo = GetComboData(ComboName);
	
	// Start first chain
	if (CurrentCombo.ComboChains.Num() > 0)
	{
		CurrentChain = CurrentCombo.ComboChains[0];
		CurrentStepIndex = 0;
		CurrentStep = CurrentChain.ComboSteps[0];
	}

	// Set combo state
	ComboState = EGSComboState::Active;
	CurrentComboCount = 1;
	ComboTimer = 0.0f;
	StepTimer = 0.0f;
	CalculateComboDamageMultiplier();

	// Broadcast combo started
	OnComboStarted.Broadcast(ComboName);

	UE_LOG(LogTemp, Warning, TEXT("Combo started: %s"), *ComboName);
	return true;
}

bool AGSComboSystem::ExecuteComboStep(const FGameplayTag& InputTag)
{
	if (!bEnableComboSystem || ComboState != EGSComboState::Active)
	{
		return false;
	}

	// Check if can execute step
	if (!CanExecuteComboStep(InputTag))
	{
		return false;
	}

	// Validate current step
	if (!ValidateComboStep(CurrentStep))
	{
		return false;
	}

	// Execute step
	ComboState = EGSComboState::Executing;
	StepTimer = 0.0f;

	// Broadcast step executed
	OnComboStepExecuted.Broadcast(CurrentCombo.ComboName, CurrentStepIndex);

	// Move to next step
	CurrentStepIndex++;
	if (CurrentStepIndex >= CurrentChain.ComboSteps.Num())
	{
		// Combo completed
		OnComboCompleted.Broadcast(CurrentCombo.ComboName);
		ResetCombo();
	}
	else
	{
		// Continue to next step
		CurrentStep = CurrentChain.ComboSteps[CurrentStepIndex];
		ComboState = EGSComboState::Active;
	}

	UE_LOG(LogTemp, Warning, TEXT("Combo step executed: %s"), *InputTag.ToString());
	return true;
}

bool AGSComboSystem::CanExecuteComboStep(const FGameplayTag& InputTag) const
{
	if (!bEnableComboSystem || ComboState != EGSComboState::Active)
	{
		return false;
	}

	// Check if input tag matches current step
	if (CurrentStep.InputTag != InputTag)
	{
		return false;
	}

	// Check timing window
	if (bEnableComboTiming && StepTimer > CurrentStep.TimingWindow)
	{
		return false;
	}

	// Check required tags
	if (!CurrentStep.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

void AGSComboSystem::ResetCombo()
{
	ComboState = EGSComboState::Idle;
	CurrentComboCount = 0;
	CurrentStepIndex = 0;
	ComboTimer = 0.0f;
	StepTimer = 0.0f;
	ComboDamageMultiplier = 1.0f;

	// Broadcast combo reset
	OnComboReset.Broadcast(CurrentCombo.ComboName);

	UE_LOG(LogTemp, Warning, TEXT("Combo reset"));
}

void AGSComboSystem::CancelCombo()
{
	ComboState = EGSComboState::Idle;
	CurrentComboCount = 0;
	CurrentStepIndex = 0;
	ComboTimer = 0.0f;
	StepTimer = 0.0f;
	ComboDamageMultiplier = 1.0f;

	// Broadcast combo cancelled
	OnComboCancelled.Broadcast(CurrentCombo.ComboName);

	UE_LOG(LogTemp, Warning, TEXT("Combo cancelled"));
}

void AGSComboSystem::ExtendCombo()
{
	if (ComboState == EGSComboState::Active && CurrentCombo.bCanExtendCombo)
	{
		CurrentComboCount++;
		CalculateComboDamageMultiplier();

		// Broadcast combo extended
		OnComboExtended.Broadcast(CurrentCombo.ComboName, CurrentComboCount);

		UE_LOG(LogTemp, Warning, TEXT("Combo extended to %d"), CurrentComboCount);
	}
}

bool AGSComboSystem::IsComboActive() const
{
	return ComboState == EGSComboState::Active;
}

bool AGSComboSystem::IsComboCharging() const
{
	return ComboState == EGSComboState::Charging;
}

bool AGSComboSystem::IsComboExecuting() const
{
	return ComboState == EGSComboState::Executing;
}

bool AGSComboSystem::IsComboInCooldown() const
{
	return ComboState == EGSComboState::Cooldown;
}

FGSComboData AGSComboSystem::GetComboData(const FString& ComboName) const
{
	for (const FGSComboData& Combo : ComboData)
	{
		if (Combo.ComboName == ComboName)
		{
			return Combo;
		}
	}
	return FGSComboData();
}

void AGSComboSystem::AddComboData(const FGSComboData& NewComboData)
{
	// Check if combo already exists
	for (int32 i = 0; i < ComboData.Num(); i++)
	{
		if (ComboData[i].ComboName == NewComboData.ComboName)
		{
			ComboData[i] = NewComboData;
			return;
		}
	}

	// Add new combo
	ComboData.Add(NewComboData);
}

void AGSComboSystem::RemoveComboData(const FString& ComboName)
{
	ComboData.RemoveAll([ComboName](const FGSComboData& Combo) {
		return Combo.ComboName == ComboName;
	});
}

void AGSComboSystem::UpdateComboData(const FString& ComboName, const FGSComboData& NewComboData)
{
	for (int32 i = 0; i < ComboData.Num(); i++)
	{
		if (ComboData[i].ComboName == ComboName)
		{
			ComboData[i] = NewComboData;
			return;
		}
	}
}

bool AGSComboSystem::IsComboValid(const FString& ComboName) const
{
	return !GetComboData(ComboName).ComboName.IsEmpty();
}

bool AGSComboSystem::CanStartCombo(const FString& ComboName) const
{
	// Check if combo is valid
	if (!IsComboValid(ComboName))
	{
		return false;
	}

	// Check if combo system is enabled
	if (!bEnableComboSystem)
	{
		return false;
	}

	// Check if not already in combo
	if (ComboState != EGSComboState::Idle)
	{
		return false;
	}

	// Check required tags
	FGSComboData Combo = GetComboData(ComboName);
	if (!Combo.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

bool AGSComboSystem::CanExecuteStep(const FGameplayTag& InputTag) const
{
	return CanExecuteComboStep(InputTag);
}

bool AGSComboSystem::ValidateComboStep(const FGSComboStep& Step) const
{
	// Check if step is valid
	if (Step.StepName.IsEmpty())
	{
		return false;
	}

	// Check if input tag is valid
	if (Step.InputTag.IsValid())
	{
		// This would typically validate the input tag
		// For now, assume always true
	}

	// Check if ability tag is valid
	if (Step.AbilityTag.IsValid())
	{
		// This would typically validate the ability tag
		// For now, assume always true
	}

	return true;
}

bool AGSComboSystem::ValidateComboChain(const FGSComboSystemChain& Chain) const
{
	// Check if chain is valid
	if (Chain.ChainName.IsEmpty())
	{
		return false;
	}

	// Check if chain has steps
	if (Chain.ComboSteps.Num() == 0)
	{
		return false;
	}

	// Validate each step
	for (const FGSComboStep& Step : Chain.ComboSteps)
	{
		if (!ValidateComboStep(Step))
		{
			return false;
		}
	}

	return true;
}

bool AGSComboSystem::ValidateComboData(const FGSComboData& Combo) const
{
	// Check if combo is valid
	if (Combo.ComboName.IsEmpty())
	{
		return false;
	}

	// Check if combo has chains
	if (Combo.ComboChains.Num() == 0)
	{
		return false;
	}

	// Validate each chain
	for (const FGSComboSystemChain& Chain : Combo.ComboChains)
	{
		if (!ValidateComboChain(Chain))
		{
			return false;
		}
	}

	return true;
}
