// Fill out your copyright notice in the Description page of Project Settings.

#include "Achievements/GSAchievementSystem.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

UGSAchievementData::UGSAchievementData()
{
	AchievementID = TEXT("Unknown");
	AchievementName = TEXT("Unknown Achievement");
	AchievementDescription = TEXT("A mysterious achievement");
	AchievementType = EGSAchievementType::Progress;
	Rarity = EGSAchievementRarity::Common;
	Category = TEXT("General");
	RequiredProgress = 1;
	RequiredAdventureRank = 1;
	bIsHidden = false;
	bIsSecret = false;
	bIsRepeatable = false;
	MaxCompletions = 1;
}

AGSAchievementSystem::AGSAchievementSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	TotalAchievementPoints = 0;
	AchievementLevel = 1;
	AchievementExperience = 0;
}

void AGSAchievementSystem::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize achievement categories
	AchievementCategories.Add(TEXT("General"));
	AchievementCategories.Add(TEXT("Combat"));
	AchievementCategories.Add(TEXT("Exploration"));
	AchievementCategories.Add(TEXT("Collection"));
	AchievementCategories.Add(TEXT("Social"));
	AchievementCategories.Add(TEXT("Special"));
}

void AGSAchievementSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSAchievementSystem::UpdateAchievementProgress(const FString& AchievementID, int32 Progress)
{
	// Find achievement data
	UGSAchievementData* AchievementData = GetAchievementData(AchievementID);
	if (!AchievementData)
	{
		return false;
	}

	// Check if can unlock achievement
	if (!CanUnlockAchievement(AchievementID))
	{
		return false;
	}

	// Find or create progress entry
	FGSAchievementProgress* ProgressEntry = nullptr;
	for (FGSAchievementProgress& ProgressItem : PlayerProgress)
	{
		if (ProgressItem.AchievementID == AchievementID)
		{
			ProgressEntry = &ProgressItem;
			break;
		}
	}

	if (!ProgressEntry)
	{
		FGSAchievementProgress NewProgress;
		NewProgress.AchievementID = AchievementID;
		NewProgress.CurrentProgress = 0;
		NewProgress.RequiredProgress = AchievementData->RequiredProgress;
		NewProgress.Status = EGSAchievementStatus::Unlocked;
		NewProgress.UnlockDate = FDateTime::Now();
		PlayerProgress.Add(NewProgress);
		ProgressEntry = &PlayerProgress.Last();
		
		OnAchievementUnlocked.Broadcast(AchievementID);
	}

	// Update progress
	ProgressEntry->CurrentProgress = FMath::Min(ProgressEntry->CurrentProgress + Progress, ProgressEntry->RequiredProgress);

	// Check if achievement is completed
	if (ProgressEntry->CurrentProgress >= ProgressEntry->RequiredProgress && ProgressEntry->Status != EGSAchievementStatus::Completed)
	{
		ProgressEntry->Status = EGSAchievementStatus::Completed;
		ProgressEntry->CompletionDate = FDateTime::Now();
		CompletedAchievements.Add(AchievementID);
		OnAchievementCompleted.Broadcast(AchievementID);
	}

	// Broadcast progress updated
	OnAchievementProgressUpdated.Broadcast(AchievementID);

	return true;
}

bool AGSAchievementSystem::UpdateAchievementProgressByType(EGSAchievementType AchievementType, int32 Progress)
{
	bool bUpdated = false;
	
	for (UGSAchievementData* Achievement : AvailableAchievements)
	{
		if (Achievement && Achievement->AchievementType == AchievementType)
		{
			if (UpdateAchievementProgress(Achievement->AchievementID, Progress))
			{
				bUpdated = true;
			}
		}
	}
	
	return bUpdated;
}

bool AGSAchievementSystem::CompleteAchievement(const FString& AchievementID)
{
	// Find achievement data
	UGSAchievementData* AchievementData = GetAchievementData(AchievementID);
	if (!AchievementData)
	{
		return false;
	}

	// Check if can complete achievement
	if (!CanCompleteAchievement(AchievementID))
	{
		return false;
	}

	// Find progress entry
	for (FGSAchievementProgress& ProgressEntry : PlayerProgress)
	{
		if (ProgressEntry.AchievementID == AchievementID)
		{
			ProgressEntry.Status = EGSAchievementStatus::Completed;
			ProgressEntry.CompletionDate = FDateTime::Now();
			CompletedAchievements.Add(AchievementID);
			OnAchievementCompleted.Broadcast(AchievementID);
			return true;
		}
	}

	return false;
}

bool AGSAchievementSystem::ClaimAchievement(const FString& AchievementID)
{
	// Find achievement data
	UGSAchievementData* AchievementData = GetAchievementData(AchievementID);
	if (!AchievementData)
	{
		return false;
	}

	// Check if can claim achievement
	if (!CanClaimAchievement(AchievementID))
	{
		return false;
	}

	// Find progress entry
	for (FGSAchievementProgress& ProgressEntry : PlayerProgress)
	{
		if (ProgressEntry.AchievementID == AchievementID)
		{
			ProgressEntry.Status = EGSAchievementStatus::Claimed;
			ProgressEntry.ClaimDate = FDateTime::Now();
			ClaimedAchievements.Add(AchievementID);
			
			// Give rewards
			for (const FGSAchievementReward& Reward : AchievementData->Rewards)
			{
				// This would typically give rewards to player
				UE_LOG(LogTemp, Warning, TEXT("Achievement reward: %s x%d"), *Reward.RewardName, Reward.Quantity);
			}
			
			OnAchievementClaimed.Broadcast(AchievementID);
			return true;
		}
	}

	return false;
}

bool AGSAchievementSystem::IsAchievementUnlocked(const FString& AchievementID) const
{
	for (const FGSAchievementProgress& ProgressEntry : PlayerProgress)
	{
		if (ProgressEntry.AchievementID == AchievementID)
		{
			return ProgressEntry.Status != EGSAchievementStatus::Locked;
		}
	}
	return false;
}

bool AGSAchievementSystem::IsAchievementCompleted(const FString& AchievementID) const
{
	return CompletedAchievements.Contains(AchievementID);
}

bool AGSAchievementSystem::IsAchievementClaimed(const FString& AchievementID) const
{
	return ClaimedAchievements.Contains(AchievementID);
}

FGSAchievementProgress AGSAchievementSystem::GetAchievementProgress(const FString& AchievementID) const
{
	for (const FGSAchievementProgress& ProgressEntry : PlayerProgress)
	{
		if (ProgressEntry.AchievementID == AchievementID)
		{
			return ProgressEntry;
		}
	}
	return FGSAchievementProgress();
}

UGSAchievementData* AGSAchievementSystem::GetAchievementData(const FString& AchievementID) const
{
	for (UGSAchievementData* Achievement : AvailableAchievements)
	{
		if (Achievement && Achievement->AchievementID == AchievementID)
		{
			return Achievement;
		}
	}
	return nullptr;
}

TArray<UGSAchievementData*> AGSAchievementSystem::GetAchievementsByType(EGSAchievementType AchievementType) const
{
	TArray<UGSAchievementData*> AchievementsOfType;
	for (UGSAchievementData* Achievement : AvailableAchievements)
	{
		if (Achievement && Achievement->AchievementType == AchievementType)
		{
			AchievementsOfType.Add(Achievement);
		}
	}
	return AchievementsOfType;
}

TArray<UGSAchievementData*> AGSAchievementSystem::GetAchievementsByCategory(const FString& Category) const
{
	TArray<UGSAchievementData*> AchievementsOfCategory;
	for (UGSAchievementData* Achievement : AvailableAchievements)
	{
		if (Achievement && Achievement->Category == Category)
		{
			AchievementsOfCategory.Add(Achievement);
		}
	}
	return AchievementsOfCategory;
}

TArray<UGSAchievementData*> AGSAchievementSystem::GetAchievementsByRarity(EGSAchievementRarity Rarity) const
{
	TArray<UGSAchievementData*> AchievementsOfRarity;
	for (UGSAchievementData* Achievement : AvailableAchievements)
	{
		if (Achievement && Achievement->Rarity == Rarity)
		{
			AchievementsOfRarity.Add(Achievement);
		}
	}
	return AchievementsOfRarity;
}

void AGSAchievementSystem::AddAchievement(UGSAchievementData* AchievementData)
{
	if (AchievementData && !AvailableAchievements.Contains(AchievementData))
	{
		AvailableAchievements.Add(AchievementData);
	}
}

bool AGSAchievementSystem::RemoveAchievement(UGSAchievementData* AchievementData)
{
	if (AchievementData && AvailableAchievements.Contains(AchievementData))
	{
		AvailableAchievements.Remove(AchievementData);
		return true;
	}
	return false;
}

bool AGSAchievementSystem::CanUnlockAchievement(const FString& AchievementID) const
{
	UGSAchievementData* AchievementData = GetAchievementData(AchievementID);
	if (!AchievementData)
	{
		return false;
	}

	// Check if already unlocked
	if (IsAchievementUnlocked(AchievementID))
	{
		return false;
	}

	// Check adventure rank requirement
	// This would typically check player's adventure rank
	// For now, assume always met

	// Check required achievements
	for (const FString& RequiredAchievement : AchievementData->RequiredAchievements)
	{
		if (!IsAchievementCompleted(RequiredAchievement))
		{
			return false;
		}
	}

	// Check required quests
	for (const FString& RequiredQuest : AchievementData->RequiredQuests)
	{
		// This would typically check if quest is completed
		// For now, assume always met
	}

	return true;
}

bool AGSAchievementSystem::CanCompleteAchievement(const FString& AchievementID) const
{
	UGSAchievementData* AchievementData = GetAchievementData(AchievementID);
	if (!AchievementData)
	{
		return false;
	}

	// Check if already completed
	if (IsAchievementCompleted(AchievementID))
	{
		return false;
	}

	// Check if unlocked
	if (!IsAchievementUnlocked(AchievementID))
	{
		return false;
	}

	// Check progress
	FGSAchievementProgress Progress = GetAchievementProgress(AchievementID);
	return Progress.CurrentProgress >= Progress.RequiredProgress;
}

bool AGSAchievementSystem::CanClaimAchievement(const FString& AchievementID) const
{
	UGSAchievementData* AchievementData = GetAchievementData(AchievementID);
	if (!AchievementData)
	{
		return false;
	}

	// Check if already claimed
	if (IsAchievementClaimed(AchievementID))
	{
		return false;
	}

	// Check if completed
	if (!IsAchievementCompleted(AchievementID))
	{
		return false;
	}

	return true;
}

TArray<FGSAchievementReward> AGSAchievementSystem::GetAchievementRewards(const FString& AchievementID) const
{
	UGSAchievementData* AchievementData = GetAchievementData(AchievementID);
	if (AchievementData)
	{
		return AchievementData->Rewards;
	}
	return TArray<FGSAchievementReward>();
}

bool AGSAchievementSystem::ClaimAchievementReward(const FString& AchievementID, const FString& RewardID)
{
	UGSAchievementData* AchievementData = GetAchievementData(AchievementID);
	if (!AchievementData)
	{
		return false;
	}

	for (const FGSAchievementReward& Reward : AchievementData->Rewards)
	{
		if (Reward.RewardID == RewardID && !Reward.bIsClaimed)
		{
			// This would typically give reward to player
			UE_LOG(LogTemp, Warning, TEXT("Achievement reward claimed: %s"), *Reward.RewardName);
			return true;
		}
	}

	return false;
}

int32 AGSAchievementSystem::GetAchievementCount() const
{
	return AvailableAchievements.Num();
}

int32 AGSAchievementSystem::GetCompletedAchievementCount() const
{
	return CompletedAchievements.Num();
}

int32 AGSAchievementSystem::GetClaimedAchievementCount() const
{
	return ClaimedAchievements.Num();
}

float AGSAchievementSystem::GetAchievementCompletionPercentage() const
{
	int32 TotalAchievements = GetAchievementCount();
	if (TotalAchievements == 0)
	{
		return 0.0f;
	}
	
	int32 CompletedCount = GetCompletedAchievementCount();
	return (float)CompletedCount / (float)TotalAchievements * 100.0f;
}
