// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayEffects/GSDefaultAttributes.h"
#include "AttributeSet/UGSAttributeSet.h"

UGSDefaultAttributes::UGSDefaultAttributes()
{
	// Set up the gameplay effect to modify attributes
	DurationPolicy = EGameplayEffectDurationType::Instant;
	
	// Add attribute modifications
	FGameplayModifierInfo HealthMod;
	HealthMod.Attribute = UUGSAttributeSet::GetHealthAttribute();
	HealthMod.ModifierOp = EGameplayModOp::Override;
	HealthMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(HealthMod);

	FGameplayModifierInfo MaxHealthMod;
	MaxHealthMod.Attribute = UUGSAttributeSet::GetMaxHealthAttribute();
	MaxHealthMod.ModifierOp = EGameplayModOp::Override;
	MaxHealthMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(MaxHealthMod);

	FGameplayModifierInfo AttackMod;
	AttackMod.Attribute = UUGSAttributeSet::GetAttackAttribute();
	AttackMod.ModifierOp = EGameplayModOp::Override;
	AttackMod.ModifierMagnitude = FScalableFloat(20.0f);
	Modifiers.Add(AttackMod);

	FGameplayModifierInfo DefenseMod;
	DefenseMod.Attribute = UUGSAttributeSet::GetDefenseAttribute();
	DefenseMod.ModifierOp = EGameplayModOp::Override;
	DefenseMod.ModifierMagnitude = FScalableFloat(10.0f);
	Modifiers.Add(DefenseMod);

	FGameplayModifierInfo StaminaMod;
	StaminaMod.Attribute = UUGSAttributeSet::GetStaminaAttribute();
	StaminaMod.ModifierOp = EGameplayModOp::Override;
	StaminaMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(StaminaMod);

	FGameplayModifierInfo MaxStaminaMod;
	MaxStaminaMod.Attribute = UUGSAttributeSet::GetMaxStaminaAttribute();
	MaxStaminaMod.ModifierOp = EGameplayModOp::Override;
	MaxStaminaMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(MaxStaminaMod);

	FGameplayModifierInfo EnergyMod;
	EnergyMod.Attribute = UUGSAttributeSet::GetEnergyAttribute();
	EnergyMod.ModifierOp = EGameplayModOp::Override;
	EnergyMod.ModifierMagnitude = FScalableFloat(0.0f);
	Modifiers.Add(EnergyMod);

	FGameplayModifierInfo MaxEnergyMod;
	MaxEnergyMod.Attribute = UUGSAttributeSet::GetMaxEnergyAttribute();
	MaxEnergyMod.ModifierOp = EGameplayModOp::Override;
	MaxEnergyMod.ModifierMagnitude = FScalableFloat(100.0f);
	Modifiers.Add(MaxEnergyMod);
}
