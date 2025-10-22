// Fill out your copyright notice in the Description page of Project Settings.

#include "SpiralAbyss/GSSpiralAbyssSystem.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

AGSSpiralAbyssSystem::AGSSpiralAbyssSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	CurrentFloor = EGSSpiralAbyssFloor::Floor1;
	CurrentChamber = EGSSpiralAbyssChamber::Chamber1;
	TotalStarsEarned = 0;
	ResetIntervalDays = 15;
	ResetDate = FDateTime::Now() + FTimespan::FromDays(ResetIntervalDays);
}

void AGSSpiralAbyssSystem::BeginPlay()
{
	Super::BeginPlay();
	InitializeSpiralAbyss();
}

void AGSSpiralAbyssSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Check if should reset
	if (ShouldReset())
	{
		ResetSpiralAbyss();
	}
}

bool AGSSpiralAbyssSystem::StartFloor(EGSSpiralAbyssFloor FloorNumber)
{
	// Check if floor is unlocked
	if (!IsFloorUnlocked(FloorNumber))
	{
		return false;
	}

	CurrentFloor = FloorNumber;
	CurrentChamber = EGSSpiralAbyssChamber::Chamber1;

	// Broadcast floor started event
	OnFloorStarted.Broadcast(FloorNumber);

	return true;
}

bool AGSSpiralAbyssSystem::StartChamber(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber)
{
	// Check if floor is unlocked
	if (!IsFloorUnlocked(FloorNumber))
	{
		return false;
	}

	CurrentFloor = FloorNumber;
	CurrentChamber = ChamberNumber;

	return true;
}

bool AGSSpiralAbyssSystem::CompleteChamber(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber, int32 StarsEarned, float CompletionTime)
{
	// Find or create progress entry
	FGSSpiralAbyssProgress* Progress = nullptr;
	for (FGSSpiralAbyssProgress& ProgressEntry : PlayerProgress)
	{
		if (ProgressEntry.FloorNumber == FloorNumber && ProgressEntry.ChamberNumber == ChamberNumber)
		{
			Progress = &ProgressEntry;
			break;
		}
	}

	if (!Progress)
	{
		FGSSpiralAbyssProgress NewProgress;
		NewProgress.FloorNumber = FloorNumber;
		NewProgress.ChamberNumber = ChamberNumber;
		NewProgress.StarsEarned = 0;
		NewProgress.bIsCompleted = false;
		NewProgress.CompletionTime = 0.0f;
		PlayerProgress.Add(NewProgress);
		Progress = &PlayerProgress.Last();
	}

	// Update progress
	Progress->StarsEarned = FMath::Max(Progress->StarsEarned, StarsEarned);
	Progress->bIsCompleted = true;
	Progress->CompletionTime = CompletionTime;
	Progress->CompletionDate = FDateTime::Now();

	// Update total stars
	TotalStarsEarned = 0;
	for (const FGSSpiralAbyssProgress& ProgressEntry : PlayerProgress)
	{
		TotalStarsEarned += ProgressEntry.StarsEarned;
	}

	// Broadcast chamber completed event
	OnChamberCompleted.Broadcast(FloorNumber, ChamberNumber);

	return true;
}

FGSSpiralAbyssFloorData AGSSpiralAbyssSystem::GetFloorData(EGSSpiralAbyssFloor FloorNumber) const
{
	for (const FGSSpiralAbyssFloorData& FloorData : SpiralAbyssFloors)
	{
		if (FloorData.FloorNumber == FloorNumber)
		{
			return FloorData;
		}
	}
	return FGSSpiralAbyssFloorData();
}

FGSSpiralAbyssChamberData AGSSpiralAbyssSystem::GetChamberData(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber) const
{
	FGSSpiralAbyssFloorData FloorData = GetFloorData(FloorNumber);
	for (const FGSSpiralAbyssChamberData& ChamberData : FloorData.Chambers)
	{
		if (ChamberData.ChamberNumber == ChamberNumber)
		{
			return ChamberData;
		}
	}
	return FGSSpiralAbyssChamberData();
}

FGSSpiralAbyssProgress AGSSpiralAbyssSystem::GetPlayerProgress(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber) const
{
	for (const FGSSpiralAbyssProgress& Progress : PlayerProgress)
	{
		if (Progress.FloorNumber == FloorNumber && Progress.ChamberNumber == ChamberNumber)
		{
			return Progress;
		}
	}
	return FGSSpiralAbyssProgress();
}

bool AGSSpiralAbyssSystem::IsFloorUnlocked(EGSSpiralAbyssFloor FloorNumber) const
{
	// Floor 1 is always unlocked
	if (FloorNumber == EGSSpiralAbyssFloor::Floor1)
	{
		return true;
	}

	// Check if previous floor is completed
	EGSSpiralAbyssFloor PreviousFloor = static_cast<EGSSpiralAbyssFloor>(static_cast<int32>(FloorNumber) - 1);
	
	// Check if all chambers of previous floor are completed
	FGSSpiralAbyssFloorData PreviousFloorData = GetFloorData(PreviousFloor);
	for (const FGSSpiralAbyssChamberData& ChamberData : PreviousFloorData.Chambers)
	{
		FGSSpiralAbyssProgress Progress = GetPlayerProgress(PreviousFloor, ChamberData.ChamberNumber);
		if (!Progress.bIsCompleted)
		{
			return false;
		}
	}

	return true;
}

bool AGSSpiralAbyssSystem::IsChamberCompleted(EGSSpiralAbyssFloor FloorNumber, EGSSpiralAbyssChamber ChamberNumber) const
{
	FGSSpiralAbyssProgress Progress = GetPlayerProgress(FloorNumber, ChamberNumber);
	return Progress.bIsCompleted;
}

int32 AGSSpiralAbyssSystem::GetStarsEarnedForFloor(EGSSpiralAbyssFloor FloorNumber) const
{
	int32 StarsEarned = 0;
	FGSSpiralAbyssFloorData FloorData = GetFloorData(FloorNumber);
	
	for (const FGSSpiralAbyssChamberData& ChamberData : FloorData.Chambers)
	{
		FGSSpiralAbyssProgress Progress = GetPlayerProgress(FloorNumber, ChamberData.ChamberNumber);
		StarsEarned += Progress.StarsEarned;
	}
	
	return StarsEarned;
}

bool AGSSpiralAbyssSystem::ShouldReset() const
{
	FDateTime CurrentTime = FDateTime::Now();
	return CurrentTime >= ResetDate;
}

void AGSSpiralAbyssSystem::ResetSpiralAbyss()
{
	// Clear player progress
	PlayerProgress.Empty();
	TotalStarsEarned = 0;
	
	// Set new reset date
	ResetDate = FDateTime::Now() + FTimespan::FromDays(ResetIntervalDays);
	
	// Broadcast reset event
	OnSpiralAbyssReset.Broadcast(ResetDate);
	
	UE_LOG(LogTemp, Warning, TEXT("Spiral Abyss reset. Next reset: %s"), *ResetDate.ToString());
}

int32 AGSSpiralAbyssSystem::GetDaysUntilReset() const
{
	FDateTime CurrentTime = FDateTime::Now();
	FTimespan TimeUntilReset = ResetDate - CurrentTime;
	return FMath::Max(0, TimeUntilReset.GetDays());
}

void AGSSpiralAbyssSystem::InitializeSpiralAbyss()
{
	// Initialize all 12 floors
	for (int32 i = 1; i <= 12; i++)
	{
		FGSSpiralAbyssFloorData FloorData;
		FloorData.FloorNumber = static_cast<EGSSpiralAbyssFloor>(i);
		FloorData.FloorName = FString::Printf(TEXT("Floor %d"), i);
		FloorData.FloorDescription = FString::Printf(TEXT("Spiral Abyss Floor %d"), i);
		FloorData.RequiredAdventureRank = FMath::Max(1, i * 2);
		
		// Add 3 chambers per floor
		for (int32 j = 1; j <= 3; j++)
		{
			FGSSpiralAbyssChamberData ChamberData;
			ChamberData.ChamberNumber = static_cast<EGSSpiralAbyssChamber>(j);
			ChamberData.ChamberName = FString::Printf(TEXT("Chamber %d"), j);
			ChamberData.ChamberDescription = FString::Printf(TEXT("Spiral Abyss Floor %d Chamber %d"), i, j);
			ChamberData.TimeLimit = 300.0f; // 5 minutes
			ChamberData.RequiredStars = 1;
			
			FloorData.Chambers.Add(ChamberData);
		}
		
		SpiralAbyssFloors.Add(FloorData);
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Spiral Abyss initialized with %d floors"), SpiralAbyssFloors.Num());
}
