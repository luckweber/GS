// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "Weapons/GSWeaponSystem.h"
#include "GSCharacterBase.generated.h"

class UAbilitySystemComponent;
class UUGSAttributeSet;
class UGSGameplayAbility;
class UGSCharacterData;


UENUM(BlueprintType)
enum class EGSCharacterElement : uint8
{
	None		UMETA(DisplayName = "None"),
	Pyro		UMETA(DisplayName = "Pyro"),
	Hydro		UMETA(DisplayName = "Hydro"),
	Electro		UMETA(DisplayName = "Electro"),
	Cryo		UMETA(DisplayName = "Cryo"),
	Anemo		UMETA(DisplayName = "Anemo"),
	Geo		UMETA(DisplayName = "Geo"),
	Dendro		UMETA(DisplayName = "Dendro")
};


UCLASS()
class GENSHIN_API AGSCharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AGSCharacterBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Character Data Asset
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character Data")
	UGSCharacterData* CharacterData;

	// Ability System Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ability System")
	UAbilitySystemComponent* AbilitySystemComponent;

	// Attribute Set
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ability System")
	UUGSAttributeSet* AttributeSet;

	// Character Element
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	EGSCharacterElement CharacterElement = EGSCharacterElement::None;

	// Weapon Type
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	EGSWeaponType WeaponType = EGSWeaponType::Sword;

	// Character Level
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	int32 CharacterLevel = 1;

	// Character Name
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	FString CharacterName;

	// Character Description
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	FString CharacterDescription;

public:
	// Initialize Abilities
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void InitializeAbilities();

	// Initialize Attributes
	UFUNCTION(BlueprintCallable, Category = "Ability System")
	void InitializeAttributes();	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	// Getters
	UFUNCTION(BlueprintCallable, Category = "Character")
	EGSCharacterElement GetCharacterElement() const { return CharacterElement; }

	UFUNCTION(BlueprintCallable, Category = "Character")
	EGSWeaponType GetWeaponType() const { return WeaponType; }

	UFUNCTION(BlueprintCallable, Category = "Character")
	int32 GetCharacterLevel() const { return CharacterLevel; }

	UFUNCTION(BlueprintCallable, Category = "Character")
	FString GetCharacterName() const { return CharacterName; }

	// Level up character
	UFUNCTION(BlueprintCallable, Category = "Character")
	void LevelUp();

	// Set character data
	UFUNCTION(BlueprintCallable, Category = "Character")
	void SetCharacterData(UGSCharacterData* NewCharacterData);
};