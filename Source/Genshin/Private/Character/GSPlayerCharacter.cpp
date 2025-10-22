// Fill out your copyright notice in the Description page of Project Settings.

#include "Character/GSPlayerCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Inventory/GSInventorySystem.h"
#include "Quest/GSQuestSystem.h"
#include "Combat/GSElementalSystem.h"
#include "AttributeSet/UGSAttributeSet.h"
#include "Abilities/GameplayAbility.h"
#include "GameplayTagsModule.h"
#include "Abilities/GSAbilityComponent.h"
#include "Abilities/GSAdvancedAbilitySystem.h"
#include "Achievements/GSAchievementSystem.h"
#include "Analytics/GSAnalyticsComponent.h"
#include "Analytics/GSAnalyticsSystem.h"
#include "Animation/GSAnimationComponent.h"
#include "Artifacts/GSArtifactSystem.h"
#include "Audio/GSSFXComponent.h"
#include "Balance/GSBalanceComponent.h"
#include "Boss/GSBossSystem.h"
#include "Combat/GSCombatComponent.h"
#include "Combat/GSComboSystem.h"
#include "Constellations/GSConstellationSystem.h"
#include "Cooking/GSCookingSystem.h"
#include "Coop/GSCoopSystem.h"
#include "Crafting/GSCraftingSystem.h"
#include "Debug/GSDebugComponent.h"
#include "Domains/GSDomainSystem.h"
#include "Effects/GSEffectComponent.h"
#include "Events/GSEventSystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Localization/GSLocalizationComponent.h"
#include "Localization/GSLocalizationSystem.h"
#include "Magic/GSMagicSystem.h"
#include "Performance/GSPerformanceComponent.h"
#include "Save/GSSaveSystem.h"
#include "SereniteaPot/GSSereniteaPotSystem.h"
#include "Settings/GSSettingsSystem.h"
#include "SpiralAbyss/GSSpiralAbyssSystem.h"
#include "Talents/GSTalentSystem.h"
#include "Tutorial/GSTutorialComponent.h"
#include "UI/GSCombatUIComponent.h"
#include "VFX/GSVFXComponent.h"
#include "Wish/GSWishSystem.h"

AGSPlayerCharacter::AGSPlayerCharacter()
{
	// Initialize systems
	InventorySystem = CreateDefaultSubobject<AGSInventorySystem>(TEXT("InventorySystem"));
	QuestSystem = CreateDefaultSubobject<AGSQuestSystem>(TEXT("QuestSystem"));
	ElementalSystem = CreateDefaultSubobject<AGSElementalSystem>(TEXT("ElementalSystem"));
	WeaponSystem = CreateDefaultSubobject<AGSWeaponSystem>(TEXT("WeaponSystem"));
	ArtifactSystem = CreateDefaultSubobject<AGSArtifactSystem>(TEXT("ArtifactSystem"));
	ConstellationSystem = CreateDefaultSubobject<AGSConstellationSystem>(TEXT("ConstellationSystem"));
	TalentSystem = CreateDefaultSubobject<AGSTalentSystem>(TEXT("TalentSystem"));
	WishSystem = CreateDefaultSubobject<AGSWishSystem>(TEXT("WishSystem"));
	CookingSystem = CreateDefaultSubobject<AGSCookingSystem>(TEXT("CookingSystem"));
	DomainSystem = CreateDefaultSubobject<AGSDomainSystem>(TEXT("DomainSystem"));
	CraftingSystem = CreateDefaultSubobject<AGSCraftingSystem>(TEXT("CraftingSystem"));
	BossSystem = CreateDefaultSubobject<AGSBossCharacter>(TEXT("BossSystem"));
	SaveSystem = CreateDefaultSubobject<AGSSaveSystem>(TEXT("SaveSystem"));
	SpiralAbyssSystem = CreateDefaultSubobject<AGSSpiralAbyssSystem>(TEXT("SpiralAbyssSystem"));
	EventSystem = CreateDefaultSubobject<AGSEventSystem>(TEXT("EventSystem"));
	SettingsSystem = CreateDefaultSubobject<AGSSettingsSystem>(TEXT("SettingsSystem"));
	LocalizationSystem = CreateDefaultSubobject<AGSLocalizationSystem>(TEXT("LocalizationSystem"));
	AchievementSystem = CreateDefaultSubobject<AGSAchievementSystem>(TEXT("AchievementSystem"));
	SereniteaPotSystem = CreateDefaultSubobject<AGSSereniteaPotSystem>(TEXT("SereniteaPotSystem"));
	CoopSystem = CreateDefaultSubobject<AGSCoopSystem>(TEXT("CoopSystem"));
	AnalyticsSystem = CreateDefaultSubobject<AGSAnalyticsSystem>(TEXT("AnalyticsSystem"));
	ComboSystem = CreateDefaultSubobject<AGSComboSystem>(TEXT("ComboSystem"));
	MagicSystem = CreateDefaultSubobject<AGSMagicSystem>(TEXT("MagicSystem"));
	AdvancedAbilitySystem = CreateDefaultSubobject<AGSAdvancedAbilitySystem>(TEXT("AdvancedAbilitySystem"));

	// Initialize new component-based systems
	CombatComponent = CreateDefaultSubobject<UGSCombatComponent>(TEXT("CombatComponent"));
	EffectComponent = CreateDefaultSubobject<UGSEffectComponent>(TEXT("EffectComponent"));
	AbilityComponent = CreateDefaultSubobject<UGSAbilityComponent>(TEXT("AbilityComponent"));

	// Initialize UI and Visual components
	CombatUIComponent = CreateDefaultSubobject<UGSCombatUIComponent>(TEXT("CombatUIComponent"));
	AnimationComponent = CreateDefaultSubobject<UGSAnimationComponent>(TEXT("AnimationComponent"));
	VFXComponent = CreateDefaultSubobject<UGSVFXComponent>(TEXT("VFXComponent"));

	// Initialize Audio and Balance components
	SFXComponent = CreateDefaultSubobject<UGSFXComponent>(TEXT("SFXComponent"));
	BalanceComponent = CreateDefaultSubobject<UGSBalanceComponent>(TEXT("BalanceComponent"));

	// Initialize Tutorial and Performance components
	TutorialComponent = CreateDefaultSubobject<UGSTutorialComponent>(TEXT("TutorialComponent"));
	PerformanceComponent = CreateDefaultSubobject<UGSPerformanceComponent>(TEXT("PerformanceComponent"));

	// Initialize Debug, Analytics and Localization components
	DebugComponent = CreateDefaultSubobject<UGSDebugComponent>(TEXT("DebugComponent"));
	AnalyticsComponent = CreateDefaultSubobject<UGSAnalyticsComponent>(TEXT("AnalyticsComponent"));
	LocalizationComponent = CreateDefaultSubobject<UGSLocalizationComponent>(TEXT("LocalizationComponent"));

	// Initialize player stats
	AdventureRank = 1;
	AdventureExperience = 0;
	Resin = 160;
	MaxResin = 160;

	// Initialize stamina
	StaminaRegenRate = 10.0f;
	StaminaRegenDelay = 2.0f;
	LastStaminaUseTime = 0.0f;

	// Initialize energy
	EnergyRegenRate = 5.0f;
}

void AGSPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AGSPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Regenerate stamina and energy
	RegenerateStamina(DeltaTime);
	RegenerateEnergy(DeltaTime);
	RegenerateResin(DeltaTime);
}

void AGSPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Attack
		if (AttackAction)
		{
			EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AGSPlayerCharacter::Attack);
		}

		// Elemental Skill
		if (ElementalSkillAction)
		{
			EnhancedInputComponent->BindAction(ElementalSkillAction, ETriggerEvent::Started, this, &AGSPlayerCharacter::ElementalSkill);
		}

		// Elemental Burst
		if (ElementalBurstAction)
		{
			EnhancedInputComponent->BindAction(ElementalBurstAction, ETriggerEvent::Started, this, &AGSPlayerCharacter::ElementalBurst);
		}

		// Sprint
		if (SprintAction)
		{
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AGSPlayerCharacter::Sprint);
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AGSPlayerCharacter::StopSprinting);
		}

		// Interact
		if (InteractAction)
		{
			EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &AGSPlayerCharacter::Interact);
		}

		// Open Inventory
		if (OpenInventoryAction)
		{
			EnhancedInputComponent->BindAction(OpenInventoryAction, ETriggerEvent::Started, this, &AGSPlayerCharacter::OpenInventory);
		}

		// Open Quest Log
		if (OpenQuestLogAction)
		{
			EnhancedInputComponent->BindAction(OpenQuestLogAction, ETriggerEvent::Started, this, &AGSPlayerCharacter::OpenQuestLog);
		}
	}
}

void AGSPlayerCharacter::Attack()
{
	// Try to activate attack ability
	if (AbilitySystemComponent)
	{
		FGameplayTag AttackTag = FGameplayTag::RequestGameplayTag(FName("Ability.Attack"));
		AbilitySystemComponent->TryActivateAbilitiesByTag(FGameplayTagContainer(AttackTag));
	}
}

void AGSPlayerCharacter::ElementalSkill()
{
	// Try to activate elemental skill ability
	if (AbilitySystemComponent)
	{
		FGameplayTag ElementalSkillTag = FGameplayTag::RequestGameplayTag(FName("Ability.ElementalSkill"));
		AbilitySystemComponent->TryActivateAbilitiesByTag(FGameplayTagContainer(ElementalSkillTag));
	}
}

void AGSPlayerCharacter::ElementalBurst()
{
	// Try to activate elemental burst ability
	if (AbilitySystemComponent)
	{
		FGameplayTag ElementalBurstTag = FGameplayTag::RequestGameplayTag(FName("Ability.ElementalBurst"));
		AbilitySystemComponent->TryActivateAbilitiesByTag(FGameplayTagContainer(ElementalBurstTag));
	}
}

void AGSPlayerCharacter::Sprint()
{
	// Start sprinting
	GetCharacterMovement()->MaxWalkSpeed = 600.0f;
	
	// Use stamina while sprinting
	if (CanUseStamina(10.0f))
	{
		UseStamina(10.0f);
	}
}

void AGSPlayerCharacter::StopSprinting()
{
	// Stop sprinting
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
}

void AGSPlayerCharacter::Interact()
{
	// Handle interaction with objects
	UE_LOG(LogTemp, Warning, TEXT("Player is trying to interact"));
}

void AGSPlayerCharacter::OpenInventory()
{
	// Open inventory UI
	UE_LOG(LogTemp, Warning, TEXT("Opening inventory"));
}

void AGSPlayerCharacter::OpenQuestLog()
{
	// Open quest log UI
	UE_LOG(LogTemp, Warning, TEXT("Opening quest log"));
}

bool AGSPlayerCharacter::CanUseStamina(float Cost) const
{
	if (UUGSAttributeSet* AttrSet = GetGSAttributeSetFromActorInfo())
	{
		return AttrSet->GetStamina() >= Cost;
	}
	return false;
}

bool AGSPlayerCharacter::UseStamina(float Cost)
{
	if (CanUseStamina(Cost))
	{
		if (UUGSAttributeSet* AttrSet = GetGSAttributeSetFromActorInfo())
		{
		float CurrentStamina = AttrSet->GetStamina();
		AttrSet->SetStamina(CurrentStamina - Cost);
			LastStaminaUseTime = GetWorld()->GetTimeSeconds();
			return true;
		}
	}
	return false;
}

void AGSPlayerCharacter::RegenerateStamina(float DeltaTime)
{
	if (UUGSAttributeSet* AttrSet = GetGSAttributeSetFromActorInfo())
	{
		float CurrentStamina = AttrSet->GetStamina();
		float MaxStamina = AttrSet->GetMaxStamina();
		
		if (CurrentStamina < MaxStamina)
		{
			float TimeSinceLastUse = GetWorld()->GetTimeSeconds() - LastStaminaUseTime;
			if (TimeSinceLastUse >= StaminaRegenDelay)
			{
				float NewStamina = FMath::Min(MaxStamina, CurrentStamina + (StaminaRegenRate * DeltaTime));
				AttrSet->SetStamina(NewStamina);
			}
		}
	}
}

bool AGSPlayerCharacter::CanUseEnergy(float Cost) const
{
	if (UUGSAttributeSet* AttrSet = GetGSAttributeSetFromActorInfo())
	{
		return AttrSet->GetEnergy() >= Cost;
	}
	return false;
}

bool AGSPlayerCharacter::UseEnergy(float Cost)
{
	if (CanUseEnergy(Cost))
	{
		if (UUGSAttributeSet* AttrSet = GetGSAttributeSetFromActorInfo())
		{
		float CurrentEnergy = AttrSet->GetEnergy();
		AttrSet->SetEnergy(CurrentEnergy - Cost);
			return true;
		}
	}
	return false;
}

void AGSPlayerCharacter::RegenerateEnergy(float DeltaTime)
{
	if (UUGSAttributeSet* AttrSet = GetGSAttributeSetFromActorInfo())
	{
		float CurrentEnergy = AttrSet->GetEnergy();
		float MaxEnergy = AttrSet->GetMaxEnergy();
		
		if (CurrentEnergy < MaxEnergy)
		{
			float NewEnergy = FMath::Min(MaxEnergy, CurrentEnergy + (EnergyRegenRate * DeltaTime));
			AttrSet->SetEnergy(NewEnergy);
		}
	}
}

void AGSPlayerCharacter::AddAdventureExperience(int32 Amount)
{
	AdventureExperience += Amount;
	
	// Check if we should level up
	int32 ExpNeededForNextLevel = AdventureRank * 1000; // Simple formula
	if (AdventureExperience >= ExpNeededForNextLevel)
	{
		LevelUpAdventureRank();
	}
}

void AGSPlayerCharacter::LevelUpAdventureRank()
{
	AdventureRank++;
	AdventureExperience = 0;
	
	// Apply level up bonuses
	if (UUGSAttributeSet* AttrSet = GetGSAttributeSetFromActorInfo())
	{
		// Increase max stamina
		float CurrentMaxStamina = AttrSet->GetMaxStamina();
		AttrSet->SetMaxStamina(CurrentMaxStamina + 10.0f);
		
		// Increase max energy
		float CurrentMaxEnergy = AttrSet->GetMaxEnergy();
		AttrSet->SetMaxEnergy(CurrentMaxEnergy + 5.0f);
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Adventure Rank increased to %d"), AdventureRank);
}

void AGSPlayerCharacter::AddResin(int32 Amount)
{
	Resin = FMath::Min(MaxResin, Resin + Amount);
}

bool AGSPlayerCharacter::SpendResin(int32 Amount)
{
	if (Resin >= Amount)
	{
		Resin -= Amount;
		return true;
	}
	return false;
}

void AGSPlayerCharacter::RegenerateResin(float DeltaTime)
{
	// Resin regenerates at 1 per 8 minutes (480 seconds)
	if (Resin < MaxResin)
	{
		static float ResinRegenTime = 0.0f;
		ResinRegenTime += DeltaTime;
		
		if (ResinRegenTime >= 480.0f) // 8 minutes
		{
			AddResin(1);
			ResinRegenTime = 0.0f;
		}
	}
}

UUGSAttributeSet* AGSPlayerCharacter::GetGSAttributeSetFromActorInfo() const
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponent())
	{
		return const_cast<UUGSAttributeSet*>(ASC->GetSet<UUGSAttributeSet>());
	}
	return nullptr;
}
