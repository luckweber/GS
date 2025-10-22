// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/GSCombatUIComponent.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

UGSCombatUIComponent::UGSCombatUIComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	UIMode = EGSCombatUIMode::Full;
	UIUpdateTimer = 0.0f;
	bEnableCombatUI = true;
	bShowHealthBar = true;
	bShowManaBar = true;
	bShowStaminaBar = true;
	bShowAbilityBar = true;
	bShowCooldowns = true;
	bShowEffects = true;
	bShowDamageNumbers = true;
	bShowCombatLog = false;
	bShowTargetInfo = true;
	UIUpdateRate = 0.1f;

	// Initialize UI data
	CombatUIData.CurrentHealth = 100.0f;
	CombatUIData.MaxHealth = 100.0f;
	CombatUIData.CurrentMana = 100.0f;
	CombatUIData.MaxMana = 100.0f;
	CombatUIData.CurrentStamina = 100.0f;
	CombatUIData.MaxStamina = 100.0f;
}

void UGSCombatUIComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeCombatUI();
}

void UGSCombatUIComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bEnableCombatUI)
	{
		UpdateUI(DeltaTime);
	}
}

void UGSCombatUIComponent::InitializeCombatUI()
{
	// Initialize UI widgets based on mode
	CreateUIWidgets();
	UpdateCombatUIData();

	UE_LOG(LogTemp, Warning, TEXT("Combat UI component initialized"));
}

void UGSCombatUIComponent::UpdateUI(float DeltaTime)
{
	UIUpdateTimer += DeltaTime;
	if (UIUpdateTimer >= UIUpdateRate)
	{
		UIUpdateTimer = 0.0f;
		UpdateCombatUIData();
		UpdateUIWidgets();
		NotifyUIUpdate();
	}
}

void UGSCombatUIComponent::RefreshUI()
{
	// Destroy existing widgets
	DestroyUIWidgets();

	// Create new widgets based on current mode
	CreateUIWidgets();
	UpdateUIWidgets();
}

void UGSCombatUIComponent::CreateUIWidgets()
{
	if (!bEnableCombatUI)
	{
		return;
	}

	// Create widgets based on UI mode
	switch (UIMode)
	{
	case EGSCombatUIMode::Hidden:
		// No widgets
		break;

	case EGSCombatUIMode::Minimal:
		// Create minimal widgets
		if (bShowHealthBar && UIWidgets.HealthBarWidget)
		{
			CreateWidget(UIWidgets.HealthBarWidget);
		}
		break;

	case EGSCombatUIMode::Full:
		// Create all widgets
		if (bShowHealthBar && UIWidgets.HealthBarWidget)
		{
			CreateWidget(UIWidgets.HealthBarWidget);
		}
		if (bShowManaBar && UIWidgets.ManaBarWidget)
		{
			CreateWidget(UIWidgets.ManaBarWidget);
		}
		if (bShowStaminaBar && UIWidgets.StaminaBarWidget)
		{
			CreateWidget(UIWidgets.StaminaBarWidget);
		}
		if (bShowAbilityBar && UIWidgets.AbilityBarWidget)
		{
			CreateWidget(UIWidgets.AbilityBarWidget);
		}
		if (bShowCooldowns && UIWidgets.CooldownWidget)
		{
			CreateWidget(UIWidgets.CooldownWidget);
		}
		if (bShowEffects && UIWidgets.EffectWidget)
		{
			CreateWidget(UIWidgets.EffectWidget);
		}
		if (bShowDamageNumbers && UIWidgets.DamageNumberWidget)
		{
			CreateWidget(UIWidgets.DamageNumberWidget);
		}
		if (bShowCombatLog && UIWidgets.CombatLogWidget)
		{
			CreateWidget(UIWidgets.CombatLogWidget);
		}
		if (bShowTargetInfo && UIWidgets.TargetInfoWidget)
		{
			CreateWidget(UIWidgets.TargetInfoWidget);
		}
		break;

	case EGSCombatUIMode::Debug:
		// Create all widgets including debug info
		if (bShowHealthBar && UIWidgets.HealthBarWidget)
		{
			CreateWidget(UIWidgets.HealthBarWidget);
		}
		if (bShowManaBar && UIWidgets.ManaBarWidget)
		{
			CreateWidget(UIWidgets.ManaBarWidget);
		}
		if (bShowStaminaBar && UIWidgets.StaminaBarWidget)
		{
			CreateWidget(UIWidgets.StaminaBarWidget);
		}
		if (bShowAbilityBar && UIWidgets.AbilityBarWidget)
		{
			CreateWidget(UIWidgets.AbilityBarWidget);
		}
		if (bShowCooldowns && UIWidgets.CooldownWidget)
		{
			CreateWidget(UIWidgets.CooldownWidget);
		}
		if (bShowEffects && UIWidgets.EffectWidget)
		{
			CreateWidget(UIWidgets.EffectWidget);
		}
		if (bShowDamageNumbers && UIWidgets.DamageNumberWidget)
		{
			CreateWidget(UIWidgets.DamageNumberWidget);
		}
		if (bShowCombatLog && UIWidgets.CombatLogWidget)
		{
			CreateWidget(UIWidgets.CombatLogWidget);
		}
		if (bShowTargetInfo && UIWidgets.TargetInfoWidget)
		{
			CreateWidget(UIWidgets.TargetInfoWidget);
		}
		break;
	}
}

void UGSCombatUIComponent::UpdateUIWidgets()
{
	// Update all active widgets with current data
	for (UUserWidget* Widget : ActiveWidgets)
	{
		if (Widget && Widget->IsValidLowLevel())
		{
			// This would typically call update functions on the widget
			// For now, just log the update
			UE_LOG(LogTemp, VeryVerbose, TEXT("Updating UI widget: %s"), *Widget->GetName());
		}
	}
}

void UGSCombatUIComponent::DestroyUIWidgets()
{
	// Destroy all active widgets
	for (UUserWidget* Widget : ActiveWidgets)
	{
		if (Widget && Widget->IsValidLowLevel())
		{
			Widget->RemoveFromParent();
			Widget->MarkAsGarbage();
		}
	}
	ActiveWidgets.Empty();
}

void UGSCombatUIComponent::UpdateCombatUIData()
{
	// This would typically get data from the character's components
	// For now, just update with current values
	CombatUIData.CurrentHealth = FMath::Clamp(CombatUIData.CurrentHealth, 0.0f, CombatUIData.MaxHealth);
	CombatUIData.CurrentMana = FMath::Clamp(CombatUIData.CurrentMana, 0.0f, CombatUIData.MaxMana);
	CombatUIData.CurrentStamina = FMath::Clamp(CombatUIData.CurrentStamina, 0.0f, CombatUIData.MaxStamina);
}

void UGSCombatUIComponent::NotifyUIUpdate()
{
	// Broadcast UI data updated
	OnCombatUIDataUpdated.Broadcast(CombatUIData);
}

void UGSCombatUIComponent::ShowCombatUI()
{
	if (!bEnableCombatUI)
	{
		return;
	}

	// Show all widgets
	for (UUserWidget* Widget : ActiveWidgets)
	{
		if (Widget && Widget->IsValidLowLevel())
		{
			Widget->SetVisibility(ESlateVisibility::Visible);
		}
	}

	OnCombatUIShown.Broadcast(true);
	UE_LOG(LogTemp, Warning, TEXT("Combat UI shown"));
}

void UGSCombatUIComponent::HideCombatUI()
{
	// Hide all widgets
	for (UUserWidget* Widget : ActiveWidgets)
	{
		if (Widget && Widget->IsValidLowLevel())
		{
			Widget->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	OnCombatUIShown.Broadcast(false);
	UE_LOG(LogTemp, Warning, TEXT("Combat UI hidden"));
}

void UGSCombatUIComponent::ToggleCombatUI()
{
	// Check if any widget is visible
	bool bAnyVisible = false;
	for (UUserWidget* Widget : ActiveWidgets)
	{
		if (Widget && Widget->IsValidLowLevel() && Widget->GetVisibility() == ESlateVisibility::Visible)
		{
			bAnyVisible = true;
			break;
		}
	}

	if (bAnyVisible)
	{
		HideCombatUI();
	}
	else
	{
		ShowCombatUI();
	}
}

void UGSCombatUIComponent::SetUIMode(EGSCombatUIMode NewMode)
{
	if (UIMode != NewMode)
	{
		UIMode = NewMode;
		RefreshUI();
		OnUIModeChanged.Broadcast(NewMode);
		UE_LOG(LogTemp, Warning, TEXT("UI mode changed to: %d"), (int32)NewMode);
	}
}

UUserWidget* UGSCombatUIComponent::CreateWidget(TSubclassOf<UUserWidget> WidgetClass)
{
	if (!WidgetClass)
	{
		return nullptr;
	}

	// Create widget
	UUserWidget* NewWidget = CreateWidget(WidgetClass);
	if (NewWidget)
	{
		NewWidget->AddToViewport();
		ActiveWidgets.Add(NewWidget);
		UE_LOG(LogTemp, Warning, TEXT("Created UI widget: %s"), *NewWidget->GetName());
	}

	return NewWidget;
}

void UGSCombatUIComponent::DestroyWidget(UUserWidget* Widget)
{
	if (Widget && Widget->IsValidLowLevel())
	{
		ActiveWidgets.Remove(Widget);
		Widget->RemoveFromParent();
		Widget->MarkAsGarbage();
		UE_LOG(LogTemp, Warning, TEXT("Destroyed UI widget: %s"), *Widget->GetName());
	}
}

void UGSCombatUIComponent::DestroyAllWidgets()
{
	DestroyUIWidgets();
	UE_LOG(LogTemp, Warning, TEXT("Destroyed all UI widgets"));
}

void UGSCombatUIComponent::UpdateHealthData(float CurrentHealth, float MaxHealth)
{
	CombatUIData.CurrentHealth = CurrentHealth;
	CombatUIData.MaxHealth = MaxHealth;
	UpdateCombatUIData();
}

void UGSCombatUIComponent::UpdateManaData(float CurrentMana, float MaxMana)
{
	CombatUIData.CurrentMana = CurrentMana;
	CombatUIData.MaxMana = MaxMana;
	UpdateCombatUIData();
}

void UGSCombatUIComponent::UpdateStaminaData(float CurrentStamina, float MaxStamina)
{
	CombatUIData.CurrentStamina = CurrentStamina;
	CombatUIData.MaxStamina = MaxStamina;
	UpdateCombatUIData();
}

void UGSCombatUIComponent::UpdateAbilityData(const TArray<FString>& ActiveAbilities)
{
	CombatUIData.ActiveAbilities = ActiveAbilities;
	UpdateCombatUIData();
}

void UGSCombatUIComponent::UpdateEffectData(const TArray<FString>& ActiveEffects)
{
	CombatUIData.ActiveEffects = ActiveEffects;
	UpdateCombatUIData();
}

void UGSCombatUIComponent::AddCombatLogEntry(const FString& Entry)
{
	CombatUIData.CombatLog.Add(Entry);
	
	// Limit combat log entries
	if (CombatUIData.CombatLog.Num() > 100)
	{
		CombatUIData.CombatLog.RemoveAt(0);
	}

	OnCombatLogEntryAdded.Broadcast(Entry);
	UE_LOG(LogTemp, Warning, TEXT("Combat log entry: %s"), *Entry);
}

void UGSCombatUIComponent::UpdateTargetData(const FString& TargetName)
{
	CombatUIData.CurrentTarget = TargetName;
	UpdateCombatUIData();
}

void UGSCombatUIComponent::SetUIEnabled(bool bEnabled)
{
	bEnableCombatUI = bEnabled;
	if (bEnabled)
	{
		ShowCombatUI();
	}
	else
	{
		HideCombatUI();
	}
}

void UGSCombatUIComponent::SetHealthBarVisible(bool bVisible)
{
	bShowHealthBar = bVisible;
	RefreshUI();
}

void UGSCombatUIComponent::SetManaBarVisible(bool bVisible)
{
	bShowManaBar = bVisible;
	RefreshUI();
}

void UGSCombatUIComponent::SetStaminaBarVisible(bool bVisible)
{
	bShowStaminaBar = bVisible;
	RefreshUI();
}

void UGSCombatUIComponent::SetAbilityBarVisible(bool bVisible)
{
	bShowAbilityBar = bVisible;
	RefreshUI();
}

void UGSCombatUIComponent::SetCooldownsVisible(bool bVisible)
{
	bShowCooldowns = bVisible;
	RefreshUI();
}

void UGSCombatUIComponent::SetEffectsVisible(bool bVisible)
{
	bShowEffects = bVisible;
	RefreshUI();
}

void UGSCombatUIComponent::SetDamageNumbersVisible(bool bVisible)
{
	bShowDamageNumbers = bVisible;
	RefreshUI();
}

void UGSCombatUIComponent::SetCombatLogVisible(bool bVisible)
{
	bShowCombatLog = bVisible;
	RefreshUI();
}

void UGSCombatUIComponent::SetTargetInfoVisible(bool bVisible)
{
	bShowTargetInfo = bVisible;
	RefreshUI();
}
