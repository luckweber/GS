// Fill out your copyright notice in the Description page of Project Settings.

#include "GameplayTags/GSGameplayTags.h"
#include "GameplayTagsManager.h"
#include "Combat/GSElementalSystem.h"
#include "Weapons/GSWeaponSystem.h"

UGSGameplayTags::UGSGameplayTags()
{
	// Initialize all tags with default values
	ElementPyro = FGameplayTag::RequestGameplayTag(TEXT("Element.Pyro"));
	ElementHydro = FGameplayTag::RequestGameplayTag(TEXT("Element.Hydro"));
	ElementElectro = FGameplayTag::RequestGameplayTag(TEXT("Element.Electro"));
	ElementCryo = FGameplayTag::RequestGameplayTag(TEXT("Element.Cryo"));
	ElementAnemo = FGameplayTag::RequestGameplayTag(TEXT("Element.Anemo"));
	ElementGeo = FGameplayTag::RequestGameplayTag(TEXT("Element.Geo"));
	ElementDendro = FGameplayTag::RequestGameplayTag(TEXT("Element.Dendro"));

	// Elemental Reactions
	ReactionOverloaded = FGameplayTag::RequestGameplayTag(TEXT("Reaction.Overloaded"));
	ReactionSuperconduct = FGameplayTag::RequestGameplayTag(TEXT("Reaction.Superconduct"));
	ReactionElectroCharged = FGameplayTag::RequestGameplayTag(TEXT("Reaction.ElectroCharged"));
	ReactionSwirl = FGameplayTag::RequestGameplayTag(TEXT("Reaction.Swirl"));
	ReactionFrozen = FGameplayTag::RequestGameplayTag(TEXT("Reaction.Frozen"));
	ReactionMelt = FGameplayTag::RequestGameplayTag(TEXT("Reaction.Melt"));
	ReactionVaporize = FGameplayTag::RequestGameplayTag(TEXT("Reaction.Vaporize"));
	ReactionBurning = FGameplayTag::RequestGameplayTag(TEXT("Reaction.Burning"));
	ReactionBloom = FGameplayTag::RequestGameplayTag(TEXT("Reaction.Bloom"));

	// Ability Tags
	AbilityNormalAttack = FGameplayTag::RequestGameplayTag(TEXT("Ability.NormalAttack"));
	AbilityElementalSkill = FGameplayTag::RequestGameplayTag(TEXT("Ability.ElementalSkill"));
	AbilityElementalBurst = FGameplayTag::RequestGameplayTag(TEXT("Ability.ElementalBurst"));
	AbilityChargedAttack = FGameplayTag::RequestGameplayTag(TEXT("Ability.ChargedAttack"));
	AbilityPlungingAttack = FGameplayTag::RequestGameplayTag(TEXT("Ability.PlungingAttack"));

	// Cooldown Tags
	CooldownNormalAttack = FGameplayTag::RequestGameplayTag(TEXT("Cooldown.NormalAttack"));
	CooldownElementalSkill = FGameplayTag::RequestGameplayTag(TEXT("Cooldown.ElementalSkill"));
	CooldownElementalBurst = FGameplayTag::RequestGameplayTag(TEXT("Cooldown.ElementalBurst"));

	// Status Tags
	StatusStunned = FGameplayTag::RequestGameplayTag(TEXT("Status.Stunned"));
	StatusFrozen = FGameplayTag::RequestGameplayTag(TEXT("Status.Frozen"));
	StatusBurning = FGameplayTag::RequestGameplayTag(TEXT("Status.Burning"));
	StatusElectroCharged = FGameplayTag::RequestGameplayTag(TEXT("Status.ElectroCharged"));
	StatusWet = FGameplayTag::RequestGameplayTag(TEXT("Status.Wet"));
	StatusPyro = FGameplayTag::RequestGameplayTag(TEXT("Status.Pyro"));
	StatusCryo = FGameplayTag::RequestGameplayTag(TEXT("Status.Cryo"));
	StatusElectro = FGameplayTag::RequestGameplayTag(TEXT("Status.Electro"));

	// Weapon Tags
	WeaponSword = FGameplayTag::RequestGameplayTag(TEXT("Weapon.Sword"));
	WeaponClaymore = FGameplayTag::RequestGameplayTag(TEXT("Weapon.Claymore"));
	WeaponPolearm = FGameplayTag::RequestGameplayTag(TEXT("Weapon.Polearm"));
	WeaponBow = FGameplayTag::RequestGameplayTag(TEXT("Weapon.Bow"));
	WeaponCatalyst = FGameplayTag::RequestGameplayTag(TEXT("Weapon.Catalyst"));

	// Character Tags
	CharacterTraveler = FGameplayTag::RequestGameplayTag(TEXT("Character.Traveler"));
	CharacterAmber = FGameplayTag::RequestGameplayTag(TEXT("Character.Amber"));
	CharacterKaeya = FGameplayTag::RequestGameplayTag(TEXT("Character.Kaeya"));
	CharacterLisa = FGameplayTag::RequestGameplayTag(TEXT("Character.Lisa"));

	// Event Tags
	EventDamageDealt = FGameplayTag::RequestGameplayTag(TEXT("Event.DamageDealt"));
	EventDamageReceived = FGameplayTag::RequestGameplayTag(TEXT("Event.DamageReceived"));
	EventHealingReceived = FGameplayTag::RequestGameplayTag(TEXT("Event.HealingReceived"));
	EventAbilityActivated = FGameplayTag::RequestGameplayTag(TEXT("Event.AbilityActivated"));
	EventAbilityEnded = FGameplayTag::RequestGameplayTag(TEXT("Event.AbilityEnded"));

	// Input Tags
	InputMove = FGameplayTag::RequestGameplayTag(TEXT("Input.Move"));
	InputLook = FGameplayTag::RequestGameplayTag(TEXT("Input.Look"));
	InputJump = FGameplayTag::RequestGameplayTag(TEXT("Input.Jump"));
	InputSprint = FGameplayTag::RequestGameplayTag(TEXT("Input.Sprint"));
	InputAttack = FGameplayTag::RequestGameplayTag(TEXT("Input.Attack"));
	InputElementalSkill = FGameplayTag::RequestGameplayTag(TEXT("Input.ElementalSkill"));
	InputElementalBurst = FGameplayTag::RequestGameplayTag(TEXT("Input.ElementalBurst"));
}

FGameplayTag UGSGameplayTags::GetElementTag(EGSElementType ElementType) const
{
	switch (ElementType)
	{
	case EGSElementType::Pyro:
		return ElementPyro;
	case EGSElementType::Hydro:
		return ElementHydro;
	case EGSElementType::Electro:
		return ElementElectro;
	case EGSElementType::Cryo:
		return ElementCryo;
	case EGSElementType::Anemo:
		return ElementAnemo;
	case EGSElementType::Geo:
		return ElementGeo;
	case EGSElementType::Dendro:
		return ElementDendro;
	default:
		return FGameplayTag::EmptyTag;
	}
}

FGameplayTag UGSGameplayTags::GetReactionTag(EGSElementalReaction ReactionType) const
{
	switch (ReactionType)
	{
	case EGSElementalReaction::Overloaded:
		return ReactionOverloaded;
	case EGSElementalReaction::Superconduct:
		return ReactionSuperconduct;
	case EGSElementalReaction::ElectroCharged:
		return ReactionElectroCharged;
	case EGSElementalReaction::Swirl:
		return ReactionSwirl;
	case EGSElementalReaction::Frozen:
		return ReactionFrozen;
	case EGSElementalReaction::Melt:
		return ReactionMelt;
	case EGSElementalReaction::Vaporize:
		return ReactionVaporize;
	case EGSElementalReaction::Burning:
		return ReactionBurning;
	case EGSElementalReaction::Bloom:
		return ReactionBloom;
	default:
		return FGameplayTag::EmptyTag;
	}
}

FGameplayTag UGSGameplayTags::GetAbilityTag(EGSAbilityType AbilityType) const
{
	switch (AbilityType)
	{
	case EGSAbilityType::Instant:
		return AbilityNormalAttack;
	case EGSAbilityType::Duration:
		return AbilityElementalSkill;
	case EGSAbilityType::Channeled:
		return AbilityElementalBurst;
	case EGSAbilityType::Toggle:
		return AbilityChargedAttack;
	case EGSAbilityType::Passive:
		return AbilityPlungingAttack;
	default:
		return FGameplayTag::EmptyTag;
	}
}

FGameplayTag UGSGameplayTags::GetWeaponTag(EGSWeaponType WeaponType) const
{
	switch (WeaponType)
	{
	case EGSWeaponType::Sword:
		return WeaponSword;
	case EGSWeaponType::Claymore:
		return WeaponClaymore;
	case EGSWeaponType::Polearm:
		return WeaponPolearm;
	case EGSWeaponType::Bow:
		return WeaponBow;
	case EGSWeaponType::Catalyst:
		return WeaponCatalyst;
	default:
		return FGameplayTag::EmptyTag;
	}
}

FGameplayTag UGSGameplayTags::GetStatusTag(EGSStatusType StatusType) const
{
	switch (StatusType)
	{
	case EGSStatusType::Stunned:
		return StatusStunned;
	case EGSStatusType::Frozen:
		return StatusFrozen;
	case EGSStatusType::Burning:
		return StatusBurning;
	case EGSStatusType::ElectroCharged:
		return StatusElectroCharged;
	case EGSStatusType::Wet:
		return StatusWet;
	case EGSStatusType::Pyro:
		return StatusPyro;
	case EGSStatusType::Cryo:
		return StatusCryo;
	case EGSStatusType::Electro:
		return StatusElectro;
	default:
		return FGameplayTag::EmptyTag;
	}
}

const UGSGameplayTags& UGSGameplayTags::Get()
{
	// This would typically be a singleton or retrieved from a manager
	// For now, return a static instance
	static UGSGameplayTags Instance;
	return Instance;
}

void UGSGameplayTags::InitializeNativeTags()
{
	UGameplayTagsManager& TagsManager = UGameplayTagsManager::Get();

	// Add all tags to the manager
	TagsManager.AddNativeGameplayTag(TEXT("Element.Pyro"), TEXT("Pyro Element"));
	TagsManager.AddNativeGameplayTag(TEXT("Element.Hydro"), TEXT("Hydro Element"));
	TagsManager.AddNativeGameplayTag(TEXT("Element.Electro"), TEXT("Electro Element"));
	TagsManager.AddNativeGameplayTag(TEXT("Element.Cryo"), TEXT("Cryo Element"));
	TagsManager.AddNativeGameplayTag(TEXT("Element.Anemo"), TEXT("Anemo Element"));
	TagsManager.AddNativeGameplayTag(TEXT("Element.Geo"), TEXT("Geo Element"));
	TagsManager.AddNativeGameplayTag(TEXT("Element.Dendro"), TEXT("Dendro Element"));

	// Add reaction tags
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.Overloaded"), TEXT("Overloaded Reaction"));
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.Superconduct"), TEXT("Superconduct Reaction"));
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.ElectroCharged"), TEXT("Electro-Charged Reaction"));
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.Swirl"), TEXT("Swirl Reaction"));
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.Frozen"), TEXT("Frozen Reaction"));
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.Melt"), TEXT("Melt Reaction"));
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.Vaporize"), TEXT("Vaporize Reaction"));
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.Burning"), TEXT("Burning Reaction"));
	TagsManager.AddNativeGameplayTag(TEXT("Reaction.Bloom"), TEXT("Bloom Reaction"));

	// Add ability tags
	TagsManager.AddNativeGameplayTag(TEXT("Ability.NormalAttack"), TEXT("Normal Attack"));
	TagsManager.AddNativeGameplayTag(TEXT("Ability.ElementalSkill"), TEXT("Elemental Skill"));
	TagsManager.AddNativeGameplayTag(TEXT("Ability.ElementalBurst"), TEXT("Elemental Burst"));
	TagsManager.AddNativeGameplayTag(TEXT("Ability.ChargedAttack"), TEXT("Charged Attack"));
	TagsManager.AddNativeGameplayTag(TEXT("Ability.PlungingAttack"), TEXT("Plunging Attack"));

	// Add cooldown tags
	TagsManager.AddNativeGameplayTag(TEXT("Cooldown.NormalAttack"), TEXT("Normal Attack Cooldown"));
	TagsManager.AddNativeGameplayTag(TEXT("Cooldown.ElementalSkill"), TEXT("Elemental Skill Cooldown"));
	TagsManager.AddNativeGameplayTag(TEXT("Cooldown.ElementalBurst"), TEXT("Elemental Burst Cooldown"));

	// Add status tags
	TagsManager.AddNativeGameplayTag(TEXT("Status.Stunned"), TEXT("Stunned Status"));
	TagsManager.AddNativeGameplayTag(TEXT("Status.Frozen"), TEXT("Frozen Status"));
	TagsManager.AddNativeGameplayTag(TEXT("Status.Burning"), TEXT("Burning Status"));
	TagsManager.AddNativeGameplayTag(TEXT("Status.ElectroCharged"), TEXT("Electro-Charged Status"));
	TagsManager.AddNativeGameplayTag(TEXT("Status.Wet"), TEXT("Wet Status"));
	TagsManager.AddNativeGameplayTag(TEXT("Status.Pyro"), TEXT("Pyro Status"));
	TagsManager.AddNativeGameplayTag(TEXT("Status.Cryo"), TEXT("Cryo Status"));
	TagsManager.AddNativeGameplayTag(TEXT("Status.Electro"), TEXT("Electro Status"));

	// Add weapon tags
	TagsManager.AddNativeGameplayTag(TEXT("Weapon.Sword"), TEXT("Sword Weapon"));
	TagsManager.AddNativeGameplayTag(TEXT("Weapon.Claymore"), TEXT("Claymore Weapon"));
	TagsManager.AddNativeGameplayTag(TEXT("Weapon.Polearm"), TEXT("Polearm Weapon"));
	TagsManager.AddNativeGameplayTag(TEXT("Weapon.Bow"), TEXT("Bow Weapon"));
	TagsManager.AddNativeGameplayTag(TEXT("Weapon.Catalyst"), TEXT("Catalyst Weapon"));

	// Add character tags
	TagsManager.AddNativeGameplayTag(TEXT("Character.Traveler"), TEXT("Traveler Character"));
	TagsManager.AddNativeGameplayTag(TEXT("Character.Amber"), TEXT("Amber Character"));
	TagsManager.AddNativeGameplayTag(TEXT("Character.Kaeya"), TEXT("Kaeya Character"));
	TagsManager.AddNativeGameplayTag(TEXT("Character.Lisa"), TEXT("Lisa Character"));

	// Add event tags
	TagsManager.AddNativeGameplayTag(TEXT("Event.DamageDealt"), TEXT("Damage Dealt Event"));
	TagsManager.AddNativeGameplayTag(TEXT("Event.DamageReceived"), TEXT("Damage Received Event"));
	TagsManager.AddNativeGameplayTag(TEXT("Event.HealingReceived"), TEXT("Healing Received Event"));
	TagsManager.AddNativeGameplayTag(TEXT("Event.AbilityActivated"), TEXT("Ability Activated Event"));
	TagsManager.AddNativeGameplayTag(TEXT("Event.AbilityEnded"), TEXT("Ability Ended Event"));

	// Add input tags
	TagsManager.AddNativeGameplayTag(TEXT("Input.Move"), TEXT("Move Input"));
	TagsManager.AddNativeGameplayTag(TEXT("Input.Look"), TEXT("Look Input"));
	TagsManager.AddNativeGameplayTag(TEXT("Input.Jump"), TEXT("Jump Input"));
	TagsManager.AddNativeGameplayTag(TEXT("Input.Sprint"), TEXT("Sprint Input"));
	TagsManager.AddNativeGameplayTag(TEXT("Input.Attack"), TEXT("Attack Input"));
	TagsManager.AddNativeGameplayTag(TEXT("Input.ElementalSkill"), TEXT("Elemental Skill Input"));
	TagsManager.AddNativeGameplayTag(TEXT("Input.ElementalBurst"), TEXT("Elemental Burst Input"));
}
