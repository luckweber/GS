// Fill out your copyright notice in the Description page of Project Settings.

#include "World/GSWorldSystem.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"

AGSWorldSystem::AGSWorldSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	TeleportationCooldown = 3.0f;
	LastTeleportationTime = 0.0f;
	CurrentLocationID = TEXT("Unknown");
}

void AGSWorldSystem::BeginPlay()
{
	Super::BeginPlay();
	InitializeDefaultLocations();
}

void AGSWorldSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSWorldSystem::TeleportToLocation(const FString& LocationID)
{
	if (!CanTeleport())
	{
		return false;
	}

	// Check if location is unlocked
	if (!IsLocationUnlocked(LocationID))
	{
		return false;
	}

	// Get location data
	FGSWorldLocation Location = GetWorldLocation(LocationID);
	if (Location.LocationID.IsEmpty())
	{
		return false;
	}

	// Teleport to location
	return TeleportToPosition(Location.LocationPosition);
}

bool AGSWorldSystem::TeleportToPosition(const FVector& Position)
{
	if (!CanTeleport())
	{
		return false;
	}

	// Get player character
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (!PlayerController)
	{
		return false;
	}

	ACharacter* PlayerCharacter = PlayerController->GetCharacter();
	if (!PlayerCharacter)
	{
		return false;
	}

	// Teleport player
	PlayerCharacter->SetActorLocation(Position);
	LastTeleportationTime = GetWorld()->GetTimeSeconds();

	// Update current location
	FString PreviousLocation = CurrentLocationID;
	CurrentLocationID = TEXT("Custom Position");

	// Broadcast teleportation event
	OnTeleportation.Broadcast(PreviousLocation, CurrentLocationID);

	return true;
}

void AGSWorldSystem::AddWorldLocation(const FGSWorldLocation& Location)
{
	// Check if location already exists
	for (int32 i = 0; i < WorldLocations.Num(); i++)
	{
		if (WorldLocations[i].LocationID == Location.LocationID)
		{
			WorldLocations[i] = Location;
			return;
		}
	}

	// Add new location
	WorldLocations.Add(Location);
}

bool AGSWorldSystem::RemoveWorldLocation(const FString& LocationID)
{
	for (int32 i = 0; i < WorldLocations.Num(); i++)
	{
		if (WorldLocations[i].LocationID == LocationID)
		{
			WorldLocations.RemoveAt(i);
			return true;
		}
	}
	return false;
}

FGSWorldLocation AGSWorldSystem::GetWorldLocation(const FString& LocationID) const
{
	for (const FGSWorldLocation& Location : WorldLocations)
	{
		if (Location.LocationID == LocationID)
		{
			return Location;
		}
	}
	return FGSWorldLocation();
}

TArray<FGSWorldLocation> AGSWorldSystem::GetUnlockedLocations() const
{
	TArray<FGSWorldLocation> UnlockedLocations;
	for (const FGSWorldLocation& Location : WorldLocations)
	{
		if (Location.bIsUnlocked)
		{
			UnlockedLocations.Add(Location);
		}
	}
	return UnlockedLocations;
}

TArray<FGSWorldLocation> AGSWorldSystem::GetLocationsInRegion(const FString& Region) const
{
	TArray<FGSWorldLocation> RegionLocations;
	for (const FGSWorldLocation& Location : WorldLocations)
	{
		if (Location.Region == Region)
		{
			RegionLocations.Add(Location);
		}
	}
	return RegionLocations;
}

bool AGSWorldSystem::UnlockLocation(const FString& LocationID)
{
	for (FGSWorldLocation& Location : WorldLocations)
	{
		if (Location.LocationID == LocationID)
		{
			if (!Location.bIsUnlocked)
			{
				Location.bIsUnlocked = true;
				OnLocationUnlocked.Broadcast(LocationID);
				return true;
			}
		}
	}
	return false;
}

bool AGSWorldSystem::IsLocationUnlocked(const FString& LocationID) const
{
	FGSWorldLocation Location = GetWorldLocation(LocationID);
	return Location.bIsUnlocked;
}

bool AGSWorldSystem::CanTeleport() const
{
	float CurrentTime = GetWorld()->GetTimeSeconds();
	return (CurrentTime - LastTeleportationTime) >= TeleportationCooldown;
}

void AGSWorldSystem::SetCurrentLocation(const FString& LocationID)
{
	CurrentLocationID = LocationID;
}

void AGSWorldSystem::InitializeDefaultLocations()
{
	// Add some default locations
	FGSWorldLocation Mondstadt;
	Mondstadt.LocationID = TEXT("Mondstadt");
	Mondstadt.LocationName = TEXT("Mondstadt");
	Mondstadt.LocationDescription = TEXT("The City of Freedom");
	Mondstadt.LocationPosition = FVector(0.0f, 0.0f, 0.0f);
	Mondstadt.Region = TEXT("Mondstadt");
	Mondstadt.bIsUnlocked = true;
	Mondstadt.RequiredAdventureRank = 1;
	WorldLocations.Add(Mondstadt);

	FGSWorldLocation Liyue;
	Liyue.LocationID = TEXT("Liyue");
	Liyue.LocationName = TEXT("Liyue Harbor");
	Liyue.LocationDescription = TEXT("The City of Contracts");
	Liyue.LocationPosition = FVector(1000.0f, 0.0f, 0.0f);
	Liyue.Region = TEXT("Liyue");
	Liyue.bIsUnlocked = false;
	Liyue.RequiredAdventureRank = 5;
	WorldLocations.Add(Liyue);

	FGSWorldLocation Inazuma;
	Inazuma.LocationID = TEXT("Inazuma");
	Inazuma.LocationName = TEXT("Inazuma City");
	Inazuma.LocationDescription = TEXT("The City of Eternity");
	Inazuma.LocationPosition = FVector(2000.0f, 0.0f, 0.0f);
	Inazuma.Region = TEXT("Inazuma");
	Inazuma.bIsUnlocked = false;
	Inazuma.RequiredAdventureRank = 10;
	WorldLocations.Add(Inazuma);
}

