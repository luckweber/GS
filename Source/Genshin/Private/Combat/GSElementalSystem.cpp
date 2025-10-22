// Fill out your copyright notice in the Description page of Project Settings.

#include "Combat/GSElementalSystem.h"
#include "GameplayTagsModule.h"
#include "GameplayTagsManager.h"
#include "Engine/World.h"

AGSElementalSystem::AGSElementalSystem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGSElementalSystem::BeginPlay()
{
	Super::BeginPlay();
	InitializeElementalSystem();
}

void AGSElementalSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGSElementalSystem::InitializeElementalSystem()
{
	// Initialize elemental tags
	PyroTag = FGameplayTag::RequestGameplayTag(FName("Element.Pyro"));
	HydroTag = FGameplayTag::RequestGameplayTag(FName("Element.Hydro"));
	ElectroTag = FGameplayTag::RequestGameplayTag(FName("Element.Electro"));
	CryoTag = FGameplayTag::RequestGameplayTag(FName("Element.Cryo"));
	AnemoTag = FGameplayTag::RequestGameplayTag(FName("Element.Anemo"));
	GeoTag = FGameplayTag::RequestGameplayTag(FName("Element.Geo"));
	DendroTag = FGameplayTag::RequestGameplayTag(FName("Element.Dendro"));

	// Initialize elemental reactions
	ElementalReactions.Empty();

	// Pyro + Hydro = Vaporize
	FGSElementalReactionData VaporizeData;
	VaporizeData.ReactionType = EGSElementalReaction::Vaporize;
	VaporizeData.FirstElement = PyroTag;
	VaporizeData.SecondElement = HydroTag;
	VaporizeData.DamageMultiplier = 2.0f;
	VaporizeData.Duration = 0.0f;
	ElementalReactions.Add(VaporizeData);

	// Pyro + Cryo = Melt
	FGSElementalReactionData MeltData;
	MeltData.ReactionType = EGSElementalReaction::Melt;
	MeltData.FirstElement = PyroTag;
	MeltData.SecondElement = CryoTag;
	MeltData.DamageMultiplier = 2.0f;
	MeltData.Duration = 0.0f;
	ElementalReactions.Add(MeltData);

	// Pyro + Electro = Overloaded
	FGSElementalReactionData OverloadedData;
	OverloadedData.ReactionType = EGSElementalReaction::Overloaded;
	OverloadedData.FirstElement = PyroTag;
	OverloadedData.SecondElement = ElectroTag;
	OverloadedData.DamageMultiplier = 1.5f;
	OverloadedData.Duration = 0.0f;
	ElementalReactions.Add(OverloadedData);

	// Hydro + Electro = Electro-Charged
	FGSElementalReactionData ElectroChargedData;
	ElectroChargedData.ReactionType = EGSElementalReaction::ElectroCharged;
	ElectroChargedData.FirstElement = HydroTag;
	ElectroChargedData.SecondElement = ElectroTag;
	ElectroChargedData.DamageMultiplier = 1.2f;
	ElectroChargedData.Duration = 3.0f;
	ElementalReactions.Add(ElectroChargedData);

	// Cryo + Electro = Superconduct
	FGSElementalReactionData SuperconductData;
	SuperconductData.ReactionType = EGSElementalReaction::Superconduct;
	SuperconductData.FirstElement = CryoTag;
	SuperconductData.SecondElement = ElectroTag;
	SuperconductData.DamageMultiplier = 1.0f;
	SuperconductData.Duration = 0.0f;
	ElementalReactions.Add(SuperconductData);

	// Hydro + Cryo = Frozen
	FGSElementalReactionData FrozenData;
	FrozenData.ReactionType = EGSElementalReaction::Frozen;
	FrozenData.FirstElement = HydroTag;
	FrozenData.SecondElement = CryoTag;
	FrozenData.DamageMultiplier = 1.0f;
	FrozenData.Duration = 2.0f;
	ElementalReactions.Add(FrozenData);

	// Anemo + Any Element = Swirl
	FGSElementalReactionData SwirlData;
	SwirlData.ReactionType = EGSElementalReaction::Swirl;
	SwirlData.FirstElement = AnemoTag;
	SwirlData.SecondElement = FGameplayTag::EmptyTag;
	SwirlData.DamageMultiplier = 1.0f;
	SwirlData.Duration = 0.0f;
	ElementalReactions.Add(SwirlData);

	// Geo + Any Element = Crystallize
	FGSElementalReactionData CrystallizeData;
	CrystallizeData.ReactionType = EGSElementalReaction::Crystallize;
	CrystallizeData.FirstElement = GeoTag;
	CrystallizeData.SecondElement = FGameplayTag::EmptyTag;
	CrystallizeData.DamageMultiplier = 0.0f;
	CrystallizeData.Duration = 0.0f;
	ElementalReactions.Add(CrystallizeData);

	// Dendro + Pyro = Burning
	FGSElementalReactionData BurningData;
	BurningData.ReactionType = EGSElementalReaction::Burning;
	BurningData.FirstElement = DendroTag;
	BurningData.SecondElement = PyroTag;
	BurningData.DamageMultiplier = 1.0f;
	BurningData.Duration = 5.0f;
	ElementalReactions.Add(BurningData);

	// Dendro + Hydro = Bloom
	FGSElementalReactionData BloomData;
	BloomData.ReactionType = EGSElementalReaction::Bloom;
	BloomData.FirstElement = DendroTag;
	BloomData.SecondElement = HydroTag;
	BloomData.DamageMultiplier = 1.5f;
	BloomData.Duration = 0.0f;
	ElementalReactions.Add(BloomData);
}

EGSElementalReaction AGSElementalSystem::GetElementalReaction(const FGameplayTag& FirstElement, const FGameplayTag& SecondElement) const
{
	for (const FGSElementalReactionData& ReactionData : ElementalReactions)
	{
		if (ReactionData.FirstElement == FirstElement && ReactionData.SecondElement == SecondElement)
		{
			return ReactionData.ReactionType;
		}
		// Check reverse order
		if (ReactionData.FirstElement == SecondElement && ReactionData.SecondElement == FirstElement)
		{
			return ReactionData.ReactionType;
		}
	}

	return EGSElementalReaction::None;
}

FGSElementalReactionData AGSElementalSystem::GetReactionData(EGSElementalReaction ReactionType) const
{
	for (const FGSElementalReactionData& ReactionData : ElementalReactions)
	{
		if (ReactionData.ReactionType == ReactionType)
		{
			return ReactionData;
		}
	}

	return FGSElementalReactionData();
}

void AGSElementalSystem::ApplyElementalReaction(AActor* Target, EGSElementalReaction ReactionType, float BaseDamage, const FGameplayTag& SourceElement)
{
	if (!Target)
	{
		return;
	}

	FGSElementalReactionData ReactionData = GetReactionData(ReactionType);
	if (ReactionData.ReactionType == EGSElementalReaction::None)
	{
		return;
	}

	// Calculate final damage
	float FinalDamage = BaseDamage * ReactionData.DamageMultiplier;

	// Apply damage to target
	// This would typically involve applying a gameplay effect or dealing damage directly
	// For now, we'll just log the reaction
	UE_LOG(LogTemp, Warning, TEXT("Elemental Reaction: %s applied to %s for %f damage"), 
		*UEnum::GetValueAsString(ReactionType), 
		*Target->GetName(), 
		FinalDamage);
}

bool AGSElementalSystem::CanElementsReact(const FGameplayTag& FirstElement, const FGameplayTag& SecondElement) const
{
	return GetElementalReaction(FirstElement, SecondElement) != EGSElementalReaction::None;
}

float AGSElementalSystem::GetElementDamageMultiplier(const FGameplayTag& Element, const FGameplayTag& TargetElement) const
{
	EGSElementalReaction Reaction = GetElementalReaction(Element, TargetElement);
	FGSElementalReactionData ReactionData = GetReactionData(Reaction);
	return ReactionData.DamageMultiplier;
}
