// Fill out your copyright notice in the Description page of Project Settings.

#include "Input/GSInputConfig.h"
#include "GameplayTags/GSGameplayTags.h"
#include "GameplayTagsModule.h"

UGSInputConfig::UGSInputConfig()
{
	InputBufferTime = 0.1f;
	HoldThreshold = 0.2f;
	ReleaseThreshold = 0.1f;
	CancelThreshold = 0.1f;
	bEnableInputBuffering = true;
	bEnableInputCombo = true;
	bEnableInputHold = true;
	bEnableInputRelease = true;

	// Initialize default input actions
	MoveAction = nullptr;
	LookAction = nullptr;
	JumpAction = nullptr;
	SprintAction = nullptr;
	AttackAction = nullptr;
	ElementalSkillAction = nullptr;
	ElementalBurstAction = nullptr;
	ChargedAttackAction = nullptr;
	PlungingAttackAction = nullptr;

	// Initialize default input mappings
	DefaultMappingContext = nullptr;
	CombatMappingContext = nullptr;
	UIMappingContext = nullptr;
}

FGSInputAction UGSInputConfig::GetInputAction(const FString& ActionName) const
{
	for (const FGSInputAction& InputAction : InputActions)
	{
		if (InputAction.ActionName == ActionName)
		{
			return InputAction;
		}
	}
	return FGSInputAction();
}

FGSInputAction UGSInputConfig::GetInputActionByTag(const FGameplayTag& InputTag) const
{
	for (const FGSInputAction& InputAction : InputActions)
	{
		if (InputAction.InputTag == InputTag)
		{
			return InputAction;
		}
	}
	return FGSInputAction();
}

FGSInputAction UGSInputConfig::GetInputActionByAbilityTag(const FGameplayTag& AbilityTag) const
{
	for (const FGSInputAction& InputAction : InputActions)
	{
		if (InputAction.AbilityTag == AbilityTag)
		{
			return InputAction;
		}
	}
	return FGSInputAction();
}

FGSInputMapping UGSInputConfig::GetInputMapping(const FString& MappingName) const
{
	for (const FGSInputMapping& InputMapping : InputMappings)
	{
		if (InputMapping.MappingName == MappingName)
		{
			return InputMapping;
		}
	}
	return FGSInputMapping();
}

TArray<FGSInputAction> UGSInputConfig::GetInputActionsByTag(const FGameplayTag& InputTag) const
{
	TArray<FGSInputAction> FoundActions;
	for (const FGSInputAction& InputAction : InputActions)
	{
		if (InputAction.InputTag == InputTag)
		{
			FoundActions.Add(InputAction);
		}
	}
	return FoundActions;
}

TArray<FGSInputAction> UGSInputConfig::GetInputActionsByAbilityTag(const FGameplayTag& AbilityTag) const
{
	TArray<FGSInputAction> FoundActions;
	for (const FGSInputAction& InputAction : InputActions)
	{
		if (InputAction.AbilityTag == AbilityTag)
		{
			FoundActions.Add(InputAction);
		}
	}
	return FoundActions;
}

bool UGSInputConfig::IsInputActionValid(const FString& ActionName) const
{
	return !GetInputAction(ActionName).ActionName.IsEmpty();
}

bool UGSInputConfig::IsInputMappingValid(const FString& MappingName) const
{
	return !GetInputMapping(MappingName).MappingName.IsEmpty();
}

void UGSInputConfig::AddInputAction(const FGSInputAction& InputAction)
{
	// Check if action already exists
	for (int32 i = 0; i < InputActions.Num(); i++)
	{
		if (InputActions[i].ActionName == InputAction.ActionName)
		{
			InputActions[i] = InputAction;
			return;
		}
	}

	// Add new action
	InputActions.Add(InputAction);
}

void UGSInputConfig::RemoveInputAction(const FString& ActionName)
{
	InputActions.RemoveAll([ActionName](const FGSInputAction& InputAction) {
		return InputAction.ActionName == ActionName;
	});
}

void UGSInputConfig::AddInputMapping(const FGSInputMapping& InputMapping)
{
	// Check if mapping already exists
	for (int32 i = 0; i < InputMappings.Num(); i++)
	{
		if (InputMappings[i].MappingName == InputMapping.MappingName)
		{
			InputMappings[i] = InputMapping;
			return;
		}
	}

	// Add new mapping
	InputMappings.Add(InputMapping);
}

void UGSInputConfig::RemoveInputMapping(const FString& MappingName)
{
	InputMappings.RemoveAll([MappingName](const FGSInputMapping& InputMapping) {
		return InputMapping.MappingName == MappingName;
	});
}

void UGSInputConfig::UpdateInputAction(const FString& ActionName, const FGSInputAction& NewInputAction)
{
	for (int32 i = 0; i < InputActions.Num(); i++)
	{
		if (InputActions[i].ActionName == ActionName)
		{
			InputActions[i] = NewInputAction;
			return;
		}
	}
}

void UGSInputConfig::UpdateInputMapping(const FString& MappingName, const FGSInputMapping& NewInputMapping)
{
	for (int32 i = 0; i < InputMappings.Num(); i++)
	{
		if (InputMappings[i].MappingName == MappingName)
		{
			InputMappings[i] = NewInputMapping;
			return;
		}
	}
}

UGSInputConfig* UGSInputConfig::Get()
{
	// This would typically be retrieved from a manager or singleton
	// For now, return a static instance
	static UGSInputConfig* Instance = nullptr;
	if (!Instance)
	{
		Instance = NewObject<UGSInputConfig>();
		InitializeDefaultConfig();
	}
	return Instance;
}

void UGSInputConfig::InitializeDefaultConfig()
{
	UGSInputConfig* Config = Get();
	if (!Config)
	{
		return;
	}

	// Initialize default input actions
	FGSInputAction MoveAction;
	MoveAction.ActionName = TEXT("Move");
	MoveAction.ActionDescription = TEXT("Move character");
	MoveAction.InputTag = UGSGameplayTags::Get().InputMove;
	MoveAction.AbilityTag = FGameplayTag::EmptyTag;
	MoveAction.bCanHold = true;
	MoveAction.bCanRelease = true;
	MoveAction.bCanCancel = true;
	MoveAction.HoldTime = 0.0f;
	MoveAction.ReleaseTime = 0.0f;
	MoveAction.CancelTime = 0.0f;
	Config->InputActions.Add(MoveAction);

	FGSInputAction LookAction;
	LookAction.ActionName = TEXT("Look");
	LookAction.ActionDescription = TEXT("Look around");
	LookAction.InputTag = UGSGameplayTags::Get().InputLook;
	LookAction.AbilityTag = FGameplayTag::EmptyTag;
	LookAction.bCanHold = true;
	LookAction.bCanRelease = true;
	LookAction.bCanCancel = true;
	LookAction.HoldTime = 0.0f;
	LookAction.ReleaseTime = 0.0f;
	LookAction.CancelTime = 0.0f;
	Config->InputActions.Add(LookAction);

	FGSInputAction JumpAction;
	JumpAction.ActionName = TEXT("Jump");
	JumpAction.ActionDescription = TEXT("Jump");
	JumpAction.InputTag = UGSGameplayTags::Get().InputJump;
	JumpAction.AbilityTag = FGameplayTag::EmptyTag;
	JumpAction.bCanHold = false;
	JumpAction.bCanRelease = false;
	JumpAction.bCanCancel = false;
	JumpAction.HoldTime = 0.0f;
	JumpAction.ReleaseTime = 0.0f;
	JumpAction.CancelTime = 0.0f;
	Config->InputActions.Add(JumpAction);

	FGSInputAction SprintAction;
	SprintAction.ActionName = TEXT("Sprint");
	SprintAction.ActionDescription = TEXT("Sprint");
	SprintAction.InputTag = UGSGameplayTags::Get().InputSprint;
	SprintAction.AbilityTag = FGameplayTag::EmptyTag;
	SprintAction.bCanHold = true;
	SprintAction.bCanRelease = true;
	SprintAction.bCanCancel = true;
	SprintAction.HoldTime = 0.0f;
	SprintAction.ReleaseTime = 0.0f;
	SprintAction.CancelTime = 0.0f;
	Config->InputActions.Add(SprintAction);

	FGSInputAction AttackAction;
	AttackAction.ActionName = TEXT("Attack");
	AttackAction.ActionDescription = TEXT("Normal attack");
	AttackAction.InputTag = UGSGameplayTags::Get().InputAttack;
	AttackAction.AbilityTag = UGSGameplayTags::Get().AbilityNormalAttack;
	AttackAction.bCanHold = false;
	AttackAction.bCanRelease = false;
	AttackAction.bCanCancel = true;
	AttackAction.HoldTime = 0.0f;
	AttackAction.ReleaseTime = 0.0f;
	AttackAction.CancelTime = 0.1f;
	Config->InputActions.Add(AttackAction);

	FGSInputAction ElementalSkillAction;
	ElementalSkillAction.ActionName = TEXT("ElementalSkill");
	ElementalSkillAction.ActionDescription = TEXT("Elemental skill");
	ElementalSkillAction.InputTag = UGSGameplayTags::Get().InputElementalSkill;
	ElementalSkillAction.AbilityTag = UGSGameplayTags::Get().AbilityElementalSkill;
	ElementalSkillAction.bCanHold = false;
	ElementalSkillAction.bCanRelease = false;
	ElementalSkillAction.bCanCancel = true;
	ElementalSkillAction.HoldTime = 0.0f;
	ElementalSkillAction.ReleaseTime = 0.0f;
	ElementalSkillAction.CancelTime = 0.1f;
	Config->InputActions.Add(ElementalSkillAction);

	FGSInputAction ElementalBurstAction;
	ElementalBurstAction.ActionName = TEXT("ElementalBurst");
	ElementalBurstAction.ActionDescription = TEXT("Elemental burst");
	ElementalBurstAction.InputTag = UGSGameplayTags::Get().InputElementalBurst;
	ElementalBurstAction.AbilityTag = UGSGameplayTags::Get().AbilityElementalBurst;
	ElementalBurstAction.bCanHold = false;
	ElementalBurstAction.bCanRelease = false;
	ElementalBurstAction.bCanCancel = true;
	ElementalBurstAction.HoldTime = 0.0f;
	ElementalBurstAction.ReleaseTime = 0.0f;
	ElementalBurstAction.CancelTime = 0.1f;
	Config->InputActions.Add(ElementalBurstAction);

	// Initialize default input mappings
	FGSInputMapping DefaultMapping;
	DefaultMapping.MappingName = TEXT("Default");
	DefaultMapping.MappingDescription = TEXT("Default input mapping");
	DefaultMapping.InputMappingContext = Config->DefaultMappingContext;
	DefaultMapping.Priority = 0;
	DefaultMapping.bIsActive = true;
	Config->InputMappings.Add(DefaultMapping);

	FGSInputMapping CombatMapping;
	CombatMapping.MappingName = TEXT("Combat");
	CombatMapping.MappingDescription = TEXT("Combat input mapping");
	CombatMapping.InputMappingContext = Config->CombatMappingContext;
	CombatMapping.Priority = 1;
	CombatMapping.bIsActive = true;
	Config->InputMappings.Add(CombatMapping);

	FGSInputMapping UIMapping;
	UIMapping.MappingName = TEXT("UI");
	UIMapping.MappingDescription = TEXT("UI input mapping");
	UIMapping.InputMappingContext = Config->UIMappingContext;
	UIMapping.Priority = 2;
	UIMapping.bIsActive = true;
	Config->InputMappings.Add(UIMapping);
}
