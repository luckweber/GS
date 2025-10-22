// Fill out your copyright notice in the Description page of Project Settings.

#include "Magic/GSMagicSystem.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"

AGSMagicSystem::AGSMagicSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	MagicState = EGSMagicState::Idle;
	CurrentComboIndex = 0;
	CastingTimer = 0.0f;
	CooldownTimer = 0.0f;
	ComboTimer = 0.0f;
	CurrentMana = 100.0f;
	MaxMana = 100.0f;
	ManaRegenRate = 5.0f;
	bEnableMagicSystem = true;
	bEnableManaSystem = true;
	bEnableMagicCombos = true;
	bEnableMagicVisuals = true;
	DefaultManaRegenRate = 5.0f;
	DefaultMaxMana = 100.0f;
}

void AGSMagicSystem::BeginPlay()
{
	Super::BeginPlay();
	InitializeMagicSystem();
}

void AGSMagicSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bEnableMagicSystem)
	{
		UpdateCastingTimer(DeltaTime);
		UpdateCooldownTimer(DeltaTime);
		UpdateComboTimer(DeltaTime);
		UpdateManaRegen(DeltaTime);
		CheckCastingTimeout();
		CheckCooldownTimeout();
		CheckComboTimeout();
	}
}

void AGSMagicSystem::InitializeMagicSystem()
{
	// Initialize default spells
	FGSMagicSpell Fireball;
	Fireball.SpellName = TEXT("Fireball");
	Fireball.SpellDescription = TEXT("A basic fire spell");
	Fireball.MagicType = EGSMagicType::Offensive;
	Fireball.MagicSchool = EGSMagicSchool::Pyromancy;
	Fireball.MagicLevel = EGSMagicLevel::Novice;
	Fireball.SpellTag = FGameplayTag::RequestGameplayTag(TEXT("Spell.Fireball"));
	Fireball.ManaCost = 10.0f;
	Fireball.CastingTime = 1.0f;
	Fireball.CooldownTime = 3.0f;
	Fireball.SpellRange = 300.0f;
	Fireball.SpellDamage = 50.0f;
	Fireball.SpellDuration = 0.0f;
	Fireball.bCanInterrupt = true;
	Fireball.bCanMoveWhileCasting = false;
	Fireball.bRequiresTarget = true;
	Fireball.bRequiresLineOfSight = true;
	AvailableSpells.Add(Fireball);

	FGSMagicSpell Heal;
	Heal.SpellName = TEXT("Heal");
	Heal.SpellDescription = TEXT("A basic healing spell");
	Heal.MagicType = EGSMagicType::Healing;
	Heal.MagicSchool = EGSMagicSchool::Arcane;
	Heal.MagicLevel = EGSMagicLevel::Novice;
	Heal.SpellTag = FGameplayTag::RequestGameplayTag(TEXT("Spell.Heal"));
	Heal.ManaCost = 15.0f;
	Heal.CastingTime = 1.5f;
	Heal.CooldownTime = 5.0f;
	Heal.SpellRange = 200.0f;
	Heal.SpellDamage = -30.0f; // Negative damage = healing
	Heal.SpellDuration = 0.0f;
	Heal.bCanInterrupt = true;
	Heal.bCanMoveWhileCasting = false;
	Heal.bRequiresTarget = true;
	Heal.bRequiresLineOfSight = true;
	AvailableSpells.Add(Heal);

	// Initialize default magic combos
	FGSMagicCombo FireCombo;
	FireCombo.ComboName = TEXT("FireCombo");
	FireCombo.ComboDescription = TEXT("Fire spell combination");
	FireCombo.SpellSequence.Add(FGameplayTag::RequestGameplayTag(TEXT("Spell.Fireball")));
	FireCombo.SpellSequence.Add(FGameplayTag::RequestGameplayTag(TEXT("Spell.Fireball")));
	FireCombo.SpellSequence.Add(FGameplayTag::RequestGameplayTag(TEXT("Spell.Fireball")));
	FireCombo.ComboWindow = 5.0f;
	FireCombo.ComboDamageMultiplier = 2.0f;
	FireCombo.bCanInterrupt = true;
	FireCombo.bCanCancel = true;
	MagicCombos.Add(FireCombo);

	UE_LOG(LogTemp, Warning, TEXT("Magic system initialized"));
}

void AGSMagicSystem::UpdateCastingTimer(float DeltaTime)
{
	if (MagicState == EGSMagicState::Casting)
	{
		CastingTimer += DeltaTime;
	}
}

void AGSMagicSystem::UpdateCooldownTimer(float DeltaTime)
{
	if (MagicState == EGSMagicState::Cooldown)
	{
		CooldownTimer += DeltaTime;
	}
}

void AGSMagicSystem::UpdateComboTimer(float DeltaTime)
{
	if (MagicState == EGSMagicState::Idle && ComboTimer > 0.0f)
	{
		ComboTimer += DeltaTime;
	}
}

void AGSMagicSystem::UpdateManaRegen(float DeltaTime)
{
	if (bEnableManaSystem && CurrentMana < MaxMana)
	{
		CurrentMana = FMath::Min(MaxMana, CurrentMana + (ManaRegenRate * DeltaTime));
		OnManaChanged.Broadcast(CurrentMana, MaxMana);
	}
}

void AGSMagicSystem::CheckCastingTimeout()
{
	if (MagicState == EGSMagicState::Casting && CastingTimer >= CurrentSpell.CastingTime)
	{
		// Spell casting completed
		ExecuteSpellEffects();
		MagicState = EGSMagicState::Cooldown;
		CooldownTimer = 0.0f;
		OnSpellCompleted.Broadcast(CurrentSpell.SpellName);
	}
}

void AGSMagicSystem::CheckCooldownTimeout()
{
	if (MagicState == EGSMagicState::Cooldown && CooldownTimer >= CurrentSpell.CooldownTime)
	{
		MagicState = EGSMagicState::Idle;
	}
}

void AGSMagicSystem::CheckComboTimeout()
{
	if (ComboTimer > 0.0f && ComboTimer >= CurrentCombo.ComboWindow)
	{
		ResetMagicCombo();
	}
}

void AGSMagicSystem::ExecuteSpellEffects()
{
	// Execute spell effects
	for (const FGSMagicEffect& Effect : CurrentSpell.SpellEffects)
	{
		// This would typically apply the effect to targets
		UE_LOG(LogTemp, Warning, TEXT("Executing spell effect: %s"), *Effect.EffectName);
	}
}

bool AGSMagicSystem::CastSpell(const FString& SpellName)
{
	if (!bEnableMagicSystem)
	{
		return false;
	}

	// Get spell data
	FGSMagicSpell Spell = GetSpell(SpellName);
	if (Spell.SpellName.IsEmpty())
	{
		return false;
	}

	// Check if can cast spell
	if (!CanCastSpell(SpellName))
	{
		return false;
	}

	// Start casting
	CurrentSpell = Spell;
	MagicState = EGSMagicState::Casting;
	CastingTimer = 0.0f;

	// Consume mana
	if (bEnableManaSystem)
	{
		ConsumeMana(Spell.ManaCost);
	}

	// Broadcast spell started
	OnSpellStarted.Broadcast(SpellName);

	UE_LOG(LogTemp, Warning, TEXT("Casting spell: %s"), *SpellName);
	return true;
}

bool AGSMagicSystem::CastSpellByTag(const FGameplayTag& SpellTag)
{
	// Find spell by tag
	for (const FGSMagicSpell& Spell : AvailableSpells)
	{
		if (Spell.SpellTag == SpellTag)
		{
			return CastSpell(Spell.SpellName);
		}
	}
	return false;
}

bool AGSMagicSystem::CanCastSpell(const FString& SpellName) const
{
	if (!bEnableMagicSystem)
	{
		return false;
	}

	// Check if not already casting
	if (MagicState != EGSMagicState::Idle)
	{
		return false;
	}

	// Get spell data
	FGSMagicSpell Spell = GetSpell(SpellName);
	if (Spell.SpellName.IsEmpty())
	{
		return false;
	}

	// Check mana cost
	if (bEnableManaSystem && CurrentMana < Spell.ManaCost)
	{
		return false;
	}

	// Check required tags
	if (!Spell.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

bool AGSMagicSystem::CanCastSpellByTag(const FGameplayTag& SpellTag) const
{
	// Find spell by tag
	for (const FGSMagicSpell& Spell : AvailableSpells)
	{
		if (Spell.SpellTag == SpellTag)
		{
			return CanCastSpell(Spell.SpellName);
		}
	}
	return false;
}

void AGSMagicSystem::InterruptCasting()
{
	if (MagicState == EGSMagicState::Casting)
	{
		MagicState = EGSMagicState::Idle;
		CastingTimer = 0.0f;
		OnSpellInterrupted.Broadcast(CurrentSpell.SpellName);
		UE_LOG(LogTemp, Warning, TEXT("Spell casting interrupted: %s"), *CurrentSpell.SpellName);
	}
}

void AGSMagicSystem::CancelCasting()
{
	if (MagicState == EGSMagicState::Casting)
	{
		MagicState = EGSMagicState::Idle;
		CastingTimer = 0.0f;
		OnSpellCancelled.Broadcast(CurrentSpell.SpellName);
		UE_LOG(LogTemp, Warning, TEXT("Spell casting cancelled: %s"), *CurrentSpell.SpellName);
	}
}

bool AGSMagicSystem::StartMagicCombo(const FString& ComboName)
{
	if (!bEnableMagicSystem || !bEnableMagicCombos)
	{
		return false;
	}

	// Get combo data
	FGSMagicCombo Combo = GetMagicCombo(ComboName);
	if (Combo.ComboName.IsEmpty())
	{
		return false;
	}

	// Start combo
	CurrentCombo = Combo;
	CurrentComboIndex = 0;
	ComboTimer = 0.0f;

	// Broadcast combo started
	OnMagicComboStarted.Broadcast(ComboName);

	UE_LOG(LogTemp, Warning, TEXT("Magic combo started: %s"), *ComboName);
	return true;
}

bool AGSMagicSystem::ExecuteComboSpell(const FGameplayTag& SpellTag)
{
	if (!bEnableMagicSystem || !bEnableMagicCombos)
	{
		return false;
	}

	// Check if can execute combo spell
	if (!CanExecuteComboSpell(SpellTag))
	{
		return false;
	}

	// Check if spell matches current combo step
	if (CurrentCombo.SpellSequence.Num() > CurrentComboIndex)
	{
		if (CurrentCombo.SpellSequence[CurrentComboIndex] == SpellTag)
		{
			// Execute spell
			CastSpellByTag(SpellTag);

			// Move to next step
			CurrentComboIndex++;
			if (CurrentComboIndex >= CurrentCombo.SpellSequence.Num())
			{
				// Combo completed
				OnMagicComboCompleted.Broadcast(CurrentCombo.ComboName);
				ResetMagicCombo();
			}
			else
			{
				// Continue combo
				ComboTimer = 0.0f;
			}

			return true;
		}
	}

	return false;
}

bool AGSMagicSystem::CanExecuteComboSpell(const FGameplayTag& SpellTag) const
{
	if (!bEnableMagicSystem || !bEnableMagicCombos)
	{
		return false;
	}

	// Check if combo is active
	if (ComboTimer <= 0.0f)
	{
		return false;
	}

	// Check if spell matches current combo step
	if (CurrentCombo.SpellSequence.Num() > CurrentComboIndex)
	{
		return CurrentCombo.SpellSequence[CurrentComboIndex] == SpellTag;
	}

	return false;
}

void AGSMagicSystem::ResetMagicCombo()
{
	CurrentComboIndex = 0;
	ComboTimer = 0.0f;
	OnMagicComboReset.Broadcast(CurrentCombo.ComboName);
	UE_LOG(LogTemp, Warning, TEXT("Magic combo reset"));
}

void AGSMagicSystem::ConsumeMana(float Amount)
{
	if (bEnableManaSystem)
	{
		CurrentMana = FMath::Max(0.0f, CurrentMana - Amount);
		OnManaChanged.Broadcast(CurrentMana, MaxMana);
	}
}

void AGSMagicSystem::RestoreMana(float Amount)
{
	if (bEnableManaSystem)
	{
		CurrentMana = FMath::Min(MaxMana, CurrentMana + Amount);
		OnManaChanged.Broadcast(CurrentMana, MaxMana);
	}
}

void AGSMagicSystem::SetMaxMana(float NewMaxMana)
{
	MaxMana = NewMaxMana;
	CurrentMana = FMath::Min(CurrentMana, MaxMana);
	OnManaChanged.Broadcast(CurrentMana, MaxMana);
}

void AGSMagicSystem::SetManaRegenRate(float NewRegenRate)
{
	ManaRegenRate = NewRegenRate;
}

bool AGSMagicSystem::IsCasting() const
{
	return MagicState == EGSMagicState::Casting;
}

bool AGSMagicSystem::IsChanneling() const
{
	return MagicState == EGSMagicState::Channeling;
}

bool AGSMagicSystem::IsInCooldown() const
{
	return MagicState == EGSMagicState::Cooldown;
}

float AGSMagicSystem::GetManaPercentage() const
{
	return MaxMana > 0.0f ? CurrentMana / MaxMana : 0.0f;
}

float AGSMagicSystem::GetCastingProgress() const
{
	if (MagicState == EGSMagicState::Casting && CurrentSpell.CastingTime > 0.0f)
	{
		return CastingTimer / CurrentSpell.CastingTime;
	}
	return 0.0f;
}

float AGSMagicSystem::GetCooldownProgress() const
{
	if (MagicState == EGSMagicState::Cooldown && CurrentSpell.CooldownTime > 0.0f)
	{
		return CooldownTimer / CurrentSpell.CooldownTime;
	}
	return 0.0f;
}

FGSMagicSpell AGSMagicSystem::GetSpell(const FString& SpellName) const
{
	for (const FGSMagicSpell& Spell : AvailableSpells)
	{
		if (Spell.SpellName == SpellName)
		{
			return Spell;
		}
	}
	return FGSMagicSpell();
}

FGSMagicSpell AGSMagicSystem::GetSpellByTag(const FGameplayTag& SpellTag) const
{
	for (const FGSMagicSpell& Spell : AvailableSpells)
	{
		if (Spell.SpellTag == SpellTag)
		{
			return Spell;
		}
	}
	return FGSMagicSpell();
}

TArray<FGSMagicSpell> AGSMagicSystem::GetSpellsByType(EGSMagicType MagicType) const
{
	TArray<FGSMagicSpell> FoundSpells;
	for (const FGSMagicSpell& Spell : AvailableSpells)
	{
		if (Spell.MagicType == MagicType)
		{
			FoundSpells.Add(Spell);
		}
	}
	return FoundSpells;
}

TArray<FGSMagicSpell> AGSMagicSystem::GetSpellsBySchool(EGSMagicSchool MagicSchool) const
{
	TArray<FGSMagicSpell> FoundSpells;
	for (const FGSMagicSpell& Spell : AvailableSpells)
	{
		if (Spell.MagicSchool == MagicSchool)
		{
			FoundSpells.Add(Spell);
		}
	}
	return FoundSpells;
}

TArray<FGSMagicSpell> AGSMagicSystem::GetSpellsByLevel(EGSMagicLevel MagicLevel) const
{
	TArray<FGSMagicSpell> FoundSpells;
	for (const FGSMagicSpell& Spell : AvailableSpells)
	{
		if (Spell.MagicLevel == MagicLevel)
		{
			FoundSpells.Add(Spell);
		}
	}
	return FoundSpells;
}

void AGSMagicSystem::AddSpell(const FGSMagicSpell& NewSpell)
{
	// Check if spell already exists
	for (int32 i = 0; i < AvailableSpells.Num(); i++)
	{
		if (AvailableSpells[i].SpellName == NewSpell.SpellName)
		{
			AvailableSpells[i] = NewSpell;
			return;
		}
	}

	// Add new spell
	AvailableSpells.Add(NewSpell);
}

void AGSMagicSystem::RemoveSpell(const FString& SpellName)
{
	AvailableSpells.RemoveAll([SpellName](const FGSMagicSpell& Spell) {
		return Spell.SpellName == SpellName;
	});
}

void AGSMagicSystem::UpdateSpell(const FString& SpellName, const FGSMagicSpell& NewSpell)
{
	for (int32 i = 0; i < AvailableSpells.Num(); i++)
	{
		if (AvailableSpells[i].SpellName == SpellName)
		{
			AvailableSpells[i] = NewSpell;
			return;
		}
	}
}

FGSMagicCombo AGSMagicSystem::GetMagicCombo(const FString& ComboName) const
{
	for (const FGSMagicCombo& Combo : MagicCombos)
	{
		if (Combo.ComboName == ComboName)
		{
			return Combo;
		}
	}
	return FGSMagicCombo();
}

void AGSMagicSystem::AddMagicCombo(const FGSMagicCombo& NewCombo)
{
	// Check if combo already exists
	for (int32 i = 0; i < MagicCombos.Num(); i++)
	{
		if (MagicCombos[i].ComboName == NewCombo.ComboName)
		{
			MagicCombos[i] = NewCombo;
			return;
		}
	}

	// Add new combo
	MagicCombos.Add(NewCombo);
}

void AGSMagicSystem::RemoveMagicCombo(const FString& ComboName)
{
	MagicCombos.RemoveAll([ComboName](const FGSMagicCombo& Combo) {
		return Combo.ComboName == ComboName;
	});
}

void AGSMagicSystem::UpdateMagicCombo(const FString& ComboName, const FGSMagicCombo& NewCombo)
{
	for (int32 i = 0; i < MagicCombos.Num(); i++)
	{
		if (MagicCombos[i].ComboName == ComboName)
		{
			MagicCombos[i] = NewCombo;
			return;
		}
	}
}

bool AGSMagicSystem::ValidateSpell(const FGSMagicSpell& Spell) const
{
	// Check if spell is valid
	if (Spell.SpellName.IsEmpty())
	{
		return false;
	}

	// Check if spell tag is valid
	if (Spell.SpellTag.IsValid())
	{
		// This would typically validate the spell tag
		// For now, assume always true
	}

	// Check if mana cost is valid
	if (Spell.ManaCost < 0.0f)
	{
		return false;
	}

	// Check if casting time is valid
	if (Spell.CastingTime < 0.0f)
	{
		return false;
	}

	// Check if cooldown time is valid
	if (Spell.CooldownTime < 0.0f)
	{
		return false;
	}

	return true;
}

bool AGSMagicSystem::ValidateMagicCombo(const FGSMagicCombo& Combo) const
{
	// Check if combo is valid
	if (Combo.ComboName.IsEmpty())
	{
		return false;
	}

	// Check if combo has spells
	if (Combo.SpellSequence.Num() == 0)
	{
		return false;
	}

	// Check if combo window is valid
	if (Combo.ComboWindow <= 0.0f)
	{
		return false;
	}

	// Check if damage multiplier is valid
	if (Combo.ComboDamageMultiplier <= 0.0f)
	{
		return false;
	}

	return true;
}
