// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSSettingsSystem.generated.h"

UENUM(BlueprintType)
enum class EGSGraphicsQuality : uint8
{
	Low			UMETA(DisplayName = "Low"),
	Medium		UMETA(DisplayName = "Medium"),
	High		UMETA(DisplayName = "High"),
	Ultra		UMETA(DisplayName = "Ultra"),
	Custom		UMETA(DisplayName = "Custom")
};

UENUM(BlueprintType)
enum class EGSResolution : uint8
{
	Resolution720p		UMETA(DisplayName = "1280x720"),
	Resolution1080p		UMETA(DisplayName = "1920x1080"),
	Resolution1440p		UMETA(DisplayName = "2560x1440"),
	Resolution4K		UMETA(DisplayName = "3840x2160"),
	Custom				UMETA(DisplayName = "Custom")
};

UENUM(BlueprintType)
enum class EGSWindowMode : uint8
{
	Fullscreen		UMETA(DisplayName = "Fullscreen"),
	Windowed		UMETA(DisplayName = "Windowed"),
	Borderless		UMETA(DisplayName = "Borderless Window")
};

UENUM(BlueprintType)
enum class EGSVSync : uint8
{
	Off			UMETA(DisplayName = "Off"),
	On			UMETA(DisplayName = "On"),
	Adaptive	UMETA(DisplayName = "Adaptive")
};

UENUM(BlueprintType)
enum class EGSAudioQuality : uint8
{
	Low			UMETA(DisplayName = "Low"),
	Medium		UMETA(DisplayName = "Medium"),
	High		UMETA(DisplayName = "High"),
	Ultra		UMETA(DisplayName = "Ultra")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSGraphicsSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSGraphicsQuality GraphicsQuality = EGSGraphicsQuality::High;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSResolution Resolution = EGSResolution::Resolution1080p;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSWindowMode WindowMode = EGSWindowMode::Fullscreen;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSVSync VSync = EGSVSync::On;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 FrameRateLimit = 60;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float RenderScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAntiAliasing = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShadows = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bTextures = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEffects = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bPostProcessing = true;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSAudioSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MasterVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MusicVolume = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SFXVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float VoiceVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AmbientVolume = 0.6f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSAudioQuality AudioQuality = EGSAudioQuality::High;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bSpatialAudio = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAudioCompression = false;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSControlSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float MouseSensitivity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bInvertMouseY = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bInvertMouseX = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ControllerSensitivity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bInvertControllerY = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bInvertControllerX = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoAim = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCameraShake = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bCameraSmoothing = true;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSUISettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float UIScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowDamageNumbers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowHealthBars = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowMinimap = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowCompass = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowQuestMarkers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowEnemyMarkers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowLootMarkers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowTutorials = true;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSGameplaySettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoSave = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float AutoSaveInterval = 300.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoLoot = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bAutoPickup = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowFPS = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowPing = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowChat = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowNotifications = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bShowTooltips = true;
};

UCLASS()
class GENSHIN_API AGSSettingsSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSSettingsSystem();

protected:
	virtual void BeginPlay() override;

	// Settings
	UPROPERTY(BlueprintReadOnly, Category = "Settings System")
	FGSGraphicsSettings GraphicsSettings;

	UPROPERTY(BlueprintReadOnly, Category = "Settings System")
	FGSAudioSettings AudioSettings;

	UPROPERTY(BlueprintReadOnly, Category = "Settings System")
	FGSControlSettings ControlSettings;

	UPROPERTY(BlueprintReadOnly, Category = "Settings System")
	FGSUISettings UISettings;

	UPROPERTY(BlueprintReadOnly, Category = "Settings System")
	FGSGameplaySettings GameplaySettings;

	// Settings file path
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings System")
	FString SettingsFilePath = TEXT("Settings/GameSettings.json");

	// Auto save settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings System")
	bool bAutoSaveSettings = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Settings System")
	float SettingsSaveInterval = 30.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Settings System")
	float LastSettingsSaveTime = 0.0f;

public:	
	virtual void Tick(float DeltaTime) override;

	// Graphics Settings
	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetGraphicsQuality(EGSGraphicsQuality Quality);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	EGSGraphicsQuality GetGraphicsQuality() const { return GraphicsSettings.GraphicsQuality; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetResolution(EGSResolution Resolution);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	EGSResolution GetResolution() const { return GraphicsSettings.Resolution; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetWindowMode(EGSWindowMode WindowMode);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	EGSWindowMode GetWindowMode() const { return GraphicsSettings.WindowMode; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetVSync(EGSVSync VSync);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	EGSVSync GetVSync() const { return GraphicsSettings.VSync; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetFrameRateLimit(int32 FrameRate);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	int32 GetFrameRateLimit() const { return GraphicsSettings.FrameRateLimit; }

	// Audio Settings
	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetMasterVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetMasterVolume() const { return AudioSettings.MasterVolume; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetMusicVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetMusicVolume() const { return AudioSettings.MusicVolume; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetSFXVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetSFXVolume() const { return AudioSettings.SFXVolume; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetVoiceVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetVoiceVolume() const { return AudioSettings.VoiceVolume; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetAmbientVolume(float Volume);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetAmbientVolume() const { return AudioSettings.AmbientVolume; }

	// Control Settings
	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetMouseSensitivity(float Sensitivity);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetMouseSensitivity() const { return ControlSettings.MouseSensitivity; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetControllerSensitivity(float Sensitivity);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetControllerSensitivity() const { return ControlSettings.ControllerSensitivity; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetInvertMouseY(bool bInvert);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool GetInvertMouseY() const { return ControlSettings.bInvertMouseY; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetInvertMouseX(bool bInvert);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool GetInvertMouseX() const { return ControlSettings.bInvertMouseX; }

	// UI Settings
	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetUIScale(float Scale);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetUIScale() const { return UISettings.UIScale; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetShowDamageNumbers(bool bShow);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool GetShowDamageNumbers() const { return UISettings.bShowDamageNumbers; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetShowHealthBars(bool bShow);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool GetShowHealthBars() const { return UISettings.bShowHealthBars; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetShowMinimap(bool bShow);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool GetShowMinimap() const { return UISettings.bShowMinimap; }

	// Gameplay Settings
	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetAutoSave(bool bAutoSave);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool GetAutoSave() const { return GameplaySettings.bAutoSave; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetAutoSaveInterval(float Interval);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	float GetAutoSaveInterval() const { return GameplaySettings.AutoSaveInterval; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetShowFPS(bool bShow);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool GetShowFPS() const { return GameplaySettings.bShowFPS; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetShowPing(bool bShow);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool GetShowPing() const { return GameplaySettings.bShowPing; }

	// Settings Management
	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void LoadSettings();

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SaveSettings();

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void ResetToDefaults();

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void ApplySettings();

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	bool AreSettingsDirty() const;

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void MarkSettingsDirty();

	// Get all settings
	UFUNCTION(BlueprintCallable, Category = "Settings System")
	FGSGraphicsSettings GetGraphicsSettings() const { return GraphicsSettings; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	FGSAudioSettings GetAudioSettings() const { return AudioSettings; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	FGSControlSettings GetControlSettings() const { return ControlSettings; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	FGSUISettings GetUISettings() const { return UISettings; }

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	FGSGameplaySettings GetGameplaySettings() const { return GameplaySettings; }

	// Set all settings
	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetGraphicsSettings(const FGSGraphicsSettings& Settings);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetAudioSettings(const FGSAudioSettings& Settings);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetControlSettings(const FGSControlSettings& Settings);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetUISettings(const FGSUISettings& Settings);

	UFUNCTION(BlueprintCallable, Category = "Settings System")
	void SetGameplaySettings(const FGSGameplaySettings& Settings);

	// Settings events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSettingsChanged, const FString&, SettingName);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSettingsLoaded);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSettingsSaved);

	UPROPERTY(BlueprintAssignable, Category = "Settings System")
	FOnSettingsChanged OnSettingsChanged;

	UPROPERTY(BlueprintAssignable, Category = "Settings System")
	FOnSettingsLoaded OnSettingsLoaded;

	UPROPERTY(BlueprintAssignable, Category = "Settings System")
	FOnSettingsSaved OnSettingsSaved;
};
