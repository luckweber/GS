// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayEffect.h"
#include "Character/GSCharacterBase.h"
#include "GSCharacterData.generated.h"

class UGSGameplayAbility;

UCLASS(BlueprintType)
class GENSHIN_API UGSCharacterData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSCharacterData();

	// Character Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Info")
	FString CharacterName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Info")
	FString CharacterDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Info")
	EGSCharacterElement Element;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Info")
	EGSWeaponType WeaponType;

	// Character Stats
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Base Stats")
	float BaseHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Base Stats")
	float BaseAttack = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Base Stats")
	float BaseDefense = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Base Stats")
	float BaseElementalMastery = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Base Stats")
	float BaseCriticalRate = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Base Stats")
	float BaseCriticalDamage = 50.0f;

	// Abilities
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Abilities")
	TArray<TSubclassOf<UGSGameplayAbility>> Abilities;

	// Default Attributes Gameplay Effect
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gameplay Effects")
	TSubclassOf<UGameplayEffect> DefaultAttributes;

	// Level Up Gameplay Effect
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Gameplay Effects")
	TSubclassOf<UGameplayEffect> LevelUpEffect;

	// Character Portrait
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	UTexture2D* CharacterPortrait;

	// Character Model
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	USkeletalMesh* CharacterMesh;

	// Character Animation Blueprint
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	TSubclassOf<UAnimInstance> AnimationBlueprint;
};
