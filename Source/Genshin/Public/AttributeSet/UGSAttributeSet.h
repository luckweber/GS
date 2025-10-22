// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "UGSAttributeSet.generated.h"

// Forward declarations
class UGameplayEffect;
class UGameplayAbility;

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

UCLASS()
class GENSHIN_API UUGSAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UUGSAttributeSet();

	// Health Attributes
	UPROPERTY(BlueprintReadOnly, Category = "Health", ReplicatedUsing = OnRep_Health, meta = (HideFromModifiers))
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, Category = "Health", ReplicatedUsing = OnRep_MaxHealth, meta = (HideFromModifiers))
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, MaxHealth)

	// Attack Attributes
	UPROPERTY(BlueprintReadOnly, Category = "Attack", ReplicatedUsing = OnRep_Attack)
	FGameplayAttributeData Attack;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, Attack)

	UPROPERTY(BlueprintReadOnly, Category = "Attack", ReplicatedUsing = OnRep_Defense)
	FGameplayAttributeData Defense;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, Defense)

	// Elemental Attributes
	UPROPERTY(BlueprintReadOnly, Category = "Elemental", ReplicatedUsing = OnRep_ElementalMastery)
	FGameplayAttributeData ElementalMastery;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, ElementalMastery)

	UPROPERTY(BlueprintReadOnly, Category = "Elemental", ReplicatedUsing = OnRep_ElementalRecharge)
	FGameplayAttributeData ElementalRecharge;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, ElementalRecharge)

	// Critical Attributes
	UPROPERTY(BlueprintReadOnly, Category = "Critical", ReplicatedUsing = OnRep_CriticalRate)
	FGameplayAttributeData CriticalRate;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, CriticalRate)

	UPROPERTY(BlueprintReadOnly, Category = "Critical", ReplicatedUsing = OnRep_CriticalDamage)
	FGameplayAttributeData CriticalDamage;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, CriticalDamage)

	// Stamina
	UPROPERTY(BlueprintReadOnly, Category = "Stamina", ReplicatedUsing = OnRep_Stamina)
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, Stamina)

	UPROPERTY(BlueprintReadOnly, Category = "Stamina", ReplicatedUsing = OnRep_MaxStamina)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, MaxStamina)

	// Energy (for Elemental Burst)
	UPROPERTY(BlueprintReadOnly, Category = "Energy", ReplicatedUsing = OnRep_Energy)
	FGameplayAttributeData Energy;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, Energy)

	UPROPERTY(BlueprintReadOnly, Category = "Energy", ReplicatedUsing = OnRep_MaxEnergy)
	FGameplayAttributeData MaxEnergy;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, MaxEnergy)

	// Experience
	UPROPERTY(BlueprintReadOnly, Category = "Experience", ReplicatedUsing = OnRep_Experience)
	FGameplayAttributeData Experience;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, Experience)

	// Level
	UPROPERTY(BlueprintReadOnly, Category = "Level", ReplicatedUsing = OnRep_Level)
	FGameplayAttributeData Level;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, Level)

	// Movement Speed
	UPROPERTY(BlueprintReadOnly, Category = "Movement", ReplicatedUsing = OnRep_MovementSpeed)
	FGameplayAttributeData MovementSpeed;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, MovementSpeed)

	// Attack Speed
	UPROPERTY(BlueprintReadOnly, Category = "Attack", ReplicatedUsing = OnRep_AttackSpeed)
	FGameplayAttributeData AttackSpeed;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, AttackSpeed)

	// Cooldown Reduction
	UPROPERTY(BlueprintReadOnly, Category = "Cooldown", ReplicatedUsing = OnRep_CooldownReduction)
	FGameplayAttributeData CooldownReduction;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, CooldownReduction)

	// Damage Reduction
	UPROPERTY(BlueprintReadOnly, Category = "Defense", ReplicatedUsing = OnRep_DamageReduction)
	FGameplayAttributeData DamageReduction;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, DamageReduction)

	// Healing Bonus
	UPROPERTY(BlueprintReadOnly, Category = "Healing", ReplicatedUsing = OnRep_HealingBonus)
	FGameplayAttributeData HealingBonus;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, HealingBonus)

	// Shield Strength
	UPROPERTY(BlueprintReadOnly, Category = "Shield", ReplicatedUsing = OnRep_ShieldStrength)
	FGameplayAttributeData ShieldStrength;
	ATTRIBUTE_ACCESSORS(UUGSAttributeSet, ShieldStrength)

	// PreAttributeChange override
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	// PostGameplayEffectExecute override
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	// Replication functions
	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& OldHealth);

	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);

	UFUNCTION()
	virtual void OnRep_Attack(const FGameplayAttributeData& OldAttack);

	UFUNCTION()
	virtual void OnRep_Defense(const FGameplayAttributeData& OldDefense);

	UFUNCTION()
	virtual void OnRep_ElementalMastery(const FGameplayAttributeData& OldElementalMastery);

	UFUNCTION()
	virtual void OnRep_ElementalRecharge(const FGameplayAttributeData& OldElementalRecharge);

	UFUNCTION()
	virtual void OnRep_CriticalRate(const FGameplayAttributeData& OldCriticalRate);

	UFUNCTION()
	virtual void OnRep_CriticalDamage(const FGameplayAttributeData& OldCriticalDamage);

	UFUNCTION()
	virtual void OnRep_Stamina(const FGameplayAttributeData& OldStamina);

	UFUNCTION()
	virtual void OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina);

	UFUNCTION()
	virtual void OnRep_Energy(const FGameplayAttributeData& OldEnergy);

	UFUNCTION()
	virtual void OnRep_MaxEnergy(const FGameplayAttributeData& OldMaxEnergy);

	UFUNCTION()
	virtual void OnRep_Experience(const FGameplayAttributeData& OldExperience);

	UFUNCTION()
	virtual void OnRep_Level(const FGameplayAttributeData& OldLevel);

	UFUNCTION()
	virtual void OnRep_MovementSpeed(const FGameplayAttributeData& OldMovementSpeed);

	UFUNCTION()
	virtual void OnRep_AttackSpeed(const FGameplayAttributeData& OldAttackSpeed);

	UFUNCTION()
	virtual void OnRep_CooldownReduction(const FGameplayAttributeData& OldCooldownReduction);

	UFUNCTION()
	virtual void OnRep_DamageReduction(const FGameplayAttributeData& OldDamageReduction);

	UFUNCTION()
	virtual void OnRep_HealingBonus(const FGameplayAttributeData& OldHealingBonus);

	UFUNCTION()
	virtual void OnRep_ShieldStrength(const FGameplayAttributeData& OldShieldStrength);

protected:
	// Helper function to clamp attributes
	void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue);

	// GetLifetimeReplicatedProps
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
