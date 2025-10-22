// Fill out your copyright notice in the Description page of Project Settings.

#include "Animation/GSAnimationComponent.h"
#include "GameplayTagsModule.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Animation/BlendSpace.h"
#include "Animation/AimOffsetBlendSpace.h"
#include "Misc/DateTime.h"

UGSAnimationComponent::UGSAnimationComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	AnimationState = EGSAnimationState::Idle;
	AnimationUpdateTimer = 0.0f;
	Character = nullptr;
	AnimInstance = nullptr;
	bEnableAnimationSystem = true;
	bEnableAnimationBlending = true;
	bEnableAnimationInterruption = true;
	bEnableAnimationEvents = true;
	AnimationUpdateRate = 0.1f;
}

void UGSAnimationComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeAnimationSystem();
}

void UGSAnimationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableAnimationSystem)
	{
		UpdateAnimations(DeltaTime);
		UpdateAnimationState();
		CheckAnimationCompletion();
	}
}

void UGSAnimationComponent::InitializeAnimationSystem()
{
	// Get character reference
	Character = Cast<ACharacter>(GetOwner());
	if (Character)
	{
		AnimInstance = Character->GetMesh()->GetAnimInstance();
	}

	// Initialize default animations
	FGSAnimationData IdleAnimation;
	IdleAnimation.AnimationName = TEXT("Idle");
	IdleAnimation.AnimationDescription = TEXT("Idle animation");
	IdleAnimation.AnimationType = EGSAnimationType::Locomotion;
	IdleAnimation.PlayRate = 1.0f;
	IdleAnimation.BlendInTime = 0.2f;
	IdleAnimation.BlendOutTime = 0.2f;
	IdleAnimation.bLooping = true;
	IdleAnimation.bCanInterrupt = true;
	IdleAnimation.bCanMoveWhilePlaying = true;
	AvailableAnimations.Add(IdleAnimation);

	FGSAnimationData WalkAnimation;
	WalkAnimation.AnimationName = TEXT("Walk");
	WalkAnimation.AnimationDescription = TEXT("Walking animation");
	WalkAnimation.AnimationType = EGSAnimationType::Locomotion;
	WalkAnimation.PlayRate = 1.0f;
	WalkAnimation.BlendInTime = 0.2f;
	WalkAnimation.BlendOutTime = 0.2f;
	WalkAnimation.bLooping = true;
	WalkAnimation.bCanInterrupt = true;
	WalkAnimation.bCanMoveWhilePlaying = true;
	AvailableAnimations.Add(WalkAnimation);

	FGSAnimationData RunAnimation;
	RunAnimation.AnimationName = TEXT("Run");
	RunAnimation.AnimationDescription = TEXT("Running animation");
	RunAnimation.AnimationType = EGSAnimationType::Locomotion;
	RunAnimation.PlayRate = 1.0f;
	RunAnimation.BlendInTime = 0.2f;
	RunAnimation.BlendOutTime = 0.2f;
	RunAnimation.bLooping = true;
	RunAnimation.bCanInterrupt = true;
	RunAnimation.bCanMoveWhilePlaying = true;
	AvailableAnimations.Add(RunAnimation);

	FGSAnimationData AttackAnimation;
	AttackAnimation.AnimationName = TEXT("Attack");
	AttackAnimation.AnimationDescription = TEXT("Attack animation");
	AttackAnimation.AnimationType = EGSAnimationType::Combat;
	AttackAnimation.PlayRate = 1.0f;
	AttackAnimation.BlendInTime = 0.1f;
	AttackAnimation.BlendOutTime = 0.2f;
	AttackAnimation.bLooping = false;
	AttackAnimation.bCanInterrupt = true;
	AttackAnimation.bCanMoveWhilePlaying = false;
	AvailableAnimations.Add(AttackAnimation);

	FGSAnimationData CastAnimation;
	CastAnimation.AnimationName = TEXT("Cast");
	CastAnimation.AnimationDescription = TEXT("Casting animation");
	CastAnimation.AnimationType = EGSAnimationType::Magic;
	CastAnimation.PlayRate = 1.0f;
	CastAnimation.BlendInTime = 0.1f;
	CastAnimation.BlendOutTime = 0.2f;
	CastAnimation.bLooping = false;
	CastAnimation.bCanInterrupt = true;
	CastAnimation.bCanMoveWhilePlaying = false;
	AvailableAnimations.Add(CastAnimation);

	UE_LOG(LogTemp, Warning, TEXT("Animation component initialized"));
}

void UGSAnimationComponent::UpdateAnimations(float DeltaTime)
{
	AnimationUpdateTimer += DeltaTime;
	if (AnimationUpdateTimer >= AnimationUpdateRate)
	{
		AnimationUpdateTimer = 0.0f;
		// Update animation logic
	}
}

void UGSAnimationComponent::UpdateAnimationState()
{
	// Update animation state based on current conditions
	// This would typically check character movement, combat state, etc.
}

void UGSAnimationComponent::CheckAnimationCompletion()
{
	// Check if any animations have completed
	for (int32 i = ActiveAnimations.Num() - 1; i >= 0; i--)
	{
		FGSActiveAnimation& Animation = ActiveAnimations[i];
		if (Animation.bIsPlaying)
		{
			Animation.RemainingTime -= AnimationUpdateRate;
			if (Animation.RemainingTime <= 0.0f && !Animation.bIsLooping)
			{
				// Animation completed
				NotifyAnimationCompleted(Animation.AnimationData.AnimationName);
				Animation.bIsPlaying = false;
				ActiveAnimations.RemoveAt(i);
			}
		}
	}
}

bool UGSAnimationComponent::PlayAnimation(const FString& AnimationName)
{
	if (!bEnableAnimationSystem)
	{
		return false;
	}

	// Find animation data
	FGSAnimationData AnimationData = GetAnimationData(AnimationName);
	if (AnimationData.AnimationName.IsEmpty())
	{
		return false;
	}

	// Check if can play animation
	if (!CanPlayAnimation(AnimationName))
	{
		return false;
	}

	// Validate animation
	if (!ValidateAnimation(AnimationData))
	{
		return false;
	}

	// Check requirements
	if (!CheckAnimationRequirements(AnimationData))
	{
		return false;
	}

	// Execute animation
	ExecuteAnimation(AnimationData);

	// Create active animation
	FGSActiveAnimation ActiveAnimation;
	ActiveAnimation.AnimationData = AnimationData;
	ActiveAnimation.AnimationState = AnimationState;
	ActiveAnimation.RemainingTime = AnimationData.AnimationMontage ? AnimationData.AnimationMontage->GetPlayLength() : 1.0f;
	ActiveAnimation.PlayRate = AnimationData.PlayRate;
	ActiveAnimation.bIsPlaying = true;
	ActiveAnimation.bIsLooping = AnimationData.bLooping;
	ActiveAnimation.StartTime = FDateTime::Now();
	ActiveAnimation.EndTime = FDateTime::Now() + FTimespan::FromSeconds(ActiveAnimation.RemainingTime);

	ActiveAnimations.Add(ActiveAnimation);
	CurrentAnimation = ActiveAnimation;

	// Notify animation started
	NotifyAnimationStarted(AnimationName);

	UE_LOG(LogTemp, Warning, TEXT("Animation started: %s"), *AnimationName);
	return true;
}

bool UGSAnimationComponent::PlayAnimationByType(EGSAnimationType AnimationType)
{
	// Find animation by type
	for (const FGSAnimationData& AnimationData : AvailableAnimations)
	{
		if (AnimationData.AnimationType == AnimationType)
		{
			return PlayAnimation(AnimationData.AnimationName);
		}
	}
	return false;
}

bool UGSAnimationComponent::PlayAnimationByState(EGSAnimationState NewAnimationState)
{
	// Find animation by state
	for (const FGSAnimationData& AnimationData : AvailableAnimations)
	{
		if (AnimationData.AnimationName == TEXT("Idle") && NewAnimationState == EGSAnimationState::Idle)
		{
			return PlayAnimation(AnimationData.AnimationName);
		}
		else if (AnimationData.AnimationName == TEXT("Walk") && NewAnimationState == EGSAnimationState::Walking)
		{
			return PlayAnimation(AnimationData.AnimationName);
		}
		else if (AnimationData.AnimationName == TEXT("Run") && NewAnimationState == EGSAnimationState::Running)
		{
			return PlayAnimation(AnimationData.AnimationName);
		}
		else if (AnimationData.AnimationName == TEXT("Attack") && NewAnimationState == EGSAnimationState::Attacking)
		{
			return PlayAnimation(AnimationData.AnimationName);
		}
		else if (AnimationData.AnimationName == TEXT("Cast") && NewAnimationState == EGSAnimationState::Casting)
		{
			return PlayAnimation(AnimationData.AnimationName);
		}
	}
	return false;
}

bool UGSAnimationComponent::StopAnimation(const FString& AnimationName)
{
	if (!bEnableAnimationSystem)
	{
		return false;
	}

	// Find and stop animation
	for (int32 i = 0; i < ActiveAnimations.Num(); i++)
	{
		if (ActiveAnimations[i].AnimationData.AnimationName == AnimationName)
		{
			StopAnimationInternal(AnimationName);
			ActiveAnimations.RemoveAt(i);
			NotifyAnimationStopped(AnimationName);
			UE_LOG(LogTemp, Warning, TEXT("Animation stopped: %s"), *AnimationName);
			return true;
		}
	}

	return false;
}

bool UGSAnimationComponent::StopAllAnimations()
{
	if (!bEnableAnimationSystem)
	{
		return false;
	}

	// Stop all animations
	for (const FGSActiveAnimation& Animation : ActiveAnimations)
	{
		StopAnimationInternal(Animation.AnimationData.AnimationName);
		NotifyAnimationStopped(Animation.AnimationData.AnimationName);
	}

	ActiveAnimations.Empty();
	UE_LOG(LogTemp, Warning, TEXT("All animations stopped"));
	return true;
}

bool UGSAnimationComponent::PauseAnimation(const FString& AnimationName)
{
	if (!bEnableAnimationSystem)
	{
		return false;
	}

	// Find and pause animation
	for (FGSActiveAnimation& Animation : ActiveAnimations)
	{
		if (Animation.AnimationData.AnimationName == AnimationName)
		{
			Animation.bIsPlaying = false;
			NotifyAnimationPaused(AnimationName);
			UE_LOG(LogTemp, Warning, TEXT("Animation paused: %s"), *AnimationName);
			return true;
		}
	}

	return false;
}

bool UGSAnimationComponent::ResumeAnimation(const FString& AnimationName)
{
	if (!bEnableAnimationSystem)
	{
		return false;
	}

	// Find and resume animation
	for (FGSActiveAnimation& Animation : ActiveAnimations)
	{
		if (Animation.AnimationData.AnimationName == AnimationName)
		{
			Animation.bIsPlaying = true;
			NotifyAnimationResumed(AnimationName);
			UE_LOG(LogTemp, Warning, TEXT("Animation resumed: %s"), *AnimationName);
			return true;
		}
	}

	return false;
}

bool UGSAnimationComponent::IsAnimationPlaying(const FString& AnimationName) const
{
	for (const FGSActiveAnimation& Animation : ActiveAnimations)
	{
		if (Animation.AnimationData.AnimationName == AnimationName)
		{
			return Animation.bIsPlaying;
		}
	}
	return false;
}

bool UGSAnimationComponent::IsAnimationPlayingByType(EGSAnimationType AnimationType) const
{
	for (const FGSActiveAnimation& Animation : ActiveAnimations)
	{
		if (Animation.AnimationData.AnimationType == AnimationType && Animation.bIsPlaying)
		{
			return true;
		}
	}
	return false;
}

bool UGSAnimationComponent::CanPlayAnimation(const FString& AnimationName) const
{
	if (!bEnableAnimationSystem)
	{
		return false;
	}

	// Find animation data
	FGSAnimationData AnimationData = GetAnimationData(AnimationName);
	if (AnimationData.AnimationName.IsEmpty())
	{
		return false;
	}

	// Check if animation can be interrupted
	if (!AnimationData.bCanInterrupt)
	{
		// Check if any non-interruptible animation is playing
		for (const FGSActiveAnimation& Animation : ActiveAnimations)
		{
			if (Animation.bIsPlaying && !Animation.AnimationData.bCanInterrupt)
			{
				return false;
			}
		}
	}

	return true;
}

float UGSAnimationComponent::GetAnimationRemainingTime(const FString& AnimationName) const
{
	for (const FGSActiveAnimation& Animation : ActiveAnimations)
	{
		if (Animation.AnimationData.AnimationName == AnimationName)
		{
			return Animation.RemainingTime;
		}
	}
	return 0.0f;
}

FGSActiveAnimation UGSAnimationComponent::GetActiveAnimation(const FString& AnimationName) const
{
	for (const FGSActiveAnimation& Animation : ActiveAnimations)
	{
		if (Animation.AnimationData.AnimationName == AnimationName)
		{
			return Animation;
		}
	}
	return FGSActiveAnimation();
}

void UGSAnimationComponent::AddAnimation(const FGSAnimationData& NewAnimation)
{
	// Check if animation already exists
	for (int32 i = 0; i < AvailableAnimations.Num(); i++)
	{
		if (AvailableAnimations[i].AnimationName == NewAnimation.AnimationName)
		{
			AvailableAnimations[i] = NewAnimation;
			return;
		}
	}

	// Add new animation
	AvailableAnimations.Add(NewAnimation);
}

void UGSAnimationComponent::RemoveAnimation(const FString& AnimationName)
{
	AvailableAnimations.RemoveAll([AnimationName](const FGSAnimationData& Animation) {
		return Animation.AnimationName == AnimationName;
	});
}

FGSAnimationData UGSAnimationComponent::GetAnimationData(const FString& AnimationName) const
{
	for (const FGSAnimationData& AnimationData : AvailableAnimations)
	{
		if (AnimationData.AnimationName == AnimationName)
		{
			return AnimationData;
		}
	}
	return FGSAnimationData();
}

void UGSAnimationComponent::SetAnimationState(EGSAnimationState NewState)
{
	if (AnimationState != NewState)
	{
		AnimationState = NewState;
		OnAnimationStateChanged.Broadcast(NewState);
		UE_LOG(LogTemp, Warning, TEXT("Animation state changed to: %d"), (int32)NewState);
	}
}

void UGSAnimationComponent::BlendToAnimation(const FString& AnimationName, float BlendTime)
{
	// This would typically handle animation blending
	// For now, just play the animation
	PlayAnimation(AnimationName);
}

void UGSAnimationComponent::CrossFadeToAnimation(const FString& AnimationName, float CrossFadeTime)
{
	// This would typically handle cross-fading between animations
	// For now, just play the animation
	PlayAnimation(AnimationName);
}

void UGSAnimationComponent::ExecuteAnimation(const FGSAnimationData& AnimationData)
{
	// Execute animation logic based on type
	if (AnimationData.AnimationMontage && AnimInstance)
	{
		// Play montage
		AnimInstance->Montage_Play(AnimationData.AnimationMontage, AnimationData.PlayRate);
	}
	else if (AnimationData.BlendSpace && AnimInstance)
	{
		// Set blend space
		// This would typically set blend space parameters
	}
	else if (AnimationData.AimOffsetBlendSpace && AnimInstance)
	{
		// Set aim offset blend space
		// This would typically set aim offset parameters
	}

	UE_LOG(LogTemp, Warning, TEXT("Executed animation: %s"), *AnimationData.AnimationName);
}

void UGSAnimationComponent::StopAnimationInternal(const FString& AnimationName)
{
	// Stop animation internally
	if (AnimInstance)
	{
		// Stop montage
		AnimInstance->Montage_Stop(0.2f);
	}
}

bool UGSAnimationComponent::ValidateAnimation(const FGSAnimationData& AnimationData) const
{
	// Check if animation is valid
	if (AnimationData.AnimationName.IsEmpty())
	{
		return false;
	}

	// Check if animation montage is valid
	if (AnimationData.AnimationMontage)
	{
		// This would typically validate the montage
		// For now, assume always true
	}

	// Check if blend space is valid
	if (AnimationData.BlendSpace)
	{
		// This would typically validate the blend space
		// For now, assume always true
	}

	// Check if aim offset blend space is valid
	if (AnimationData.AimOffsetBlendSpace)
	{
		// This would typically validate the aim offset blend space
		// For now, assume always true
	}

	return true;
}

bool UGSAnimationComponent::CheckAnimationRequirements(const FGSAnimationData& AnimationData) const
{
	// Check required tags
	if (!AnimationData.RequiredTags.IsEmpty())
	{
		// This would typically check against character tags
		// For now, assume always true
	}

	return true;
}

void UGSAnimationComponent::NotifyAnimationStarted(const FString& AnimationName)
{
	OnAnimationStarted.Broadcast(AnimationName);
}

void UGSAnimationComponent::NotifyAnimationCompleted(const FString& AnimationName)
{
	OnAnimationCompleted.Broadcast(AnimationName);
}

void UGSAnimationComponent::NotifyAnimationStopped(const FString& AnimationName)
{
	OnAnimationStopped.Broadcast(AnimationName);
}

void UGSAnimationComponent::NotifyAnimationPaused(const FString& AnimationName)
{
	OnAnimationPaused.Broadcast(AnimationName);
}

void UGSAnimationComponent::NotifyAnimationResumed(const FString& AnimationName)
{
	OnAnimationResumed.Broadcast(AnimationName);
}
