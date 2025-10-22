// Fill out your copyright notice in the Description page of Project Settings.

#include "Enemy/GSEnemyCharacter.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "AttributeSet/UGSAttributeSet.h"

AGSEnemyCharacter::AGSEnemyCharacter()
{
	// Initialize enemy properties
	EnemyType = EGSEnemyType::Common;
	EnemyLevel = 1;
	ExperienceReward = 10.0f;
	MoraReward = 10;
	CurrentTarget = nullptr;
	bIsAggro = false;
	bIsDead = false;

	// Initialize AI properties
	DetectionRange = 500.0f;
	AttackRange = 200.0f;
	MoveSpeed = 300.0f;
}

void AGSEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize enemy data
	EnemyData.EnemyID = TEXT("Unknown");
	EnemyData.EnemyName = TEXT("Unknown Enemy");
	EnemyData.EnemyDescription = TEXT("A mysterious enemy");
	EnemyData.EnemyType = EnemyType;
	EnemyData.EnemyLevel = EnemyLevel;
	EnemyData.BaseHealth = 100.0f;
	EnemyData.BaseAttack = 20.0f;
	EnemyData.BaseDefense = 10.0f;
	EnemyData.ExperienceReward = ExperienceReward;
	EnemyData.MoraReward = MoraReward;
	EnemyData.DropItems = DropItems;
}

void AGSEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update AI behavior
	if (!bIsDead)
	{
		UpdateAI(DeltaTime);
	}
}

void AGSEnemyCharacter::SetEnemyData(const FGSEnemyData& NewEnemyData)
{
	EnemyData = NewEnemyData;
	EnemyType = NewEnemyData.EnemyType;
	EnemyLevel = NewEnemyData.EnemyLevel;
	ExperienceReward = NewEnemyData.ExperienceReward;
	MoraReward = NewEnemyData.MoraReward;
	DropItems = NewEnemyData.DropItems;
}

void AGSEnemyCharacter::SetCurrentTarget(AActor* Target)
{
	CurrentTarget = Target;
}

void AGSEnemyCharacter::SetAggro(bool bNewAggro)
{
	bIsAggro = bNewAggro;
	if (bIsAggro)
	{
		OnEnemyAggro.Broadcast(this);
	}
}

void AGSEnemyCharacter::SetDead(bool bNewDead)
{
	bIsDead = bNewDead;
	if (bIsDead)
	{
		OnDeath();
	}
}

void AGSEnemyCharacter::UpdateAI(float DeltaTime)
{
	// Find target if we don't have one
	if (!CurrentTarget)
	{
		FindTarget();
	}

	// If we have a target, move towards it
	if (CurrentTarget && !bIsDead)
	{
		if (IsTargetInRange())
		{
			// Attack target
			AttackTarget();
		}
		else if (IsTargetInDetectionRange())
		{
			// Move to target
			MoveToTarget();
		}
		else
		{
			// Target is out of range, lose aggro
			SetAggro(false);
			CurrentTarget = nullptr;
		}
	}
}

void AGSEnemyCharacter::FindTarget()
{
	// Find player character
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		ACharacter* PlayerCharacter = PlayerController->GetCharacter();
		if (PlayerCharacter)
		{
			float Distance = FVector::Dist(GetActorLocation(), PlayerCharacter->GetActorLocation());
			if (Distance <= DetectionRange)
			{
				CurrentTarget = PlayerCharacter;
				SetAggro(true);
			}
		}
	}
}

void AGSEnemyCharacter::MoveToTarget()
{
	if (!CurrentTarget)
	{
		return;
	}

	// Move towards target
	FVector Direction = (CurrentTarget->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	FVector NewLocation = GetActorLocation() + (Direction * MoveSpeed * GetWorld()->GetDeltaSeconds());
	SetActorLocation(NewLocation);
}

void AGSEnemyCharacter::AttackTarget()
{
	if (!CurrentTarget)
	{
		return;
	}

	// Perform attack
	UE_LOG(LogTemp, Warning, TEXT("Enemy %s attacks target %s"), *GetName(), *CurrentTarget->GetName());
}

bool AGSEnemyCharacter::IsTargetInRange() const
{
	if (!CurrentTarget)
	{
		return false;
	}

	float Distance = FVector::Dist(GetActorLocation(), CurrentTarget->GetActorLocation());
	return Distance <= AttackRange;
}

bool AGSEnemyCharacter::IsTargetInDetectionRange() const
{
	if (!CurrentTarget)
	{
		return false;
	}

	float Distance = FVector::Dist(GetActorLocation(), CurrentTarget->GetActorLocation());
	return Distance <= DetectionRange;
}

void AGSEnemyCharacter::OnDeath()
{
	// Give rewards
	GiveRewards();

	// Broadcast death event
	OnEnemyDeath.Broadcast(this);

	// Destroy enemy after a delay
	FTimerHandle DestroyTimer;
	GetWorld()->GetTimerManager().SetTimer(DestroyTimer, [this]()
	{
		Destroy();
	}, 2.0f, false);
}

void AGSEnemyCharacter::GiveRewards()
{
	// Give experience and mora to player
	APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
	if (PlayerController)
	{
		ACharacter* PlayerCharacter = PlayerController->GetCharacter();
		if (PlayerCharacter)
		{
			// This would typically give rewards to the player
			UE_LOG(LogTemp, Warning, TEXT("Enemy %s gives %f experience and %d mora"), 
				*GetName(), ExperienceReward, MoraReward);
		}
	}
}

