// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/GSCharacterBase.h"
#include "GSPlayerCharacter.generated.h"

class UInputMappingContext;
class UInputAction;
class AGSInventorySystem;
class AGSQuestSystem;
class AGSElementalSystem;

UCLASS()
class GENSHIN_API AGSPlayerCharacter : public AGSCharacterBase
{
	GENERATED_BODY()

public:
	AGSPlayerCharacter();

protected:
	virtual void BeginPlay() override;

	// Input Actions
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* AttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* ElementalSkillAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* ElementalBurstAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* InteractAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* OpenInventoryAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* OpenQuestLogAction;

	// Systems
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	AGSInventorySystem* InventorySystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	AGSQuestSystem* QuestSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	AGSElementalSystem* ElementalSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSWeaponSystem* WeaponSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSArtifactSystem* ArtifactSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSConstellationSystem* ConstellationSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSTalentSystem* TalentSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSWishSystem* WishSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSCookingSystem* CookingSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSDomainSystem* DomainSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSCraftingSystem* CraftingSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSBossCharacter* BossSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSSaveSystem* SaveSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSSpiralAbyssSystem* SpiralAbyssSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSEventSystem* EventSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSSettingsSystem* SettingsSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSLocalizationSystem* LocalizationSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSAchievementSystem* AchievementSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSSereniteaPotSystem* SereniteaPotSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSCoopSystem* CoopSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSAnalyticsSystem* AnalyticsSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSComboSystem* ComboSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSMagicSystem* MagicSystem;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Systems")
	class AGSAdvancedAbilitySystem* AdvancedAbilitySystem;

	// New component-based systems
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat Components")
	class UGSCombatComponent* CombatComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat Components")
	class UGSEffectComponent* EffectComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat Components")
	class UGSAbilityComponent* AbilityComponent;

	// UI and Visual Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI Components")
	class UGSCombatUIComponent* CombatUIComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Animation Components")
	class UGSAnimationComponent* AnimationComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "VFX Components")
	class UGSVFXComponent* VFXComponent;

	// Audio and Balance Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio Components")
	class UGSFXComponent* SFXComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Balance Components")
	class UGSBalanceComponent* BalanceComponent;

	// Tutorial and Performance Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tutorial Components")
	class UGSTutorialComponent* TutorialComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Performance Components")
	class UGSPerformanceComponent* PerformanceComponent;

	// Debug, Analytics and Localization Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Debug Components")
	class UGSDebugComponent* DebugComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Analytics Components")
	class UGSAnalyticsComponent* AnalyticsComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Localization Components")
	class UGSLocalizationComponent* LocalizationComponent;

	// Player Stats
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player Stats")
	int32 AdventureRank = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player Stats")
	int32 AdventureExperience = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player Stats")
	int32 Resin = 160;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Player Stats")
	int32 MaxResin = 160;

	// Stamina
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stamina")
	float StaminaRegenRate = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stamina")
	float StaminaRegenDelay = 2.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Stamina")
	float LastStaminaUseTime = 0.0f;

	// Energy
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Energy")
	float EnergyRegenRate = 5.0f;

	// Input Functions
	void Attack();
	void ElementalSkill();
	void ElementalBurst();
	void Sprint();
	void StopSprinting();
	void Interact();
	void OpenInventory();
	void OpenQuestLog();

	// Stamina Functions
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	bool CanUseStamina(float Cost) const;

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	bool UseStamina(float Cost);

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void RegenerateStamina(float DeltaTime);

	// Energy Functions
	UFUNCTION(BlueprintCallable, Category = "Energy")
	bool CanUseEnergy(float Cost) const;

	UFUNCTION(BlueprintCallable, Category = "Energy")
	bool UseEnergy(float Cost);

	UFUNCTION(BlueprintCallable, Category = "Energy")
	void RegenerateEnergy(float DeltaTime);

	// Adventure Rank Functions
	UFUNCTION(BlueprintCallable, Category = "Adventure Rank")
	void AddAdventureExperience(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Adventure Rank")
	void LevelUpAdventureRank();

	// Resin Functions
	UFUNCTION(BlueprintCallable, Category = "Resin")
	void AddResin(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Resin")
	bool SpendResin(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Resin")
	void RegenerateResin(float DeltaTime);


	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSWeaponSystem* GetWeaponSystem() const { return WeaponSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSArtifactSystem* GetArtifactSystem() const { return ArtifactSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSConstellationSystem* GetConstellationSystem() const { return ConstellationSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSTalentSystem* GetTalentSystem() const { return TalentSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSWishSystem* GetWishSystem() const { return WishSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSCookingSystem* GetCookingSystem() const { return CookingSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSDomainSystem* GetDomainSystem() const { return DomainSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSCraftingSystem* GetCraftingSystem() const { return CraftingSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSBossCharacter* GetBossSystem() const { return BossSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSSaveSystem* GetSaveSystem() const { return SaveSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSSpiralAbyssSystem* GetSpiralAbyssSystem() const { return SpiralAbyssSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSEventSystem* GetEventSystem() const { return EventSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSSettingsSystem* GetSettingsSystem() const { return SettingsSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSLocalizationSystem* GetLocalizationSystem() const { return LocalizationSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSAchievementSystem* GetAchievementSystem() const { return AchievementSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSSereniteaPotSystem* GetSereniteaPotSystem() const { return SereniteaPotSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSCoopSystem* GetCoopSystem() const { return CoopSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSAnalyticsSystem* GetAnalyticsSystem() const { return AnalyticsSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSComboSystem* GetComboSystem() const { return ComboSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSMagicSystem* GetMagicSystem() const { return MagicSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	class AGSAdvancedAbilitySystem* GetAdvancedAbilitySystem() const { return AdvancedAbilitySystem; }

	// New component getters
	UFUNCTION(BlueprintCallable, Category = "Combat Components")
	class UGSCombatComponent* GetCombatComponent() const { return CombatComponent; }

	UFUNCTION(BlueprintCallable, Category = "Combat Components")
	class UGSEffectComponent* GetEffectComponent() const { return EffectComponent; }

	UFUNCTION(BlueprintCallable, Category = "Combat Components")
	class UGSAbilityComponent* GetAbilityComponent() const { return AbilityComponent; }

	// UI and Visual component getters
	UFUNCTION(BlueprintCallable, Category = "UI Components")
	class UGSCombatUIComponent* GetCombatUIComponent() const { return CombatUIComponent; }

	UFUNCTION(BlueprintCallable, Category = "Animation Components")
	class UGSAnimationComponent* GetAnimationComponent() const { return AnimationComponent; }

	UFUNCTION(BlueprintCallable, Category = "VFX Components")
	class UGSVFXComponent* GetVFXComponent() const { return VFXComponent; }

	// Audio and Balance component getters
	UFUNCTION(BlueprintCallable, Category = "Audio Components")
	class UGSFXComponent* GetSFXComponent() const { return SFXComponent; }

	UFUNCTION(BlueprintCallable, Category = "Balance Components")
	class UGSBalanceComponent* GetBalanceComponent() const { return BalanceComponent; }

	// Tutorial and Performance component getters
	UFUNCTION(BlueprintCallable, Category = "Tutorial Components")
	class UGSTutorialComponent* GetTutorialComponent() const { return TutorialComponent; }

	UFUNCTION(BlueprintCallable, Category = "Performance Components")
	class UGSPerformanceComponent* GetPerformanceComponent() const { return PerformanceComponent; }

	// Debug, Analytics and Localization component getters
	UFUNCTION(BlueprintCallable, Category = "Debug Components")
	class UGSDebugComponent* GetDebugComponent() const { return DebugComponent; }

	UFUNCTION(BlueprintCallable, Category = "Analytics Components")
	class UGSAnalyticsComponent* GetAnalyticsComponent() const { return AnalyticsComponent; }

	UFUNCTION(BlueprintCallable, Category = "Localization Components")
	class UGSLocalizationComponent* GetLocalizationComponent() const { return LocalizationComponent; }

public:
	// Getters

	UFUNCTION(BlueprintCallable, Category = "Player Stats")
	int32 GetAdventureExperience() const { return AdventureExperience; }
	
	UFUNCTION(BlueprintCallable, Category = "Player Stats")
	int32 GetMaxResin() const { return MaxResin; }

	UFUNCTION(BlueprintCallable, Category = "Player Stats")
	int32 GetResin() const { return Resin; }

	UFUNCTION(BlueprintCallable, Category = "Player Stats")
	int32 GetAdventureRank() const { return AdventureRank; }
	// System Getters
	UFUNCTION(BlueprintCallable, Category = "Systems")
	AGSInventorySystem* GetInventorySystem() const { return InventorySystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	AGSQuestSystem* GetQuestSystem() const { return QuestSystem; }

	UFUNCTION(BlueprintCallable, Category = "Systems")
	AGSElementalSystem* GetElementalSystem() const { return ElementalSystem; }

	// Attribute Set Getter
	UFUNCTION(BlueprintCallable, Category = "Attribute Set")
	UUGSAttributeSet* GetGSAttributeSetFromActorInfo() const;

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
};
