// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GSWorldSystem.generated.h"

USTRUCT(BlueprintType)
struct GENSHIN_API FGSWorldLocation
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString LocationID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString LocationName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString LocationDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector LocationPosition;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Region;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsUnlocked = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredAdventureRank = 1;
};

UCLASS()
class GENSHIN_API AGSWorldSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSWorldSystem();

protected:
	virtual void BeginPlay() override;

	// World locations
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "World")
	TArray<FGSWorldLocation> WorldLocations;

	// Current location
	UPROPERTY(BlueprintReadOnly, Category = "World")
	FString CurrentLocationID;

	// Teleportation cooldown
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "World")
	float TeleportationCooldown = 3.0f;

	UPROPERTY(BlueprintReadOnly, Category = "World")
	float LastTeleportationTime = 0.0f;

public:	
	virtual void Tick(float DeltaTime) override;

	// Teleport to location
	UFUNCTION(BlueprintCallable, Category = "World System")
	bool TeleportToLocation(const FString& LocationID);

	// Teleport to position
	UFUNCTION(BlueprintCallable, Category = "World System")
	bool TeleportToPosition(const FVector& Position);

	// Add world location
	UFUNCTION(BlueprintCallable, Category = "World System")
	void AddWorldLocation(const FGSWorldLocation& Location);

	// Remove world location
	UFUNCTION(BlueprintCallable, Category = "World System")
	bool RemoveWorldLocation(const FString& LocationID);

	// Get world location
	UFUNCTION(BlueprintCallable, Category = "World System")
	FGSWorldLocation GetWorldLocation(const FString& LocationID) const;

	// Get all world locations
	UFUNCTION(BlueprintCallable, Category = "World System")
	TArray<FGSWorldLocation> GetAllWorldLocations() const { return WorldLocations; }

	// Get unlocked locations
	UFUNCTION(BlueprintCallable, Category = "World System")
	TArray<FGSWorldLocation> GetUnlockedLocations() const;

	// Get locations in region
	UFUNCTION(BlueprintCallable, Category = "World System")
	TArray<FGSWorldLocation> GetLocationsInRegion(const FString& Region) const;

	// Unlock location
	UFUNCTION(BlueprintCallable, Category = "World System")
	bool UnlockLocation(const FString& LocationID);

	// Check if location is unlocked
	UFUNCTION(BlueprintCallable, Category = "World System")
	bool IsLocationUnlocked(const FString& LocationID) const;

	// Check if can teleport
	UFUNCTION(BlueprintCallable, Category = "World System")
	bool CanTeleport() const;

	// Get current location
	UFUNCTION(BlueprintCallable, Category = "World System")
	FString GetCurrentLocation() const { return CurrentLocationID; }

	// Set current location
	UFUNCTION(BlueprintCallable, Category = "World System")
	void SetCurrentLocation(const FString& LocationID);

	// Initialize default locations
	UFUNCTION(BlueprintCallable, Category = "World System")
	void InitializeDefaultLocations();

	// World events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLocationUnlocked, const FString&, LocationID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTeleportation, const FString&, FromLocation, const FString&, ToLocation);

	UPROPERTY(BlueprintAssignable, Category = "World System")
	FOnLocationUnlocked OnLocationUnlocked;

	UPROPERTY(BlueprintAssignable, Category = "World System")
	FOnTeleportation OnTeleportation;
};

