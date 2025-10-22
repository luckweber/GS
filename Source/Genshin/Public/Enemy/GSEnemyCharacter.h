// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/GSCharacterBase.h"
#include "GSEnemyCharacter.generated.h"

UENUM(BlueprintType)
enum class EGSEnemyType : uint8
{
	Common		UMETA(DisplayName = "Common Enemy"),
	Elite		UMETA(DisplayName = "Elite Enemy"),
	Boss		UMETA(DisplayName = "Boss Enemy"),
	WeeklyBoss	UMETA(DisplayName = "Weekly Boss")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSEnemyData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnemyID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnemyName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnemyDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSEnemyType EnemyType;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 EnemyLevel = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseAttack = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float BaseDefense = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ExperienceReward = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MoraReward = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FString> DropItems;
};

UCLASS()
class GENSHIN_API AGSEnemyCharacter : public AGSCharacterBase
{
	GENERATED_BODY()

public:
	AGSEnemyCharacter();

protected:
	virtual void BeginPlay() override;

	// Enemy data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	FGSEnemyData EnemyData;

	// Enemy type
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	EGSEnemyType EnemyType = EGSEnemyType::Common;

	// Enemy level
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	int32 EnemyLevel = 1;

	// Experience reward
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	float ExperienceReward = 10.0f;

	// Mora reward
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	int32 MoraReward = 10;

	// Drop items
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	TArray<FString> DropItems;

	// AI behavior
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	float DetectionRange = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	float AttackRange = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	float MoveSpeed = 300.0f;

	// Current target
	UPROPERTY(BlueprintReadOnly, Category = "AI")
	AActor* CurrentTarget;

	// AI state
	UPROPERTY(BlueprintReadOnly, Category = "AI")
	bool bIsAggro = false;

	UPROPERTY(BlueprintReadOnly, Category = "AI")
	bool bIsDead = false;

public:
	virtual void Tick(float DeltaTime) override;

	// Set enemy data
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void SetEnemyData(const FGSEnemyData& NewEnemyData);

	// Get enemy data
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	FGSEnemyData GetEnemyData() const { return EnemyData; }

	// Get enemy type
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	EGSEnemyType GetEnemyType() const { return EnemyType; }

	// Get enemy level
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	int32 GetEnemyLevel() const { return EnemyLevel; }

	// Get experience reward
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	float GetExperienceReward() const { return ExperienceReward; }

	// Get mora reward
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	int32 GetMoraReward() const { return MoraReward; }

	// Get drop items
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	TArray<FString> GetDropItems() const { return DropItems; }

	// Set current target
	UFUNCTION(BlueprintCallable, Category = "AI")
	void SetCurrentTarget(AActor* Target);

	// Get current target
	UFUNCTION(BlueprintCallable, Category = "AI")
	AActor* GetCurrentTarget() const { return CurrentTarget; }

	// Check if enemy is aggro
	UFUNCTION(BlueprintCallable, Category = "AI")
	bool IsAggro() const { return bIsAggro; }

	// Set aggro state
	UFUNCTION(BlueprintCallable, Category = "AI")
	void SetAggro(bool bNewAggro);

	// Check if enemy is dead
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	bool IsDead() const { return bIsDead; }

	// Set dead state
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void SetDead(bool bNewDead);

	// AI behavior functions
	UFUNCTION(BlueprintCallable, Category = "AI")
	void UpdateAI(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "AI")
	void FindTarget();

	UFUNCTION(BlueprintCallable, Category = "AI")
	void MoveToTarget();

	UFUNCTION(BlueprintCallable, Category = "AI")
	void AttackTarget();

	UFUNCTION(BlueprintCallable, Category = "AI")
	bool IsTargetInRange() const;

	UFUNCTION(BlueprintCallable, Category = "AI")
	bool IsTargetInDetectionRange() const;

	// Death functions
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void OnDeath();

	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void GiveRewards();

	// Enemy events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyDeath, AGSEnemyCharacter*, Enemy);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyAggro, AGSEnemyCharacter*, Enemy);

	UPROPERTY(BlueprintAssignable, Category = "Enemy")
	FOnEnemyDeath OnEnemyDeath;

	UPROPERTY(BlueprintAssignable, Category = "Enemy")
	FOnEnemyAggro OnEnemyAggro;
};

