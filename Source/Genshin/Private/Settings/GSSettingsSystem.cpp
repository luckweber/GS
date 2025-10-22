// Fill out your copyright notice in the Description page of Project Settings.

#include "Settings/GSSettingsSystem.h"
#include "Engine/World.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Dom/JsonObject.h"

AGSSettingsSystem::AGSSettingsSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	SettingsFilePath = TEXT("Settings/GameSettings.json");
	bAutoSaveSettings = true;
	SettingsSaveInterval = 30.0f;
	LastSettingsSaveTime = 0.0f;
}

void AGSSettingsSystem::BeginPlay()
{
	Super::BeginPlay();
	LoadSettings();
}

void AGSSettingsSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Auto save settings
	if (bAutoSaveSettings)
	{
		LastSettingsSaveTime += DeltaTime;
		if (LastSettingsSaveTime >= SettingsSaveInterval)
		{
			SaveSettings();
			LastSettingsSaveTime = 0.0f;
		}
	}
}

void AGSSettingsSystem::SetGraphicsQuality(EGSGraphicsQuality Quality)
{
	GraphicsSettings.GraphicsQuality = Quality;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("GraphicsQuality"));
}

void AGSSettingsSystem::SetResolution(EGSResolution Resolution)
{
	GraphicsSettings.Resolution = Resolution;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("Resolution"));
}

void AGSSettingsSystem::SetWindowMode(EGSWindowMode WindowMode)
{
	GraphicsSettings.WindowMode = WindowMode;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("WindowMode"));
}

void AGSSettingsSystem::SetVSync(EGSVSync VSync)
{
	GraphicsSettings.VSync = VSync;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("VSync"));
}

void AGSSettingsSystem::SetFrameRateLimit(int32 FrameRate)
{
	GraphicsSettings.FrameRateLimit = FrameRate;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("FrameRateLimit"));
}

void AGSSettingsSystem::SetMasterVolume(float Volume)
{
	AudioSettings.MasterVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("MasterVolume"));
}

void AGSSettingsSystem::SetMusicVolume(float Volume)
{
	AudioSettings.MusicVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("MusicVolume"));
}

void AGSSettingsSystem::SetSFXVolume(float Volume)
{
	AudioSettings.SFXVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("SFXVolume"));
}

void AGSSettingsSystem::SetVoiceVolume(float Volume)
{
	AudioSettings.VoiceVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("VoiceVolume"));
}

void AGSSettingsSystem::SetAmbientVolume(float Volume)
{
	AudioSettings.AmbientVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("AmbientVolume"));
}

void AGSSettingsSystem::SetMouseSensitivity(float Sensitivity)
{
	ControlSettings.MouseSensitivity = FMath::Clamp(Sensitivity, 0.1f, 5.0f);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("MouseSensitivity"));
}

void AGSSettingsSystem::SetControllerSensitivity(float Sensitivity)
{
	ControlSettings.ControllerSensitivity = FMath::Clamp(Sensitivity, 0.1f, 5.0f);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("ControllerSensitivity"));
}

void AGSSettingsSystem::SetInvertMouseY(bool bInvert)
{
	ControlSettings.bInvertMouseY = bInvert;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("InvertMouseY"));
}

void AGSSettingsSystem::SetInvertMouseX(bool bInvert)
{
	ControlSettings.bInvertMouseX = bInvert;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("InvertMouseX"));
}

void AGSSettingsSystem::SetUIScale(float Scale)
{
	UISettings.UIScale = FMath::Clamp(Scale, 0.5f, 2.0f);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("UIScale"));
}

void AGSSettingsSystem::SetShowDamageNumbers(bool bShow)
{
	UISettings.bShowDamageNumbers = bShow;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("ShowDamageNumbers"));
}

void AGSSettingsSystem::SetShowHealthBars(bool bShow)
{
	UISettings.bShowHealthBars = bShow;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("ShowHealthBars"));
}

void AGSSettingsSystem::SetShowMinimap(bool bShow)
{
	UISettings.bShowMinimap = bShow;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("ShowMinimap"));
}

void AGSSettingsSystem::SetAutoSave(bool bAutoSave)
{
	GameplaySettings.bAutoSave = bAutoSave;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("AutoSave"));
}

void AGSSettingsSystem::SetAutoSaveInterval(float Interval)
{
	GameplaySettings.AutoSaveInterval = FMath::Max(30.0f, Interval);
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("AutoSaveInterval"));
}

void AGSSettingsSystem::SetShowFPS(bool bShow)
{
	GameplaySettings.bShowFPS = bShow;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("ShowFPS"));
}

void AGSSettingsSystem::SetShowPing(bool bShow)
{
	GameplaySettings.bShowPing = bShow;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("ShowPing"));
}

void AGSSettingsSystem::LoadSettings()
{
	FString SettingsPath = FPaths::Combine(FPaths::ProjectSavedDir(), SettingsFilePath);
	
	if (FPlatformFileManager::Get().GetPlatformFile().FileExists(*SettingsPath))
	{
		FString SettingsString;
		if (FFileHelper::LoadFileToString(SettingsString, *SettingsPath))
		{
			// Parse JSON
			TSharedPtr<FJsonObject> JsonObject;
			TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(SettingsString);
			
			if (FJsonSerializer::Deserialize(Reader, JsonObject))
			{
				// Load graphics settings
				if (JsonObject->HasField(TEXT("Graphics")))
				{
					TSharedPtr<FJsonObject> GraphicsObj = JsonObject->GetObjectField(TEXT("Graphics"));
					GraphicsSettings.GraphicsQuality = static_cast<EGSGraphicsQuality>(GraphicsObj->GetIntegerField(TEXT("Quality")));
					GraphicsSettings.Resolution = static_cast<EGSResolution>(GraphicsObj->GetIntegerField(TEXT("Resolution")));
					GraphicsSettings.WindowMode = static_cast<EGSWindowMode>(GraphicsObj->GetIntegerField(TEXT("WindowMode")));
					GraphicsSettings.VSync = static_cast<EGSVSync>(GraphicsObj->GetIntegerField(TEXT("VSync")));
					GraphicsSettings.FrameRateLimit = GraphicsObj->GetIntegerField(TEXT("FrameRateLimit"));
					GraphicsSettings.RenderScale = GraphicsObj->GetNumberField(TEXT("RenderScale"));
					GraphicsSettings.bAntiAliasing = GraphicsObj->GetBoolField(TEXT("AntiAliasing"));
					GraphicsSettings.bShadows = GraphicsObj->GetBoolField(TEXT("Shadows"));
					GraphicsSettings.bTextures = GraphicsObj->GetBoolField(TEXT("Textures"));
					GraphicsSettings.bEffects = GraphicsObj->GetBoolField(TEXT("Effects"));
					GraphicsSettings.bPostProcessing = GraphicsObj->GetBoolField(TEXT("PostProcessing"));
				}
				
				// Load audio settings
				if (JsonObject->HasField(TEXT("Audio")))
				{
					TSharedPtr<FJsonObject> AudioObj = JsonObject->GetObjectField(TEXT("Audio"));
					AudioSettings.MasterVolume = AudioObj->GetNumberField(TEXT("MasterVolume"));
					AudioSettings.MusicVolume = AudioObj->GetNumberField(TEXT("MusicVolume"));
					AudioSettings.SFXVolume = AudioObj->GetNumberField(TEXT("SFXVolume"));
					AudioSettings.VoiceVolume = AudioObj->GetNumberField(TEXT("VoiceVolume"));
					AudioSettings.AmbientVolume = AudioObj->GetNumberField(TEXT("AmbientVolume"));
					AudioSettings.AudioQuality = static_cast<EGSAudioQuality>(AudioObj->GetIntegerField(TEXT("Quality")));
					AudioSettings.bSpatialAudio = AudioObj->GetBoolField(TEXT("SpatialAudio"));
					AudioSettings.bAudioCompression = AudioObj->GetBoolField(TEXT("AudioCompression"));
				}
				
				// Load control settings
				if (JsonObject->HasField(TEXT("Control")))
				{
					TSharedPtr<FJsonObject> ControlObj = JsonObject->GetObjectField(TEXT("Control"));
					ControlSettings.MouseSensitivity = ControlObj->GetNumberField(TEXT("MouseSensitivity"));
					ControlSettings.bInvertMouseY = ControlObj->GetBoolField(TEXT("InvertMouseY"));
					ControlSettings.bInvertMouseX = ControlObj->GetBoolField(TEXT("InvertMouseX"));
					ControlSettings.ControllerSensitivity = ControlObj->GetNumberField(TEXT("ControllerSensitivity"));
					ControlSettings.bInvertControllerY = ControlObj->GetBoolField(TEXT("InvertControllerY"));
					ControlSettings.bInvertControllerX = ControlObj->GetBoolField(TEXT("InvertControllerX"));
					ControlSettings.bAutoAim = ControlObj->GetBoolField(TEXT("AutoAim"));
					ControlSettings.bCameraShake = ControlObj->GetBoolField(TEXT("CameraShake"));
					ControlSettings.bCameraSmoothing = ControlObj->GetBoolField(TEXT("CameraSmoothing"));
				}
				
				// Load UI settings
				if (JsonObject->HasField(TEXT("UI")))
				{
					TSharedPtr<FJsonObject> UIObj = JsonObject->GetObjectField(TEXT("UI"));
					UISettings.UIScale = UIObj->GetNumberField(TEXT("UIScale"));
					UISettings.bShowDamageNumbers = UIObj->GetBoolField(TEXT("ShowDamageNumbers"));
					UISettings.bShowHealthBars = UIObj->GetBoolField(TEXT("ShowHealthBars"));
					UISettings.bShowMinimap = UIObj->GetBoolField(TEXT("ShowMinimap"));
					UISettings.bShowCompass = UIObj->GetBoolField(TEXT("ShowCompass"));
					UISettings.bShowQuestMarkers = UIObj->GetBoolField(TEXT("ShowQuestMarkers"));
					UISettings.bShowEnemyMarkers = UIObj->GetBoolField(TEXT("ShowEnemyMarkers"));
					UISettings.bShowLootMarkers = UIObj->GetBoolField(TEXT("ShowLootMarkers"));
					UISettings.bShowTutorials = UIObj->GetBoolField(TEXT("ShowTutorials"));
				}
				
				// Load gameplay settings
				if (JsonObject->HasField(TEXT("Gameplay")))
				{
					TSharedPtr<FJsonObject> GameplayObj = JsonObject->GetObjectField(TEXT("Gameplay"));
					GameplaySettings.bAutoSave = GameplayObj->GetBoolField(TEXT("AutoSave"));
					GameplaySettings.AutoSaveInterval = GameplayObj->GetNumberField(TEXT("AutoSaveInterval"));
					GameplaySettings.bAutoLoot = GameplayObj->GetBoolField(TEXT("AutoLoot"));
					GameplaySettings.bAutoPickup = GameplayObj->GetBoolField(TEXT("AutoPickup"));
					GameplaySettings.bShowFPS = GameplayObj->GetBoolField(TEXT("ShowFPS"));
					GameplaySettings.bShowPing = GameplayObj->GetBoolField(TEXT("ShowPing"));
					GameplaySettings.bShowChat = GameplayObj->GetBoolField(TEXT("ShowChat"));
					GameplaySettings.bShowNotifications = GameplayObj->GetBoolField(TEXT("ShowNotifications"));
					GameplaySettings.bShowTooltips = GameplayObj->GetBoolField(TEXT("ShowTooltips"));
				}
				
				OnSettingsLoaded.Broadcast();
				UE_LOG(LogTemp, Warning, TEXT("Settings loaded from %s"), *SettingsPath);
			}
		}
	}
	else
	{
		// Create default settings
		ResetToDefaults();
		SaveSettings();
	}
}

void AGSSettingsSystem::SaveSettings()
{
	FString SettingsPath = FPaths::Combine(FPaths::ProjectSavedDir(), SettingsFilePath);
	
	// Create directory if it doesn't exist
	FString Directory = FPaths::GetPath(SettingsPath);
	IFileManager::Get().MakeDirectory(*Directory, true);
	
	// Create JSON object
	TSharedPtr<FJsonObject> JsonObject = MakeShareable(new FJsonObject);
	
	// Graphics settings
	TSharedPtr<FJsonObject> GraphicsObj = MakeShareable(new FJsonObject);
	GraphicsObj->SetNumberField(TEXT("Quality"), static_cast<int32>(GraphicsSettings.GraphicsQuality));
	GraphicsObj->SetNumberField(TEXT("Resolution"), static_cast<int32>(GraphicsSettings.Resolution));
	GraphicsObj->SetNumberField(TEXT("WindowMode"), static_cast<int32>(GraphicsSettings.WindowMode));
	GraphicsObj->SetNumberField(TEXT("VSync"), static_cast<int32>(GraphicsSettings.VSync));
	GraphicsObj->SetNumberField(TEXT("FrameRateLimit"), GraphicsSettings.FrameRateLimit);
	GraphicsObj->SetNumberField(TEXT("RenderScale"), GraphicsSettings.RenderScale);
	GraphicsObj->SetBoolField(TEXT("AntiAliasing"), GraphicsSettings.bAntiAliasing);
	GraphicsObj->SetBoolField(TEXT("Shadows"), GraphicsSettings.bShadows);
	GraphicsObj->SetBoolField(TEXT("Textures"), GraphicsSettings.bTextures);
	GraphicsObj->SetBoolField(TEXT("Effects"), GraphicsSettings.bEffects);
	GraphicsObj->SetBoolField(TEXT("PostProcessing"), GraphicsSettings.bPostProcessing);
	JsonObject->SetObjectField(TEXT("Graphics"), GraphicsObj);
	
	// Audio settings
	TSharedPtr<FJsonObject> AudioObj = MakeShareable(new FJsonObject);
	AudioObj->SetNumberField(TEXT("MasterVolume"), AudioSettings.MasterVolume);
	AudioObj->SetNumberField(TEXT("MusicVolume"), AudioSettings.MusicVolume);
	AudioObj->SetNumberField(TEXT("SFXVolume"), AudioSettings.SFXVolume);
	AudioObj->SetNumberField(TEXT("VoiceVolume"), AudioSettings.VoiceVolume);
	AudioObj->SetNumberField(TEXT("AmbientVolume"), AudioSettings.AmbientVolume);
	AudioObj->SetNumberField(TEXT("Quality"), static_cast<int32>(AudioSettings.AudioQuality));
	AudioObj->SetBoolField(TEXT("SpatialAudio"), AudioSettings.bSpatialAudio);
	AudioObj->SetBoolField(TEXT("AudioCompression"), AudioSettings.bAudioCompression);
	JsonObject->SetObjectField(TEXT("Audio"), AudioObj);
	
	// Control settings
	TSharedPtr<FJsonObject> ControlObj = MakeShareable(new FJsonObject);
	ControlObj->SetNumberField(TEXT("MouseSensitivity"), ControlSettings.MouseSensitivity);
	ControlObj->SetBoolField(TEXT("InvertMouseY"), ControlSettings.bInvertMouseY);
	ControlObj->SetBoolField(TEXT("InvertMouseX"), ControlSettings.bInvertMouseX);
	ControlObj->SetNumberField(TEXT("ControllerSensitivity"), ControlSettings.ControllerSensitivity);
	ControlObj->SetBoolField(TEXT("InvertControllerY"), ControlSettings.bInvertControllerY);
	ControlObj->SetBoolField(TEXT("InvertControllerX"), ControlSettings.bInvertControllerX);
	ControlObj->SetBoolField(TEXT("AutoAim"), ControlSettings.bAutoAim);
	ControlObj->SetBoolField(TEXT("CameraShake"), ControlSettings.bCameraShake);
	ControlObj->SetBoolField(TEXT("CameraSmoothing"), ControlSettings.bCameraSmoothing);
	JsonObject->SetObjectField(TEXT("Control"), ControlObj);
	
	// UI settings
	TSharedPtr<FJsonObject> UIObj = MakeShareable(new FJsonObject);
	UIObj->SetNumberField(TEXT("UIScale"), UISettings.UIScale);
	UIObj->SetBoolField(TEXT("ShowDamageNumbers"), UISettings.bShowDamageNumbers);
	UIObj->SetBoolField(TEXT("ShowHealthBars"), UISettings.bShowHealthBars);
	UIObj->SetBoolField(TEXT("ShowMinimap"), UISettings.bShowMinimap);
	UIObj->SetBoolField(TEXT("ShowCompass"), UISettings.bShowCompass);
	UIObj->SetBoolField(TEXT("ShowQuestMarkers"), UISettings.bShowQuestMarkers);
	UIObj->SetBoolField(TEXT("ShowEnemyMarkers"), UISettings.bShowEnemyMarkers);
	UIObj->SetBoolField(TEXT("ShowLootMarkers"), UISettings.bShowLootMarkers);
	UIObj->SetBoolField(TEXT("ShowTutorials"), UISettings.bShowTutorials);
	JsonObject->SetObjectField(TEXT("UI"), UIObj);
	
	// Gameplay settings
	TSharedPtr<FJsonObject> GameplayObj = MakeShareable(new FJsonObject);
	GameplayObj->SetBoolField(TEXT("AutoSave"), GameplaySettings.bAutoSave);
	GameplayObj->SetNumberField(TEXT("AutoSaveInterval"), GameplaySettings.AutoSaveInterval);
	GameplayObj->SetBoolField(TEXT("AutoLoot"), GameplaySettings.bAutoLoot);
	GameplayObj->SetBoolField(TEXT("AutoPickup"), GameplaySettings.bAutoPickup);
	GameplayObj->SetBoolField(TEXT("ShowFPS"), GameplaySettings.bShowFPS);
	GameplayObj->SetBoolField(TEXT("ShowPing"), GameplaySettings.bShowPing);
	GameplayObj->SetBoolField(TEXT("ShowChat"), GameplaySettings.bShowChat);
	GameplayObj->SetBoolField(TEXT("ShowNotifications"), GameplaySettings.bShowNotifications);
	GameplayObj->SetBoolField(TEXT("ShowTooltips"), GameplaySettings.bShowTooltips);
	JsonObject->SetObjectField(TEXT("Gameplay"), GameplayObj);
	
	// Convert to string and save
	FString OutputString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutputString);
	FJsonSerializer::Serialize(JsonObject.ToSharedRef(), Writer);
	
	bool bSuccess = FFileHelper::SaveStringToFile(OutputString, *SettingsPath);
	
	if (bSuccess)
	{
		OnSettingsSaved.Broadcast();
		UE_LOG(LogTemp, Warning, TEXT("Settings saved to %s"), *SettingsPath);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to save settings to %s"), *SettingsPath);
	}
}

void AGSSettingsSystem::ResetToDefaults()
{
	// Reset graphics settings
	GraphicsSettings.GraphicsQuality = EGSGraphicsQuality::High;
	GraphicsSettings.Resolution = EGSResolution::Resolution1080p;
	GraphicsSettings.WindowMode = EGSWindowMode::Fullscreen;
	GraphicsSettings.VSync = EGSVSync::On;
	GraphicsSettings.FrameRateLimit = 60;
	GraphicsSettings.RenderScale = 1.0f;
	GraphicsSettings.bAntiAliasing = true;
	GraphicsSettings.bShadows = true;
	GraphicsSettings.bTextures = true;
	GraphicsSettings.bEffects = true;
	GraphicsSettings.bPostProcessing = true;
	
	// Reset audio settings
	AudioSettings.MasterVolume = 1.0f;
	AudioSettings.MusicVolume = 0.8f;
	AudioSettings.SFXVolume = 1.0f;
	AudioSettings.VoiceVolume = 1.0f;
	AudioSettings.AmbientVolume = 0.6f;
	AudioSettings.AudioQuality = EGSAudioQuality::High;
	AudioSettings.bSpatialAudio = true;
	AudioSettings.bAudioCompression = false;
	
	// Reset control settings
	ControlSettings.MouseSensitivity = 1.0f;
	ControlSettings.bInvertMouseY = false;
	ControlSettings.bInvertMouseX = false;
	ControlSettings.ControllerSensitivity = 1.0f;
	ControlSettings.bInvertControllerY = false;
	ControlSettings.bInvertControllerX = false;
	ControlSettings.bAutoAim = true;
	ControlSettings.bCameraShake = true;
	ControlSettings.bCameraSmoothing = true;
	
	// Reset UI settings
	UISettings.UIScale = 1.0f;
	UISettings.bShowDamageNumbers = true;
	UISettings.bShowHealthBars = true;
	UISettings.bShowMinimap = true;
	UISettings.bShowCompass = true;
	UISettings.bShowQuestMarkers = true;
	UISettings.bShowEnemyMarkers = true;
	UISettings.bShowLootMarkers = true;
	UISettings.bShowTutorials = true;
	
	// Reset gameplay settings
	GameplaySettings.bAutoSave = true;
	GameplaySettings.AutoSaveInterval = 300.0f;
	GameplaySettings.bAutoLoot = false;
	GameplaySettings.bAutoPickup = false;
	GameplaySettings.bShowFPS = false;
	GameplaySettings.bShowPing = false;
	GameplaySettings.bShowChat = true;
	GameplaySettings.bShowNotifications = true;
	GameplaySettings.bShowTooltips = true;
	
	UE_LOG(LogTemp, Warning, TEXT("Settings reset to defaults"));
}

void AGSSettingsSystem::ApplySettings()
{
	// This would typically apply the settings to the game engine
	// For now, just log the changes
	UE_LOG(LogTemp, Warning, TEXT("Settings applied"));
}

bool AGSSettingsSystem::AreSettingsDirty() const
{
	// This would typically check if settings have been modified
	// For now, always return false
	return false;
}

void AGSSettingsSystem::MarkSettingsDirty()
{
	// This would typically mark settings as dirty
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Settings marked as dirty"));
}

void AGSSettingsSystem::SetGraphicsSettings(const FGSGraphicsSettings& Settings)
{
	GraphicsSettings = Settings;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("GraphicsSettings"));
}

void AGSSettingsSystem::SetAudioSettings(const FGSAudioSettings& Settings)
{
	AudioSettings = Settings;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("AudioSettings"));
}

void AGSSettingsSystem::SetControlSettings(const FGSControlSettings& Settings)
{
	ControlSettings = Settings;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("ControlSettings"));
}

void AGSSettingsSystem::SetUISettings(const FGSUISettings& Settings)
{
	UISettings = Settings;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("UISettings"));
}

void AGSSettingsSystem::SetGameplaySettings(const FGSGameplaySettings& Settings)
{
	GameplaySettings = Settings;
	ApplySettings();
	OnSettingsChanged.Broadcast(TEXT("GameplaySettings"));
}
