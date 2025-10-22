// Fill out your copyright notice in the Description page of Project Settings.

#include "Domains/GSDomainSystem.h"
#include "Engine/World.h"

UGSDomainData::UGSDomainData()
{
	DomainID = TEXT("Unknown");
	DomainName = TEXT("Unknown Domain");
	DomainDescription = TEXT("A mysterious domain");
	DomainType = EGSDomainType::Artifact;
	Difficulty = EGSDomainDifficulty::Level1;
	Region = TEXT("Unknown");
	RequiredAdventureRank = 1;
	RequiredResin = 20;
}

AGSDomainSystem::AGSDomainSystem()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AGSDomainSystem::BeginPlay()
{
	Super::BeginPlay();
}

void AGSDomainSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSDomainSystem::StartDomain(UGSDomainData* DomainData)
{
	if (!DomainData)
	{
		return false;
	}

	// Check if domain is available
	if (!IsDomainAvailable(DomainData))
	{
		return false;
	}

	// Check adventure rank requirement
	// This would typically check player's adventure rank
	// For now, assume always met

	// Check resin requirement
	// This would typically check player's resin
	// For now, assume always met

	// Broadcast domain started event
	OnDomainStarted.Broadcast(DomainData);

	return true;
}

bool AGSDomainSystem::CompleteDomain(UGSDomainData* DomainData)
{
	if (!DomainData)
	{
		return false;
	}

	// Add to completed domains
	if (!CompletedDomains.Contains(DomainData->DomainID))
	{
		CompletedDomains.Add(DomainData->DomainID);
	}

	// Set domain progress to 100%
	SetDomainProgress(DomainData, 100);

	// Give rewards
	TArray<FGSDomainReward> Rewards = GetDomainRewards(DomainData);
	// This would typically give rewards to player
	// For now, just log them
	for (const FGSDomainReward& Reward : Rewards)
	{
		UE_LOG(LogTemp, Warning, TEXT("Domain reward: %s x%d"), *Reward.RewardName, Reward.Quantity);
	}

	// Broadcast domain completed event
	OnDomainCompleted.Broadcast(DomainData);

	return true;
}

bool AGSDomainSystem::FailDomain(UGSDomainData* DomainData)
{
	if (!DomainData)
	{
		return false;
	}

	// Broadcast domain failed event
	OnDomainFailed.Broadcast(DomainData);

	return true;
}

TArray<FGSDomainReward> AGSDomainSystem::GetDomainRewards(UGSDomainData* DomainData) const
{
	if (!DomainData)
	{
		return TArray<FGSDomainReward>();
	}

	return DomainData->Rewards;
}

bool AGSDomainSystem::IsDomainAvailable(UGSDomainData* DomainData) const
{
	return DomainData && AvailableDomains.Contains(DomainData);
}

bool AGSDomainSystem::IsDomainCompleted(UGSDomainData* DomainData) const
{
	return DomainData && CompletedDomains.Contains(DomainData->DomainID);
}

int32 AGSDomainSystem::GetDomainProgress(UGSDomainData* DomainData) const
{
	if (!DomainData)
	{
		return 0;
	}

	const int32* Progress = DomainProgress.Find(DomainData->DomainID);
	return Progress ? *Progress : 0;
}

void AGSDomainSystem::SetDomainProgress(UGSDomainData* DomainData, int32 Progress)
{
	if (DomainData)
	{
		DomainProgress.Add(DomainData->DomainID, FMath::Clamp(Progress, 0, 100));
	}
}

TArray<UGSDomainData*> AGSDomainSystem::GetDomainsByType(EGSDomainType DomainType) const
{
	TArray<UGSDomainData*> DomainsOfType;
	for (UGSDomainData* Domain : AvailableDomains)
	{
		if (Domain && Domain->DomainType == DomainType)
		{
			DomainsOfType.Add(Domain);
		}
	}
	return DomainsOfType;
}

TArray<UGSDomainData*> AGSDomainSystem::GetDomainsByDifficulty(EGSDomainDifficulty Difficulty) const
{
	TArray<UGSDomainData*> DomainsOfDifficulty;
	for (UGSDomainData* Domain : AvailableDomains)
	{
		if (Domain && Domain->Difficulty == Difficulty)
		{
			DomainsOfDifficulty.Add(Domain);
		}
	}
	return DomainsOfDifficulty;
}

TArray<UGSDomainData*> AGSDomainSystem::GetDomainsByRegion(const FString& Region) const
{
	TArray<UGSDomainData*> DomainsOfRegion;
	for (UGSDomainData* Domain : AvailableDomains)
	{
		if (Domain && Domain->Region == Region)
		{
			DomainsOfRegion.Add(Domain);
		}
	}
	return DomainsOfRegion;
}

void AGSDomainSystem::AddDomain(UGSDomainData* DomainData)
{
	if (DomainData && !AvailableDomains.Contains(DomainData))
	{
		AvailableDomains.Add(DomainData);
	}
}

bool AGSDomainSystem::RemoveDomain(UGSDomainData* DomainData)
{
	if (DomainData && AvailableDomains.Contains(DomainData))
	{
		AvailableDomains.Remove(DomainData);
		return true;
	}
	return false;
}
