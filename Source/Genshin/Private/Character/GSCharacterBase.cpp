// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/GSCharacterBase.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet/UGSAttributeSet.h"
#include "Data/GSCharacterData.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayTagsModule.h"
#include "GameplayAbilities/GSGameplayAbility.h"

// Sets default values
AGSCharacterBase::AGSCharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	// Create Ability System Component
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	// Create Attribute Set
	AttributeSet = CreateDefaultSubobject<UUGSAttributeSet>(TEXT("AttributeSet"));

	// Initialize default values
	CharacterElement = EGSCharacterElement::None;
	WeaponType = EGSWeaponType::Sword;
	CharacterLevel = 1;
	CharacterName = TEXT("Unknown");
	CharacterDescription = TEXT("A mysterious character");
}

// Called when the game starts or when spawned
void AGSCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize abilities and attributes
	InitializeAttributes();
	InitializeAbilities();
}

// Called every frame
void AGSCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

// Called to bind functionality to input
void AGSCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

UAbilitySystemComponent* AGSCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AGSCharacterBase::InitializeAbilities()
{
	if (!AbilitySystemComponent || !CharacterData)
	{
		return;
	}

	// Grant abilities from character data
	for (TSubclassOf<UGSGameplayAbility> AbilityClass : CharacterData->Abilities)
	{
		if (AbilityClass)
		{
			FGameplayAbilitySpec AbilitySpec(*AbilityClass, 1, INDEX_NONE, this);
			AbilitySystemComponent->GiveAbility(AbilitySpec);
		}
	}
}

void AGSCharacterBase::InitializeAttributes()
{
	if (!AbilitySystemComponent || !CharacterData)
	{
		return;
	}

	// Apply default attributes from character data
	if (CharacterData->DefaultAttributes)
	{
		FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		EffectContext.AddSourceObject(this);

		FGameplayEffectSpecHandle NewHandle = AbilitySystemComponent->MakeOutgoingSpec(CharacterData->DefaultAttributes, CharacterLevel, EffectContext);
		if (NewHandle.IsValid())
		{
			AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*NewHandle.Data.Get());
		}
	}
}

void AGSCharacterBase::LevelUp()
{
	CharacterLevel++;
	
	// Apply level up effects
	if (CharacterData && CharacterData->LevelUpEffect)
	{
		FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		EffectContext.AddSourceObject(this);

		FGameplayEffectSpecHandle NewHandle = AbilitySystemComponent->MakeOutgoingSpec(CharacterData->LevelUpEffect, CharacterLevel, EffectContext);
		if (NewHandle.IsValid())
		{
			AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*NewHandle.Data.Get());
		}
	}
}

void AGSCharacterBase::SetCharacterData(UGSCharacterData* NewCharacterData)
{
	CharacterData = NewCharacterData;
	
	if (CharacterData)
	{
		CharacterElement = CharacterData->Element;
		WeaponType = CharacterData->WeaponType;
		CharacterName = CharacterData->CharacterName;
		CharacterDescription = CharacterData->CharacterDescription;
		
		// Reinitialize with new data
		InitializeAttributes();
		InitializeAbilities();
	}
}