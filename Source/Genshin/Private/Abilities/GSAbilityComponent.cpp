// Fill out your copyright notice in the Description page of Project Settings.

#include "Abilities/GSAbilityComponent.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

UGSAbilityComponent::UGSAbilityComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	bIsUsingAbility = false;
	GlobalCooldownTimer = 0.0f;
	CurrentMana = 100.0f;
	MaxMana = 100.0f;
	CurrentStamina = 100.0f;
	MaxStamina = 100.0f;
	bEnableAbilitySystem = true;
	bEnableCooldowns = true;
	bEnableManaSystem = true;
	bEnableStaminaSystem = true;
	bEnableGlobalCooldown = true;
	GlobalCooldown = 1.0f;
	ManaRegenRate = 5.0f;
	StaminaRegenRate = 10.0f;
}

void UGSAbilityComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeAbilitySystem();
}

void UGSAbilityComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableAbilitySystem)
	{
		UpdateAbilities(DeltaTime);
		UpdateCooldowns(DeltaTime);
		UpdateResources(DeltaTime);
	}
}

void UGSAbilityComponent::InitializeAbilitySystem()
{
	// Initialize default abilities
	FGSAbilityData BasicAttack;
	BasicAttack.AbilityName = TEXT("BasicAttack");
	BasicAttack.AbilityDescription = TEXT("Basic melee attack");
	BasicAttack.AbilityType = EGSAbilityType::Instant;
	BasicAttack.AbilityTag = FGameplayTag::RequestGameplayTag(TEXT("Ability.BasicAttack"));
	BasicAttack.ElementTag = FGameplayTag::EmptyTag;
	BasicAttack.Cooldown = 1.0f;
	BasicAttack.Duration = 0.0f;
	BasicAttack.ManaCost = 0.0f;
	BasicAttack.StaminaCost = 5.0f;
	BasicAttack.Range = 200.0f;
	BasicAttack.Damage = 50.0f;
	BasicAttack.bCanInterrupt = true;
	BasicAttack.bRequiresTarget = true;
	BasicAttack.bRequiresLineOfSight = true;
	BasicAttack.bCanMoveWhileActive = false;
	BasicAttack.bCanUseWhileMoving = true;
	AvailableAbilities.Add(BasicAttack);

	FGSAbilityData Fireball;
	Fireball.AbilityName = TEXT("Fireball");
	Fireball.AbilityDescription = TEXT("Fire magic attack");
	Fireball.AbilityType = EGSAbilityType::Instant;
	Fireball.AbilityTag = FGameplayTag::RequestGameplayTag(TEXT("Ability.Fireball"));
	Fireball.ElementTag = FGameplayTag::RequestGameplayTag(TEXT("Element.Pyro"));
	Fireball.Cooldown = 3.0f;
	Fireball.Duration = 0.0f;
	Fireball.ManaCost = 20.0f;
	Fireball.StaminaCost = 0.0f;
	Fireball.Range = 400.0f;
	Fireball.Damage = 75.0f;
	Fireball.bCanInterrupt = true;
	Fireball.bRequiresTarget = true;
	Fireball.bRequiresLineOfSight = true;
	Fireball.bCanMoveWhileActive = false;
	Fireball.bCanUseWhileMoving = false;
	AvailableAbilities.Add(Fireball);

	FGSAbilityData Shield;
	Shield.AbilityName = TEXT("Shield");
	Shield.AbilityDescription = TEXT("Protective barrier");
	Shield.AbilityType = EGSAbilityType::Duration;
	Shield.AbilityTag = FGameplayTag::RequestGameplayTag(TEXT("Ability.Shield"));
	Shield.ElementTag = FGameplayTag::RequestGameplayTag(TEXT("Element.Geo"));
	Shield.Cooldown = 10.0f;
	Shield.Duration = 15.0f;
	Shield.ManaCost = 30.0f;
	Shield.StaminaCost = 0.0f;
	Shield.Range = 0.0f;
	Shield.Damage = 0.0f;
	Shield.bCanInterrupt = true;
	Shield.bRequiresTarget = false;
	Shield.bRequiresLineOfSight = false;
	Shield.bCanMoveWhileActive = true;
	Shield.bCanUseWhileMoving = true;
	AvailableAbilities.Add(Shield);

	// Initialize active abilities
	for (const FGSAbilityData& AbilityData : AvailableAbilities)
	{
		FGSActiveAbility ActiveAbility;
		ActiveAbility.AbilityData = AbilityData;
		ActiveAbility.AbilityState = EGSAbilityState::Idle;
		ActiveAbility.RemainingCooldown = 0.0f;
		ActiveAbility.RemainingDuration = 0.0f;
		ActiveAbility.bIsActive = false;
		ActiveAbility.bIsOnCooldown = false;
		ActiveAbility.bIsDisabled = false;
		ActiveAbilities.Add(ActiveAbility);
	}

	UE_LOG(LogTemp, Warning, TEXT("Ability component initialized"));
}

void UGSAbilityComponent::UpdateAbilities(float DeltaTime)
{
	// Update active abilities
	for (FGSActiveAbility& Ability : ActiveAbilities)
	{
		if (Ability.bIsActive)
		{
			// Update duration
			if (Ability.AbilityData.AbilityType == EGSAbilityType::Duration)
			{
				Ability.RemainingDuration -= DeltaTime;
				if (Ability.RemainingDuration <= 0.0f)
				{
					// Ability duration ended
					DeactivateAbility(Ability.AbilityData.AbilityName);
				}
			}
		}
	}
}

void UGSAbilityComponent::UpdateCooldowns(float DeltaTime)
{
	// Update global cooldown
	if (GlobalCooldownTimer > 0.0f)
	{
		GlobalCooldownTimer -= DeltaTime;
		if (GlobalCooldownTimer <= 0.0f)
		{
			GlobalCooldownTimer = 0.0f;
		}
	}

	// Update ability cooldowns
	for (FGSActiveAbility& Ability : ActiveAbilities)
	{
		if (Ability.bIsOnCooldown)
		{
			Ability.RemainingCooldown -= DeltaTime;
			if (Ability.RemainingCooldown <= 0.0f)
			{
				// Cooldown ended
				EndAbilityCooldown(Ability.AbilityData.AbilityName);
			}
		}
	}
}

void UGSAbilityComponent::UpdateResources(float DeltaTime)
{
	// Update mana regeneration
	if (bEnableManaSystem && CurrentMana < MaxMana)
	{
		CurrentMana = FMath::Min(MaxMana, CurrentMana + (ManaRegenRate * DeltaTime));
		OnManaChanged.Broadcast(CurrentMana, MaxMana);
	}

	// Update stamina regeneration
	if (bEnableStaminaSystem && CurrentStamina < MaxStamina)
	{
		CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + (StaminaRegenRate * DeltaTime));
		OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
	}
}

bool UGSAbilityComponent::ActivateAbility(const FString& AbilityName)
{
	if (!bEnableAbilitySystem)
	{
		return false;
	}

	// Find ability
	FGSAbilityData AbilityData = GetAbilityData(AbilityName);
	if (AbilityData.AbilityName.IsEmpty())
	{
		return false;
	}

	// Check if can activate
	if (!CanActivateAbility(AbilityName))
	{
		return false;
	}

	// Find active ability
	for (FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			// Activate ability
			ActiveAbility.bIsActive = true;
			ActiveAbility.AbilityState = EGSAbilityState::Active;
			ActiveAbility.RemainingDuration = AbilityData.Duration;
			ActiveAbility.LastUsedTime = FDateTime::Now();

			// Set current ability
			CurrentAbility = ActiveAbility;
			bIsUsingAbility = true;

			// Consume resources
			if (bEnableManaSystem && AbilityData.ManaCost > 0.0f)
			{
				ConsumeMana(AbilityData.ManaCost);
			}

			if (bEnableStaminaSystem && AbilityData.StaminaCost > 0.0f)
			{
				ConsumeStamina(AbilityData.StaminaCost);
			}

			// Execute ability
			ExecuteAbility(AbilityData);

			// Start cooldown
			if (bEnableCooldowns && AbilityData.Cooldown > 0.0f)
			{
				StartAbilityCooldown(AbilityName, AbilityData.Cooldown);
			}

			// Set global cooldown
			if (bEnableGlobalCooldown && GlobalCooldown > 0.0f)
			{
				GlobalCooldownTimer = GlobalCooldown;
			}

			// Broadcast ability activated
			OnAbilityActivated.Broadcast(AbilityName);

			UE_LOG(LogTemp, Warning, TEXT("Ability activated: %s"), *AbilityName);
			return true;
		}
	}

	return false;
}

bool UGSAbilityComponent::ActivateAbilityByTag(const FGameplayTag& AbilityTag)
{
	// Find ability by tag
	for (const FGSAbilityData& AbilityData : AvailableAbilities)
	{
		if (AbilityData.AbilityTag == AbilityTag)
		{
			return ActivateAbility(AbilityData.AbilityName);
		}
	}
	return false;
}

bool UGSAbilityComponent::DeactivateAbility(const FString& AbilityName)
{
	if (!bEnableAbilitySystem)
	{
		return false;
	}

	// Find active ability
	for (FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			// Check if ability can be deactivated
			if (ActiveAbility.AbilityData.AbilityType == EGSAbilityType::Toggle)
			{
				// Deactivate ability
				ActiveAbility.bIsActive = false;
				ActiveAbility.AbilityState = EGSAbilityState::Idle;
				ActiveAbility.RemainingDuration = 0.0f;

				// Reset current ability if it's the one being deactivated
				if (CurrentAbility.AbilityData.AbilityName == AbilityName)
				{
					ResetAbilityState();
				}

				// Broadcast ability deactivated
				OnAbilityDeactivated.Broadcast(AbilityName);

				UE_LOG(LogTemp, Warning, TEXT("Ability deactivated: %s"), *AbilityName);
				return true;
			}
		}
	}

	return false;
}

bool UGSAbilityComponent::DeactivateAbilityByTag(const FGameplayTag& AbilityTag)
{
	// Find ability by tag
	for (const FGSAbilityData& AbilityData : AvailableAbilities)
	{
		if (AbilityData.AbilityTag == AbilityTag)
		{
			return DeactivateAbility(AbilityData.AbilityName);
		}
	}
	return false;
}

bool UGSAbilityComponent::ToggleAbility(const FString& AbilityName)
{
	// Find active ability
	for (FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			if (ActiveAbility.bIsActive)
			{
				return DeactivateAbility(AbilityName);
			}
			else
			{
				return ActivateAbility(AbilityName);
			}
		}
	}

	return false;
}

bool UGSAbilityComponent::CanActivateAbility(const FString& AbilityName) const
{
	if (!bEnableAbilitySystem)
	{
		return false;
	}

	// Find ability
	FGSAbilityData AbilityData = GetAbilityData(AbilityName);
	if (AbilityData.AbilityName.IsEmpty())
	{
		return false;
	}

	// Find active ability
	for (const FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			// Check if ability is disabled
			if (ActiveAbility.bIsDisabled)
			{
				return false;
			}

			// Check if ability is on cooldown
			if (ActiveAbility.bIsOnCooldown)
			{
				return false;
			}

			// Check if already active (for toggle abilities)
			if (ActiveAbility.bIsActive && AbilityData.AbilityType != EGSAbilityType::Toggle)
			{
				return false;
			}

			// Check global cooldown
			if (bEnableGlobalCooldown && GlobalCooldownTimer > 0.0f)
			{
				return false;
			}

			// Check requirements
			if (!CheckAbilityRequirements(AbilityData))
			{
				return false;
			}

			return true;
		}
	}

	return false;
}

bool UGSAbilityComponent::CanActivateAbilityByTag(const FGameplayTag& AbilityTag) const
{
	// Find ability by tag
	for (const FGSAbilityData& AbilityData : AvailableAbilities)
	{
		if (AbilityData.AbilityTag == AbilityTag)
		{
			return CanActivateAbility(AbilityData.AbilityName);
		}
	}
	return false;
}

bool UGSAbilityComponent::IsAbilityActive(const FString& AbilityName) const
{
	for (const FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			return ActiveAbility.bIsActive;
		}
	}
	return false;
}

bool UGSAbilityComponent::IsAbilityOnCooldown(const FString& AbilityName) const
{
	for (const FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			return ActiveAbility.bIsOnCooldown;
		}
	}
	return false;
}

bool UGSAbilityComponent::IsAbilityDisabled(const FString& AbilityName) const
{
	for (const FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			return ActiveAbility.bIsDisabled;
		}
	}
	return false;
}

float UGSAbilityComponent::GetAbilityCooldown(const FString& AbilityName) const
{
	FGSAbilityData AbilityData = GetAbilityData(AbilityName);
	return AbilityData.Cooldown;
}

float UGSAbilityComponent::GetAbilityRemainingCooldown(const FString& AbilityName) const
{
	for (const FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			return ActiveAbility.RemainingCooldown;
		}
	}
	return 0.0f;
}

FGSActiveAbility UGSAbilityComponent::GetActiveAbility(const FString& AbilityName) const
{
	for (const FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			return ActiveAbility;
		}
	}
	return FGSActiveAbility();
}

void UGSAbilityComponent::AddAbility(const FGSAbilityData& NewAbility)
{
	// Check if ability already exists
	for (int32 i = 0; i < AvailableAbilities.Num(); i++)
	{
		if (AvailableAbilities[i].AbilityName == NewAbility.AbilityName)
		{
			AvailableAbilities[i] = NewAbility;
			return;
		}
	}

	// Add new ability
	AvailableAbilities.Add(NewAbility);

	// Add to active abilities
	FGSActiveAbility ActiveAbility;
	ActiveAbility.AbilityData = NewAbility;
	ActiveAbility.AbilityState = EGSAbilityState::Idle;
	ActiveAbility.RemainingCooldown = 0.0f;
	ActiveAbility.RemainingDuration = 0.0f;
	ActiveAbility.bIsActive = false;
	ActiveAbility.bIsOnCooldown = false;
	ActiveAbility.bIsDisabled = false;
	ActiveAbilities.Add(ActiveAbility);
}

void UGSAbilityComponent::RemoveAbility(const FString& AbilityName)
{
	// Remove from available abilities
	AvailableAbilities.RemoveAll([AbilityName](const FGSAbilityData& Ability) {
		return Ability.AbilityName == AbilityName;
	});

	// Remove from active abilities
	ActiveAbilities.RemoveAll([AbilityName](const FGSActiveAbility& Ability) {
		return Ability.AbilityData.AbilityName == AbilityName;
	});
}

FGSAbilityData UGSAbilityComponent::GetAbilityData(const FString& AbilityName) const
{
	for (const FGSAbilityData& AbilityData : AvailableAbilities)
	{
		if (AbilityData.AbilityName == AbilityName)
		{
			return AbilityData;
		}
	}
	return FGSAbilityData();
}

void UGSAbilityComponent::ConsumeMana(float Amount)
{
	if (bEnableManaSystem)
	{
		CurrentMana = FMath::Max(0.0f, CurrentMana - Amount);
		OnManaChanged.Broadcast(CurrentMana, MaxMana);
	}
}

void UGSAbilityComponent::ConsumeStamina(float Amount)
{
	if (bEnableStaminaSystem)
	{
		CurrentStamina = FMath::Max(0.0f, CurrentStamina - Amount);
		OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
	}
}

void UGSAbilityComponent::RestoreMana(float Amount)
{
	if (bEnableManaSystem)
	{
		CurrentMana = FMath::Min(MaxMana, CurrentMana + Amount);
		OnManaChanged.Broadcast(CurrentMana, MaxMana);
	}
}

void UGSAbilityComponent::RestoreStamina(float Amount)
{
	if (bEnableStaminaSystem)
	{
		CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + Amount);
		OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
	}
}

float UGSAbilityComponent::GetManaPercentage() const
{
	return MaxMana > 0.0f ? CurrentMana / MaxMana : 0.0f;
}

float UGSAbilityComponent::GetStaminaPercentage() const
{
	return MaxStamina > 0.0f ? CurrentStamina / MaxStamina : 0.0f;
}

void UGSAbilityComponent::ExecuteAbility(const FGSAbilityData& AbilityData)
{
	// Execute ability logic based on type
	switch (AbilityData.AbilityType)
	{
	case EGSAbilityType::Instant:
		// Instant ability - execute immediately
		UE_LOG(LogTemp, Warning, TEXT("Executed instant ability: %s"), *AbilityData.AbilityName);
		break;
	case EGSAbilityType::Duration:
		// Duration ability - execute and maintain for duration
		UE_LOG(LogTemp, Warning, TEXT("Executed duration ability: %s"), *AbilityData.AbilityName);
		break;
	case EGSAbilityType::Channeled:
		// Channeled ability - execute continuously
		UE_LOG(LogTemp, Warning, TEXT("Executed channeled ability: %s"), *AbilityData.AbilityName);
		break;
	case EGSAbilityType::Toggle:
		// Toggle ability - execute and maintain until toggled off
		UE_LOG(LogTemp, Warning, TEXT("Executed toggle ability: %s"), *AbilityData.AbilityName);
		break;
	case EGSAbilityType::Passive:
		// Passive ability - execute automatically
		UE_LOG(LogTemp, Warning, TEXT("Executed passive ability: %s"), *AbilityData.AbilityName);
		break;
	default:
		break;
	}
}

void UGSAbilityComponent::StartAbilityCooldown(const FString& AbilityName, float Cooldown)
{
	// Find active ability
	for (FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			ActiveAbility.bIsOnCooldown = true;
			ActiveAbility.RemainingCooldown = Cooldown;
			ActiveAbility.CooldownEndTime = FDateTime::Now() + FTimespan::FromSeconds(Cooldown);
			OnAbilityCooldownStarted.Broadcast(AbilityName);
			break;
		}
	}
}

void UGSAbilityComponent::EndAbilityCooldown(const FString& AbilityName)
{
	// Find active ability
	for (FGSActiveAbility& ActiveAbility : ActiveAbilities)
	{
		if (ActiveAbility.AbilityData.AbilityName == AbilityName)
		{
			ActiveAbility.bIsOnCooldown = false;
			ActiveAbility.RemainingCooldown = 0.0f;
			OnAbilityCooldownEnded.Broadcast(AbilityName);
			break;
		}
	}
}

bool UGSAbilityComponent::ValidateAbility(const FGSAbilityData& AbilityData) const
{
	// Check if ability is valid
	if (AbilityData.AbilityName.IsEmpty())
	{
		return false;
	}

	// Check if ability tag is valid
	if (AbilityData.AbilityTag.IsValid())
	{
		// This would typically validate the ability tag
		// For now, assume always true
	}

	// Check if cooldown is valid
	if (AbilityData.Cooldown < 0.0f)
	{
		return false;
	}

	// Check if duration is valid
	if (AbilityData.Duration < 0.0f)
	{
		return false;
	}

	// Check if mana cost is valid
	if (AbilityData.ManaCost < 0.0f)
	{
		return false;
	}

	// Check if stamina cost is valid
	if (AbilityData.StaminaCost < 0.0f)
	{
		return false;
	}

	return true;
}

bool UGSAbilityComponent::CheckAbilityRequirements(const FGSAbilityData& AbilityData) const
{
	// Check required tags
	if (!AbilityData.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	// Check mana cost
	if (bEnableManaSystem && AbilityData.ManaCost > 0.0f)
	{
		if (CurrentMana < AbilityData.ManaCost)
		{
			return false;
		}
	}

	// Check stamina cost
	if (bEnableStaminaSystem && AbilityData.StaminaCost > 0.0f)
	{
		if (CurrentStamina < AbilityData.StaminaCost)
		{
			return false;
		}
	}

	return true;
}

void UGSAbilityComponent::ResetAbilityState()
{
	CurrentAbility = FGSActiveAbility();
	bIsUsingAbility = false;
}
