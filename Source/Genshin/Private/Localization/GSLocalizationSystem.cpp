// Fill out your copyright notice in the Description page of Project Settings.

#include "Localization/GSLocalizationSystem.h"
#include "Engine/World.h"
#include "HAL/PlatformFilemanager.h"
#include "Misc/FileHelper.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Dom/JsonObject.h"

UGSLocalizationData::UGSLocalizationData()
{
	LocalizationID = TEXT("Unknown");
	LocalizationName = TEXT("Unknown Localization");
	Language = EGSLanguage::English;
	AudioLanguage = EGSAudioLanguage::English;
	bIsRTL = false;
	DateFormat = TEXT("MM/DD/YYYY");
	TimeFormat = TEXT("HH:MM:SS");
	NumberFormat = TEXT("0,000.00");
}

AGSLocalizationSystem::AGSLocalizationSystem()
{
	PrimaryActorTick.bCanEverTick = true;
	CurrentLanguage = EGSLanguage::English;
	CurrentAudioLanguage = EGSAudioLanguage::English;
	bAutoDetectLanguage = true;
	bFallbackToEnglish = true;
	LocalizationDirectory = TEXT("Localization");
}

void AGSLocalizationSystem::BeginPlay()
{
	Super::BeginPlay();
	
	// Initialize available languages
	AvailableLanguages.Add(EGSLanguage::English);
	AvailableLanguages.Add(EGSLanguage::Chinese);
	AvailableLanguages.Add(EGSLanguage::Japanese);
	AvailableLanguages.Add(EGSLanguage::Korean);
	AvailableLanguages.Add(EGSLanguage::Spanish);
	AvailableLanguages.Add(EGSLanguage::French);
	AvailableLanguages.Add(EGSLanguage::German);
	AvailableLanguages.Add(EGSLanguage::Italian);
	AvailableLanguages.Add(EGSLanguage::Portuguese);
	AvailableLanguages.Add(EGSLanguage::Russian);
	
	// Initialize available audio languages
	AvailableAudioLanguages.Add(EGSAudioLanguage::English);
	AvailableAudioLanguages.Add(EGSAudioLanguage::Chinese);
	AvailableAudioLanguages.Add(EGSAudioLanguage::Japanese);
	AvailableAudioLanguages.Add(EGSAudioLanguage::Korean);
	
	// Auto detect language if enabled
	if (bAutoDetectLanguage)
	{
		EGSLanguage DetectedLanguage = AutoDetectLanguage();
		if (DetectedLanguage != EGSLanguage::English)
		{
			SetLanguage(DetectedLanguage);
		}
		
		EGSAudioLanguage DetectedAudioLanguage = AutoDetectAudioLanguage();
		if (DetectedAudioLanguage != EGSAudioLanguage::English)
		{
			SetAudioLanguage(DetectedAudioLanguage);
		}
	}
	
	// Load localization data
	LoadLocalizationData();
}

void AGSLocalizationSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGSLocalizationSystem::SetLanguage(EGSLanguage Language)
{
	if (Language != CurrentLanguage)
	{
		CurrentLanguage = Language;
		ClearTextCache();
		OnLanguageChanged.Broadcast(Language);
		UE_LOG(LogTemp, Warning, TEXT("Language changed to: %s"), *GetLanguageName(Language));
	}
}

void AGSLocalizationSystem::SetAudioLanguage(EGSAudioLanguage AudioLanguage)
{
	if (AudioLanguage != CurrentAudioLanguage)
	{
		CurrentAudioLanguage = AudioLanguage;
		ClearAudioCache();
		OnAudioLanguageChanged.Broadcast(AudioLanguage);
		UE_LOG(LogTemp, Warning, TEXT("Audio language changed to: %s"), *GetAudioLanguageName(AudioLanguage));
	}
}

FString AGSLocalizationSystem::GetLocalizedText(const FString& TextID) const
{
	// Check cache first
	if (const FString* CachedText = TextCache.Find(TextID))
	{
		return *CachedText;
	}
	
	// Find localization data for current language
	for (UGSLocalizationData* Data : LocalizationData)
	{
		if (Data && Data->Language == CurrentLanguage)
		{
			for (const FGSLocalizedText& LocalizedText : Data->LocalizedTexts)
			{
				if (LocalizedText.TextID == TextID)
				{
					FString LocalizedString = GetLocalizedTextForLanguage(LocalizedText, CurrentLanguage);
					if (!LocalizedString.IsEmpty())
					{
						// Cache the result
						const_cast<AGSLocalizationSystem*>(this)->TextCache.Add(TextID, LocalizedString);
						return LocalizedString;
					}
				}
			}
		}
	}
	
	// Fallback to English if enabled
	if (bFallbackToEnglish && CurrentLanguage != EGSLanguage::English)
	{
		for (UGSLocalizationData* Data : LocalizationData)
		{
			if (Data && Data->Language == EGSLanguage::English)
			{
				for (const FGSLocalizedText& LocalizedText : Data->LocalizedTexts)
				{
					if (LocalizedText.TextID == TextID)
					{
						FString LocalizedString = GetLocalizedTextForLanguage(LocalizedText, EGSLanguage::English);
						if (!LocalizedString.IsEmpty())
						{
							return LocalizedString;
						}
					}
				}
			}
		}
	}
	
	// Return text ID if no localization found
	return TextID;
}

FString AGSLocalizationSystem::GetLocalizedTextWithFallback(const FString& TextID, const FString& FallbackText) const
{
	FString LocalizedText = GetLocalizedText(TextID);
	return LocalizedText == TextID ? FallbackText : LocalizedText;
}

FString AGSLocalizationSystem::GetLocalizedAudio(const FString& AudioID) const
{
	// Check cache first
	if (const FString* CachedAudio = AudioCache.Find(AudioID))
	{
		return *CachedAudio;
	}
	
	// Find localization data for current audio language
	for (UGSLocalizationData* Data : LocalizationData)
	{
		if (Data && Data->AudioLanguage == CurrentAudioLanguage)
		{
			for (const FGSLocalizedAudio& LocalizedAudio : Data->LocalizedAudios)
			{
				if (LocalizedAudio.AudioID == AudioID)
				{
					FString LocalizedString = GetLocalizedAudioForLanguage(LocalizedAudio, CurrentAudioLanguage);
					if (!LocalizedString.IsEmpty())
					{
						// Cache the result
						const_cast<AGSLocalizationSystem*>(this)->AudioCache.Add(AudioID, LocalizedString);
						return LocalizedString;
					}
				}
			}
		}
	}
	
	// Fallback to English if enabled
	if (bFallbackToEnglish && CurrentAudioLanguage != EGSAudioLanguage::English)
	{
		for (UGSLocalizationData* Data : LocalizationData)
		{
			if (Data && Data->AudioLanguage == EGSAudioLanguage::English)
			{
				for (const FGSLocalizedAudio& LocalizedAudio : Data->LocalizedAudios)
				{
					if (LocalizedAudio.AudioID == AudioID)
					{
						FString LocalizedString = GetLocalizedAudioForLanguage(LocalizedAudio, EGSAudioLanguage::English);
						if (!LocalizedString.IsEmpty())
						{
							return LocalizedString;
						}
					}
				}
			}
		}
	}
	
	// Return audio ID if no localization found
	return AudioID;
}

FString AGSLocalizationSystem::GetLocalizedAudioWithFallback(const FString& AudioID, const FString& FallbackAudio) const
{
	FString LocalizedAudio = GetLocalizedAudio(AudioID);
	return LocalizedAudio == AudioID ? FallbackAudio : LocalizedAudio;
}

bool AGSLocalizationSystem::IsTextLocalized(const FString& TextID) const
{
	for (UGSLocalizationData* Data : LocalizationData)
	{
		if (Data && Data->Language == CurrentLanguage)
		{
			for (const FGSLocalizedText& LocalizedText : Data->LocalizedTexts)
			{
				if (LocalizedText.TextID == TextID)
				{
					return true;
				}
			}
		}
	}
	return false;
}

bool AGSLocalizationSystem::IsAudioLocalized(const FString& AudioID) const
{
	for (UGSLocalizationData* Data : LocalizationData)
	{
		if (Data && Data->AudioLanguage == CurrentAudioLanguage)
		{
			for (const FGSLocalizedAudio& LocalizedAudio : Data->LocalizedAudios)
			{
				if (LocalizedAudio.AudioID == AudioID)
				{
					return true;
				}
			}
		}
	}
	return false;
}

void AGSLocalizationSystem::AddLocalizationData(UGSLocalizationData* Data)
{
	if (Data && !LocalizationData.Contains(Data))
	{
		LocalizationData.Add(Data);
	}
}

bool AGSLocalizationSystem::RemoveLocalizationData(UGSLocalizationData* Data)
{
	if (Data && LocalizationData.Contains(Data))
	{
		LocalizationData.Remove(Data);
		return true;
	}
	return false;
}

void AGSLocalizationSystem::LoadLocalizationData()
{
	// This would typically load localization data from files
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Loading localization data from %s"), *LocalizationDirectory);
}

void AGSLocalizationSystem::SaveLocalizationData()
{
	// This would typically save localization data to files
	// For now, just log
	UE_LOG(LogTemp, Warning, TEXT("Saving localization data to %s"), *LocalizationDirectory);
}

EGSLanguage AGSLocalizationSystem::AutoDetectLanguage() const
{
	// This would typically detect language from system settings
	// For now, return English
	return EGSLanguage::English;
}

EGSAudioLanguage AGSLocalizationSystem::AutoDetectAudioLanguage() const
{
	// This would typically detect audio language from system settings
	// For now, return English
	return EGSAudioLanguage::English;
}

FString AGSLocalizationSystem::GetLanguageName(EGSLanguage Language) const
{
	switch (Language)
	{
	case EGSLanguage::English: return TEXT("English");
	case EGSLanguage::Chinese: return TEXT("Chinese");
	case EGSLanguage::Japanese: return TEXT("Japanese");
	case EGSLanguage::Korean: return TEXT("Korean");
	case EGSLanguage::Spanish: return TEXT("Spanish");
	case EGSLanguage::French: return TEXT("French");
	case EGSLanguage::German: return TEXT("German");
	case EGSLanguage::Italian: return TEXT("Italian");
	case EGSLanguage::Portuguese: return TEXT("Portuguese");
	case EGSLanguage::Russian: return TEXT("Russian");
	default: return TEXT("Unknown");
	}
}

FString AGSLocalizationSystem::GetAudioLanguageName(EGSAudioLanguage AudioLanguage) const
{
	switch (AudioLanguage)
	{
	case EGSAudioLanguage::English: return TEXT("English");
	case EGSAudioLanguage::Chinese: return TEXT("Chinese");
	case EGSAudioLanguage::Japanese: return TEXT("Japanese");
	case EGSAudioLanguage::Korean: return TEXT("Korean");
	default: return TEXT("Unknown");
	}
}

FString AGSLocalizationSystem::GetLanguageCode(EGSLanguage Language) const
{
	switch (Language)
	{
	case EGSLanguage::English: return TEXT("en");
	case EGSLanguage::Chinese: return TEXT("zh");
	case EGSLanguage::Japanese: return TEXT("ja");
	case EGSLanguage::Korean: return TEXT("ko");
	case EGSLanguage::Spanish: return TEXT("es");
	case EGSLanguage::French: return TEXT("fr");
	case EGSLanguage::German: return TEXT("de");
	case EGSLanguage::Italian: return TEXT("it");
	case EGSLanguage::Portuguese: return TEXT("pt");
	case EGSLanguage::Russian: return TEXT("ru");
	default: return TEXT("en");
	}
}

FString AGSLocalizationSystem::GetAudioLanguageCode(EGSAudioLanguage AudioLanguage) const
{
	switch (AudioLanguage)
	{
	case EGSAudioLanguage::English: return TEXT("en");
	case EGSAudioLanguage::Chinese: return TEXT("zh");
	case EGSAudioLanguage::Japanese: return TEXT("ja");
	case EGSAudioLanguage::Korean: return TEXT("ko");
	default: return TEXT("en");
	}
}

FString AGSLocalizationSystem::FormatText(const FString& TextID, const TArray<FString>& Parameters) const
{
	FString LocalizedText = GetLocalizedText(TextID);
	
	// Replace parameters in the text
	for (int32 i = 0; i < Parameters.Num(); i++)
	{
		FString ParameterPlaceholder = FString::Printf(TEXT("{%d}"), i);
		LocalizedText = LocalizedText.Replace(*ParameterPlaceholder, *Parameters[i]);
	}
	
	return LocalizedText;
}

FString AGSLocalizationSystem::FormatTextWithFallback(const FString& TextID, const FString& FallbackText, const TArray<FString>& Parameters) const
{
	FString LocalizedText = GetLocalizedTextWithFallback(TextID, FallbackText);
	
	// Replace parameters in the text
	for (int32 i = 0; i < Parameters.Num(); i++)
	{
		FString ParameterPlaceholder = FString::Printf(TEXT("{%d}"), i);
		LocalizedText = LocalizedText.Replace(*ParameterPlaceholder, *Parameters[i]);
	}
	
	return LocalizedText;
}

void AGSLocalizationSystem::ClearTextCache()
{
	TextCache.Empty();
}

void AGSLocalizationSystem::ClearAudioCache()
{
	AudioCache.Empty();
}

void AGSLocalizationSystem::ClearAllCache()
{
	ClearTextCache();
	ClearAudioCache();
}

FString AGSLocalizationSystem::GetLocalizedTextForLanguage(const FGSLocalizedText& LocalizedText, EGSLanguage Language) const
{
	switch (Language)
	{
	case EGSLanguage::English: return LocalizedText.EnglishText;
	case EGSLanguage::Chinese: return LocalizedText.ChineseText;
	case EGSLanguage::Japanese: return LocalizedText.JapaneseText;
	case EGSLanguage::Korean: return LocalizedText.KoreanText;
	case EGSLanguage::Spanish: return LocalizedText.SpanishText;
	case EGSLanguage::French: return LocalizedText.FrenchText;
	case EGSLanguage::German: return LocalizedText.GermanText;
	case EGSLanguage::Italian: return LocalizedText.ItalianText;
	case EGSLanguage::Portuguese: return LocalizedText.PortugueseText;
	case EGSLanguage::Russian: return LocalizedText.RussianText;
	default: return LocalizedText.EnglishText;
	}
}

FString AGSLocalizationSystem::GetLocalizedAudioForLanguage(const FGSLocalizedAudio& LocalizedAudio, EGSAudioLanguage AudioLanguage) const
{
	switch (AudioLanguage)
	{
	case EGSAudioLanguage::English: return LocalizedAudio.EnglishAudioPath;
	case EGSAudioLanguage::Chinese: return LocalizedAudio.ChineseAudioPath;
	case EGSAudioLanguage::Japanese: return LocalizedAudio.JapaneseAudioPath;
	case EGSAudioLanguage::Korean: return LocalizedAudio.KoreanAudioPath;
	default: return LocalizedAudio.EnglishAudioPath;
	}
}
