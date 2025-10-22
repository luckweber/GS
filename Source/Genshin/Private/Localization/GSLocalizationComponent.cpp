// Fill out your copyright notice in the Description page of Project Settings.

#include "Localization/GSLocalizationComponent.h"
#include "Engine/World.h"
#include "Misc/DateTime.h"

UGSLocalizationComponent::UGSLocalizationComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	LocalizationUpdateTimer = 0.0f;
	TotalEntries = 0;
	TranslatedEntries = 0;
	ValidatedEntries = 0;
	LocalizationSettings.bEnableLocalizationSystem = true;
	LocalizationSettings.bEnableAutoTranslation = false;
	LocalizationSettings.bEnableTranslationValidation = true;
	LocalizationSettings.bEnableTranslationCaching = true;
	LocalizationSettings.bEnableTranslationLogging = false;
	LocalizationSettings.DefaultLanguage = EGSLocalizationLanguage::English;
	LocalizationSettings.CurrentLanguage = EGSLocalizationLanguage::English;
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::English);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::Spanish);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::French);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::German);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::Italian);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::Portuguese);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::Russian);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::Chinese);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::Japanese);
	LocalizationSettings.SupportedLanguages.Add(EGSLocalizationLanguage::Korean);
	LocalizationSettings.MaxCacheSize = 1000;
	LocalizationSettings.CacheExpirationTime = 3600.0f;
	LocalizationSettings.bEnableFallbackLanguage = true;
	LocalizationSettings.FallbackLanguage = EGSLocalizationLanguage::English;
}

void UGSLocalizationComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeLocalizationSystem();
}

void UGSLocalizationComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (LocalizationSettings.bEnableLocalizationSystem)
	{
		UpdateLocalization(DeltaTime);
	}
}

void UGSLocalizationComponent::InitializeLocalizationSystem()
{
	// Initialize default localization entries
	FGSLocalizationEntry WelcomeEntry;
	WelcomeEntry.EntryID = TEXT("welcome_message");
	WelcomeEntry.EntryKey = TEXT("Welcome to Genshin Impact Clone!");
	WelcomeEntry.EntryValue = TEXT("Welcome to Genshin Impact Clone!");
	WelcomeEntry.EntryType = EGSLocalizationType::Text;
	WelcomeEntry.EntryLanguage = EGSLocalizationLanguage::English;
	WelcomeEntry.EntryCategory = TEXT("UI");
	WelcomeEntry.EntryDescription = TEXT("Welcome message for new players");
	WelcomeEntry.bIsTranslated = true;
	WelcomeEntry.bIsValidated = true;
	WelcomeEntry.LastModified = FDateTime::Now();
	WelcomeEntry.Translator = TEXT("System");
	WelcomeEntry.Validator = TEXT("System");
	LocalizationEntries.Add(WelcomeEntry);

	FGSLocalizationEntry AttackEntry;
	AttackEntry.EntryID = TEXT("attack_button");
	AttackEntry.EntryKey = TEXT("Attack");
	AttackEntry.EntryValue = TEXT("Attack");
	AttackEntry.EntryType = EGSLocalizationType::UI;
	AttackEntry.EntryLanguage = EGSLocalizationLanguage::English;
	AttackEntry.EntryCategory = TEXT("Combat");
	AttackEntry.EntryDescription = TEXT("Attack button text");
	AttackEntry.bIsTranslated = true;
	AttackEntry.bIsValidated = true;
	AttackEntry.LastModified = FDateTime::Now();
	AttackEntry.Translator = TEXT("System");
	AttackEntry.Validator = TEXT("System");
	LocalizationEntries.Add(AttackEntry);

	FGSLocalizationEntry SkillEntry;
	SkillEntry.EntryID = TEXT("skill_button");
	SkillEntry.EntryKey = TEXT("Skill");
	SkillEntry.EntryValue = TEXT("Skill");
	SkillEntry.EntryType = EGSLocalizationType::UI;
	SkillEntry.EntryLanguage = EGSLocalizationLanguage::English;
	SkillEntry.EntryCategory = TEXT("Combat");
	SkillEntry.EntryDescription = TEXT("Skill button text");
	SkillEntry.bIsTranslated = true;
	SkillEntry.bIsValidated = true;
	SkillEntry.LastModified = FDateTime::Now();
	SkillEntry.Translator = TEXT("System");
	SkillEntry.Validator = TEXT("System");
	LocalizationEntries.Add(SkillEntry);

	FGSLocalizationEntry BurstEntry;
	BurstEntry.EntryID = TEXT("burst_button");
	BurstEntry.EntryKey = TEXT("Burst");
	BurstEntry.EntryValue = TEXT("Burst");
	BurstEntry.EntryType = EGSLocalizationType::UI;
	BurstEntry.EntryLanguage = EGSLocalizationLanguage::English;
	BurstEntry.EntryCategory = TEXT("Combat");
	BurstEntry.EntryDescription = TEXT("Burst button text");
	BurstEntry.bIsTranslated = true;
	BurstEntry.bIsValidated = true;
	BurstEntry.LastModified = FDateTime::Now();
	BurstEntry.Translator = TEXT("System");
	BurstEntry.Validator = TEXT("System");
	LocalizationEntries.Add(BurstEntry);

	// Update statistics
	UpdateStatistics();

	UE_LOG(LogTemp, Warning, TEXT("Localization component initialized"));
}

void UGSLocalizationComponent::UpdateLocalization(float DeltaTime)
{
	LocalizationUpdateTimer += DeltaTime;
	if (LocalizationUpdateTimer >= 1.0f) // Update every second
	{
		LocalizationUpdateTimer = 0.0f;
		UpdateStatistics();
		UpdateCache();
	}
}

void UGSLocalizationComponent::UpdateStatistics()
{
	// Update total entries
	TotalEntries = LocalizationEntries.Num();

	// Update translated entries
	TranslatedEntries = 0;
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.bIsTranslated)
		{
			TranslatedEntries++;
		}
	}

	// Update validated entries
	ValidatedEntries = 0;
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.bIsValidated)
		{
			ValidatedEntries++;
		}
	}

	// Update language statistics
	LanguageStatistics.Empty();
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (int32* Count = LanguageStatistics.Find(Entry.EntryLanguage))
		{
			(*Count)++;
		}
		else
		{
			LanguageStatistics.Add(Entry.EntryLanguage, 1);
		}
	}

	// Update type statistics
	TypeStatistics.Empty();
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (int32* Count = TypeStatistics.Find(Entry.EntryType))
		{
			(*Count)++;
		}
		else
		{
			TypeStatistics.Add(Entry.EntryType, 1);
		}
	}
}

void UGSLocalizationComponent::UpdateCache()
{
	if (!LocalizationSettings.bEnableTranslationCaching)
	{
		return;
	}

	// Update cache with current language entries
	LocalizationCache.Empty();
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryLanguage == LocalizationSettings.CurrentLanguage)
		{
			AddToCache(Entry.EntryKey, Entry.EntryValue);
		}
	}
}

void UGSLocalizationComponent::AddToCache(const FString& Key, const FString& Value)
{
	if (LocalizationCache.Num() >= LocalizationSettings.MaxCacheSize)
	{
		// Remove oldest entry
		TArray<FString> Keys;
		LocalizationCache.GetKeys(Keys);
		if (Keys.Num() > 0)
		{
			LocalizationCache.Remove(Keys[0]);
		}
	}

	LocalizationCache.Add(Key, Value);
}

void UGSLocalizationComponent::RemoveFromCache(const FString& Key)
{
	LocalizationCache.Remove(Key);
}

void UGSLocalizationComponent::SetCurrentLanguage(EGSLocalizationLanguage NewLanguage)
{
	if (LocalizationSettings.CurrentLanguage != NewLanguage)
	{
		LocalizationSettings.CurrentLanguage = NewLanguage;
		UpdateCache();
		NotifyLanguageChanged(NewLanguage);
		UE_LOG(LogTemp, Warning, TEXT("Language changed to: %d"), (int32)NewLanguage);
	}
}

FString UGSLocalizationComponent::GetLocalizedText(const FString& TextKey, EGSLocalizationLanguage Language)
{
	// Check cache first
	if (LocalizationSettings.bEnableTranslationCaching && Language == LocalizationSettings.CurrentLanguage)
	{
		if (const FString* CachedValue = LocalizationCache.Find(TextKey))
		{
			return *CachedValue;
		}
	}

	// Find entry
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryKey == TextKey && Entry.EntryLanguage == Language)
		{
			return Entry.EntryValue;
		}
	}

	// Return key if not found
	return TextKey;
}

FString UGSLocalizationComponent::GetLocalizedTextWithFallback(const FString& TextKey, EGSLocalizationLanguage Language)
{
	// Try to get localized text
	FString LocalizedText = GetLocalizedText(TextKey, Language);
	if (LocalizedText != TextKey)
	{
		return LocalizedText;
	}

	// Try fallback language
	if (LocalizationSettings.bEnableFallbackLanguage && Language != LocalizationSettings.FallbackLanguage)
	{
		LocalizedText = GetLocalizedText(TextKey, LocalizationSettings.FallbackLanguage);
		if (LocalizedText != TextKey)
		{
			return LocalizedText;
		}
	}

	// Try default language
	if (Language != LocalizationSettings.DefaultLanguage)
	{
		LocalizedText = GetLocalizedText(TextKey, LocalizationSettings.DefaultLanguage);
		if (LocalizedText != TextKey)
		{
			return LocalizedText;
		}
	}

	// Return key if not found
	return TextKey;
}

bool UGSLocalizationComponent::HasLocalizedText(const FString& TextKey, EGSLocalizationLanguage Language) const
{
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryKey == TextKey && Entry.EntryLanguage == Language)
		{
			return true;
		}
	}
	return false;
}

void UGSLocalizationComponent::SetLocalizedText(const FString& TextKey, const FString& TextValue, EGSLocalizationLanguage Language)
{
	// Find existing entry
	for (FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryKey == TextKey && Entry.EntryLanguage == Language)
		{
			Entry.EntryValue = TextValue;
			Entry.LastModified = FDateTime::Now();
			NotifyLocalizationEntryUpdated(Entry);
			return;
		}
	}

	// Create new entry
	FGSLocalizationEntry NewEntry;
	NewEntry.EntryID = FGuid::NewGuid().ToString();
	NewEntry.EntryKey = TextKey;
	NewEntry.EntryValue = TextValue;
	NewEntry.EntryType = EGSLocalizationType::Text;
	NewEntry.EntryLanguage = Language;
	NewEntry.EntryCategory = TEXT("Custom");
	NewEntry.EntryDescription = TEXT("Custom localization entry");
	NewEntry.bIsTranslated = true;
	NewEntry.bIsValidated = false;
	NewEntry.LastModified = FDateTime::Now();
	NewEntry.Translator = TEXT("User");
	NewEntry.Validator = TEXT("");

	AddLocalizationEntry(NewEntry);
}

void UGSLocalizationComponent::AddLocalizationEntry(const FGSLocalizationEntry& NewEntry)
{
	LocalizationEntries.Add(NewEntry);
	UpdateStatistics();
	NotifyLocalizationEntryAdded(NewEntry);
	UE_LOG(LogTemp, Warning, TEXT("Localization entry added: %s"), *NewEntry.EntryID);
}

void UGSLocalizationComponent::RemoveLocalizationEntry(const FString& EntryID)
{
	for (int32 i = 0; i < LocalizationEntries.Num(); i++)
	{
		if (LocalizationEntries[i].EntryID == EntryID)
		{
			LocalizationEntries.RemoveAt(i);
			UpdateStatistics();
			NotifyLocalizationEntryRemoved(EntryID);
			UE_LOG(LogTemp, Warning, TEXT("Localization entry removed: %s"), *EntryID);
			return;
		}
	}
}

void UGSLocalizationComponent::UpdateLocalizationEntry(const FString& EntryID, const FGSLocalizationEntry& UpdatedEntry)
{
	for (int32 i = 0; i < LocalizationEntries.Num(); i++)
	{
		if (LocalizationEntries[i].EntryID == EntryID)
		{
			LocalizationEntries[i] = UpdatedEntry;
			UpdateStatistics();
			NotifyLocalizationEntryUpdated(UpdatedEntry);
			UE_LOG(LogTemp, Warning, TEXT("Localization entry updated: %s"), *EntryID);
			return;
		}
	}
}

FGSLocalizationEntry UGSLocalizationComponent::GetLocalizationEntry(const FString& EntryID) const
{
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryID == EntryID)
		{
			return Entry;
		}
	}
	return FGSLocalizationEntry();
}

TArray<FGSLocalizationEntry> UGSLocalizationComponent::GetLocalizationEntriesByLanguage(EGSLocalizationLanguage Language) const
{
	TArray<FGSLocalizationEntry> FilteredEntries;
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryLanguage == Language)
		{
			FilteredEntries.Add(Entry);
		}
	}
	return FilteredEntries;
}

TArray<FGSLocalizationEntry> UGSLocalizationComponent::GetLocalizationEntriesByType(EGSLocalizationType Type) const
{
	TArray<FGSLocalizationEntry> FilteredEntries;
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryType == Type)
		{
			FilteredEntries.Add(Entry);
		}
	}
	return FilteredEntries;
}

TArray<FGSLocalizationEntry> UGSLocalizationComponent::GetLocalizationEntriesByCategory(const FString& Category) const
{
	TArray<FGSLocalizationEntry> FilteredEntries;
	for (const FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryCategory == Category)
		{
			FilteredEntries.Add(Entry);
		}
	}
	return FilteredEntries;
}

void UGSLocalizationComponent::TranslateEntry(const FString& EntryID, EGSLocalizationLanguage TargetLanguage)
{
	if (!LocalizationSettings.bEnableAutoTranslation)
	{
		return;
	}

	// Find entry
	for (FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryID == EntryID)
		{
			// This would typically call a translation service
			// For now, just mark as translated
			Entry.bIsTranslated = true;
			Entry.LastModified = FDateTime::Now();
			Entry.Translator = TEXT("Auto");
			NotifyTranslationCompleted(EntryID);
			UE_LOG(LogTemp, Warning, TEXT("Entry translated: %s"), *EntryID);
			return;
		}
	}
}

void UGSLocalizationComponent::TranslateAllEntries(EGSLocalizationLanguage TargetLanguage)
{
	if (!LocalizationSettings.bEnableAutoTranslation)
	{
		return;
	}

	// Translate all entries
	for (FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryLanguage == TargetLanguage && !Entry.bIsTranslated)
		{
			Entry.bIsTranslated = true;
			Entry.LastModified = FDateTime::Now();
			Entry.Translator = TEXT("Auto");
		}
	}

	UpdateStatistics();
	UE_LOG(LogTemp, Warning, TEXT("All entries translated to: %d"), (int32)TargetLanguage);
}

void UGSLocalizationComponent::ValidateEntry(const FString& EntryID)
{
	if (!LocalizationSettings.bEnableTranslationValidation)
	{
		return;
	}

	// Find entry
	for (FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryID == EntryID)
		{
			// This would typically call a validation service
			// For now, just mark as validated
			Entry.bIsValidated = true;
			Entry.LastModified = FDateTime::Now();
			Entry.Validator = TEXT("Auto");
			NotifyValidationCompleted(EntryID);
			UE_LOG(LogTemp, Warning, TEXT("Entry validated: %s"), *EntryID);
			return;
		}
	}
}

void UGSLocalizationComponent::ValidateAllEntries()
{
	if (!LocalizationSettings.bEnableTranslationValidation)
	{
		return;
	}

	// Validate all entries
	for (FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (!Entry.bIsValidated)
		{
			Entry.bIsValidated = true;
			Entry.LastModified = FDateTime::Now();
			Entry.Validator = TEXT("Auto");
		}
	}

	UpdateStatistics();
	UE_LOG(LogTemp, Warning, TEXT("All entries validated"));
}

void UGSLocalizationComponent::MarkEntryAsTranslated(const FString& EntryID, bool bTranslated)
{
	for (FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryID == EntryID)
		{
			Entry.bIsTranslated = bTranslated;
			Entry.LastModified = FDateTime::Now();
			UpdateStatistics();
			return;
		}
	}
}

void UGSLocalizationComponent::MarkEntryAsValidated(const FString& EntryID, bool bValidated)
{
	for (FGSLocalizationEntry& Entry : LocalizationEntries)
	{
		if (Entry.EntryID == EntryID)
		{
			Entry.bIsValidated = bValidated;
			Entry.LastModified = FDateTime::Now();
			UpdateStatistics();
			return;
		}
	}
}

float UGSLocalizationComponent::GetTranslationProgress() const
{
	if (TotalEntries == 0)
	{
		return 0.0f;
	}
	return (float)TranslatedEntries / (float)TotalEntries;
}

float UGSLocalizationComponent::GetValidationProgress() const
{
	if (TotalEntries == 0)
	{
		return 0.0f;
	}
	return (float)ValidatedEntries / (float)TotalEntries;
}

void UGSLocalizationComponent::ClearLocalizationCache()
{
	LocalizationCache.Empty();
	UE_LOG(LogTemp, Warning, TEXT("Localization cache cleared"));
}

void UGSLocalizationComponent::RefreshLocalizationCache()
{
	UpdateCache();
	UE_LOG(LogTemp, Warning, TEXT("Localization cache refreshed"));
}

void UGSLocalizationComponent::SetLocalizationEnabled(bool bEnabled)
{
	LocalizationSettings.bEnableLocalizationSystem = bEnabled;
	if (!bEnabled)
	{
		ClearLocalizationCache();
	}
}

void UGSLocalizationComponent::SetAutoTranslationEnabled(bool bEnabled)
{
	LocalizationSettings.bEnableAutoTranslation = bEnabled;
}

void UGSLocalizationComponent::SetTranslationValidationEnabled(bool bEnabled)
{
	LocalizationSettings.bEnableTranslationValidation = bEnabled;
}

void UGSLocalizationComponent::SetTranslationCachingEnabled(bool bEnabled)
{
	LocalizationSettings.bEnableTranslationCaching = bEnabled;
	if (!bEnabled)
	{
		ClearLocalizationCache();
	}
}

void UGSLocalizationComponent::SetTranslationLoggingEnabled(bool bEnabled)
{
	LocalizationSettings.bEnableTranslationLogging = bEnabled;
}

void UGSLocalizationComponent::SetLocalizationSettings(const FGSLocalizationSettings& NewSettings)
{
	LocalizationSettings = NewSettings;
	UpdateCache();
	UE_LOG(LogTemp, Warning, TEXT("Localization settings updated"));
}

void UGSLocalizationComponent::NotifyLanguageChanged(EGSLocalizationLanguage NewLanguage)
{
	OnLanguageChanged.Broadcast(NewLanguage);
}

void UGSLocalizationComponent::NotifyLocalizationEntryAdded(const FGSLocalizationEntry& LocalizationEntry)
{
	OnLocalizationEntryAdded.Broadcast(LocalizationEntry);
}

void UGSLocalizationComponent::NotifyLocalizationEntryUpdated(const FGSLocalizationEntry& LocalizationEntry)
{
	OnLocalizationEntryUpdated.Broadcast(LocalizationEntry);
}

void UGSLocalizationComponent::NotifyLocalizationEntryRemoved(const FString& EntryID)
{
	OnLocalizationEntryRemoved.Broadcast(EntryID);
}

void UGSLocalizationComponent::NotifyTranslationCompleted(const FString& EntryID)
{
	OnTranslationCompleted.Broadcast(EntryID);
}

void UGSLocalizationComponent::NotifyValidationCompleted(const FString& EntryID)
{
	OnValidationCompleted.Broadcast(EntryID);
}
