// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "Abilities/GSAbilityComponent.h"
#include "Weapons/GSWeaponSystem.h"
#include "Combat/GSElementalSystem.h"
#include "GSGameplayTags.generated.h"

UENUM(BlueprintType)
enum class EGSElementType : uint8
{
	None		UMETA(DisplayName = "None"),
	Pyro		UMETA(DisplayName = "Pyro"),
	Hydro		UMETA(DisplayName = "Hydro"),
	Electro		UMETA(DisplayName = "Electro"),
	Cryo		UMETA(DisplayName = "Cryo"),
	Anemo		UMETA(DisplayName = "Anemo"),
	Geo			UMETA(DisplayName = "Geo"),
	Dendro		UMETA(DisplayName = "Dendro")
};

UENUM(BlueprintType)
enum class EGSStatusType : uint8
{
	None		UMETA(DisplayName = "None"),
	Stunned		UMETA(DisplayName = "Stunned"),
	Frozen		UMETA(DisplayName = "Frozen"),
	Burning		UMETA(DisplayName = "Burning"),
	ElectroCharged	UMETA(DisplayName = "Electro-Charged"),
	Wet		UMETA(DisplayName = "Wet"),
	Pyro		UMETA(DisplayName = "Pyro"),
	Cryo		UMETA(DisplayName = "Cryo"),
	Electro		UMETA(DisplayName = "Electro"),
	Overloaded	UMETA(DisplayName = "Overloaded"),
	Superconduct	UMETA(DisplayName = "Superconduct"),
	Swirl		UMETA(DisplayName = "Swirl"),
	Melt		UMETA(DisplayName = "Melt"),
	Vaporize	UMETA(DisplayName = "Vaporize"),
	Bloom		UMETA(DisplayName = "Bloom")
};


UCLASS()
class GENSHIN_API UGSGameplayTags : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSGameplayTags();

	// Element Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag ElementPyro;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag ElementHydro;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag ElementElectro;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag ElementCryo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag ElementAnemo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag ElementGeo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Elements")
	FGameplayTag ElementDendro;

	// Elemental Reactions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionOverloaded;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionSuperconduct;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionElectroCharged;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionSwirl;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionFrozen;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionMelt;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionVaporize;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionBurning;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Reactions")
	FGameplayTag ReactionBloom;

	// Ability Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Abilities")
	FGameplayTag AbilityNormalAttack;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Abilities")
	FGameplayTag AbilityElementalSkill;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Abilities")
	FGameplayTag AbilityElementalBurst;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Abilities")
	FGameplayTag AbilityChargedAttack;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Abilities")
	FGameplayTag AbilityPlungingAttack;

	// Cooldown Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooldowns")
	FGameplayTag CooldownNormalAttack;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooldowns")
	FGameplayTag CooldownElementalSkill;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cooldowns")
	FGameplayTag CooldownElementalBurst;

	// Status Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	FGameplayTag StatusStunned;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	FGameplayTag StatusFrozen;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	FGameplayTag StatusBurning;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	FGameplayTag StatusElectroCharged;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	FGameplayTag StatusWet;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	FGameplayTag StatusPyro;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	FGameplayTag StatusCryo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Status")
	FGameplayTag StatusElectro;

	// Weapon Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	FGameplayTag WeaponSword;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	FGameplayTag WeaponClaymore;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	FGameplayTag WeaponPolearm;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	FGameplayTag WeaponBow;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	FGameplayTag WeaponCatalyst;

	// Character Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Characters")
	FGameplayTag CharacterTraveler;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Characters")
	FGameplayTag CharacterAmber;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Characters")
	FGameplayTag CharacterKaeya;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Characters")
	FGameplayTag CharacterLisa;

	// Event Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Events")
	FGameplayTag EventDamageDealt;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Events")
	FGameplayTag EventDamageReceived;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Events")
	FGameplayTag EventHealingReceived;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Events")
	FGameplayTag EventAbilityActivated;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Events")
	FGameplayTag EventAbilityEnded;

	// Input Tags
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	FGameplayTag InputMove;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	FGameplayTag InputLook;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	FGameplayTag InputJump;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	FGameplayTag InputSprint;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	FGameplayTag InputAttack;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	FGameplayTag InputElementalSkill;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	FGameplayTag InputElementalBurst;

	// Utility functions
	UFUNCTION(BlueprintCallable, Category = "Gameplay Tags")
	FGameplayTag GetElementTag(EGSElementType ElementType) const;

	UFUNCTION(BlueprintCallable, Category = "Gameplay Tags")
	FGameplayTag GetReactionTag(EGSElementalReaction ReactionType) const;

	UFUNCTION(BlueprintCallable, Category = "Gameplay Tags")
	FGameplayTag GetAbilityTag(EGSAbilityType AbilityType) const;

	UFUNCTION(BlueprintCallable, Category = "Gameplay Tags")
	FGameplayTag GetWeaponTag(EGSWeaponType WeaponType) const;

	UFUNCTION(BlueprintCallable, Category = "Gameplay Tags")
	FGameplayTag GetStatusTag(EGSStatusType StatusType) const;

	// Static access
	static const UGSGameplayTags& Get();
	static void InitializeNativeTags();
};
