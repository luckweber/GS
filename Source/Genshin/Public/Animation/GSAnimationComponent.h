// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/BlendSpace.h"
#include "Animation/AimOffsetBlendSpace.h"
#include "GameplayTagContainer.h"
#include "GSAnimationComponent.generated.h"

UENUM(BlueprintType)
enum class EGSAnimationState : uint8
{
	Idle		UMETA(DisplayName = "Idle"),
	Walking		UMETA(DisplayName = "Walking"),
	Running		UMETA(DisplayName = "Running"),
	Sprinting	UMETA(DisplayName = "Sprinting"),
	Jumping		UMETA(DisplayName = "Jumping"),
	Falling		UMETA(DisplayName = "Falling"),
	Landing		UMETA(DisplayName = "Landing"),
	Attacking	UMETA(DisplayName = "Attacking"),
	Casting		UMETA(DisplayName = "Casting"),
	Channeling	UMETA(DisplayName = "Channeling"),
	Stunned		UMETA(DisplayName = "Stunned"),
	Dead		UMETA(DisplayName = "Dead")
};

UENUM(BlueprintType)
enum class EGSAnimationType : uint8
{
	Locomotion	UMETA(DisplayName = "Locomotion"),
	Combat		UMETA(DisplayName = "Combat"),
	Magic		UMETA(DisplayName = "Magic"),
	Emote		UMETA(DisplayName = "Emote"),
	Death		UMETA(DisplayName = "Death")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAnimationData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AnimationName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AnimationDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAnimationType AnimationType = EGSAnimationType::Locomotion;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UAnimMontage* AnimationMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UBlendSpace* BlendSpace;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UAimOffsetBlendSpace* AimOffsetBlendSpace;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float PlayRate = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BlendInTime = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BlendOutTime = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bLooping = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanInterrupt = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanMoveWhilePlaying = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer ApplicationTags;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSActiveAnimation
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FGSAnimationData AnimationData;

	UPROPERTY(BlueprintReadOnly)
	EGSAnimationState AnimationState = EGSAnimationState::Idle;

	UPROPERTY(BlueprintReadOnly)
	float RemainingTime = 0.0f;

	UPROPERTY(BlueprintReadOnly)
	float PlayRate = 1.0f;

	UPROPERTY(BlueprintReadOnly)
	bool bIsPlaying = false;

	UPROPERTY(BlueprintReadOnly)
	bool bIsLooping = false;

	UPROPERTY(BlueprintReadOnly)
	FDateTime StartTime;

	UPROPERTY(BlueprintReadOnly)
	FDateTime EndTime;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSAnimationComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSAnimationComponent();

protected:
	virtual void BeginPlay() override;

	// Animation data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation System")
	TArray<FGSAnimationData> AvailableAnimations;

	// Active animations
	UPROPERTY(BlueprintReadOnly, Category = "Animation System")
	TArray<FGSActiveAnimation> ActiveAnimations;

	// Current animation
	UPROPERTY(BlueprintReadOnly, Category = "Animation System")
	FGSActiveAnimation CurrentAnimation;

	// Animation state
	UPROPERTY(BlueprintReadOnly, Category = "Animation System")
	EGSAnimationState AnimationState = EGSAnimationState::Idle;

	// Animation settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation Settings")
	bool bEnableAnimationSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation Settings")
	bool bEnableAnimationBlending = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation Settings")
	bool bEnableAnimationInterruption = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation Settings")
	bool bEnableAnimationEvents = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Animation Settings")
	float AnimationUpdateRate = 0.1f;

	UPROPERTY(BlueprintReadOnly, Category = "Animation System")
	float AnimationUpdateTimer = 0.0f;

	// Character reference
	UPROPERTY(BlueprintReadOnly, Category = "Animation System")
	class ACharacter* Character;

	UPROPERTY(BlueprintReadOnly, Category = "Animation System")
	class UAnimInstance* AnimInstance;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializeAnimationSystem();

	// Animation management
	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool PlayAnimation(const FString& AnimationName);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool PlayAnimationByType(EGSAnimationType AnimationType);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool PlayAnimationByState(EGSAnimationState NewAnimationState);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool StopAnimation(const FString& AnimationName);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool StopAllAnimations();

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool PauseAnimation(const FString& AnimationName);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool ResumeAnimation(const FString& AnimationName);

	// Animation queries
	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool IsAnimationPlaying(const FString& AnimationName) const;

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool IsAnimationPlayingByType(EGSAnimationType AnimationType) const;

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	bool CanPlayAnimation(const FString& AnimationName) const;

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	float GetAnimationRemainingTime(const FString& AnimationName) const;

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	FGSActiveAnimation GetActiveAnimation(const FString& AnimationName) const;

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	TArray<FGSActiveAnimation> GetActiveAnimations() const { return ActiveAnimations; }

	// Animation data management
	UFUNCTION(BlueprintCallable, Category = "Animation System")
	void AddAnimation(const FGSAnimationData& NewAnimation);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	void RemoveAnimation(const FString& AnimationName);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	FGSAnimationData GetAnimationData(const FString& AnimationName) const;

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	TArray<FGSAnimationData> GetAvailableAnimations() const { return AvailableAnimations; }

	// Animation state management
	UFUNCTION(BlueprintCallable, Category = "Animation System")
	void SetAnimationState(EGSAnimationState NewState);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	EGSAnimationState GetAnimationState() const { return AnimationState; }

	// Animation blending
	UFUNCTION(BlueprintCallable, Category = "Animation System")
	void BlendToAnimation(const FString& AnimationName, float BlendTime = 0.2f);

	UFUNCTION(BlueprintCallable, Category = "Animation System")
	void CrossFadeToAnimation(const FString& AnimationName, float CrossFadeTime = 0.2f);

	// Animation events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnimationStarted, const FString&, AnimationName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnimationCompleted, const FString&, AnimationName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnimationStopped, const FString&, AnimationName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnimationPaused, const FString&, AnimationName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnimationResumed, const FString&, AnimationName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAnimationStateChanged, EGSAnimationState, NewState);

	UPROPERTY(BlueprintAssignable, Category = "Animation System")
	FOnAnimationStarted OnAnimationStarted;

	UPROPERTY(BlueprintAssignable, Category = "Animation System")
	FOnAnimationCompleted OnAnimationCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Animation System")
	FOnAnimationStopped OnAnimationStopped;

	UPROPERTY(BlueprintAssignable, Category = "Animation System")
	FOnAnimationPaused OnAnimationPaused;

	UPROPERTY(BlueprintAssignable, Category = "Animation System")
	FOnAnimationResumed OnAnimationResumed;

	UPROPERTY(BlueprintAssignable, Category = "Animation System")
	FOnAnimationStateChanged OnAnimationStateChanged;

private:
	// Internal functions
	void UpdateAnimations(float DeltaTime);
	void UpdateAnimationState();
	void CheckAnimationCompletion();
	void ExecuteAnimation(const FGSAnimationData& AnimationData);
	void StopAnimationInternal(const FString& AnimationName);
	bool ValidateAnimation(const FGSAnimationData& AnimationData) const;
	bool CheckAnimationRequirements(const FGSAnimationData& AnimationData) const;
	void NotifyAnimationStarted(const FString& AnimationName);
	void NotifyAnimationCompleted(const FString& AnimationName);
	void NotifyAnimationStopped(const FString& AnimationName);
	void NotifyAnimationPaused(const FString& AnimationName);
	void NotifyAnimationResumed(const FString& AnimationName);
};
