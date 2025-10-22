// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSArtifactSystem.generated.h"

UENUM(BlueprintType)
enum class EGSArtifactSlot : uint8
{
	Flower		UMETA(DisplayName = "Flower of Life"),
	Plume		UMETA(DisplayName = "Plume of Death"),
	Sands		UMETA(DisplayName = "Sands of Eon"),
	Goblet		UMETA(DisplayName = "Goblet of Eonothem"),
	Circlet		UMETA(DisplayName = "Circlet of Logos")
};

UENUM(BlueprintType)
enum class EGSArtifactRarity : uint8
{
	ThreeStar	UMETA(DisplayName = "3 Star"),
	FourStar	UMETA(DisplayName = "4 Star"),
	FiveStar	UMETA(DisplayName = "5 Star")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSArtifactStat
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString StatName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float StatValue = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsPercentage = false;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSArtifactSetBonus
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredPieces = 2;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString BonusName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString BonusDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSArtifactStat> BonusStats;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSArtifactSlots
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TMap<EGSArtifactSlot, UGSArtifactData*> Slots;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSArtifactData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSArtifactData();

	// Artifact Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Info")
	FString ArtifactID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Info")
	FString ArtifactName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Info")
	FString ArtifactDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Info")
	EGSArtifactRarity Rarity;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Info")
	EGSArtifactSlot Slot;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Info")
	FString SetName;

	// Artifact Stats
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Stats")
	FGSArtifactStat MainStat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Stats")
	TArray<FGSArtifactStat> SubStats;

	// Set Bonuses
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Set Bonuses")
	TArray<FGSArtifactSetBonus> SetBonuses;

	// Artifact Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Artifact Visual")
	UTexture2D* ArtifactIcon;
};

UCLASS()
class GENSHIN_API AGSArtifactSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSArtifactSystem();

protected:
	virtual void BeginPlay() override;

	// Equipped artifacts
	UPROPERTY(BlueprintReadOnly, Category = "Artifact System")
	TMap<FString, FGSArtifactSlots> EquippedArtifacts;

	// Artifact inventory
	UPROPERTY(BlueprintReadOnly, Category = "Artifact System")
	TArray<UGSArtifactData*> ArtifactInventory;

	// Artifact levels
	UPROPERTY(BlueprintReadOnly, Category = "Artifact System")
	TMap<FString, int32> ArtifactLevels;

	// Artifact experience
	UPROPERTY(BlueprintReadOnly, Category = "Artifact System")
	TMap<FString, int32> ArtifactExperience;

public:	
	virtual void Tick(float DeltaTime) override;

	// Equip artifact
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	bool EquipArtifact(const FString& CharacterID, EGSArtifactSlot Slot, UGSArtifactData* ArtifactData);

	// Unequip artifact
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	bool UnequipArtifact(const FString& CharacterID, EGSArtifactSlot Slot);

	// Get equipped artifact
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	UGSArtifactData* GetEquippedArtifact(const FString& CharacterID, EGSArtifactSlot Slot) const;

	// Add artifact to inventory
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	void AddArtifactToInventory(UGSArtifactData* ArtifactData);

	// Remove artifact from inventory
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	bool RemoveArtifactFromInventory(UGSArtifactData* ArtifactData);

	// Level up artifact
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	bool LevelUpArtifact(const FString& ArtifactID, int32 Experience);

	// Get artifact level
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	int32 GetArtifactLevel(const FString& ArtifactID) const;

	// Get artifact experience
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	int32 GetArtifactExperience(const FString& ArtifactID) const;

	// Get artifact stats at level
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	TArray<FGSArtifactStat> GetArtifactStatsAtLevel(UGSArtifactData* ArtifactData, int32 Level) const;

	// Get set bonuses for character
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	TArray<FGSArtifactSetBonus> GetActiveSetBonuses(const FString& CharacterID) const;

	// Get artifacts by set
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	TArray<UGSArtifactData*> GetArtifactsBySet(const FString& SetName) const;

	// Get artifacts by rarity
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	TArray<UGSArtifactData*> GetArtifactsByRarity(EGSArtifactRarity Rarity) const;

	// Get artifacts by slot
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	TArray<UGSArtifactData*> GetArtifactsBySlot(EGSArtifactSlot Slot) const;

	// Get artifact inventory
	UFUNCTION(BlueprintCallable, Category = "Artifact System")
	TArray<UGSArtifactData*> GetArtifactInventory() const { return ArtifactInventory; }

	// Artifact events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnArtifactEquipped, const FString&, CharacterID, EGSArtifactSlot, Slot, UGSArtifactData*, ArtifactData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnArtifactLeveledUp, const FString&, ArtifactID, int32, NewLevel);

	UPROPERTY(BlueprintAssignable, Category = "Artifact System")
	FOnArtifactEquipped OnArtifactEquipped;

	UPROPERTY(BlueprintAssignable, Category = "Artifact System")
	FOnArtifactLeveledUp OnArtifactLeveledUp;
};
