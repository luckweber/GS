// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSEventSystem.generated.h"

UENUM(BlueprintType)
enum class EGSEventType : uint8
{
	CharacterEvent	UMETA(DisplayName = "Character Event"),
	WeaponEvent		UMETA(DisplayName = "Weapon Event"),
	StoryEvent		UMETA(DisplayName = "Story Event"),
	MinigameEvent	UMETA(DisplayName = "Minigame Event"),
	LoginEvent		UMETA(DisplayName = "Login Event"),
	SpecialEvent	UMETA(DisplayName = "Special Event")
};

UENUM(BlueprintType)
enum class EGSEventStatus : uint8
{
	NotStarted		UMETA(DisplayName = "Not Started"),
	Active			UMETA(DisplayName = "Active"),
	Completed		UMETA(DisplayName = "Completed"),
	Expired			UMETA(DisplayName = "Expired")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSEventReward
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RewardID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RewardName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RewardType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Quantity = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsClaimed = false;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSEventObjective
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ObjectiveID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ObjectiveName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ObjectiveDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentProgress = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 RequiredProgress = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsCompleted = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSEventReward> Rewards;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSEventObjectives
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSEventObjective> Objectives;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSEventData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSEventData();

	// Event Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Info")
	FString EventID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Info")
	FString EventName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Info")
	FString EventDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Info")
	EGSEventType EventType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Info")
	FString EventCategory;

	// Event Timing
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Timing")
	FDateTime StartDate;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Timing")
	FDateTime EndDate;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Timing")
	bool bIsRecurring = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Timing")
	int32 RecurrenceDays = 0;

	// Event Requirements
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Requirements")
	int32 RequiredAdventureRank = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Requirements")
	TArray<FString> RequiredQuests;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Requirements")
	TArray<FString> RequiredCharacters;

	// Event Content
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Content")
	TArray<FGSEventObjective> Objectives;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Content")
	TArray<FGSEventReward> CompletionRewards;

	// Event Visual
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Visual")
	UTexture2D* EventIcon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Event Visual")
	UTexture2D* EventBanner;
};

UCLASS()
class GENSHIN_API AGSEventSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSEventSystem();

protected:
	virtual void BeginPlay() override;

	// Available events
	UPROPERTY(BlueprintReadOnly, Category = "Event System")
	TArray<UGSEventData*> AvailableEvents;

	// Active events
	UPROPERTY(BlueprintReadOnly, Category = "Event System")
	TArray<UGSEventData*> ActiveEvents;

	// Completed events
	UPROPERTY(BlueprintReadOnly, Category = "Event System")
	TArray<FString> CompletedEvents;

	// Event progress
	UPROPERTY(BlueprintReadOnly, Category = "Event System")
	TMap<FString, FGSEventObjectives> EventProgress;

	// Event status
	UPROPERTY(BlueprintReadOnly, Category = "Event System")
	TMap<FString, EGSEventStatus> EventStatus;

public:	
	virtual void Tick(float DeltaTime) override;

	// Start event
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool StartEvent(UGSEventData* EventData);

	// Complete event
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool CompleteEvent(UGSEventData* EventData);

	// Update event objective
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool UpdateEventObjective(const FString& EventID, const FString& ObjectiveID, int32 Progress);

	// Claim event reward
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool ClaimEventReward(const FString& EventID, const FString& RewardID);

	// Get event status
	UFUNCTION(BlueprintCallable, Category = "Event System")
	EGSEventStatus GetEventStatus(const FString& EventID) const;

	// Check if event is active
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool IsEventActive(const FString& EventID) const;

	// Check if event is completed
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool IsEventCompleted(const FString& EventID) const;

	// Get active events
	UFUNCTION(BlueprintCallable, Category = "Event System")
	TArray<UGSEventData*> GetActiveEvents() const { return ActiveEvents; }

	// Get available events
	UFUNCTION(BlueprintCallable, Category = "Event System")
	TArray<UGSEventData*> GetAvailableEvents() const { return AvailableEvents; }

	// Get events by type
	UFUNCTION(BlueprintCallable, Category = "Event System")
	TArray<UGSEventData*> GetEventsByType(EGSEventType EventType) const;

	// Get events by category
	UFUNCTION(BlueprintCallable, Category = "Event System")
	TArray<UGSEventData*> GetEventsByCategory(const FString& Category) const;

	// Add event
	UFUNCTION(BlueprintCallable, Category = "Event System")
	void AddEvent(UGSEventData* EventData);

	// Remove event
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool RemoveEvent(UGSEventData* EventData);

	// Update event status
	UFUNCTION(BlueprintCallable, Category = "Event System")
	void UpdateEventStatus();

	// Check if event should start
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool ShouldEventStart(UGSEventData* EventData) const;

	// Check if event should end
	UFUNCTION(BlueprintCallable, Category = "Event System")
	bool ShouldEventEnd(UGSEventData* EventData) const;

	// Get event progress
	UFUNCTION(BlueprintCallable, Category = "Event System")
	TArray<FGSEventObjective> GetEventProgress(const FString& EventID) const;

	// Get event rewards
	UFUNCTION(BlueprintCallable, Category = "Event System")
	TArray<FGSEventReward> GetEventRewards(const FString& EventID) const;

	// Event events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEventStarted, UGSEventData*, EventData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEventCompleted, UGSEventData*, EventData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEventExpired, UGSEventData*, EventData);

	UPROPERTY(BlueprintAssignable, Category = "Event System")
	FOnEventStarted OnEventStarted;

	UPROPERTY(BlueprintAssignable, Category = "Event System")
	FOnEventCompleted OnEventCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Event System")
	FOnEventExpired OnEventExpired;
};
