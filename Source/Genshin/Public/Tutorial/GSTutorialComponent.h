// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GSTutorialComponent.generated.h"

UENUM(BlueprintType)
enum class EGSTutorialType : uint8
{
	Basic		UMETA(DisplayName = "Basic"),
	Combat		UMETA(DisplayName = "Combat"),
	Magic		UMETA(DisplayName = "Magic"),
	Movement	UMETA(DisplayName = "Movement"),
	UI			UMETA(DisplayName = "UI"),
	Advanced	UMETA(DisplayName = "Advanced")
};

UENUM(BlueprintType)
enum class EGSTutorialState : uint8
{
	NotStarted	UMETA(DisplayName = "Not Started"),
	InProgress	UMETA(DisplayName = "In Progress"),
	Completed	UMETA(DisplayName = "Completed"),
	Skipped		UMETA(DisplayName = "Skipped"),
	Failed		UMETA(DisplayName = "Failed")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSTutorialStep
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString StepName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString StepDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString StepInstructions;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSTutorialType StepType = EGSTutorialType::Basic;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float StepDuration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsRequired = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanSkip = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoComplete = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer CompletionTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer FailureTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSTutorialData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString TutorialName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString TutorialDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSTutorialType TutorialType = EGSTutorialType::Basic;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FGSTutorialStep> TutorialSteps;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSTutorialState TutorialState = EGSTutorialState::NotStarted;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentStepIndex = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float TutorialDuration = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsRequired = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanSkip = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoStart = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer CompletionTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer FailureTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSTutorialProgress
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FString TutorialName;

	UPROPERTY(BlueprintReadOnly)
	EGSTutorialState TutorialState = EGSTutorialState::NotStarted;

	UPROPERTY(BlueprintReadOnly)
	int32 CurrentStepIndex = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 CompletedSteps = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 TotalSteps = 0;

	UPROPERTY(BlueprintReadOnly)
	float ProgressPercentage = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float TimeSpent = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	FDateTime StartTime;

	UPROPERTY(BlueprintReadOnly)
	FDateTime EndTime;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSTutorialComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSTutorialComponent();

protected:
	virtual void BeginPlay() override;

	// Tutorial data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tutorial System")
	TArray<FGSTutorialData> AvailableTutorials;

	// Active tutorials
	UPROPERTY(BlueprintReadOnly, Category = "Tutorial System")
	TArray<FGSTutorialData> ActiveTutorials;

	// Tutorial progress
	UPROPERTY(BlueprintReadOnly, Category = "Tutorial System")
	TArray<FGSTutorialProgress> TutorialProgress;

	// Tutorial settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tutorial Settings")
	bool bEnableTutorialSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tutorial Settings")
	bool bEnableAutoTutorials = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tutorial Settings")
	bool bEnableTutorialHints = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tutorial Settings")
	bool bEnableTutorialUI = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tutorial Settings")
	float TutorialUpdateRate = 0.1f;

	UPROPERTY(BlueprintReadOnly, Category = "Tutorial System")
	float TutorialUpdateTimer = 0.0f;

	// Tutorial limits
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tutorial Settings")
	int32 MaxActiveTutorials = 3;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tutorial Settings")
	int32 MaxTutorialSteps = 20;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializeTutorialSystem();

	// Tutorial management
	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool StartTutorial(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool StopTutorial(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool PauseTutorial(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool ResumeTutorial(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool SkipTutorial(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool CompleteTutorial(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool FailTutorial(const FString& TutorialName);

	// Tutorial step management
	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool NextStep(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool PreviousStep(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool GoToStep(const FString& TutorialName, int32 StepIndex);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool CompleteCurrentStep(const FString& TutorialName);

	// Tutorial queries
	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool IsTutorialActive(const FString& TutorialName) const;

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool IsTutorialCompleted(const FString& TutorialName) const;

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	bool CanStartTutorial(const FString& TutorialName) const;

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	EGSTutorialState GetTutorialState(const FString& TutorialName) const;

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	int32 GetCurrentStepIndex(const FString& TutorialName) const;

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	FGSTutorialStep GetCurrentStep(const FString& TutorialName) const;

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	FGSTutorialProgress GetTutorialProgress(const FString& TutorialName) const;

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	TArray<FGSTutorialData> GetActiveTutorials() const { return ActiveTutorials; }

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	TArray<FGSTutorialProgress> GetAllTutorialProgress() const { return TutorialProgress; }

	// Tutorial data management
	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	void AddTutorial(const FGSTutorialData& NewTutorial);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	void RemoveTutorial(const FString& TutorialName);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	FGSTutorialData GetTutorialData(const FString& TutorialName) const;

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	TArray<FGSTutorialData> GetAvailableTutorials() const { return AvailableTutorials; }

	// Tutorial settings
	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	void SetTutorialEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	void SetAutoTutorialsEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	void SetTutorialHintsEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Tutorial System")
	void SetTutorialUIEnabled(bool bEnabled);

	// Tutorial events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialStarted, const FString&, TutorialName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialStopped, const FString&, TutorialName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialPaused, const FString&, TutorialName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialResumed, const FString&, TutorialName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialSkipped, const FString&, TutorialName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialCompleted, const FString&, TutorialName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialFailed, const FString&, TutorialName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTutorialStepChanged, const FString&, TutorialName, int32, NewStepIndex);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTutorialProgressChanged, const FString&, TutorialName, float, NewProgress);

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialStarted OnTutorialStarted;

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialStopped OnTutorialStopped;

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialPaused OnTutorialPaused;

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialResumed OnTutorialResumed;

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialSkipped OnTutorialSkipped;

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialCompleted OnTutorialCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialFailed OnTutorialFailed;

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialStepChanged OnTutorialStepChanged;

	UPROPERTY(BlueprintAssignable, Category = "Tutorial System")
	FOnTutorialProgressChanged OnTutorialProgressChanged;

private:
	// Internal functions
	void UpdateTutorials(float DeltaTime);
	void UpdateTutorialProgress(float DeltaTime);
	void CheckTutorialCompletion();
	void CheckTutorialRequirements();
	void ExecuteTutorialStep(const FString& TutorialName, int32 StepIndex);
	void CompleteTutorialStep(const FString& TutorialName, int32 StepIndex);
	bool ValidateTutorial(const FGSTutorialData& TutorialData) const;
	bool CheckTutorialRequirements(const FGSTutorialData& TutorialData) const;
	void NotifyTutorialStarted(const FString& TutorialName);
	void NotifyTutorialStopped(const FString& TutorialName);
	void NotifyTutorialPaused(const FString& TutorialName);
	void NotifyTutorialResumed(const FString& TutorialName);
	void NotifyTutorialSkipped(const FString& TutorialName);
	void NotifyTutorialCompleted(const FString& TutorialName);
	void NotifyTutorialFailed(const FString& TutorialName);
	void NotifyTutorialStepChanged(const FString& TutorialName, int32 NewStepIndex);
	void NotifyTutorialProgressChanged(const FString& TutorialName, float NewProgress);
};
