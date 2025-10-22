// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GSCharacterStatsWidget.generated.h"

class AGSPlayerCharacter;
class UUGSAttributeSet;

UCLASS()
class GENSHIN_API UGSCharacterStatsWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UGSCharacterStatsWidget(const FObjectInitializer& ObjectInitializer);

	// Character reference
	UPROPERTY(BlueprintReadOnly, Category = "Character")
	AGSPlayerCharacter* PlayerCharacter;

	// Attribute set reference
	UPROPERTY(BlueprintReadOnly, Category = "Attributes")
	UUGSAttributeSet* AttributeSet;

	// Health bar
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UProgressBar* HealthBar;

	// Stamina bar
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UProgressBar* StaminaBar;

	// Energy bar
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UProgressBar* EnergyBar;

	// Health text
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* HealthText;

	// Stamina text
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* StaminaText;

	// Energy text
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* EnergyText;

	// Level text
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* LevelText;

	// Adventure Rank text
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* AdventureRankText;

	// Resin text
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* ResinText;

	// Initialize widget
	UFUNCTION(BlueprintCallable, Category = "UI")
	void InitializeWidget(AGSPlayerCharacter* Character);

	// Update health bar
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateHealthBar();

	// Update stamina bar
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateStaminaBar();

	// Update energy bar
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateEnergyBar();

	// Update level text
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateLevelText();

	// Update adventure rank text
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateAdventureRankText();

	// Update resin text
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateResinText();

	// Update all UI elements
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateAllUI();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// Update UI periodically
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	float UpdateInterval = 0.1f;

	UPROPERTY(BlueprintReadOnly, Category = "UI")
	float LastUpdateTime = 0.0f;
};
