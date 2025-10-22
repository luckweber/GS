// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Blueprint/UserWidget.h"
#include "GSCombatUIComponent.generated.h"

UENUM(BlueprintType)
enum class EGSCombatUIMode : uint8
{
	Hidden		UMETA(DisplayName = "Hidden"),
	Minimal		UMETA(DisplayName = "Minimal"),
	Full		UMETA(DisplayName = "Full"),
	Debug		UMETA(DisplayName = "Debug")
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCombatUIWidgets
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> HealthBarWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> ManaBarWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> StaminaBarWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> AbilityBarWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> CooldownWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> EffectWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> DamageNumberWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> CombatLogWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UUserWidget> TargetInfoWidget;
};

USTRUCT(BlueprintType)
struct GENSHIN_API FGSCombatUIData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	float CurrentHealth = 100.0f;

	UPROPERTY(BlueprintReadOnly)
	float MaxHealth = 100.0f;

	UPROPERTY(BlueprintReadOnly)
	float CurrentMana = 100.0f;

	UPROPERTY(BlueprintReadOnly)
	float MaxMana = 100.0f;

	UPROPERTY(BlueprintReadOnly)
	float CurrentStamina = 100.0f;

	UPROPERTY(BlueprintReadOnly)
	float MaxStamina = 100.0f;

	UPROPERTY(BlueprintReadOnly)
	TArray<FString> ActiveAbilities;

	UPROPERTY(BlueprintReadOnly)
	TArray<FString> ActiveEffects;

	UPROPERTY(BlueprintReadOnly)
	TArray<FString> CombatLog;

	UPROPERTY(BlueprintReadOnly)
	FString CurrentTarget;
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GENSHIN_API UGSCombatUIComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UGSCombatUIComponent();

protected:
	virtual void BeginPlay() override;

	// UI Widgets
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI")
	FGSCombatUIWidgets UIWidgets;

	// Active Widgets
	UPROPERTY(BlueprintReadOnly, Category = "Combat UI")
	TArray<UUserWidget*> ActiveWidgets;

	// UI Mode
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI")
	EGSCombatUIMode UIMode = EGSCombatUIMode::Full;

	// UI Data
	UPROPERTY(BlueprintReadOnly, Category = "Combat UI")
	FGSCombatUIData CombatUIData;

	// UI Settings
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bEnableCombatUI = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowHealthBar = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowManaBar = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowStaminaBar = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowAbilityBar = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowCooldowns = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowEffects = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowDamageNumbers = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowCombatLog = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	bool bShowTargetInfo = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat UI Settings")
	float UIUpdateRate = 0.1f;

	UPROPERTY(BlueprintReadOnly, Category = "Combat UI")
	float UIUpdateTimer = 0.0f;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void InitializeCombatUI();

	// UI Management
	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void ShowCombatUI();

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void HideCombatUI();

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void ToggleCombatUI();

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetUIMode(EGSCombatUIMode NewMode);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	EGSCombatUIMode GetUIMode() const { return UIMode; }

	// Widget Management
	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	UUserWidget* CreateWidget(TSubclassOf<UUserWidget> WidgetClass);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void DestroyWidget(UUserWidget* Widget);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void DestroyAllWidgets();

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	TArray<UUserWidget*> GetActiveWidgets() const { return ActiveWidgets; }

	// UI Data Management
	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void UpdateHealthData(float CurrentHealth, float MaxHealth);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void UpdateManaData(float CurrentMana, float MaxMana);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void UpdateStaminaData(float CurrentStamina, float MaxStamina);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void UpdateAbilityData(const TArray<FString>& ActiveAbilities);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void UpdateEffectData(const TArray<FString>& ActiveEffects);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void AddCombatLogEntry(const FString& Entry);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void UpdateTargetData(const FString& TargetName);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	FGSCombatUIData GetCombatUIData() const { return CombatUIData; }

	// UI Settings
	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetUIEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetHealthBarVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetManaBarVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetStaminaBarVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetAbilityBarVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetCooldownsVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetEffectsVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetDamageNumbersVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetCombatLogVisible(bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "Combat UI")
	void SetTargetInfoVisible(bool bVisible);

	// UI Events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombatUIShown, bool, bShown);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUIModeChanged, EGSCombatUIMode, NewMode);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombatUIDataUpdated, const FGSCombatUIData&, NewData);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombatLogEntryAdded, const FString&, Entry);

	UPROPERTY(BlueprintAssignable, Category = "Combat UI")
	FOnCombatUIShown OnCombatUIShown;

	UPROPERTY(BlueprintAssignable, Category = "Combat UI")
	FOnUIModeChanged OnUIModeChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat UI")
	FOnCombatUIDataUpdated OnCombatUIDataUpdated;

	UPROPERTY(BlueprintAssignable, Category = "Combat UI")
	FOnCombatLogEntryAdded OnCombatLogEntryAdded;

private:
	// Internal functions
	void UpdateUI(float DeltaTime);
	void RefreshUI();
	void CreateUIWidgets();
	void UpdateUIWidgets();
	void DestroyUIWidgets();
	void UpdateCombatUIData();
	void NotifyUIUpdate();
};
