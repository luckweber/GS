// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataAsset.h"
#include "GSLocalizationSystem.generated.h"

UENUM(BlueprintType)
enum class EGSLanguage : uint8
{
	English		UMETA(DisplayName = "English"),
	Chinese		UMETA(DisplayName = "Chinese"),
	Japanese	UMETA(DisplayName = "Japanese"),
	Korean		UMETA(DisplayName = "Korean"),
	Spanish		UMETA(DisplayName = "Spanish"),
	French		UMETA(DisplayName = "French"),
	German		UMETA(DisplayName = "German"),
	Italian		UMETA(DisplayName = "Italian"),
	Portuguese	UMETA(DisplayName = "Portuguese"),
	Russian		UMETA(DisplayName = "Russian")
};

UENUM(BlueprintType)
enum class EGSAudioLanguage : uint8
{
	English		UMETA(DisplayName = "English"),
	Chinese		UMETA(DisplayName = "Chinese"),
	Japanese	UMETA(DisplayName = "Japanese"),
	Korean		UMETA(DisplayName = "Korean")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSLocalizedText
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString TextID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnglishText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ChineseText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString JapaneseText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString KoreanText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString SpanishText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString FrenchText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString GermanText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ItalianText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PortugueseText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString RussianText;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSLocalizedAudio
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString AudioID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EnglishAudioPath;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString ChineseAudioPath;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString JapaneseAudioPath;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString KoreanAudioPath;
};

UCLASS(BlueprintType)
class GENSHIN_API UGSLocalizationData : public UDataAsset
{
	GENERATED_BODY()

public:
	UGSLocalizationData();

	// Localization Information
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Info")
	FString LocalizationID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Info")
	FString LocalizationName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Info")
	EGSLanguage Language;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Info")
	EGSAudioLanguage AudioLanguage;

	// Localized Content
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localized Content")
	TArray<FGSLocalizedText> LocalizedTexts;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localized Content")
	TArray<FGSLocalizedAudio> LocalizedAudios;

	// Localization Settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Settings")
	bool bIsRTL = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Settings")
	FString DateFormat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Settings")
	FString TimeFormat;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Settings")
	FString NumberFormat;
};

UCLASS()
class GENSHIN_API AGSLocalizationSystem : public AActor
{
	GENERATED_BODY()
	
public:	
	AGSLocalizationSystem();

protected:
	virtual void BeginPlay() override;

	// Current language
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	EGSLanguage CurrentLanguage = EGSLanguage::English;

	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	EGSAudioLanguage CurrentAudioLanguage = EGSAudioLanguage::English;

	// Available languages
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TArray<EGSLanguage> AvailableLanguages;

	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TArray<EGSAudioLanguage> AvailableAudioLanguages;

	// Localization data
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TArray<UGSLocalizationData*> LocalizationData;

	// Text cache
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TMap<FString, FString> TextCache;

	// Audio cache
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TMap<FString, FString> AudioCache;

	// Localization settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization System")
	bool bAutoDetectLanguage = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization System")
	bool bFallbackToEnglish = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization System")
	FString LocalizationDirectory = TEXT("Localization");

public:	
	virtual void Tick(float DeltaTime) override;

	// Set language
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetLanguage(EGSLanguage Language);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	EGSLanguage GetLanguage() const { return CurrentLanguage; }

	// Set audio language
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetAudioLanguage(EGSAudioLanguage AudioLanguage);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	EGSAudioLanguage GetAudioLanguage() const { return CurrentAudioLanguage; }

	// Get localized text
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetLocalizedText(const FString& TextID) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetLocalizedTextWithFallback(const FString& TextID, const FString& FallbackText) const;

	// Get localized audio
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetLocalizedAudio(const FString& AudioID) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetLocalizedAudioWithFallback(const FString& AudioID, const FString& FallbackAudio) const;

	// Check if text is localized
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	bool IsTextLocalized(const FString& TextID) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	bool IsAudioLocalized(const FString& AudioID) const;

	// Get available languages
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TArray<EGSLanguage> GetAvailableLanguages() const { return AvailableLanguages; }

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TArray<EGSAudioLanguage> GetAvailableAudioLanguages() const { return AvailableAudioLanguages; }

	// Add localization data
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void AddLocalizationData(UGSLocalizationData* Data);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	bool RemoveLocalizationData(UGSLocalizationData* Data);

	// Load localization data
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void LoadLocalizationData();

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SaveLocalizationData();

	// Auto detect language
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	EGSLanguage AutoDetectLanguage() const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	EGSAudioLanguage AutoDetectAudioLanguage() const;

	// Get language name
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetLanguageName(EGSLanguage Language) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetAudioLanguageName(EGSAudioLanguage AudioLanguage) const;

	// Get language code
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetLanguageCode(EGSLanguage Language) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetAudioLanguageCode(EGSAudioLanguage AudioLanguage) const;

	// Format text
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString FormatText(const FString& TextID, const TArray<FString>& Parameters) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString FormatTextWithFallback(const FString& TextID, const FString& FallbackText, const TArray<FString>& Parameters) const;

	// Clear cache
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void ClearTextCache();

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void ClearAudioCache();

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void ClearAllCache();

	// Localization events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLanguageChanged, EGSLanguage, NewLanguage);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAudioLanguageChanged, EGSAudioLanguage, NewAudioLanguage);

	UPROPERTY(BlueprintAssignable, Category = "Localization System")
	FOnLanguageChanged OnLanguageChanged;

	UPROPERTY(BlueprintAssignable, Category = "Localization System")
	FOnAudioLanguageChanged OnAudioLanguageChanged;

private:
	// Helper functions
	FString GetLocalizedTextForLanguage(const FGSLocalizedText& LocalizedText, EGSLanguage Language) const;
	FString GetLocalizedAudioForLanguage(const FGSLocalizedAudio& LocalizedAudio, EGSAudioLanguage AudioLanguage) const;
};
