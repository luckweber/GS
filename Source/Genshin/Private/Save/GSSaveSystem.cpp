// Fill out your copyright notice in the Description page of Project Settings.

#include "Save/GSSaveSystem.h"
#include "Engine/World.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/FileHelper.h"
#include "Misc/DateTime.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Dom/JsonObject.h"

AGSSaveSystem::AGSSaveSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	MaxSaveSlots = 10;
	CurrentSaveSlot = 0;
	bAutoSaveEnabled = true;
	AutoSaveInterval = 300.0f;
	LastAutoSaveTime = 0.0f;
	SaveDirectory = TEXT("SaveGames");
	SaveFilePrefix = TEXT("GenshinSave");
}

void AGSSaveSystem::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize save slots
	SaveSlots.SetNum(MaxSaveSlots);
}

void AGSSaveSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Auto save check
	if (bAutoSaveEnabled)
	{
		LastAutoSaveTime += DeltaTime;
		if (LastAutoSaveTime >= AutoSaveInterval)
		{
			AutoSave();
			LastAutoSaveTime = 0.0f;
		}
	}
}

bool AGSSaveSystem::SaveGame(int32 SlotIndex)
{
	if (SlotIndex < 0)
	{
		SlotIndex = CurrentSaveSlot;
	}

	if (SlotIndex < 0 || SlotIndex >= MaxSaveSlots)
	{
		return false;
	}

	// This would typically collect data from the player character
	// For now, create a basic save data
	FGSPlayerSaveData SaveData;
	SaveData.CharacterName = TEXT("Traveler");
	SaveData.AdventureRank = 1;
	SaveData.AdventureExperience = 0;
	SaveData.Resin = 160;
	SaveData.Mora = 0;
	SaveData.Primogems = 0;
	SaveData.GenesisCrystals = 0;
	SaveData.Health = 100.0f;
	SaveData.MaxHealth = 100.0f;
	SaveData.Attack = 20.0f;
	SaveData.Defense = 10.0f;
	SaveData.Stamina = 100.0f;
	SaveData.MaxStamina = 100.0f;
	SaveData.Energy = 0.0f;
	SaveData.MaxEnergy = 100.0f;
	SaveData.PlayerPosition = FVector::ZeroVector;
	SaveData.PlayerRotation = FRotator::ZeroRotator;
	SaveData.CurrentLocation = TEXT("Mondstadt");
	SaveData.SaveTimestamp = FDateTime::Now();

	// Set save data
	SaveSlots[SlotIndex] = SaveData;

	// Save to file
	FString SaveFilePath = GetSaveFilePath(SlotIndex);
	FString SaveDataString = ExportSaveData(SlotIndex);
	
	bool bSuccess = FFileHelper::SaveStringToFile(SaveDataString, *SaveFilePath);
	
	if (bSuccess)
	{
		OnGameSaved.Broadcast(SlotIndex);
		UE_LOG(LogTemp, Warning, TEXT("Game saved to slot %d"), SlotIndex);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save game to slot %d"), SlotIndex);
	}

	return bSuccess;
}

bool AGSSaveSystem::LoadGame(int32 SlotIndex)
{
	if (SlotIndex < 0 || SlotIndex >= MaxSaveSlots)
	{
		return false;
	}

	// Check if save exists
	if (!DoesSaveExist(SlotIndex))
	{
		return false;
	}

	// Load from file
	FString SaveFilePath = GetSaveFilePath(SlotIndex);
	FString SaveDataString;
	
	bool bSuccess = FFileHelper::LoadFileToString(SaveDataString, *SaveFilePath);
	
	if (bSuccess)
	{
		// Import save data
		bSuccess = ImportSaveData(SlotIndex, SaveDataString);
		
		if (bSuccess)
		{
			OnGameLoaded.Broadcast(SlotIndex);
			UE_LOG(LogTemp, Warning, TEXT("Game loaded from slot %d"), SlotIndex);
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load game from slot %d"), SlotIndex);
	}

	return bSuccess;
}

bool AGSSaveSystem::DeleteSave(int32 SlotIndex)
{
	if (SlotIndex < 0 || SlotIndex >= MaxSaveSlots)
	{
		return false;
	}

	// Clear save data
	SaveSlots[SlotIndex] = FGSPlayerSaveData();

	// Delete save file
	FString SaveFilePath = GetSaveFilePath(SlotIndex);
	bool bSuccess = IFileManager::Get().Delete(*SaveFilePath);
	
	if (bSuccess)
	{
		OnSaveDeleted.Broadcast(SlotIndex);
		UE_LOG(LogTemp, Warning, TEXT("Save deleted from slot %d"), SlotIndex);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to delete save from slot %d"), SlotIndex);
	}

	return bSuccess;
}

bool AGSSaveSystem::DoesSaveExist(int32 SlotIndex) const
{
	if (SlotIndex < 0 || SlotIndex >= MaxSaveSlots)
	{
		return false;
	}

	// Check if save data exists
	FGSPlayerSaveData SaveData = SaveSlots[SlotIndex];
	return !SaveData.CharacterName.IsEmpty();
}

FGSPlayerSaveData AGSSaveSystem::GetSaveData(int32 SlotIndex) const
{
	if (SlotIndex >= 0 && SlotIndex < MaxSaveSlots)
	{
		return SaveSlots[SlotIndex];
	}
	return FGSPlayerSaveData();
}

void AGSSaveSystem::SetSaveData(int32 SlotIndex, const FGSPlayerSaveData& SaveData)
{
	if (SlotIndex >= 0 && SlotIndex < MaxSaveSlots)
	{
		SaveSlots[SlotIndex] = SaveData;
	}
}

void AGSSaveSystem::SetCurrentSaveSlot(int32 SlotIndex)
{
	if (SlotIndex >= 0 && SlotIndex < MaxSaveSlots)
	{
		CurrentSaveSlot = SlotIndex;
	}
}

void AGSSaveSystem::AutoSave()
{
	if (bAutoSaveEnabled)
	{
		SaveGame(CurrentSaveSlot);
		UE_LOG(LogTemp, Warning, TEXT("Auto save completed"));
	}
}

void AGSSaveSystem::SetAutoSaveEnabled(bool bEnabled)
{
	bAutoSaveEnabled = bEnabled;
}

void AGSSaveSystem::SetAutoSaveInterval(float Interval)
{
	AutoSaveInterval = FMath::Max(0.0f, Interval);
}

FString AGSSaveSystem::GetSaveFilePath(int32 SlotIndex) const
{
	FString FileName = FString::Printf(TEXT("%s_%d.json"), *SaveFilePrefix, SlotIndex);
	return FPaths::Combine(FPaths::ProjectSavedDir(), SaveDirectory, FileName);
}

FString AGSSaveSystem::ExportSaveData(int32 SlotIndex) const
{
	if (SlotIndex < 0 || SlotIndex >= MaxSaveSlots)
	{
		return TEXT("");
	}

	FGSPlayerSaveData SaveData = SaveSlots[SlotIndex];
	
	// Create JSON object
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
	
	// Add basic data
	JsonObject->SetStringField(TEXT("CharacterName"), SaveData.CharacterName);
	JsonObject->SetNumberField(TEXT("AdventureRank"), SaveData.AdventureRank);
	JsonObject->SetNumberField(TEXT("AdventureExperience"), SaveData.AdventureExperience);
	JsonObject->SetNumberField(TEXT("Resin"), SaveData.Resin);
	JsonObject->SetNumberField(TEXT("Mora"), SaveData.Mora);
	JsonObject->SetNumberField(TEXT("Primogems"), SaveData.Primogems);
	JsonObject->SetNumberField(TEXT("GenesisCrystals"), SaveData.GenesisCrystals);
	
	// Add position data
	JsonObject->SetStringField(TEXT("PlayerPosition"), SaveData.PlayerPosition.ToString());
	JsonObject->SetStringField(TEXT("PlayerRotation"), SaveData.PlayerRotation.ToString());
	JsonObject->SetStringField(TEXT("CurrentLocation"), SaveData.CurrentLocation);
	
	// Add timestamp
	JsonObject->SetStringField(TEXT("SaveTimestamp"), SaveData.SaveTimestamp.ToString());
	
	// Convert to string
	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);
	
	return OutputString;
}

bool AGSSaveSystem::ImportSaveData(int32 SlotIndex, const FString& SaveData)
{
	if (SlotIndex < 0 || SlotIndex >= MaxSaveSlots)
	{
		return false;
	}

	// Parse JSON
	TSharedPtr<FJsonObject> JsonObject;
	TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(SaveData);
	
	if (!FJsonSerializer::Deserialize(Reader, JsonObject))
	{
		return false;
	}

	// Create save data from JSON
	FGSPlayerSaveData NewSaveData;
	NewSaveData.CharacterName = JsonObject->GetStringField(TEXT("CharacterName"));
	NewSaveData.AdventureRank = JsonObject->GetIntegerField(TEXT("AdventureRank"));
	NewSaveData.AdventureExperience = JsonObject->GetIntegerField(TEXT("AdventureExperience"));
	NewSaveData.Resin = JsonObject->GetIntegerField(TEXT("Resin"));
	NewSaveData.Mora = JsonObject->GetIntegerField(TEXT("Mora"));
	NewSaveData.Primogems = JsonObject->GetIntegerField(TEXT("Primogems"));
	NewSaveData.GenesisCrystals = JsonObject->GetIntegerField(TEXT("GenesisCrystals"));
	
	// Parse position data
	FString PositionString = JsonObject->GetStringField(TEXT("PlayerPosition"));
	NewSaveData.PlayerPosition.InitFromString(PositionString);
	
	FString RotationString = JsonObject->GetStringField(TEXT("PlayerRotation"));
	NewSaveData.PlayerRotation.InitFromString(RotationString);
	
	NewSaveData.CurrentLocation = JsonObject->GetStringField(TEXT("CurrentLocation"));
	
	// Parse timestamp
	FString TimestampString = JsonObject->GetStringField(TEXT("SaveTimestamp"));
	FDateTime::ParseIso8601(*TimestampString, NewSaveData.SaveTimestamp);
	
	// Set save data
	SaveSlots[SlotIndex] = NewSaveData;
	
	return true;
}
