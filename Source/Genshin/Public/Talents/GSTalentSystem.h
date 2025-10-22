// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSTalentSystem.generated.h"

UENUM(BlueprintType)
enum class EGSTalentType : uint8
{
	NormalAttack	UMETA(DisplayName = "Normal Attack"),
	ElementalSkill	UMETA(DisplayName = "Elemental Skill"),
	ElementalBurst	UMETA(DisplayName = "Elemental Burst"),
	Passive1		UMETA(DisplayName = "Passive Talent 1"),
	Passive2		UMETA(DisplayName = "Passive Talent 2"),
	Passive3		UMETA(DisplayName = "Passive Talent 3")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSTalentLevel
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Level = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString LevelDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float DamageMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CooldownReduction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float EnergyCostReduction = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> RequiredMaterials;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredMora = 0;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSTalentLevels
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TMap<EGSTalentType, int32> Levels;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSTalentData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSTalentData();

	// Talent Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Talent Info")
	FString CharacterID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Talent Info")
	EGSTalentType TalentType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Talent Info")
	FString TalentName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Talent Info")
	FString TalentDescription;

	// Talent Levels
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Talent Levels")
	TArray<FGSTalentLevel> TalentLevels;

	// Talent Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Talent Visual")
	UTexture2D* TalentIcon;
};

UCLASS()
class GENSHIN_API AGSTalentSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSTalentSystem();

protected:
	virtual void BeginPlay() override;

	// Character talents
	UPROPERTY(BlueprintReadOnly, Category = "Talent System")
	TMap<FString, FGSTalentLevels> CharacterTalents;

	// Talent experience
	UPROPERTY(BlueprintReadOnly, Category = "Talent System")
	TMap<FString, FGSTalentLevels> TalentExperience;

public:	
	virtual void Tick(float DeltaTime) override;

	// Level up talent
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	bool LevelUpTalent(const FString& CharacterID, EGSTalentType TalentType, int32 Levels = 1);

	// Get talent level
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	int32 GetTalentLevel(const FString& CharacterID, EGSTalentType TalentType) const;

	// Get talent experience
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	int32 GetTalentExperience(const FString& CharacterID, EGSTalentType TalentType) const;

	// Add talent experience
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	void AddTalentExperience(const FString& CharacterID, EGSTalentType TalentType, int32 Experience);

	// Get talent data
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	UGSTalentData* GetTalentData(const FString& CharacterID, EGSTalentType TalentType) const;

	// Get talent level data
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	FGSTalentLevel GetTalentLevelData(const FString& CharacterID, EGSTalentType TalentType, int32 Level) const;

	// Check if can level up talent
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	bool CanLevelUpTalent(const FString& CharacterID, EGSTalentType TalentType) const;

	// Get all talents for character
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	TMap<EGSTalentType, int32> GetCharacterTalents(const FString& CharacterID) const;

	// Get talent damage multiplier
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	float GetTalentDamageMultiplier(const FString& CharacterID, EGSTalentType TalentType) const;

	// Get talent cooldown reduction
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	float GetTalentCooldownReduction(const FString& CharacterID, EGSTalentType TalentType) const;

	// Get talent energy cost reduction
	UFUNCTION(BlueprintCallable, Category = "Talent System")
	float GetTalentEnergyCostReduction(const FString& CharacterID, EGSTalentType TalentType) const;

	// Talent events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnTalentLeveledUp, const FString&, CharacterID, EGSTalentType, TalentType, int32, NewLevel);

	UPROPERTY(BlueprintAssignable, Category = "Talent System")
	FOnTalentLeveledUp OnTalentLeveledUp;
};
