// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSSereniteaPotSystem.generated.h"

UENUM(BlueprintType)
enum class EGSSereniteaPotType : uint8
{
	Mondstadt	UMETA(DisplayName = "Mondstadt"),
	Liyue		UMETA(DisplayName = "Liyue"),
	Inazuma		UMETA(DisplayName = "Inazuma"),
	Sumeru		UMETA(DisplayName = "Sumeru"),
	Fontaine	UMETA(DisplayName = "Fontaine"),
	Natlan		UMETA(DisplayName = "Natlan"),
	Snezhnaya	UMETA(DisplayName = "Snezhnaya")
};

UENUM(BlueprintType)
enum class EGSFurnitureType : uint8
{
	Chair		UMETA(DisplayName = "Chair"),
	Table		UMETA(DisplayName = "Table"),
	Bed			UMETA(DisplayName = "Bed"),
	Shelf		UMETA(DisplayName = "Shelf"),
	Decoration	UMETA(DisplayName = "Decoration"),
	Light		UMETA(DisplayName = "Light"),
	Plant		UMETA(DisplayName = "Plant"),
	Artwork		UMETA(DisplayName = "Artwork")
};

UENUM(BlueprintType)
enum class EGSFurnitureRarity : uint8
{
	Common		UMETA(DisplayName = "Common"),
	Uncommon	UMETA(DisplayName = "Uncommon"),
	Rare		UMETA(DisplayName = "Rare"),
	Epic		UMETA(DisplayName = "Epic"),
	Legendary	UMETA(DisplayName = "Legendary")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSFurnitureData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString FurnitureID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString FurnitureName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString FurnitureDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSFurnitureType FurnitureType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSFurnitureRarity Rarity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Category;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector Size = FVector(1.0f, 1.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 LoadValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 ComfortValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> RequiredMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredMora = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UTexture2D* FurnitureIcon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UStaticMesh* FurnitureMesh;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSFurnitureInstance
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString InstanceID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString FurnitureID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector Position = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FRotator Rotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FVector Scale = FVector(1.0f, 1.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsPlaced = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime PlacementDate;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSSereniteaPotData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PotID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PotName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSSereniteaPotType PotType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Region;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxLoad = 1000;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentLoad = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 ComfortLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 TrustLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSFurnitureInstance> PlacedFurniture;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> UnlockedFurniture;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> UnlockedAreas;
};

UCLASS()
class GENSHIN_API AGSSereniteaPotSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSSereniteaPotSystem();

protected:
	virtual void BeginPlay() override;

	// Current pot data
	UPROPERTY(BlueprintReadOnly, Category = "Serenitea Pot System")
	FGSSereniteaPotData CurrentPotData;

	// Available furniture
	UPROPERTY(BlueprintReadOnly, Category = "Serenitea Pot System")
	TArray<FGSFurnitureData> AvailableFurniture;

	// Placed furniture
	UPROPERTY(BlueprintReadOnly, Category = "Serenitea Pot System")
	TArray<FGSFurnitureInstance> PlacedFurniture;

	// Unlocked furniture
	UPROPERTY(BlueprintReadOnly, Category = "Serenitea Pot System")
	TArray<FString> UnlockedFurniture;

	// Unlocked areas
	UPROPERTY(BlueprintReadOnly, Category = "Serenitea Pot System")
	TArray<FString> UnlockedAreas;

	// Pot settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Serenitea Pot System")
	int32 MaxLoad = 1000;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Serenitea Pot System")
	int32 MaxFurnitureCount = 100;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Serenitea Pot System")
	bool bAllowOverlap = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Serenitea Pot System")
	bool bSnapToGrid = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Serenitea Pot System")
	float GridSize = 100.0f;

public:	
	virtual void Tick(float DeltaTime) override;

	// Place furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	bool PlaceFurniture(const FString& FurnitureID, const FVector& Position, const FRotator& Rotation, const FVector& Scale);

	// Remove furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	bool RemoveFurniture(const FString& InstanceID);

	// Move furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	bool MoveFurniture(const FString& InstanceID, const FVector& NewPosition, const FRotator& NewRotation);

	// Rotate furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	bool RotateFurniture(const FString& InstanceID, const FRotator& NewRotation);

	// Scale furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	bool ScaleFurniture(const FString& InstanceID, const FVector& NewScale);

	// Get furniture instance
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	FGSFurnitureInstance GetFurnitureInstance(const FString& InstanceID) const;

	// Get furniture data
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	FGSFurnitureData GetFurnitureData(const FString& FurnitureID) const;

	// Check if furniture can be placed
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	bool CanPlaceFurniture(const FString& FurnitureID, const FVector& Position) const;

	// Check if furniture is unlocked
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	bool IsFurnitureUnlocked(const FString& FurnitureID) const;

	// Unlock furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	void UnlockFurniture(const FString& FurnitureID);

	// Lock furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	void LockFurniture(const FString& FurnitureID);

	// Get available furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	TArray<FGSFurnitureData> GetAvailableFurniture() const { return AvailableFurniture; }

	// Get placed furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	TArray<FGSFurnitureInstance> GetPlacedFurniture() const { return PlacedFurniture; }

	// Get unlocked furniture
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	TArray<FString> GetUnlockedFurniture() const { return UnlockedFurniture; }

	// Get furniture by type
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	TArray<FGSFurnitureData> GetFurnitureByType(EGSFurnitureType FurnitureType) const;

	// Get furniture by category
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	TArray<FGSFurnitureData> GetFurnitureByCategory(const FString& Category) const;

	// Get furniture by rarity
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	TArray<FGSFurnitureData> GetFurnitureByRarity(EGSFurnitureRarity Rarity) const;

	// Get current load
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	int32 GetCurrentLoad() const;

	// Get max load
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	int32 GetMaxLoad() const { return MaxLoad; }

	// Get load percentage
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	float GetLoadPercentage() const;

	// Get comfort level
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	int32 GetComfortLevel() const;

	// Get trust level
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	int32 GetTrustLevel() const;

	// Add comfort
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	void AddComfort(int32 Comfort);

	// Add trust
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	void AddTrust(int32 Trust);

	// Unlock area
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	void UnlockArea(const FString& AreaID);

	// Check if area is unlocked
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	bool IsAreaUnlocked(const FString& AreaID) const;

	// Get unlocked areas
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	TArray<FString> GetUnlockedAreas() const { return UnlockedAreas; }

	// Save pot data
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	void SavePotData();

	// Load pot data
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	void LoadPotData();

	// Reset pot
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	void ResetPot();

	// Get pot statistics
	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	int32 GetFurnitureCount() const;

	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	int32 GetUnlockedFurnitureCount() const;

	UFUNCTION(BlueprintCallable, Category = "Serenitea Pot System")
	int32 GetUnlockedAreaCount() const;

	// Serenitea Pot events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFurniturePlaced, const FString&, InstanceID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFurnitureRemoved, const FString&, InstanceID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnFurnitureUnlocked, const FString&, FurnitureID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAreaUnlocked, const FString&, AreaID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnComfortLevelChanged, int32, NewLevel);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTrustLevelChanged, int32, NewLevel);

	UPROPERTY(BlueprintAssignable, Category = "Serenitea Pot System")
	FOnFurniturePlaced OnFurniturePlaced;

	UPROPERTY(BlueprintAssignable, Category = "Serenitea Pot System")
	FOnFurnitureRemoved OnFurnitureRemoved;

	UPROPERTY(BlueprintAssignable, Category = "Serenitea Pot System")
	FOnFurnitureUnlocked OnFurnitureUnlocked;

	UPROPERTY(BlueprintAssignable, Category = "Serenitea Pot System")
	FOnAreaUnlocked OnAreaUnlocked;

	UPROPERTY(BlueprintAssignable, Category = "Serenitea Pot System")
	FOnComfortLevelChanged OnComfortLevelChanged;

	UPROPERTY(BlueprintAssignable, Category = "Serenitea Pot System")
	FOnTrustLevelChanged OnTrustLevelChanged;
};
