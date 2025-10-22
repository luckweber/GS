// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "GameplayTagContainer.h"
#include "GSInputConfig.generated.h"

USTRUCT(BlueprintType)
struct GENSHIN_API FGSInputAction
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ActionName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ActionDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputAction* InputAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag InputTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanHold = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanRelease = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCanCancel = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float HoldTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ReleaseTime = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CancelTime = 0.0f;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSInputMapping
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString MappingName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString MappingDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UInputMappingContext* InputMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 Priority = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsActive = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer RequiredTags;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTagContainer IgnoreTags;
};

UCLASS()
class GENSHIN_API UGSInputConfig : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSInputConfig();

	// Input actions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Actions")
	TArray<FGSInputAction> InputActions;

	// Input mappings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Mappings")
	TArray<FGSInputMapping> InputMappings;

	// Default input actions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* AttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* ElementalSkillAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* ElementalBurstAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* ChargedAttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Actions")
	UInputAction* PlungingAttackAction;

	// Default input mappings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Mappings")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Mappings")
	UInputMappingContext* CombatMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Default Mappings")
	UInputMappingContext* UIMappingContext;

	// Input settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Settings")
	float InputBufferTime = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Settings")
	float HoldThreshold = 0.2f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Settings")
	float ReleaseThreshold = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Settings")
	float CancelThreshold = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Settings")
	bool bEnableInputBuffering = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Settings")
	bool bEnableInputCombo = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Settings")
	bool bEnableInputHold = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input Settings")
	bool bEnableInputRelease = true;

	// Utility functions
	UFUNCTION(BlueprintCallable, Category = "Input Config")
	FGSInputAction GetInputAction(const FString& ActionName) const;

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	FGSInputAction GetInputActionByTag(const FGameplayTag& InputTag) const;

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	FGSInputAction GetInputActionByAbilityTag(const FGameplayTag& AbilityTag) const;

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	FGSInputMapping GetInputMapping(const FString& MappingName) const;

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	TArray<FGSInputAction> GetInputActionsByTag(const FGameplayTag& InputTag) const;

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	TArray<FGSInputAction> GetInputActionsByAbilityTag(const FGameplayTag& AbilityTag) const;

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	bool IsInputActionValid(const FString& ActionName) const;

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	bool IsInputMappingValid(const FString& MappingName) const;

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	void AddInputAction(const FGSInputAction& InputAction);

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	void RemoveInputAction(const FString& ActionName);

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	void AddInputMapping(const FGSInputMapping& InputMapping);

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	void RemoveInputMapping(const FString& MappingName);

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	void UpdateInputAction(const FString& ActionName, const FGSInputAction& NewInputAction);

	UFUNCTION(BlueprintCallable, Category = "Input Config")
	void UpdateInputMapping(const FString& MappingName, const FGSInputMapping& NewInputMapping);

	// Static access
	static UGSInputConfig* Get();
	static void InitializeDefaultConfig();
};
