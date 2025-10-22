// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSQuestSystem.generated.h"

UENUM(BlueprintType)
enum class EGSQuestType : uint8
{
	Main			UMETA(DisplayName = "Main Quest"),
	Side			UMETA(DisplayName = "Side Quest"),
	Daily			UMETA(DisplayName = "Daily Quest"),
	Event			UMETA(DisplayName = "Event Quest"),
	World			UMETA(DisplayName = "World Quest")
};

UENUM(BlueprintType)
enum class EGSQuestStatus : uint8
{
	NotStarted		UMETA(DisplayName = "Not Started"),
	InProgress		UMETA(DisplayName = "In Progress"),
	Completed		UMETA(DisplayName = "Completed"),
	Failed			UMETA(DisplayName = "Failed")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSQuestObjective
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ObjectiveID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ObjectiveDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentProgress = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredProgress = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsCompleted = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag ObjectiveTag;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSQuestReward
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Experience = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Mora = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Primogems = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> Items;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> Weapons;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> Artifacts;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSQuestObjectives
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSQuestObjective> Objectives;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSQuestData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSQuestData();

	// Quest Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest Info")
	FString QuestID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest Info")
	FString QuestName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest Info")
	FString QuestDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest Info")
	EGSQuestType QuestType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Quest Info")
	int32 QuestLevel = 1;

	// Quest Requirements
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Requirements")
	TArray<FString> PrerequisiteQuests;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Requirements")
	int32 RequiredAdventureRank = 1;

	// Quest Objectives
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Objectives")
	TArray<FGSQuestObjective> Objectives;

	// Quest Rewards
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rewards")
	FGSQuestReward Rewards;

	// Quest Location
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Location")
	FVector QuestLocation;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Location")
	FString QuestRegion;
};

UCLASS()
class GENSHIN_API AGSQuestSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSQuestSystem();

protected:
	virtual void BeginPlay() override;

	// Active Quests
	UPROPERTY(BlueprintReadOnly, Category = "Quest System")
	TArray<UGSQuestData*> ActiveQuests;

	// Completed Quests
	UPROPERTY(BlueprintReadOnly, Category = "Quest System")
	TArray<FString> CompletedQuests;

	// Failed Quests
	UPROPERTY(BlueprintReadOnly, Category = "Quest System")
	TArray<FString> FailedQuests;

	// Quest Progress
	UPROPERTY(BlueprintReadOnly, Category = "Quest System")
	TMap<FString, FGSQuestObjectives> QuestProgress;

public:	
	virtual void Tick(float DeltaTime) override;

	// Start a quest
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	bool StartQuest(UGSQuestData* QuestData);

	// Complete a quest
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	bool CompleteQuest(const FString& QuestID);

	// Fail a quest
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	bool FailQuest(const FString& QuestID);

	// Update quest objective
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	bool UpdateQuestObjective(const FString& QuestID, const FString& ObjectiveID, int32 Progress);

	// Check if quest is completed
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	bool IsQuestCompleted(const FString& QuestID) const;

	// Check if quest is active
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	bool IsQuestActive(const FString& QuestID) const;

	// Get quest status
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	EGSQuestStatus GetQuestStatus(const FString& QuestID) const;

	// Get active quests
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	TArray<UGSQuestData*> GetActiveQuests() const { return ActiveQuests; }

	// Get completed quests
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	TArray<FString> GetCompletedQuests() const { return CompletedQuests; }

	// Check quest requirements
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	bool CanStartQuest(UGSQuestData* QuestData) const;

	// Get quest by ID
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	UGSQuestData* GetQuestByID(const FString& QuestID) const;

	// Update quest progress
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	void UpdateQuestProgress(const FString& QuestID, const FString& ObjectiveID, int32 Progress);

	// Check if all objectives are completed
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	bool AreAllObjectivesCompleted(const FString& QuestID) const;

	// Give quest rewards
	UFUNCTION(BlueprintCallable, Category = "Quest System")
	void GiveQuestRewards(const FGSQuestReward& Rewards);

	// Quest events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestStarted, UGSQuestData*, QuestData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestCompleted, UGSQuestData*, QuestData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQuestFailed, UGSQuestData*, QuestData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnQuestObjectiveUpdated, UGSQuestData*, QuestData, const FString&, ObjectiveID, int32, Progress);

	UPROPERTY(BlueprintAssignable, Category = "Quest System")
	FOnQuestStarted OnQuestStarted;

	UPROPERTY(BlueprintAssignable, Category = "Quest System")
	FOnQuestCompleted OnQuestCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Quest System")
	FOnQuestFailed OnQuestFailed;

	UPROPERTY(BlueprintAssignable, Category = "Quest System")
	FOnQuestObjectiveUpdated OnQuestObjectiveUpdated;
};
