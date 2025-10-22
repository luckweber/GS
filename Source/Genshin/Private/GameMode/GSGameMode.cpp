// Fill out your copyright notice in the Description page of Project Settings.

#include "GameMode/GSGameMode.h"
#include "Character/GSPlayerCharacter.h"
#include "Data/GSCharacterData.h"
#include "Engine/World.h"

AGSGameMode::AGSGameMode()
{
	// Set default player character class
	DefaultPlayerCharacterClass = AGSPlayerCharacter::StaticClass();
	DefaultPawnClass = DefaultPlayerCharacterClass;
}

void AGSGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize game systems
	InitializeGameSystems();
}

void AGSGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGSGameMode::InitializeGameSystems()
{
	// Initialize any global game systems here
	UE_LOG(LogTemp, Warning, TEXT("Initializing Genshin Impact game systems"));
}

void AGSGameMode::SetupDefaultCharacter(AGSPlayerCharacter* PlayerCharacter)
{
	if (!PlayerCharacter)
	{
		return;
	}

	// Set up default character data
	if (DefaultCharacterData)
	{
		PlayerCharacter->SetCharacterData(DefaultCharacterData);
	}

	// Initialize character systems
	PlayerCharacter->InitializeAttributes();
	PlayerCharacter->InitializeAbilities();
}

void AGSGameMode::SetDefaultCharacterData(UGSCharacterData* NewCharacterData)
{
	DefaultCharacterData = NewCharacterData;
}

