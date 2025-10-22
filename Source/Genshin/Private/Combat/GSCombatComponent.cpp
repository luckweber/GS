// Fill out your copyright notice in the Description page of Project Settings.

#include "Combat/GSCombatComponent.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

UGSCombatComponent::UGSCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	CombatState = EGSCombatState::Idle;
	CombatType = EGSCombatType::Melee;
	bIsAbilityActive = false;
	AbilityTimer = 0.0f;
	CooldownTimer = 0.0f;
	GlobalCooldownTimer = 0.0f;
	CurrentTarget = nullptr;
	DetectionRange = 500.0f;
	AttackRange = 200.0f;
	bEnableCombat = true;
	bEnableAbilities = true;
	bEnableCooldowns = true;
	bEnableManaSystem = true;
	GlobalCooldown = 1.0f;

	// Initialize combat stats
	CombatStats.BaseDamage = 50.0f;
	CombatStats.AttackSpeed = 1.0f;
	CombatStats.CriticalChance = 0.05f;
	CombatStats.CriticalMultiplier = 1.5f;
	CombatStats.ElementalMastery = 0.0f;
	CombatStats.ElementalRecharge = 1.0f;
	CombatStats.PhysicalResistance = 0.0f;
	CombatStats.ElementalResistance = 0.0f;

	// Initialize parry and dodge systems
	ParryData.ParryWindow = 0.3f;
	ParryData.ParryCooldown = 1.0f;
	ParryData.CounterDamageMultiplier = 2.0f;
	ParryData.bCanParry = true;
	ParryData.ParryTimer = 0.0f;
	ParryData.ParryCooldownTimer = 0.0f;

	DodgeData.DodgeDistance = 500.0f;
	DodgeData.DodgeDuration = 0.5f;
	DodgeData.DodgeCooldown = 2.0f;
	DodgeData.bCanDodge = true;
	DodgeData.DodgeTimer = 0.0f;
	DodgeData.DodgeCooldownTimer = 0.0f;
	DodgeData.DodgeDirection = FVector::ZeroVector;
	DodgeData.DodgeSpeed = 1000.0f;
	DodgeData.bDodgeInvincibility = true;
	DodgeData.bDodgeCanInterrupt = true;

	bIsParrying = false;
	bIsDodging = false;
	bIsDodgeMoving = false;
	ParryTarget = nullptr;
	DodgeStartLocation = FVector::ZeroVector;
	DodgeTargetLocation = FVector::ZeroVector;

	// Initialize combo system
	ComboCount = 0;
	ComboMultiplier = 1.0f;
	ActiveCombo.bIsActive = false;
	ActiveCombo.CurrentStep = 0;
	ActiveCombo.TimeRemaining = 0.0f;

	// Initialize cooldown system
	GlobalCooldownReduction = 0.0f;
	AbilityCooldownReduction = 0.0f;
	UltimateCooldownReduction = 0.0f;
	bGlobalCooldownActive = false;
	GlobalCooldownTimeRemaining = 0.0f;

	// Initialize resource system
	MaxMana = 100.0f;
	CurrentMana = 100.0f;
	MaxStamina = 100.0f;
	CurrentStamina = 100.0f;
	MaxEnergy = 100.0f;
	CurrentEnergy = 100.0f;
	ManaRegenRate = 10.0f;
	StaminaRegenRate = 15.0f;
	EnergyRegenRate = 5.0f;
	bManaRegenActive = true;
	bStaminaRegenActive = true;
	bEnergyRegenActive = true;
}

void UGSCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeCombatSystem();
}

void UGSCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableCombat)
	{
		UpdateCombatTimers(DeltaTime);
		UpdateTargetSystem();
		CheckAbilityCooldowns();
		UpdateParrySystem(DeltaTime);
		UpdateDodgeSystem(DeltaTime);
		UpdateComboSystem(DeltaTime);
		UpdateCooldownSystem(DeltaTime);
		UpdateResourceSystem(DeltaTime);
	}
}

void UGSCombatComponent::InitializeCombatSystem()
{
	// Initialize default abilities
	FGSCombatAbility BasicAttack;
	BasicAttack.AbilityName = TEXT("BasicAttack");
	BasicAttack.AbilityDescription = TEXT("Basic melee attack");
	BasicAttack.AbilityTag = FGameplayTag::RequestGameplayTag(TEXT("Ability.BasicAttack"));
	BasicAttack.ElementTag = FGameplayTag::EmptyTag;
	BasicAttack.Damage = 50.0f;
	BasicAttack.Cooldown = 1.0f;
	BasicAttack.ManaCost = 0.0f;
	BasicAttack.Range = 200.0f;
	BasicAttack.Duration = 0.0f;
	BasicAttack.bCanInterrupt = true;
	BasicAttack.bRequiresTarget = true;
	BasicAttack.bIsChanneled = false;
	AvailableAbilities.Add(BasicAttack);

	FGSCombatAbility Fireball;
	Fireball.AbilityName = TEXT("Fireball");
	Fireball.AbilityDescription = TEXT("Fire magic attack");
	Fireball.AbilityTag = FGameplayTag::RequestGameplayTag(TEXT("Ability.Fireball"));
	Fireball.ElementTag = FGameplayTag::RequestGameplayTag(TEXT("Element.Pyro"));
	Fireball.Damage = 75.0f;
	Fireball.Cooldown = 3.0f;
	Fireball.ManaCost = 20.0f;
	Fireball.Range = 400.0f;
	Fireball.Duration = 0.0f;
	Fireball.bCanInterrupt = true;
	Fireball.bRequiresTarget = true;
	Fireball.bIsChanneled = false;
	AvailableAbilities.Add(Fireball);

	UE_LOG(LogTemp, Warning, TEXT("Combat component initialized"));
}

void UGSCombatComponent::UpdateCombatTimers(float DeltaTime)
{
	// Update ability timer
	if (bIsAbilityActive)
	{
		AbilityTimer += DeltaTime;
		if (AbilityTimer >= CurrentAbility.Duration)
		{
			// Ability completed
			OnAttackCompleted.Broadcast(CurrentAbility.AbilityName);
			ResetCombatState();
		}
	}

	// Update cooldown timer
	if (CooldownTimer > 0.0f)
	{
		CooldownTimer -= DeltaTime;
		if (CooldownTimer <= 0.0f)
		{
			CooldownTimer = 0.0f;
		}
	}

	// Update global cooldown timer
	if (GlobalCooldownTimer > 0.0f)
	{
		GlobalCooldownTimer -= DeltaTime;
		if (GlobalCooldownTimer <= 0.0f)
		{
			GlobalCooldownTimer = 0.0f;
		}
	}
}

void UGSCombatComponent::UpdateTargetSystem()
{
	// Find nearby enemies
	FindNearbyEnemies();

	// Auto-target nearest enemy if no current target
	if (!CurrentTarget && NearbyEnemies.Num() > 0)
	{
		AActor* NearestEnemy = FindNearestEnemy();
		if (NearestEnemy)
		{
			SetTarget(NearestEnemy);
		}
	}
}

void UGSCombatComponent::CheckAbilityCooldowns()
{
	// Check if abilities are off cooldown
	for (FGSCombatAbility& Ability : AvailableAbilities)
	{
		// This would typically check individual ability cooldowns
		// For now, we use global cooldown
	}
}

bool UGSCombatComponent::StartAttack(const FString& AbilityName)
{
	if (!bEnableCombat || !bEnableAbilities)
	{
		return false;
	}

	// Find ability
	FGSCombatAbility Ability = GetAbility(AbilityName);
	if (Ability.AbilityName.IsEmpty())
	{
		return false;
	}

	// Check if can attack
	if (!CanAttack(AbilityName))
	{
		return false;
	}

	// Start attack
	CurrentAbility = Ability;
	bIsAbilityActive = true;
	AbilityTimer = 0.0f;
	SetCombatState(EGSCombatState::Attacking);

	// Execute ability
	ExecuteAbility(Ability);

	// Set cooldowns
	CooldownTimer = Ability.Cooldown;
	GlobalCooldownTimer = GlobalCooldown;

	// Broadcast attack started
	OnAttackStarted.Broadcast(AbilityName);

	UE_LOG(LogTemp, Warning, TEXT("Attack started: %s"), *AbilityName);
	return true;
}

bool UGSCombatComponent::StartAttackByTag(const FGameplayTag& AbilityTag)
{
	// Find ability by tag
	for (const FGSCombatAbility& Ability : AvailableAbilities)
	{
		if (Ability.AbilityTag == AbilityTag)
		{
			return StartAttack(Ability.AbilityName);
		}
	}
	return false;
}

void UGSCombatComponent::StopAttack()
{
	if (bIsAbilityActive)
	{
		// Check if ability can be interrupted
		if (CurrentAbility.bCanInterrupt)
		{
			OnAttackInterrupted.Broadcast(CurrentAbility.AbilityName);
			ResetCombatState();
		}
	}
}

void UGSCombatComponent::InterruptAttack()
{
	if (bIsAbilityActive)
	{
		OnAttackInterrupted.Broadcast(CurrentAbility.AbilityName);
		ResetCombatState();
	}
}

bool UGSCombatComponent::CanAttack(const FString& AbilityName) const
{
	if (!bEnableCombat || !bEnableAbilities)
	{
		return false;
	}

	// Find ability
	FGSCombatAbility Ability = GetAbility(AbilityName);
	if (Ability.AbilityName.IsEmpty())
	{
		return false;
	}

	// Check if already attacking
	if (bIsAbilityActive)
	{
		return false;
	}

	// Check global cooldown
	if (GlobalCooldownTimer > 0.0f)
	{
		return false;
	}

	// Check ability cooldown
	if (IsAbilityOnCooldown(AbilityName))
	{
		return false;
	}

	// Check combat state
	if (CombatState != EGSCombatState::Idle)
	{
		return false;
	}

	// Check requirements
	if (!CheckAbilityRequirements(Ability))
	{
		return false;
	}

	return true;
}

bool UGSCombatComponent::CanAttackByTag(const FGameplayTag& AbilityTag) const
{
	// Find ability by tag
	for (const FGSCombatAbility& Ability : AvailableAbilities)
	{
		if (Ability.AbilityTag == AbilityTag)
		{
			return CanAttack(Ability.AbilityName);
		}
	}
	return false;
}

void UGSCombatComponent::SetTarget(AActor* NewTarget)
{
	if (CurrentTarget != NewTarget)
	{
		CurrentTarget = NewTarget;
		OnTargetChanged.Broadcast(NewTarget);
		UE_LOG(LogTemp, Warning, TEXT("Target changed to: %s"), NewTarget ? *NewTarget->GetName() : TEXT("None"));
	}
}

void UGSCombatComponent::ClearTarget()
{
	SetTarget(nullptr);
}

void UGSCombatComponent::FindNearbyEnemies()
{
	NearbyEnemies.Empty();

	if (!GetOwner())
	{
		return;
	}

	// Find all actors in range
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AActor::StaticClass(), FoundActors);

	FVector OwnerLocation = GetOwner()->GetActorLocation();
	for (AActor* Actor : FoundActors)
	{
		if (Actor && Actor != GetOwner())
		{
			float Distance = FVector::Dist(OwnerLocation, Actor->GetActorLocation());
			if (Distance <= DetectionRange)
			{
				// Check if actor is an enemy
				// This would typically check for enemy tags or team affiliation
				// For now, add all actors in range
				NearbyEnemies.Add(Actor);
			}
		}
	}
}

AActor* UGSCombatComponent::FindNearestEnemy() const
{
	if (NearbyEnemies.Num() == 0)
	{
		return nullptr;
	}

	AActor* NearestEnemy = nullptr;
	float NearestDistance = FLT_MAX;

	FVector OwnerLocation = GetOwner()->GetActorLocation();
	for (AActor* Enemy : NearbyEnemies)
	{
		if (Enemy)
		{
			float Distance = FVector::Dist(OwnerLocation, Enemy->GetActorLocation());
			if (Distance < NearestDistance)
			{
				NearestDistance = Distance;
				NearestEnemy = Enemy;
			}
		}
	}

	return NearestEnemy;
}

void UGSCombatComponent::AddAbility(const FGSCombatAbility& NewAbility)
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
}

void UGSCombatComponent::RemoveAbility(const FString& AbilityName)
{
	AvailableAbilities.RemoveAll([AbilityName](const FGSCombatAbility& Ability) {
		return Ability.AbilityName == AbilityName;
	});
}

FGSCombatAbility UGSCombatComponent::GetAbility(const FString& AbilityName) const
{
	for (const FGSCombatAbility& Ability : AvailableAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			return Ability;
		}
	}
	return FGSCombatAbility();
}

bool UGSCombatComponent::HasAbility(const FString& AbilityName) const
{
	return !GetAbility(AbilityName).AbilityName.IsEmpty();
}

bool UGSCombatComponent::IsAbilityOnCooldown(const FString& AbilityName) const
{
	// For now, use global cooldown
	return GlobalCooldownTimer > 0.0f;
}

bool UGSCombatComponent::IsAttacking() const
{
	return CombatState == EGSCombatState::Attacking;
}

bool UGSCombatComponent::IsCasting() const
{
	return CombatState == EGSCombatState::Casting;
}

bool UGSCombatComponent::IsChanneling() const
{
	return CombatState == EGSCombatState::Channeling;
}

bool UGSCombatComponent::IsStunned() const
{
	return CombatState == EGSCombatState::Stunned;
}

bool UGSCombatComponent::IsDead() const
{
	return CombatState == EGSCombatState::Dead;
}

void UGSCombatComponent::SetCombatState(EGSCombatState NewState)
{
	if (CombatState != NewState)
	{
		CombatState = NewState;
		OnCombatStateChanged.Broadcast(NewState);
		UE_LOG(LogTemp, Warning, TEXT("Combat state changed to: %d"), (int32)NewState);
	}
}

void UGSCombatComponent::SetCombatType(EGSCombatType NewType)
{
	CombatType = NewType;
}

void UGSCombatComponent::SetCombatStats(const FGSCombatStats& NewStats)
{
	CombatStats = NewStats;
}

float UGSCombatComponent::CalculateDamage(const FGSCombatAbility& Ability, AActor* Target) const
{
	float BaseDamage = Ability.Damage;
	float FinalDamage = BaseDamage;

	// Apply critical hit
	if (IsCriticalHit())
	{
		FinalDamage *= GetCriticalMultiplier();
	}

	// Apply elemental mastery bonus
	if (Ability.ElementTag.IsValid())
	{
		FinalDamage *= (1.0f + (CombatStats.ElementalMastery / 100.0f));
	}

	// Apply attack speed bonus
	FinalDamage *= CombatStats.AttackSpeed;

	return FinalDamage;
}

bool UGSCombatComponent::IsCriticalHit() const
{
	return FMath::RandRange(0.0f, 1.0f) < CombatStats.CriticalChance;
}

float UGSCombatComponent::GetCriticalMultiplier() const
{
	return CombatStats.CriticalMultiplier;
}

void UGSCombatComponent::ExecuteAbility(const FGSCombatAbility& Ability)
{
	// Validate ability
	if (!ValidateAbility(Ability))
	{
		return;
	}

	// Check requirements
	if (!CheckAbilityRequirements(Ability))
	{
		return;
	}

	// Execute ability logic
	if (Ability.bRequiresTarget && CurrentTarget)
	{
		// Calculate damage
		float Damage = CalculateDamage(Ability, CurrentTarget);
		
		// Apply damage
		ApplyDamage(CurrentTarget, Damage);
	}
	else if (!Ability.bRequiresTarget)
	{
		// Area of effect ability
		for (AActor* Enemy : NearbyEnemies)
		{
			if (Enemy)
			{
				float Distance = FVector::Dist(GetOwner()->GetActorLocation(), Enemy->GetActorLocation());
				if (Distance <= Ability.Range)
				{
					float Damage = CalculateDamage(Ability, Enemy);
					ApplyDamage(Enemy, Damage);
				}
			}
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Executed ability: %s"), *Ability.AbilityName);
}

void UGSCombatComponent::ApplyDamage(AActor* Target, float Damage)
{
	if (Target)
	{
		// This would typically apply damage through the target's health component
		// For now, just log the damage
		UE_LOG(LogTemp, Warning, TEXT("Applied %f damage to %s"), Damage, *Target->GetName());
		
		// Broadcast damage dealt
		OnDamageDealt.Broadcast(Target, Damage);
	}
}

bool UGSCombatComponent::ValidateAbility(const FGSCombatAbility& Ability) const
{
	// Check if ability is valid
	if (Ability.AbilityName.IsEmpty())
	{
		return false;
	}

	// Check if ability tag is valid
	if (Ability.AbilityTag.IsValid())
	{
		// This would typically validate the ability tag
		// For now, assume always true
	}

	// Check if damage is valid
	if (Ability.Damage < 0.0f)
	{
		return false;
	}

	// Check if cooldown is valid
	if (Ability.Cooldown < 0.0f)
	{
		return false;
	}

	// Check if mana cost is valid
	if (Ability.ManaCost < 0.0f)
	{
		return false;
	}

	return true;
}

bool UGSCombatComponent::CheckAbilityRequirements(const FGSCombatAbility& Ability) const
{
	// Check required tags
	if (!Ability.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	// Check mana cost
	if (bEnableManaSystem && Ability.ManaCost > 0.0f)
	{
		// This would typically check current mana
		// For now, assume always true
	}

	return true;
}

void UGSCombatComponent::ResetCombatState()
{
	bIsAbilityActive = false;
	AbilityTimer = 0.0f;
	SetCombatState(EGSCombatState::Idle);
}

// Parry and Dodge implementations
bool UGSCombatComponent::TryParry(AActor* Target)
{
	if (!CanParry() || !Target)
	{
		return false;
	}

	// Set parry state
	bIsParrying = true;
	ParryTarget = Target;
	ParryData.ParryTimer = ParryData.ParryWindow;
	SetCombatState(EGSCombatState::Parrying);

	// Broadcast parry started event
	OnParryStarted.Broadcast(Target);

	UE_LOG(LogTemp, Warning, TEXT("Parry started against: %s"), *Target->GetName());
	return true;
}

bool UGSCombatComponent::TryDodge(FVector Direction)
{
	if (!CanDodge())
	{
		return false;
	}

	// Set dodge state
	bIsDodging = true;
	DodgeData.DodgeDirection = Direction.GetSafeNormal();
	DodgeData.DodgeTimer = DodgeData.DodgeDuration;
	SetCombatState(EGSCombatState::Dodging);

	// Start dodge movement
	StartDodgeMovement(Direction);

	// Broadcast dodge started event
	OnDodgeStarted.Broadcast(Direction);

	UE_LOG(LogTemp, Warning, TEXT("Dodge started in direction: %s"), *Direction.ToString());
	return true;
}

bool UGSCombatComponent::TryCounterAttack(AActor* Target)
{
	if (!bIsParrying || !Target || !ParryTarget)
	{
		return false;
	}

	// Calculate counter attack damage
	float CounterDamage = CombatStats.BaseDamage * ParryData.CounterDamageMultiplier;
	
	// Apply damage to target
	ApplyDamage(Target, CounterDamage);

	// Complete parry
	CompleteParry();

	// Broadcast counter attack event
	OnCounterAttack.Broadcast(Target);

	UE_LOG(LogTemp, Warning, TEXT("Counter attack executed against: %s for %f damage"), *Target->GetName(), CounterDamage);
	return true;
}

void UGSCombatComponent::StopParry()
{
	if (bIsParrying)
	{
		FailParry();
	}
}

void UGSCombatComponent::StopDodge()
{
	if (bIsDodging)
	{
		FailDodge();
	}
}

bool UGSCombatComponent::CanParry() const
{
	return ParryData.bCanParry && ParryData.ParryCooldownTimer <= 0.0f && !bIsParrying && !bIsDodging;
}

bool UGSCombatComponent::CanDodge() const
{
	return DodgeData.bCanDodge && DodgeData.DodgeCooldownTimer <= 0.0f && !bIsDodging && !bIsParrying;
}

void UGSCombatComponent::SetParryData(const FGSParryData& NewParryData)
{
	ParryData = NewParryData;
}

void UGSCombatComponent::SetDodgeData(const FGSDodgeData& NewDodgeData)
{
	DodgeData = NewDodgeData;
}

void UGSCombatComponent::UpdateParrySystem(float DeltaTime)
{
	// Update parry cooldown
	if (ParryData.ParryCooldownTimer > 0.0f)
	{
		ParryData.ParryCooldownTimer -= DeltaTime;
	}

	// Update parry window
	if (bIsParrying)
	{
		ProcessParryWindow(DeltaTime);
	}
}

void UGSCombatComponent::UpdateDodgeSystem(float DeltaTime)
{
	// Update dodge cooldown
	if (DodgeData.DodgeCooldownTimer > 0.0f)
	{
		DodgeData.DodgeCooldownTimer -= DeltaTime;
	}

	// Update dodge movement
	if (bIsDodging)
	{
		ProcessDodgeMovement(DeltaTime);
	}
}

void UGSCombatComponent::ProcessParryWindow(float DeltaTime)
{
	ParryData.ParryTimer -= DeltaTime;

	if (ParryData.ParryTimer <= 0.0f)
	{
		// Parry window expired
		FailParry();
	}
}

void UGSCombatComponent::ProcessDodgeMovement(float DeltaTime)
{
	DodgeData.DodgeTimer -= DeltaTime;

	// Update dodge movement if active
	if (bIsDodgeMoving)
	{
		UpdateDodgeMovement(DeltaTime);
	}

	if (DodgeData.DodgeTimer <= 0.0f)
	{
		// Dodge completed
		CompleteDodge();
	}
}

void UGSCombatComponent::CompleteParry()
{
	bIsParrying = false;
	ParryData.ParryCooldownTimer = ParryData.ParryCooldown;
	SetCombatState(EGSCombatState::Idle);

	// Broadcast parry completed event
	OnParryCompleted.Broadcast(ParryTarget);

	ParryTarget = nullptr;
	UE_LOG(LogTemp, Warning, TEXT("Parry completed"));
}

void UGSCombatComponent::CompleteDodge()
{
	bIsDodging = false;
	bIsDodgeMoving = false;
	DodgeData.DodgeCooldownTimer = DodgeData.DodgeCooldown;
	SetCombatState(EGSCombatState::Idle);

	// Stop dodge movement
	StopDodgeMovement();

	// Broadcast dodge completed event
	OnDodgeCompleted.Broadcast(DodgeData.DodgeDirection);

	UE_LOG(LogTemp, Warning, TEXT("Dodge completed"));
}

void UGSCombatComponent::FailParry()
{
	bIsParrying = false;
	ParryData.ParryCooldownTimer = ParryData.ParryCooldown;
	SetCombatState(EGSCombatState::Idle);

	// Broadcast parry failed event
	OnParryFailed.Broadcast(ParryTarget);

	ParryTarget = nullptr;
	UE_LOG(LogTemp, Warning, TEXT("Parry failed"));
}

void UGSCombatComponent::FailDodge()
{
	bIsDodging = false;
	DodgeData.DodgeCooldownTimer = DodgeData.DodgeCooldown;
	SetCombatState(EGSCombatState::Idle);

	UE_LOG(LogTemp, Warning, TEXT("Dodge failed"));
}

bool UGSCombatComponent::IsInParryWindow() const
{
	return bIsParrying && ParryData.ParryTimer > 0.0f;
}

bool UGSCombatComponent::IsInDodgeWindow() const
{
	return bIsDodging && DodgeData.DodgeTimer > 0.0f;
}

// Dodge movement implementations
void UGSCombatComponent::SetDodgeSpeed(float NewSpeed)
{
	DodgeData.DodgeSpeed = NewSpeed;
}

void UGSCombatComponent::SetDodgeInvincibility(bool bInvincible)
{
	DodgeData.bDodgeInvincibility = bInvincible;
}

void UGSCombatComponent::SetDodgeCanInterrupt(bool bCanInterrupt)
{
	DodgeData.bDodgeCanInterrupt = bCanInterrupt;
}

float UGSCombatComponent::GetDodgeProgress() const
{
	if (!bIsDodging || DodgeData.DodgeDuration <= 0.0f)
	{
		return 0.0f;
	}
	
	return 1.0f - (DodgeData.DodgeTimer / DodgeData.DodgeDuration);
}

void UGSCombatComponent::StartDodgeMovement(FVector Direction)
{
	if (!CanStartDodge())
	{
		return;
	}

	// Get owner actor
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	// Calculate dodge target
	CalculateDodgeTarget(Direction);

	// Set movement state
	bIsDodgeMoving = true;
	DodgeStartLocation = Owner->GetActorLocation();

	UE_LOG(LogTemp, Warning, TEXT("Dodge movement started from %s to %s"), 
		*DodgeStartLocation.ToString(), *DodgeTargetLocation.ToString());
}

void UGSCombatComponent::UpdateDodgeMovement(float DeltaTime)
{
	if (!bIsDodgeMoving)
	{
		return;
	}

	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	// Calculate current position
	FVector CurrentLocation = Owner->GetActorLocation();
	FVector Direction = (DodgeTargetLocation - CurrentLocation).GetSafeNormal();
	
	// Calculate movement
	float MovementSpeed = DodgeData.DodgeSpeed * DeltaTime;
	FVector NewLocation = CurrentLocation + (Direction * MovementSpeed);

	// Check if we've reached the target
	float DistanceToTarget = FVector::Dist(CurrentLocation, DodgeTargetLocation);
	if (DistanceToTarget <= MovementSpeed)
	{
		// Snap to target location
		NewLocation = DodgeTargetLocation;
		StopDodgeMovement();
	}

	// Apply movement
	Owner->SetActorLocation(NewLocation, false);
}

void UGSCombatComponent::StopDodgeMovement()
{
	bIsDodgeMoving = false;
	UE_LOG(LogTemp, Warning, TEXT("Dodge movement stopped"));
}

void UGSCombatComponent::CalculateDodgeTarget(FVector Direction)
{
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	FVector StartLocation = Owner->GetActorLocation();
	FVector NormalizedDirection = Direction.GetSafeNormal();
	
	// Calculate target location
	DodgeTargetLocation = StartLocation + (NormalizedDirection * DodgeData.DodgeDistance);
	
	UE_LOG(LogTemp, Warning, TEXT("Dodge target calculated: %s"), *DodgeTargetLocation.ToString());
}

bool UGSCombatComponent::CanStartDodge() const
{
	return bIsDodging && !bIsDodgeMoving;
}

bool UGSCombatComponent::IsDodgeMovementComplete() const
{
	return !bIsDodgeMoving;
}

// Combo system implementations
void UGSCombatComponent::AddComboChain(const FGSComboChain& ComboChain)
{
	AvailableCombos.Add(ComboChain);
	UE_LOG(LogTemp, Warning, TEXT("Combo chain added: %s"), *ComboChain.ComboName);
}

void UGSCombatComponent::RemoveComboChain(const FString& ComboName)
{
	for (int32 i = AvailableCombos.Num() - 1; i >= 0; i--)
	{
		if (AvailableCombos[i].ComboName == ComboName)
		{
			AvailableCombos.RemoveAt(i);
			UE_LOG(LogTemp, Warning, TEXT("Combo chain removed: %s"), *ComboName);
			break;
		}
	}
}

bool UGSCombatComponent::TryExecuteCombo(FGameplayTag AbilityTag)
{
	if (!IsValidComboStep(AbilityTag))
	{
		return false;
	}

	ProcessComboStep(AbilityTag);
	return true;
}

void UGSCombatComponent::ResetComboChain()
{
	ResetCombo();
}

bool UGSCombatComponent::IsComboActive() const
{
	return ActiveCombo.bIsActive;
}

void UGSCombatComponent::SetComboMultiplier(float NewMultiplier)
{
	ComboMultiplier = NewMultiplier;
}

void UGSCombatComponent::UpdateComboSystem(float DeltaTime)
{
	if (ActiveCombo.bIsActive)
	{
		ActiveCombo.TimeRemaining -= DeltaTime;
		
		if (ActiveCombo.TimeRemaining <= 0.0f)
		{
			FailCombo();
		}
	}
}

void UGSCombatComponent::ProcessComboStep(FGameplayTag AbilityTag)
{
	if (!ActiveCombo.bIsActive)
	{
		// Try to start a new combo
		for (const FGSComboChain& ComboChain : AvailableCombos)
		{
			if (ComboChain.ComboSequence.Num() > 0 && ComboChain.ComboSequence[0] == AbilityTag)
			{
				StartCombo(ComboChain);
				return;
			}
		}
	}
	else
	{
		// Continue existing combo
		if (ActiveCombo.CurrentStep < ActiveCombo.ComboChain.ComboSequence.Num())
		{
			FGameplayTag ExpectedTag = ActiveCombo.ComboChain.ComboSequence[ActiveCombo.CurrentStep];
			if (ExpectedTag == AbilityTag)
			{
				ActiveCombo.CurrentStep++;
				ComboCount++;
				ComboMultiplier = ActiveCombo.ComboChain.DamageMultiplier;
				
				// Broadcast combo step
				OnComboStep.Broadcast(ActiveCombo.CurrentStep);
				
				// Check if combo is complete
				if (ActiveCombo.CurrentStep >= ActiveCombo.ComboChain.ComboSequence.Num())
				{
					CompleteCombo();
				}
				else
				{
					// Reset timer for next step
					ActiveCombo.TimeRemaining = ActiveCombo.ComboChain.ComboWindow;
				}
			}
			else
			{
				// Wrong step, fail combo
				FailCombo();
			}
		}
	}
}

void UGSCombatComponent::CompleteCombo()
{
	UE_LOG(LogTemp, Warning, TEXT("Combo completed: %s"), *ActiveCombo.ComboChain.ComboName);
	
	// Broadcast combo completed
	OnComboCompleted.Broadcast(ActiveCombo.ComboChain.ComboName);
	
	// Reset combo
	ResetCombo();
}

void UGSCombatComponent::FailCombo()
{
	UE_LOG(LogTemp, Warning, TEXT("Combo failed: %s"), *ActiveCombo.ComboChain.ComboName);
	
	// Broadcast combo failed
	OnComboFailed.Broadcast(ActiveCombo.ComboChain.ComboName);
	
	// Reset combo
	ResetCombo();
}

void UGSCombatComponent::ResetCombo()
{
	int32 OldComboCount = ComboCount;
	ComboCount = 0;
	ComboMultiplier = 1.0f;
	ActiveCombo.bIsActive = false;
	ActiveCombo.CurrentStep = 0;
	ActiveCombo.TimeRemaining = 0.0f;
	
	// Broadcast combo reset
	OnComboReset.Broadcast(OldComboCount);
}

bool UGSCombatComponent::IsValidComboStep(FGameplayTag AbilityTag) const
{
	if (ActiveCombo.bIsActive)
	{
		// Check if this is the next expected step
		if (ActiveCombo.CurrentStep < ActiveCombo.ComboChain.ComboSequence.Num())
		{
			return ActiveCombo.ComboChain.ComboSequence[ActiveCombo.CurrentStep] == AbilityTag;
		}
	}
	else
	{
		// Check if this can start a new combo
		for (const FGSComboChain& ComboChain : AvailableCombos)
		{
			if (ComboChain.ComboSequence.Num() > 0 && ComboChain.ComboSequence[0] == AbilityTag)
			{
				return true;
			}
		}
	}
	
	return false;
}

FGSComboChain* UGSCombatComponent::FindComboChain(const FString& ComboName)
{
	for (FGSComboChain& ComboChain : AvailableCombos)
	{
		if (ComboChain.ComboName == ComboName)
		{
			return &ComboChain;
		}
	}
	return nullptr;
}

void UGSCombatComponent::StartCombo(const FGSComboChain& ComboChain)
{
	ActiveCombo.ComboChain = ComboChain;
	ActiveCombo.bIsActive = true;
	ActiveCombo.CurrentStep = 1; // First step completed
	ActiveCombo.TimeRemaining = ComboChain.ComboWindow;
	ComboCount = 1;
	ComboMultiplier = ComboChain.DamageMultiplier;
	
	// Broadcast combo started
	OnComboStarted.Broadcast(ComboChain.ComboName);
	OnComboStep.Broadcast(1);
	
	UE_LOG(LogTemp, Warning, TEXT("Combo started: %s"), *ComboChain.ComboName);
}

// Advanced Cooldown System implementations
void UGSCombatComponent::SetGlobalCooldownReduction(float Reduction)
{
	GlobalCooldownReduction = FMath::Clamp(Reduction, 0.0f, 1.0f);
}

void UGSCombatComponent::SetAbilityCooldownReduction(float Reduction)
{
	AbilityCooldownReduction = FMath::Clamp(Reduction, 0.0f, 1.0f);
}

void UGSCombatComponent::SetUltimateCooldownReduction(float Reduction)
{
	UltimateCooldownReduction = FMath::Clamp(Reduction, 0.0f, 1.0f);
}

void UGSCombatComponent::StartAbilityCooldown(FGameplayTag AbilityTag, float CooldownTime)
{
	float ReducedCooldown = CalculateReducedCooldown(CooldownTime, AbilityCooldownReduction);
	AbilityCooldowns.Add(AbilityTag, ReducedCooldown);
	
	// Broadcast cooldown started event
	OnCooldownStarted.Broadcast(AbilityTag, ReducedCooldown);
	
	UE_LOG(LogTemp, Warning, TEXT("Ability cooldown started: %s for %f seconds"), *AbilityTag.ToString(), ReducedCooldown);
}

void UGSCombatComponent::StartAbilityCooldownByName(const FString& AbilityName, float CooldownTime)
{
	float ReducedCooldown = CalculateReducedCooldown(CooldownTime, AbilityCooldownReduction);
	AbilityCooldownsByName.Add(AbilityName, ReducedCooldown);
	
	UE_LOG(LogTemp, Warning, TEXT("Ability cooldown started: %s for %f seconds"), *AbilityName, ReducedCooldown);
}

void UGSCombatComponent::StartGlobalCooldown(float CooldownTime)
{
	float ReducedCooldown = CalculateReducedCooldown(CooldownTime, GlobalCooldownReduction);
	bGlobalCooldownActive = true;
	GlobalCooldownTimeRemaining = ReducedCooldown;
	
	// Broadcast global cooldown started event
	OnGlobalCooldownStarted.Broadcast(ReducedCooldown);
	
	UE_LOG(LogTemp, Warning, TEXT("Global cooldown started for %f seconds"), ReducedCooldown);
}

bool UGSCombatComponent::IsAbilityOnCooldown(FGameplayTag AbilityTag) const
{
	if (const float* CooldownTime = AbilityCooldowns.Find(AbilityTag))
	{
		return *CooldownTime > 0.0f;
	}
	return false;
}

bool UGSCombatComponent::IsAbilityOnCooldownByName(const FString& AbilityName) const
{
	if (const float* CooldownTime = AbilityCooldownsByName.Find(AbilityName))
	{
		return *CooldownTime > 0.0f;
	}
	return false;
}

float UGSCombatComponent::GetAbilityCooldownRemaining(FGameplayTag AbilityTag) const
{
	if (const float* CooldownTime = AbilityCooldowns.Find(AbilityTag))
	{
		return *CooldownTime;
	}
	return 0.0f;
}

float UGSCombatComponent::GetAbilityCooldownRemainingByName(const FString& AbilityName) const
{
	if (const float* CooldownTime = AbilityCooldownsByName.Find(AbilityName))
	{
		return *CooldownTime;
	}
	return 0.0f;
}

void UGSCombatComponent::ReduceAllCooldowns(float ReductionAmount)
{
	ApplyCooldownReduction(ReductionAmount);
	
	// Broadcast cooldown reduced event
	OnCooldownReduced.Broadcast(ReductionAmount);
	
	UE_LOG(LogTemp, Warning, TEXT("All cooldowns reduced by %f seconds"), ReductionAmount);
}

void UGSCombatComponent::ResetAllCooldowns()
{
	AbilityCooldowns.Empty();
	AbilityCooldownsByName.Empty();
	bGlobalCooldownActive = false;
	GlobalCooldownTimeRemaining = 0.0f;
	
	UE_LOG(LogTemp, Warning, TEXT("All cooldowns reset"));
}

void UGSCombatComponent::ResetAbilityCooldown(FGameplayTag AbilityTag)
{
	AbilityCooldowns.Remove(AbilityTag);
	UE_LOG(LogTemp, Warning, TEXT("Ability cooldown reset: %s"), *AbilityTag.ToString());
}

void UGSCombatComponent::ResetAbilityCooldownByName(const FString& AbilityName)
{
	AbilityCooldownsByName.Remove(AbilityName);
	UE_LOG(LogTemp, Warning, TEXT("Ability cooldown reset: %s"), *AbilityName);
}

void UGSCombatComponent::UpdateCooldownSystem(float DeltaTime)
{
	UpdateAbilityCooldowns(DeltaTime);
	UpdateGlobalCooldown(DeltaTime);
}

void UGSCombatComponent::UpdateAbilityCooldowns(float DeltaTime)
{
	// Update cooldowns by tag
	for (auto& CooldownPair : AbilityCooldowns)
	{
		CooldownPair.Value -= DeltaTime;
		if (CooldownPair.Value <= 0.0f)
		{
			CompleteAbilityCooldown(CooldownPair.Key);
		}
	}
	
	// Update cooldowns by name
	for (auto& CooldownPair : AbilityCooldownsByName)
	{
		CooldownPair.Value -= DeltaTime;
		if (CooldownPair.Value <= 0.0f)
		{
			AbilityCooldownsByName.Remove(CooldownPair.Key);
		}
	}
}

void UGSCombatComponent::UpdateGlobalCooldown(float DeltaTime)
{
	if (bGlobalCooldownActive)
	{
		GlobalCooldownTimeRemaining -= DeltaTime;
		if (GlobalCooldownTimeRemaining <= 0.0f)
		{
			CompleteGlobalCooldown();
		}
	}
}

void UGSCombatComponent::CompleteAbilityCooldown(FGameplayTag AbilityTag)
{
	AbilityCooldowns.Remove(AbilityTag);
	
	// Broadcast cooldown completed event
	OnCooldownCompleted.Broadcast(AbilityTag);
	
	UE_LOG(LogTemp, Warning, TEXT("Ability cooldown completed: %s"), *AbilityTag.ToString());
}

void UGSCombatComponent::CompleteGlobalCooldown()
{
	bGlobalCooldownActive = false;
	GlobalCooldownTimeRemaining = 0.0f;
	
	// Broadcast global cooldown completed event
	OnGlobalCooldownCompleted.Broadcast(0.0f);
	
	UE_LOG(LogTemp, Warning, TEXT("Global cooldown completed"));
}

float UGSCombatComponent::CalculateReducedCooldown(float BaseCooldown, float Reduction) const
{
	return BaseCooldown * (1.0f - FMath::Clamp(Reduction, 0.0f, 1.0f));
}

void UGSCombatComponent::ApplyCooldownReduction(float ReductionAmount)
{
	// Reduce ability cooldowns by tag
	for (auto& CooldownPair : AbilityCooldowns)
	{
		CooldownPair.Value = FMath::Max(0.0f, CooldownPair.Value - ReductionAmount);
	}
	
	// Reduce ability cooldowns by name
	for (auto& CooldownPair : AbilityCooldownsByName)
	{
		CooldownPair.Value = FMath::Max(0.0f, CooldownPair.Value - ReductionAmount);
	}
	
	// Reduce global cooldown
	if (bGlobalCooldownActive)
	{
		GlobalCooldownTimeRemaining = FMath::Max(0.0f, GlobalCooldownTimeRemaining - ReductionAmount);
	}
}

// Advanced Resource System implementations
void UGSCombatComponent::SetMaxMana(float NewMaxMana)
{
	MaxMana = FMath::Max(0.0f, NewMaxMana);
	CurrentMana = FMath::Min(CurrentMana, MaxMana);
	BroadcastManaChanged();
}

void UGSCombatComponent::SetMaxStamina(float NewMaxStamina)
{
	MaxStamina = FMath::Max(0.0f, NewMaxStamina);
	CurrentStamina = FMath::Min(CurrentStamina, MaxStamina);
	BroadcastStaminaChanged();
}

void UGSCombatComponent::SetMaxEnergy(float NewMaxEnergy)
{
	MaxEnergy = FMath::Max(0.0f, NewMaxEnergy);
	CurrentEnergy = FMath::Min(CurrentEnergy, MaxEnergy);
	BroadcastEnergyChanged();
}

void UGSCombatComponent::SetManaRegenRate(float NewRate)
{
	ManaRegenRate = FMath::Max(0.0f, NewRate);
}

void UGSCombatComponent::SetStaminaRegenRate(float NewRate)
{
	StaminaRegenRate = FMath::Max(0.0f, NewRate);
}

void UGSCombatComponent::SetEnergyRegenRate(float NewRate)
{
	EnergyRegenRate = FMath::Max(0.0f, NewRate);
}

bool UGSCombatComponent::ConsumeMana(float Amount)
{
	if (CurrentMana >= Amount)
	{
		CurrentMana -= Amount;
		ClampResources();
		BroadcastManaChanged();
		
		if (CurrentMana <= 0.0f)
		{
			OnManaDepleted.Broadcast(Amount);
		}
		
		UE_LOG(LogTemp, Warning, TEXT("Mana consumed: %f, remaining: %f"), Amount, CurrentMana);
		return true;
	}
	return false;
}

bool UGSCombatComponent::ConsumeStamina(float Amount)
{
	if (CurrentStamina >= Amount)
	{
		CurrentStamina -= Amount;
		ClampResources();
		BroadcastStaminaChanged();
		
		if (CurrentStamina <= 0.0f)
		{
			OnStaminaDepleted.Broadcast(Amount);
		}
		
		UE_LOG(LogTemp, Warning, TEXT("Stamina consumed: %f, remaining: %f"), Amount, CurrentStamina);
		return true;
	}
	return false;
}

bool UGSCombatComponent::ConsumeEnergy(float Amount)
{
	if (CurrentEnergy >= Amount)
	{
		CurrentEnergy -= Amount;
		ClampResources();
		BroadcastEnergyChanged();
		
		if (CurrentEnergy <= 0.0f)
		{
			OnEnergyDepleted.Broadcast(Amount);
		}
		
		UE_LOG(LogTemp, Warning, TEXT("Energy consumed: %f, remaining: %f"), Amount, CurrentEnergy);
		return true;
	}
	return false;
}

void UGSCombatComponent::RestoreMana(float Amount)
{
	float OldMana = CurrentMana;
	CurrentMana += Amount;
	ClampResources();
	BroadcastManaChanged();
	
	float RestoredAmount = CurrentMana - OldMana;
	if (RestoredAmount > 0.0f)
	{
		OnManaRestored.Broadcast(RestoredAmount);
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Mana restored: %f, current: %f"), RestoredAmount, CurrentMana);
}

void UGSCombatComponent::RestoreStamina(float Amount)
{
	float OldStamina = CurrentStamina;
	CurrentStamina += Amount;
	ClampResources();
	BroadcastStaminaChanged();
	
	float RestoredAmount = CurrentStamina - OldStamina;
	if (RestoredAmount > 0.0f)
	{
		OnStaminaRestored.Broadcast(RestoredAmount);
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Stamina restored: %f, current: %f"), RestoredAmount, CurrentStamina);
}

void UGSCombatComponent::RestoreEnergy(float Amount)
{
	float OldEnergy = CurrentEnergy;
	CurrentEnergy += Amount;
	ClampResources();
	BroadcastEnergyChanged();
	
	float RestoredAmount = CurrentEnergy - OldEnergy;
	if (RestoredAmount > 0.0f)
	{
		OnEnergyRestored.Broadcast(RestoredAmount);
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Energy restored: %f, current: %f"), RestoredAmount, CurrentEnergy);
}

void UGSCombatComponent::SetMana(float NewMana)
{
	CurrentMana = FMath::Clamp(NewMana, 0.0f, MaxMana);
	BroadcastManaChanged();
}

void UGSCombatComponent::SetStamina(float NewStamina)
{
	CurrentStamina = FMath::Clamp(NewStamina, 0.0f, MaxStamina);
	BroadcastStaminaChanged();
}

void UGSCombatComponent::SetEnergy(float NewEnergy)
{
	CurrentEnergy = FMath::Clamp(NewEnergy, 0.0f, MaxEnergy);
	BroadcastEnergyChanged();
}

float UGSCombatComponent::GetManaPercentage() const
{
	return MaxMana > 0.0f ? (CurrentMana / MaxMana) : 0.0f;
}

float UGSCombatComponent::GetStaminaPercentage() const
{
	return MaxStamina > 0.0f ? (CurrentStamina / MaxStamina) : 0.0f;
}

float UGSCombatComponent::GetEnergyPercentage() const
{
	return MaxEnergy > 0.0f ? (CurrentEnergy / MaxEnergy) : 0.0f;
}

bool UGSCombatComponent::HasEnoughMana(float Amount) const
{
	return CurrentMana >= Amount;
}

bool UGSCombatComponent::HasEnoughStamina(float Amount) const
{
	return CurrentStamina >= Amount;
}

bool UGSCombatComponent::HasEnoughEnergy(float Amount) const
{
	return CurrentEnergy >= Amount;
}

void UGSCombatComponent::SetManaRegenActive(bool bActive)
{
	bManaRegenActive = bActive;
}

void UGSCombatComponent::SetStaminaRegenActive(bool bActive)
{
	bStaminaRegenActive = bActive;
}

void UGSCombatComponent::SetEnergyRegenActive(bool bActive)
{
	bEnergyRegenActive = bActive;
}

void UGSCombatComponent::RestoreAllResources()
{
	CurrentMana = MaxMana;
	CurrentStamina = MaxStamina;
	CurrentEnergy = MaxEnergy;
	BroadcastManaChanged();
	BroadcastStaminaChanged();
	BroadcastEnergyChanged();
	
	UE_LOG(LogTemp, Warning, TEXT("All resources restored"));
}

void UGSCombatComponent::UpdateResourceSystem(float DeltaTime)
{
	UpdateManaRegen(DeltaTime);
	UpdateStaminaRegen(DeltaTime);
	UpdateEnergyRegen(DeltaTime);
}

void UGSCombatComponent::UpdateManaRegen(float DeltaTime)
{
	if (bManaRegenActive && CurrentMana < MaxMana)
	{
		float RegenAmount = ManaRegenRate * DeltaTime;
		RestoreMana(RegenAmount);
	}
}

void UGSCombatComponent::UpdateStaminaRegen(float DeltaTime)
{
	if (bStaminaRegenActive && CurrentStamina < MaxStamina)
	{
		float RegenAmount = StaminaRegenRate * DeltaTime;
		RestoreStamina(RegenAmount);
	}
}

void UGSCombatComponent::UpdateEnergyRegen(float DeltaTime)
{
	if (bEnergyRegenActive && CurrentEnergy < MaxEnergy)
	{
		float RegenAmount = EnergyRegenRate * DeltaTime;
		RestoreEnergy(RegenAmount);
	}
}

void UGSCombatComponent::ClampResources()
{
	CurrentMana = FMath::Clamp(CurrentMana, 0.0f, MaxMana);
	CurrentStamina = FMath::Clamp(CurrentStamina, 0.0f, MaxStamina);
	CurrentEnergy = FMath::Clamp(CurrentEnergy, 0.0f, MaxEnergy);
}

void UGSCombatComponent::BroadcastManaChanged()
{
	OnManaChanged.Broadcast(CurrentMana, MaxMana);
}

void UGSCombatComponent::BroadcastStaminaChanged()
{
	OnStaminaChanged.Broadcast(CurrentStamina, MaxStamina);
}

void UGSCombatComponent::BroadcastEnergyChanged()
{
	OnEnergyChanged.Broadcast(CurrentEnergy, MaxEnergy);
}

bool UGSCombatComponent::IsCombatAbilityOnCooldown(const FString& AbilityName) const
{
	// Check if ability is on cooldown
	for (const FGSCombatAbility& Ability : AvailableAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if the cooldown timer is still active
			return CooldownTimer > 0.0f;
		}
	}
	return false;
}