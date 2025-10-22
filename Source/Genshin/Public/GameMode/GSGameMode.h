// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GSGameMode.generated.h"

class AGSPlayerCharacter;
class UGSCharacterData;

UCLASS()
class GENSHIN_API AGSGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGSGameMode();

protected:
	virtual void BeginPlay() override;

	// Default character data
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	UGSCharacterData* DefaultCharacterData;

	// Default player character class
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Character")
	TSubclassOf<AGSPlayerCharacter> DefaultPlayerCharacterClass;

	// Initialize game systems
	UFUNCTION(BlueprintCallable, Category = "Game Mode")
	void InitializeGameSystems();

	// Set up default character
	UFUNCTION(BlueprintCallable, Category = "Game Mode")
	void SetupDefaultCharacter(AGSPlayerCharacter* PlayerCharacter);

	// Get default character data
	UFUNCTION(BlueprintCallable, Category = "Game Mode")
	UGSCharacterData* GetDefaultCharacterData() const { return DefaultCharacterData; }

	// Set default character data
	UFUNCTION(BlueprintCallable, Category = "Game Mode")
	void SetDefaultCharacterData(UGSCharacterData* NewCharacterData);

public:
	virtual void Tick(float DeltaTime) override;
};
