// Fill out your copyright notice in the Description page of Project Settings.

#include "SereniteaPot/GSSereniteaPotSystem.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

AGSSereniteaPotSystem::AGSSereniteaPotSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	MaxLoad = 1000;
	MaxFurnitureCount = 100;
	bAllowOverlap = false;
	bSnapToGrid = true;
	GridSize = 100.0f;
}

void AGSSereniteaPotSystem::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize pot data
	CurrentPotData.PotID = TEXT("DefaultPot");
	CurrentPotData.PotName = TEXT("Default Serenitea Pot");
	CurrentPotData.PotType = EGSSereniteaPotType::Mondstadt;
	CurrentPotData.Region = TEXT("Mondstadt");
	CurrentPotData.MaxLoad = MaxLoad;
	CurrentPotData.CurrentLoad = 0;
	CurrentPotData.ComfortLevel = 1;
	CurrentPotData.TrustLevel = 1;
}

void AGSSereniteaPotSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AGSSereniteaPotSystem::PlaceFurniture(const FString& FurnitureID, const FVector& Position, const FRotator& Rotation, const FVector& Scale)
{
	// Check if furniture is unlocked
	if (!IsFurnitureUnlocked(FurnitureID))
	{
		return false;
	}

	// Check if can place furniture
	if (!CanPlaceFurniture(FurnitureID, Position))
	{
		return false;
	}

	// Get furniture data
	FGSFurnitureData FurnitureData = GetFurnitureData(FurnitureID);
	if (FurnitureData.FurnitureID.IsEmpty())
	{
		return false;
	}

	// Check load limit
	if (GetCurrentLoad() + FurnitureData.LoadValue > MaxLoad)
	{
		return false;
	}

	// Check furniture count limit
	if (PlacedFurniture.Num() >= MaxFurnitureCount)
	{
		return false;
	}

	// Create furniture instance
	FGSFurnitureInstance FurnitureInstance;
	FurnitureInstance.InstanceID = FString::Printf(TEXT("%s_%d"), *FurnitureID, PlacedFurniture.Num());
	FurnitureInstance.FurnitureID = FurnitureID;
	FurnitureInstance.Position = Position;
	FurnitureInstance.Rotation = Rotation;
	FurnitureInstance.Scale = Scale;
	FurnitureInstance.bIsPlaced = true;
	FurnitureInstance.PlacementDate = FDateTime::Now();

	// Add to placed furniture
	PlacedFurniture.Add(FurnitureInstance);
	CurrentPotData.PlacedFurniture.Add(FurnitureInstance);

	// Update load
	CurrentPotData.CurrentLoad += FurnitureData.LoadValue;

	// Add comfort
	AddComfort(FurnitureData.ComfortValue);

	// Broadcast furniture placed event
	OnFurniturePlaced.Broadcast(FurnitureInstance.InstanceID);

	return true;
}

bool AGSSereniteaPotSystem::RemoveFurniture(const FString& InstanceID)
{
	// Find furniture instance
	for (int32 i = 0; i < PlacedFurniture.Num(); i++)
	{
		if (PlacedFurniture[i].InstanceID == InstanceID)
		{
			// Get furniture data
			FGSFurnitureData FurnitureData = GetFurnitureData(PlacedFurniture[i].FurnitureID);
			
			// Remove from placed furniture
			PlacedFurniture.RemoveAt(i);
			CurrentPotData.PlacedFurniture.RemoveAt(i);

			// Update load
			CurrentPotData.CurrentLoad -= FurnitureData.LoadValue;

			// Remove comfort
			AddComfort(-FurnitureData.ComfortValue);

			// Broadcast furniture removed event
			OnFurnitureRemoved.Broadcast(InstanceID);

			return true;
		}
	}

	return false;
}

bool AGSSereniteaPotSystem::MoveFurniture(const FString& InstanceID, const FVector& NewPosition, const FRotator& NewRotation)
{
	// Find furniture instance
	for (FGSFurnitureInstance& FurnitureInstance : PlacedFurniture)
	{
		if (FurnitureInstance.InstanceID == InstanceID)
		{
			// Check if new position is valid
			if (!CanPlaceFurniture(FurnitureInstance.FurnitureID, NewPosition))
			{
				return false;
			}

			// Update position and rotation
			FurnitureInstance.Position = NewPosition;
			FurnitureInstance.Rotation = NewRotation;

			return true;
		}
	}

	return false;
}

bool AGSSereniteaPotSystem::RotateFurniture(const FString& InstanceID, const FRotator& NewRotation)
{
	// Find furniture instance
	for (FGSFurnitureInstance& FurnitureInstance : PlacedFurniture)
	{
		if (FurnitureInstance.InstanceID == InstanceID)
		{
			FurnitureInstance.Rotation = NewRotation;
			return true;
		}
	}

	return false;
}

bool AGSSereniteaPotSystem::ScaleFurniture(const FString& InstanceID, const FVector& NewScale)
{
	// Find furniture instance
	for (FGSFurnitureInstance& FurnitureInstance : PlacedFurniture)
	{
		if (FurnitureInstance.InstanceID == InstanceID)
		{
			FurnitureInstance.Scale = NewScale;
			return true;
		}
	}

	return false;
}

FGSFurnitureInstance AGSSereniteaPotSystem::GetFurnitureInstance(const FString& InstanceID) const
{
	for (const FGSFurnitureInstance& FurnitureInstance : PlacedFurniture)
	{
		if (FurnitureInstance.InstanceID == InstanceID)
		{
			return FurnitureInstance;
		}
	}
	return FGSFurnitureInstance();
}

FGSFurnitureData AGSSereniteaPotSystem::GetFurnitureData(const FString& FurnitureID) const
{
	for (const FGSFurnitureData& FurnitureData : AvailableFurniture)
	{
		if (FurnitureData.FurnitureID == FurnitureID)
		{
			return FurnitureData;
		}
	}
	return FGSFurnitureData();
}

bool AGSSereniteaPotSystem::CanPlaceFurniture(const FString& FurnitureID, const FVector& Position) const
{
	// Check if furniture is unlocked
	if (!IsFurnitureUnlocked(FurnitureID))
	{
		return false;
	}

	// Check if position is valid
	// This would typically check for collisions and boundaries
	// For now, assume always valid

	// Check for overlap if not allowed
	if (!bAllowOverlap)
	{
		FGSFurnitureData FurnitureData = GetFurnitureData(FurnitureID);
		for (const FGSFurnitureInstance& FurnitureInstance : PlacedFurniture)
		{
			// Check if furniture would overlap
			// This would typically check bounding boxes
			// For now, assume no overlap
		}
	}

	return true;
}

bool AGSSereniteaPotSystem::IsFurnitureUnlocked(const FString& FurnitureID) const
{
	return UnlockedFurniture.Contains(FurnitureID);
}

void AGSSereniteaPotSystem::UnlockFurniture(const FString& FurnitureID)
{
	if (!UnlockedFurniture.Contains(FurnitureID))
	{
		UnlockedFurniture.Add(FurnitureID);
		CurrentPotData.UnlockedFurniture.Add(FurnitureID);
		OnFurnitureUnlocked.Broadcast(FurnitureID);
	}
}

void AGSSereniteaPotSystem::LockFurniture(const FString& FurnitureID)
{
	UnlockedFurniture.Remove(FurnitureID);
	CurrentPotData.UnlockedFurniture.Remove(FurnitureID);
}

TArray<FGSFurnitureData> AGSSereniteaPotSystem::GetFurnitureByType(EGSFurnitureType FurnitureType) const
{
	TArray<FGSFurnitureData> FurnitureOfType;
	for (const FGSFurnitureData& FurnitureData : AvailableFurniture)
	{
		if (FurnitureData.FurnitureType == FurnitureType)
		{
			FurnitureOfType.Add(FurnitureData);
		}
	}
	return FurnitureOfType;
}

TArray<FGSFurnitureData> AGSSereniteaPotSystem::GetFurnitureByCategory(const FString& Category) const
{
	TArray<FGSFurnitureData> FurnitureOfCategory;
	for (const FGSFurnitureData& FurnitureData : AvailableFurniture)
	{
		if (FurnitureData.Category == Category)
		{
			FurnitureOfCategory.Add(FurnitureData);
		}
	}
	return FurnitureOfCategory;
}

TArray<FGSFurnitureData> AGSSereniteaPotSystem::GetFurnitureByRarity(EGSFurnitureRarity Rarity) const
{
	TArray<FGSFurnitureData> FurnitureOfRarity;
	for (const FGSFurnitureData& FurnitureData : AvailableFurniture)
	{
		if (FurnitureData.Rarity == Rarity)
		{
			FurnitureOfRarity.Add(FurnitureData);
		}
	}
	return FurnitureOfRarity;
}

int32 AGSSereniteaPotSystem::GetCurrentLoad() const
{
	return CurrentPotData.CurrentLoad;
}

float AGSSereniteaPotSystem::GetLoadPercentage() const
{
	if (MaxLoad == 0)
	{
		return 0.0f;
	}
	return (float)GetCurrentLoad() / (float)MaxLoad * 100.0f;
}

int32 AGSSereniteaPotSystem::GetComfortLevel() const
{
	return CurrentPotData.ComfortLevel;
}

int32 AGSSereniteaPotSystem::GetTrustLevel() const
{
	return CurrentPotData.TrustLevel;
}

void AGSSereniteaPotSystem::AddComfort(int32 Comfort)
{
	int32 OldLevel = CurrentPotData.ComfortLevel;
	CurrentPotData.ComfortLevel += Comfort;
	
	if (CurrentPotData.ComfortLevel != OldLevel)
	{
		OnComfortLevelChanged.Broadcast(CurrentPotData.ComfortLevel);
	}
}

void AGSSereniteaPotSystem::AddTrust(int32 Trust)
{
	int32 OldLevel = CurrentPotData.TrustLevel;
	CurrentPotData.TrustLevel += Trust;
	
	if (CurrentPotData.TrustLevel != OldLevel)
	{
		OnTrustLevelChanged.Broadcast(CurrentPotData.TrustLevel);
	}
}

void AGSSereniteaPotSystem::UnlockArea(const FString& AreaID)
{
	if (!UnlockedAreas.Contains(AreaID))
	{
		UnlockedAreas.Add(AreaID);
		CurrentPotData.UnlockedAreas.Add(AreaID);
		OnAreaUnlocked.Broadcast(AreaID);
	}
}

bool AGSSereniteaPotSystem::IsAreaUnlocked(const FString& AreaID) const
{
	return UnlockedAreas.Contains(AreaID);
}

void AGSSereniteaPotSystem::SavePotData()
{
	// This would typically save pot data to file
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Serenitea Pot data saved"));
}

void AGSSereniteaPotSystem::LoadPotData()
{
	// This would typically load pot data from file
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Serenitea Pot data loaded"));
}

void AGSSereniteaPotSystem::ResetPot()
{
	// Clear all furniture
	PlacedFurniture.Empty();
	CurrentPotData.PlacedFurniture.Empty();
	CurrentPotData.CurrentLoad = 0;
	
	// Reset levels
	CurrentPotData.ComfortLevel = 1;
	CurrentPotData.TrustLevel = 1;
	
	UE_LOG(LogTemp, Warning, TEXT("Serenitea Pot reset"));
}

int32 AGSSereniteaPotSystem::GetFurnitureCount() const
{
	return PlacedFurniture.Num();
}

int32 AGSSereniteaPotSystem::GetUnlockedFurnitureCount() const
{
	return UnlockedFurniture.Num();
}

int32 AGSSereniteaPotSystem::GetUnlockedAreaCount() const
{
	return UnlockedAreas.Num();
}
