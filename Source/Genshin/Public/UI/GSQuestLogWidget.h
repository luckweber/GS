// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Quest/GSQuestSystem.h"
#include "GSQuestLogWidget.generated.h"

class AGSPlayerCharacter;

UCLASS()
class GENSHIN_API UGSQuestLogWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UGSQuestLogWidget(const FObjectInitializer& ObjectInitializer);

	// Character reference
	UPROPERTY(BlueprintReadOnly, Category = "Character")
	AGSPlayerCharacter* PlayerCharacter;

	// Quest system reference
	UPROPERTY(BlueprintReadOnly, Category = "Quest")
	AGSQuestSystem* QuestSystem;

	// Quest list
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UScrollBox* QuestList;

	// Quest details
	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* QuestNameText;

	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* QuestDescriptionText;

	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* QuestObjectivesText;

	UPROPERTY(BlueprintReadOnly, Category = "UI", meta = (BindWidget))
	class UTextBlock* QuestRewardsText;

	// Initialize widget
	UFUNCTION(BlueprintCallable, Category = "UI")
	void InitializeWidget(AGSPlayerCharacter* Character);

	// Update quest list
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateQuestList();

	// Update quest details
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateQuestDetails(UGSQuestData* QuestData);

	// Update all UI elements
	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateAllUI();

	// Create quest entry widget
	UFUNCTION(BlueprintCallable, Category = "UI")
	class UUserWidget* CreateQuestEntryWidget(UGSQuestData* QuestData);

	// On quest entry clicked
	UFUNCTION(BlueprintCallable, Category = "UI")
	void OnQuestEntryClicked(UGSQuestData* QuestData);

	// On quest entry hovered
	UFUNCTION(BlueprintCallable, Category = "UI")
	void OnQuestEntryHovered(UGSQuestData* QuestData);

	// On quest entry unhovered
	UFUNCTION(BlueprintCallable, Category = "UI")
	void OnQuestEntryUnhovered(UGSQuestData* QuestData);

	// Get quest status text
	UFUNCTION(BlueprintCallable, Category = "UI")
	FString GetQuestStatusText(EGSQuestStatus Status) const;

	// Get quest type text
	UFUNCTION(BlueprintCallable, Category = "UI")
	FString GetQuestTypeText(EGSQuestType Type) const;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// Update UI periodically
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	float UpdateInterval = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "UI")
	float LastUpdateTime = 0.0f;

	// Quest entry widgets
	UPROPERTY(BlueprintReadOnly, Category = "UI")
	TArray<class UUserWidget*> QuestEntryWidgets;

	// Selected quest
	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UGSQuestData* SelectedQuest;
};
