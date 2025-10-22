// Fill out your copyright notice in the Description page of Project Settings.

#include "AttributeSet/UGSAttributeSet.h"
#include "Net/UnrealNetwork.h"
#include "GameplayEffectExtension.h"
#include "GameplayEffectTypes.h"
#include "GameplayTagsModule.h"

UUGSAttributeSet::UUGSAttributeSet()
{
	// Initialize default values
	Health.SetBaseValue(100.0f);
	MaxHealth.SetBaseValue(100.0f);
	Attack.SetBaseValue(20.0f);
	Defense.SetBaseValue(10.0f);
	ElementalMastery.SetBaseValue(0.0f);
	ElementalRecharge.SetBaseValue(100.0f);
	CriticalRate.SetBaseValue(5.0f);
	CriticalDamage.SetBaseValue(50.0f);
	Stamina.SetBaseValue(100.0f);
	MaxStamina.SetBaseValue(100.0f);
	Energy.SetBaseValue(0.0f);
	MaxEnergy.SetBaseValue(100.0f);
	Experience.SetBaseValue(0.0f);
	Level.SetBaseValue(1.0f);
	MovementSpeed.SetBaseValue(1.0f);
	AttackSpeed.SetBaseValue(1.0f);
	CooldownReduction.SetBaseValue(0.0f);
	DamageReduction.SetBaseValue(0.0f);
	HealingBonus.SetBaseValue(0.0f);
	ShieldStrength.SetBaseValue(0.0f);
}

void UUGSAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	// Clamp health to max health
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	// Clamp stamina to max stamina
	else if (Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
	}
	// Clamp energy to max energy
	else if (Attribute == GetEnergyAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxEnergy());
	}
	// Clamp critical rate to 0-100%
	else if (Attribute == GetCriticalRateAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, 100.0f);
	}
}

void UUGSAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	// Handle health changes
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		// Clamp health to max health
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
	}

	// Handle stamina changes
	if (Data.EvaluatedData.Attribute == GetStaminaAttribute())
	{
		// Clamp stamina to max stamina
		SetStamina(FMath::Clamp(GetStamina(), 0.0f, GetMaxStamina()));
	}

	// Handle energy changes
	if (Data.EvaluatedData.Attribute == GetEnergyAttribute())
	{
		// Clamp energy to max energy
		SetEnergy(FMath::Clamp(GetEnergy(), 0.0f, GetMaxEnergy()));
	}

	// Handle experience changes and level up
	if (Data.EvaluatedData.Attribute == GetExperienceAttribute())
	{
		float CurrentExp = GetExperience();
		float CurrentLevel = GetLevel();
		float ExpNeededForNextLevel = CurrentLevel * 100.0f; // Simple formula: level * 100

		// Check if we should level up
		if (CurrentExp >= ExpNeededForNextLevel)
		{
			float NewLevel = CurrentLevel + 1.0f;
			SetLevel(NewLevel);
			SetExperience(CurrentExp - ExpNeededForNextLevel);
			
			// Apply level up bonuses
			SetMaxHealth(GetMaxHealth() + 20.0f);
			SetHealth(GetMaxHealth()); // Full heal on level up
			SetAttack(GetAttack() + 2.0f);
			SetDefense(GetDefense() + 1.0f);
		}
	}
}

void UUGSAttributeSet::ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue)
{
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	else if (Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
	}
	else if (Attribute == GetEnergyAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxEnergy());
	}
}

void UUGSAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, Attack, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, Defense, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, ElementalMastery, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, ElementalRecharge, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, CriticalRate, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, CriticalDamage, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, Stamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, MaxStamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, Energy, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, MaxEnergy, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, Experience, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UUGSAttributeSet, Level, COND_None, REPNOTIFY_Always);
}

// Replication functions
void UUGSAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, Health, OldHealth);
}

void UUGSAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, MaxHealth, OldMaxHealth);
}

void UUGSAttributeSet::OnRep_Attack(const FGameplayAttributeData& OldAttack)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, Attack, OldAttack);
}

void UUGSAttributeSet::OnRep_Defense(const FGameplayAttributeData& OldDefense)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, Defense, OldDefense);
}

void UUGSAttributeSet::OnRep_ElementalMastery(const FGameplayAttributeData& OldElementalMastery)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, ElementalMastery, OldElementalMastery);
}

void UUGSAttributeSet::OnRep_ElementalRecharge(const FGameplayAttributeData& OldElementalRecharge)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, ElementalRecharge, OldElementalRecharge);
}

void UUGSAttributeSet::OnRep_CriticalRate(const FGameplayAttributeData& OldCriticalRate)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, CriticalRate, OldCriticalRate);
}

void UUGSAttributeSet::OnRep_CriticalDamage(const FGameplayAttributeData& OldCriticalDamage)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, CriticalDamage, OldCriticalDamage);
}

void UUGSAttributeSet::OnRep_Stamina(const FGameplayAttributeData& OldStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, Stamina, OldStamina);
}

void UUGSAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, MaxStamina, OldMaxStamina);
}

void UUGSAttributeSet::OnRep_Energy(const FGameplayAttributeData& OldEnergy)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, Energy, OldEnergy);
}

void UUGSAttributeSet::OnRep_MaxEnergy(const FGameplayAttributeData& OldMaxEnergy)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, MaxEnergy, OldMaxEnergy);
}

void UUGSAttributeSet::OnRep_Experience(const FGameplayAttributeData& OldExperience)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, Experience, OldExperience);
}

void UUGSAttributeSet::OnRep_Level(const FGameplayAttributeData& OldLevel)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, Level, OldLevel);
}

void UUGSAttributeSet::OnRep_MovementSpeed(const FGameplayAttributeData& OldMovementSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, MovementSpeed, OldMovementSpeed);
}

void UUGSAttributeSet::OnRep_AttackSpeed(const FGameplayAttributeData& OldAttackSpeed)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, AttackSpeed, OldAttackSpeed);
}

void UUGSAttributeSet::OnRep_CooldownReduction(const FGameplayAttributeData& OldCooldownReduction)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, CooldownReduction, OldCooldownReduction);
}

void UUGSAttributeSet::OnRep_DamageReduction(const FGameplayAttributeData& OldDamageReduction)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, DamageReduction, OldDamageReduction);
}

void UUGSAttributeSet::OnRep_HealingBonus(const FGameplayAttributeData& OldHealingBonus)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, HealingBonus, OldHealingBonus);
}

void UUGSAttributeSet::OnRep_ShieldStrength(const FGameplayAttributeData& OldShieldStrength)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UUGSAttributeSet, ShieldStrength, OldShieldStrength);
}

