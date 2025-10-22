// Fill out your copyright notice in the Description page of Project Settings.

#include "Abilities/GSAdvancedAbilitySystem.h"
#include "GameplayTagsModule.h"
#include "Abilities/GSAbilityComponent.h"
#include "Engine/World.h"

AGSAdvancedAbilitySystem::AGSAdvancedAbilitySystem()
{
	PrimaryActorTick.bCanEverTick = true;
	TotalAbilityPoints = 0;
	AvailableAbilityPoints = 0;
	SpentAbilityPoints = 0;
	bEnableAbilitySystem = true;
	bEnableAbilityTrees = true;
	bEnableAbilityUpgrades = true;
	bEnablePassiveAbilities = true;
	bEnableUltimateAbilities = true;
	DefaultAbilityPoints = 10;
	MaxAbilityPoints = 1000;
}

void AGSAdvancedAbilitySystem::BeginPlay()
{
	Super::BeginPlay();
	InitializeAbilitySystem();
}

void AGSAdvancedAbilitySystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bEnableAbilitySystem)
	{
		UpdateAbilityStates();
		CheckAbilityRequirements();
		CalculateAbilityPoints();
	}
}

void AGSAdvancedAbilitySystem::InitializeAbilitySystem()
{
	// Initialize default ability trees
	FGSAbilityTree CombatTree;
	CombatTree.TreeName = TEXT("Combat");
	CombatTree.TreeDescription = TEXT("Combat abilities and skills");
	CombatTree.TreeCategory = EGSAbilityCategory::Combat;
	CombatTree.MaxPoints = 100;
	CombatTree.CurrentPoints = 0;
	CombatTree.AvailablePoints = 0;
	CombatTree.bIsUnlocked = true;
	AbilityTrees.Add(CombatTree);

	FGSAbilityTree MagicTree;
	MagicTree.TreeName = TEXT("Magic");
	MagicTree.TreeDescription = TEXT("Magic abilities and spells");
	MagicTree.TreeCategory = EGSAbilityCategory::Magic;
	MagicTree.MaxPoints = 100;
	MagicTree.CurrentPoints = 0;
	MagicTree.AvailablePoints = 0;
	MagicTree.bIsUnlocked = true;
	AbilityTrees.Add(MagicTree);

	FGSAbilityTree SupportTree;
	SupportTree.TreeName = TEXT("Support");
	SupportTree.TreeDescription = TEXT("Support abilities and buffs");
	SupportTree.TreeCategory = EGSAbilityCategory::Support;
	SupportTree.MaxPoints = 100;
	SupportTree.CurrentPoints = 0;
	SupportTree.AvailablePoints = 0;
	SupportTree.bIsUnlocked = true;
	AbilityTrees.Add(SupportTree);

	// Initialize default abilities
	FGSAdvancedAbility Fireball;
	Fireball.AbilityName = TEXT("Fireball");
	Fireball.AbilityDescription = TEXT("A basic fire spell");
	Fireball.AbilityCategory = EGSAbilityCategory::Magic;
	Fireball.AbilityType = EGSAdvancedAbilityType::Active;
	Fireball.AbilityRank = EGSAbilityRank::Novice;
	Fireball.AbilityTag = FGameplayTag::RequestGameplayTag(TEXT("Ability.Fireball"));
	Fireball.ElementTag = FGameplayTag::RequestGameplayTag(TEXT("Element.Pyro"));
	Fireball.BaseDamage = 50.0f;
	Fireball.BaseCooldown = 5.0f;
	Fireball.BaseManaCost = 20.0f;
	Fireball.BaseRange = 300.0f;
	Fireball.BaseDuration = 0.0f;
	Fireball.MaxLevel = 10;
	Fireball.CurrentLevel = 0;
	Fireball.UpgradePoints = 0;
	Fireball.bIsUnlocked = false;
	Fireball.bIsActive = false;
	Fireball.bCanUpgrade = true;
	UnlockedAbilities.Add(Fireball);

	FGSAdvancedAbility Heal;
	Heal.AbilityName = TEXT("Heal");
	Heal.AbilityDescription = TEXT("A basic healing spell");
	Heal.AbilityCategory = EGSAbilityCategory::Support;
	Heal.AbilityType = EGSAdvancedAbilityType::Active;
	Heal.AbilityRank = EGSAbilityRank::Novice;
	Heal.AbilityTag = FGameplayTag::RequestGameplayTag(TEXT("Ability.Heal"));
	Heal.ElementTag = FGameplayTag::RequestGameplayTag(TEXT("Element.Arcane"));
	Heal.BaseDamage = -30.0f; // Negative damage = healing
	Heal.BaseCooldown = 8.0f;
	Heal.BaseManaCost = 25.0f;
	Heal.BaseRange = 200.0f;
	Heal.BaseDuration = 0.0f;
	Heal.MaxLevel = 10;
	Heal.CurrentLevel = 0;
	Heal.UpgradePoints = 0;
	Heal.bIsUnlocked = false;
	Heal.bIsActive = false;
	Heal.bCanUpgrade = true;
	UnlockedAbilities.Add(Heal);

	// Set initial ability points
	TotalAbilityPoints = DefaultAbilityPoints;
	AvailableAbilityPoints = DefaultAbilityPoints;
	SpentAbilityPoints = 0;

	UE_LOG(LogTemp, Warning, TEXT("Advanced ability system initialized"));
}

void AGSAdvancedAbilitySystem::UpdateAbilityStates()
{
	// Update ability states based on current conditions
	for (FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		// Check if ability can be activated
		if (Ability.bIsUnlocked && CanActivateAbility(Ability.AbilityName))
		{
			// Ability is available for activation
		}
		else
		{
			// Ability is not available
			if (Ability.bIsActive)
			{
				DeactivateAbility(Ability.AbilityName);
			}
		}
	}
}

void AGSAdvancedAbilitySystem::CheckAbilityRequirements()
{
	// Check if any abilities can be unlocked based on requirements
	for (FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (!Ability.bIsUnlocked && CanUnlockAbility(Ability.AbilityName))
		{
			// Ability can be unlocked
			// This would typically show a notification or update UI
		}
	}
}

void AGSAdvancedAbilitySystem::CalculateAbilityPoints()
{
	// Calculate total ability points
	TotalAbilityPoints = AvailableAbilityPoints + SpentAbilityPoints;
	
	// Broadcast points changed
	OnAbilityPointsChanged.Broadcast(TotalAbilityPoints, AvailableAbilityPoints);
}

bool AGSAdvancedAbilitySystem::UnlockAbility(const FString& AbilityName)
{
	if (!bEnableAbilitySystem)
	{
		return false;
	}

	// Find ability
	for (FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if already unlocked
			if (Ability.bIsUnlocked)
			{
				return false;
			}

			// Check if can unlock
			if (!CanUnlockAbility(AbilityName))
			{
				return false;
			}

			// Unlock ability
			Ability.bIsUnlocked = true;
			OnAbilityUnlocked.Broadcast(AbilityName);
			UE_LOG(LogTemp, Warning, TEXT("Ability unlocked: %s"), *AbilityName);
			return true;
		}
	}

	return false;
}

bool AGSAdvancedAbilitySystem::LockAbility(const FString& AbilityName)
{
	if (!bEnableAbilitySystem)
	{
		return false;
	}

	// Find ability
	for (FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if already locked
			if (!Ability.bIsUnlocked)
			{
				return false;
			}

			// Deactivate if active
			if (Ability.bIsActive)
			{
				DeactivateAbility(AbilityName);
			}

			// Lock ability
			Ability.bIsUnlocked = false;
			OnAbilityLocked.Broadcast(AbilityName);
			UE_LOG(LogTemp, Warning, TEXT("Ability locked: %s"), *AbilityName);
			return true;
		}
	}

	return false;
}

bool AGSAdvancedAbilitySystem::ActivateAbility(const FString& AbilityName)
{
	if (!bEnableAbilitySystem)
	{
		return false;
	}

	// Find ability
	for (FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if already active
			if (Ability.bIsActive)
			{
				return false;
			}

			// Check if can activate
			if (!CanActivateAbility(AbilityName))
			{
				return false;
			}

			// Activate ability
			Ability.bIsActive = true;
			ActiveAbilities.Add(Ability);
			OnAbilityActivated.Broadcast(AbilityName);
			UE_LOG(LogTemp, Warning, TEXT("Ability activated: %s"), *AbilityName);
			return true;
		}
	}

	return false;
}

bool AGSAdvancedAbilitySystem::DeactivateAbility(const FString& AbilityName)
{
	if (!bEnableAbilitySystem)
	{
		return false;
	}

	// Find ability
	for (FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if already inactive
			if (!Ability.bIsActive)
			{
				return false;
			}

			// Deactivate ability
			Ability.bIsActive = false;
			ActiveAbilities.RemoveAll([AbilityName](const FGSAdvancedAbility& ActiveAbility) {
				return ActiveAbility.AbilityName == AbilityName;
			});
			OnAbilityDeactivated.Broadcast(AbilityName);
			UE_LOG(LogTemp, Warning, TEXT("Ability deactivated: %s"), *AbilityName);
			return true;
		}
	}

	return false;
}

bool AGSAdvancedAbilitySystem::ToggleAbility(const FString& AbilityName)
{
	if (!bEnableAbilitySystem)
	{
		return false;
	}

	// Find ability
	for (FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			if (Ability.bIsActive)
			{
				return DeactivateAbility(AbilityName);
			}
			else
			{
				return ActivateAbility(AbilityName);
			}
		}
	}

	return false;
}

bool AGSAdvancedAbilitySystem::UpgradeAbility(const FString& AbilityName, int32 UpgradeLevel)
{
	if (!bEnableAbilitySystem || !bEnableAbilityUpgrades)
	{
		return false;
	}

	// Find ability
	for (FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if can upgrade
			if (!CanUpgradeAbility(AbilityName))
			{
				return false;
			}

			// Check if upgrade level is valid
			if (Ability.CurrentLevel + UpgradeLevel > Ability.MaxLevel)
			{
				return false;
			}

			// Check if has enough points
			int32 UpgradeCost = GetAbilityUpgradeCost(AbilityName, UpgradeLevel);
			if (AvailableAbilityPoints < UpgradeCost)
			{
				return false;
			}

			// Upgrade ability
			Ability.CurrentLevel += UpgradeLevel;
			Ability.UpgradePoints += UpgradeLevel;
			SpendAbilityPoints(UpgradeCost);
			OnAbilityUpgraded.Broadcast(AbilityName, Ability.CurrentLevel);
			UE_LOG(LogTemp, Warning, TEXT("Ability upgraded: %s to level %d"), *AbilityName, Ability.CurrentLevel);
			return true;
		}
	}

	return false;
}

bool AGSAdvancedAbilitySystem::CanUpgradeAbility(const FString& AbilityName) const
{
	// Find ability
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if ability is unlocked
			if (!Ability.bIsUnlocked)
			{
				return false;
			}

			// Check if can upgrade
			if (!Ability.bCanUpgrade)
			{
				return false;
			}

			// Check if not at max level
			if (Ability.CurrentLevel >= Ability.MaxLevel)
			{
				return false;
			}

			// Check if has enough points
			int32 UpgradeCost = GetAbilityUpgradeCost(AbilityName, 1);
			if (AvailableAbilityPoints < UpgradeCost)
			{
				return false;
			}

			return true;
		}
	}

	return false;
}

int32 AGSAdvancedAbilitySystem::GetAbilityUpgradeCost(const FString& AbilityName, int32 UpgradeLevel) const
{
	// Find ability
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Calculate upgrade cost based on current level
			int32 BaseCost = 1;
			int32 LevelCost = Ability.CurrentLevel + 1;
			return BaseCost + (LevelCost * UpgradeLevel);
		}
	}

	return 0;
}

bool AGSAdvancedAbilitySystem::IsAbilityUnlocked(const FString& AbilityName) const
{
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			return Ability.bIsUnlocked;
		}
	}
	return false;
}

bool AGSAdvancedAbilitySystem::IsAbilityActive(const FString& AbilityName) const
{
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			return Ability.bIsActive;
		}
	}
	return false;
}

bool AGSAdvancedAbilitySystem::CanUnlockAbility(const FString& AbilityName) const
{
	// Find ability
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if already unlocked
			if (Ability.bIsUnlocked)
			{
				return false;
			}

			// Check requirements
			return CheckAbilityRequirements(Ability);
		}
	}

	return false;
}

bool AGSAdvancedAbilitySystem::CanActivateAbility(const FString& AbilityName) const
{
	// Find ability
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			// Check if unlocked
			if (!Ability.bIsUnlocked)
			{
				return false;
			}

			// Check if already active
			if (Ability.bIsActive)
			{
				return false;
			}

			// Check ability type specific requirements
			if (Ability.AbilityType == EGSAdvancedAbilityType::Passive)
			{
				// Passive abilities can always be activated if unlocked
				return true;
			}
			else if (Ability.AbilityType == EGSAdvancedAbilityType::Ultimate)
			{
				// Ultimate abilities have special requirements
				// This would typically check for ultimate points or special conditions
				return true;
			}
			else
			{
				// Active abilities can be activated if unlocked
				return true;
			}
		}
	}

	return false;
}

int32 AGSAdvancedAbilitySystem::GetAbilityLevel(const FString& AbilityName) const
{
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			return Ability.CurrentLevel;
		}
	}
	return 0;
}

int32 AGSAdvancedAbilitySystem::GetAbilityMaxLevel(const FString& AbilityName) const
{
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			return Ability.MaxLevel;
		}
	}
	return 0;
}

FGSAdvancedAbility AGSAdvancedAbilitySystem::GetAbility(const FString& AbilityName) const
{
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityName == AbilityName)
		{
			return Ability;
		}
	}
	return FGSAdvancedAbility();
}

TArray<FGSAdvancedAbility> AGSAdvancedAbilitySystem::GetAbilitiesByCategory(EGSAbilityCategory Category) const
{
	TArray<FGSAdvancedAbility> FoundAbilities;
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityCategory == Category)
		{
			FoundAbilities.Add(Ability);
		}
	}
	return FoundAbilities;
}

TArray<FGSAdvancedAbility> AGSAdvancedAbilitySystem::GetAbilitiesByType(EGSAdvancedAbilityType Type) const
{
	TArray<FGSAdvancedAbility> FoundAbilities;
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityType == Type)
		{
			FoundAbilities.Add(Ability);
		}
	}
	return FoundAbilities;
}

TArray<FGSAdvancedAbility> AGSAdvancedAbilitySystem::GetAbilitiesByRank(EGSAbilityRank Rank) const
{
	TArray<FGSAdvancedAbility> FoundAbilities;
	for (const FGSAdvancedAbility& Ability : UnlockedAbilities)
	{
		if (Ability.AbilityRank == Rank)
		{
			FoundAbilities.Add(Ability);
		}
	}
	return FoundAbilities;
}

FGSAbilityTree AGSAdvancedAbilitySystem::GetAbilityTree(const FString& TreeName) const
{
	for (const FGSAbilityTree& Tree : AbilityTrees)
	{
		if (Tree.TreeName == TreeName)
		{
			return Tree;
		}
	}
	return FGSAbilityTree();
}

bool AGSAdvancedAbilitySystem::UnlockAbilityTree(const FString& TreeName)
{
	if (!bEnableAbilitySystem || !bEnableAbilityTrees)
	{
		return false;
	}

	// Find tree
	for (FGSAbilityTree& Tree : AbilityTrees)
	{
		if (Tree.TreeName == TreeName)
		{
			// Check if already unlocked
			if (Tree.bIsUnlocked)
			{
				return false;
			}

			// Check if can unlock
			if (!CanUnlockAbilityTree(TreeName))
			{
				return false;
			}

			// Unlock tree
			Tree.bIsUnlocked = true;
			OnAbilityTreeUnlocked.Broadcast(TreeName);
			UE_LOG(LogTemp, Warning, TEXT("Ability tree unlocked: %s"), *TreeName);
			return true;
		}
	}

	return false;
}

bool AGSAdvancedAbilitySystem::CanUnlockAbilityTree(const FString& TreeName) const
{
	// Find tree
	for (const FGSAbilityTree& Tree : AbilityTrees)
	{
		if (Tree.TreeName == TreeName)
		{
			// Check if already unlocked
			if (Tree.bIsUnlocked)
			{
				return false;
			}

			// Check requirements
			return CheckAbilityTreeRequirements(Tree);
		}
	}

	return false;
}

void AGSAdvancedAbilitySystem::AddAbilityPoints(int32 Points)
{
	AvailableAbilityPoints += Points;
	CalculateAbilityPoints();
	UE_LOG(LogTemp, Warning, TEXT("Added %d ability points"), Points);
}

void AGSAdvancedAbilitySystem::SpendAbilityPoints(int32 Points)
{
	AvailableAbilityPoints = FMath::Max(0, AvailableAbilityPoints - Points);
	SpentAbilityPoints += Points;
	CalculateAbilityPoints();
}

void AGSAdvancedAbilitySystem::RefundAbilityPoints(int32 Points)
{
	SpentAbilityPoints = FMath::Max(0, SpentAbilityPoints - Points);
	AvailableAbilityPoints += Points;
	CalculateAbilityPoints();
}

void AGSAdvancedAbilitySystem::AddAbility(const FGSAdvancedAbility& NewAbility)
{
	// Check if ability already exists
	for (int32 i = 0; i < UnlockedAbilities.Num(); i++)
	{
		if (UnlockedAbilities[i].AbilityName == NewAbility.AbilityName)
		{
			UnlockedAbilities[i] = NewAbility;
			return;
		}
	}

	// Add new ability
	UnlockedAbilities.Add(NewAbility);
}

void AGSAdvancedAbilitySystem::RemoveAbility(const FString& AbilityName)
{
	UnlockedAbilities.RemoveAll([AbilityName](const FGSAdvancedAbility& Ability) {
		return Ability.AbilityName == AbilityName;
	});
	ActiveAbilities.RemoveAll([AbilityName](const FGSAdvancedAbility& Ability) {
		return Ability.AbilityName == AbilityName;
	});
}

void AGSAdvancedAbilitySystem::UpdateAbility(const FString& AbilityName, const FGSAdvancedAbility& NewAbility)
{
	for (int32 i = 0; i < UnlockedAbilities.Num(); i++)
	{
		if (UnlockedAbilities[i].AbilityName == AbilityName)
		{
			UnlockedAbilities[i] = NewAbility;
			return;
		}
	}
}

void AGSAdvancedAbilitySystem::AddAbilityTree(const FGSAbilityTree& NewTree)
{
	// Check if tree already exists
	for (int32 i = 0; i < AbilityTrees.Num(); i++)
	{
		if (AbilityTrees[i].TreeName == NewTree.TreeName)
		{
			AbilityTrees[i] = NewTree;
			return;
		}
	}

	// Add new tree
	AbilityTrees.Add(NewTree);
}

void AGSAdvancedAbilitySystem::RemoveAbilityTree(const FString& TreeName)
{
	AbilityTrees.RemoveAll([TreeName](const FGSAbilityTree& Tree) {
		return Tree.TreeName == TreeName;
	});
}

void AGSAdvancedAbilitySystem::UpdateAbilityTree(const FString& TreeName, const FGSAbilityTree& NewTree)
{
	for (int32 i = 0; i < AbilityTrees.Num(); i++)
	{
		if (AbilityTrees[i].TreeName == TreeName)
		{
			AbilityTrees[i] = NewTree;
			return;
		}
	}
}

bool AGSAdvancedAbilitySystem::ValidateAbility(const FGSAdvancedAbility& Ability) const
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

	// Check if max level is valid
	if (Ability.MaxLevel <= 0)
	{
		return false;
	}

	// Check if base values are valid
	if (Ability.BaseDamage < 0.0f)
	{
		return false;
	}

	if (Ability.BaseCooldown < 0.0f)
	{
		return false;
	}

	if (Ability.BaseManaCost < 0.0f)
	{
		return false;
	}

	return true;
}

bool AGSAdvancedAbilitySystem::ValidateAbilityTree(const FGSAbilityTree& Tree) const
{
	// Check if tree is valid
	if (Tree.TreeName.IsEmpty())
	{
		return false;
	}

	// Check if max points is valid
	if (Tree.MaxPoints <= 0)
	{
		return false;
	}

	// Validate each ability
	for (const FGSAdvancedAbility& Ability : Tree.Abilities)
	{
		if (!ValidateAbility(Ability))
		{
			return false;
		}
	}

	return true;
}

bool AGSAdvancedAbilitySystem::CheckAbilityRequirements(const FGSAdvancedAbility& Ability) const
{
	// Check each requirement
	for (const FGSAbilityRequirement& Requirement : Ability.Requirements)
	{
		if (Requirement.bIsRequired)
		{
			// Check level requirement
			if (Requirement.RequiredLevel > 0)
			{
				// This would typically check character level
				// For now, assume always true
			}

			// Check points requirement
			if (Requirement.RequiredPoints > 0)
			{
				if (AvailableAbilityPoints < Requirement.RequiredPoints)
				{
					return false;
				}
			}

			// Check prerequisite requirement
			if (Requirement.bIsPrerequisite)
			{
				// This would typically check if prerequisite ability is unlocked
				// For now, assume always true
			}

			// Check required tags
			if (!Requirement.RequiredTags.IsEmpty())
			{
				// This would typically check against character tags
				// For now, assume always true
			}
		}
	}

	return true;
}

bool AGSAdvancedAbilitySystem::CheckAbilityTreeRequirements(const FGSAbilityTree& Tree) const
{
	// Check required tags
	if (!Tree.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}
