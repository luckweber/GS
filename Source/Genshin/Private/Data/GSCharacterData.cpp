// Fill out your copyright notice in the Description page of Project Settings.

#include "Data/GSCharacterData.h"

UGSCharacterData::UGSCharacterData()
{
	// Initialize default values
	CharacterName = TEXT("Unknown Character");
	CharacterDescription = TEXT("A mysterious character");
	Element = EGSCharacterElement::None;
	WeaponType = EGSWeaponType::Sword;
	
	BaseHealth = 100.0f;
	BaseAttack = 20.0f;
	BaseDefense = 10.0f;
	BaseElementalMastery = 0.0f;
	BaseCriticalRate = 5.0f;
	BaseCriticalDamage = 50.0f;
}
