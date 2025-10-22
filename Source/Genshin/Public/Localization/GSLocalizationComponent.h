// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "GSLocalizationComponent.generated.h"

UENUM(BlueprintType)
enum class EGSLocalizationLanguage : uint8
{
	English		UMETA(DisplayName = "English"),
	Spanish		UMETA(DisplayName = "Spanish"),
	French		UMETA(DisplayName = "French"),
	German		UMETA(DisplayName = "German"),
	Italian		UMETA(DisplayName = "Italian"),
	Portuguese	UMETA(DisplayName = "Portuguese"),
	Russian		UMETA(DisplayName = "Russian"),
	Chinese		UMETA(DisplayName = "Chinese"),
	Japanese	UMETA(DisplayName = "Japanese"),
	Korean		UMETA(DisplayName = "Korean")
};

UENUM(BlueprintType)
enum class EGSLocalizationType : uint8
{
	Text		UMETA(DisplayName = "Text"),
	Audio		UMETA(DisplayName = "Audio"),
	UI			UMETA(DisplayName = "UI"),
	Subtitles	UMETA(DisplayName = "Subtitles"),
	Tooltips	UMETA(DisplayName = "Tooltips"),
	Help		UMETA(DisplayName = "Help"),
	Error		UMETA(DisplayName = "Error"),
	Custom		UMETA(DisplayName = "Custom")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSLocalizationEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EntryID;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EntryKey;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EntryValue;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSLocalizationType EntryType = EGSLocalizationType::Text;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSLocalizationLanguage EntryLanguage = EGSLocalizationLanguage::English;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EntryCategory;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString EntryDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsTranslated = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bIsValidated = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FDateTime LastModified;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Translator;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString Validator;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSLocalizationSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableLocalizationSystem = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableAutoTranslation = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableTranslationValidation = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableTranslationCaching = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableTranslationLogging = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSLocalizationLanguage DefaultLanguage = EGSLocalizationLanguage::English;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSLocalizationLanguage CurrentLanguage = EGSLocalizationLanguage::English;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<EGSLocalizationLanguage> SupportedLanguages;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 MaxCacheSize = 1000;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float CacheExpirationTime = 3600.0f; // 1 hour

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bEnableFallbackLanguage = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EGSLocalizationLanguage FallbackLanguage = EGSLocalizationLanguage::English;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSLocalizationComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSLocalizationComponent();

	// Initialize localization system
	void InitializeLocalizationSystem();

protected:
	virtual void BeginPlay() override;

	// Localization settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Localization Settings")
	FGSLocalizationSettings LocalizationSettings;

	// Localization entries
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TArray<FGSLocalizationEntry> LocalizationEntries;

	// Localization cache
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TMap<FString, FString> LocalizationCache;

	// Localization statistics
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TMap<EGSLocalizationLanguage, int32> LanguageStatistics;

	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	TMap<EGSLocalizationType, int32> TypeStatistics;

	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	int32 TotalEntries = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	int32 TranslatedEntries = 0;

	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	int32 ValidatedEntries = 0;

	// Localization update timer
	UPROPERTY(BlueprintReadOnly, Category = "Localization System")
	float LocalizationUpdateTimer = 0.0f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Localization management
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetCurrentLanguage(EGSLocalizationLanguage NewLanguage);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	EGSLocalizationLanguage GetCurrentLanguage() const { return LocalizationSettings.CurrentLanguage; }

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	EGSLocalizationLanguage GetDefaultLanguage() const { return LocalizationSettings.DefaultLanguage; }

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TArray<EGSLocalizationLanguage> GetSupportedLanguages() const { return LocalizationSettings.SupportedLanguages; }

	// Text localization
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetLocalizedText(const FString& TextKey, EGSLocalizationLanguage Language = EGSLocalizationLanguage::English);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FString GetLocalizedTextWithFallback(const FString& TextKey, EGSLocalizationLanguage Language = EGSLocalizationLanguage::English);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	bool HasLocalizedText(const FString& TextKey, EGSLocalizationLanguage Language = EGSLocalizationLanguage::English) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetLocalizedText(const FString& TextKey, const FString& TextValue, EGSLocalizationLanguage Language = EGSLocalizationLanguage::English);

	// Entry management
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void AddLocalizationEntry(const FGSLocalizationEntry& NewEntry);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void RemoveLocalizationEntry(const FString& EntryID);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void UpdateLocalizationEntry(const FString& EntryID, const FGSLocalizationEntry& UpdatedEntry);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FGSLocalizationEntry GetLocalizationEntry(const FString& EntryID) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TArray<FGSLocalizationEntry> GetLocalizationEntries() const { return LocalizationEntries; }

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TArray<FGSLocalizationEntry> GetLocalizationEntriesByLanguage(EGSLocalizationLanguage Language) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TArray<FGSLocalizationEntry> GetLocalizationEntriesByType(EGSLocalizationType Type) const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TArray<FGSLocalizationEntry> GetLocalizationEntriesByCategory(const FString& Category) const;

	// Translation management
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void TranslateEntry(const FString& EntryID, EGSLocalizationLanguage TargetLanguage);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void TranslateAllEntries(EGSLocalizationLanguage TargetLanguage);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void ValidateEntry(const FString& EntryID);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void ValidateAllEntries();

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void MarkEntryAsTranslated(const FString& EntryID, bool bTranslated = true);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void MarkEntryAsValidated(const FString& EntryID, bool bValidated = true);

	// Statistics
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	int32 GetTotalEntries() const { return TotalEntries; }

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	int32 GetTranslatedEntries() const { return TranslatedEntries; }

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	int32 GetValidatedEntries() const { return ValidatedEntries; }

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	float GetTranslationProgress() const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	float GetValidationProgress() const;

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TMap<EGSLocalizationLanguage, int32> GetLanguageStatistics() const { return LanguageStatistics; }

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	TMap<EGSLocalizationType, int32> GetTypeStatistics() const { return TypeStatistics; }

	// Cache management
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void ClearLocalizationCache();

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void RefreshLocalizationCache();

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	int32 GetCacheSize() const { return LocalizationCache.Num(); }

	// Settings
	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetLocalizationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetAutoTranslationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetTranslationValidationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetTranslationCachingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetTranslationLoggingEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	void SetLocalizationSettings(const FGSLocalizationSettings& NewSettings);

	UFUNCTION(BlueprintCallable, Category = "Localization System")
	FGSLocalizationSettings GetLocalizationSettings() const { return LocalizationSettings; }

	// Localization events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLanguageChanged, EGSLocalizationLanguage, NewLanguage);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLocalizationEntryAdded, const FGSLocalizationEntry&, LocalizationEntry);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLocalizationEntryUpdated, const FGSLocalizationEntry&, LocalizationEntry);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLocalizationEntryRemoved, const FString&, EntryID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTranslationCompleted, const FString&, EntryID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnValidationCompleted, const FString&, EntryID);

	UPROPERTY(BlueprintAssignable, Category = "Localization System")
	FOnLanguageChanged OnLanguageChanged;

	UPROPERTY(BlueprintAssignable, Category = "Localization System")
	FOnLocalizationEntryAdded OnLocalizationEntryAdded;

	UPROPERTY(BlueprintAssignable, Category = "Localization System")
	FOnLocalizationEntryUpdated OnLocalizationEntryUpdated;

	UPROPERTY(BlueprintAssignable, Category = "Localization System")
	FOnLocalizationEntryRemoved OnLocalizationEntryRemoved;

	UPROPERTY(BlueprintAssignable, Category = "Localization System")
	FOnTranslationCompleted OnTranslationCompleted;

	UPROPERTY(BlueprintAssignable, Category = "Localization System")
	FOnValidationCompleted OnValidationCompleted;

protected:
	// Internal functions
	void UpdateLocalization(float DeltaTime);
	void UpdateStatistics();
	void UpdateCache();
	void AddToCache(const FString& Key, const FString& Value);
	void RemoveFromCache(const FString& Key);
	void NotifyLanguageChanged(EGSLocalizationLanguage NewLanguage);
	void NotifyLocalizationEntryAdded(const FGSLocalizationEntry& LocalizationEntry);
	void NotifyLocalizationEntryUpdated(const FGSLocalizationEntry& LocalizationEntry);
	void NotifyLocalizationEntryRemoved(const FString& EntryID);
	void NotifyTranslationCompleted(const FString& EntryID);
	void NotifyValidationCompleted(const FString& EntryID);
};
