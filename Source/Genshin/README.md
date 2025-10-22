# Genshin Impact Clone - Unreal Engine 5

A comprehensive Genshin Impact clone built with Unreal Engine 5 using the Gameplay Ability System (GAS).

## Features

### Core Systems

- **Gameplay Ability System (GAS)** - Complete implementation with attributes, abilities, and effects
- **Character System** - Player and enemy characters with stats, elements, and abilities
- **Combat System** - Elemental reactions, damage calculation, and combat mechanics
- **Quest System** - Main quests, side quests, daily quests, and world quests
- **Inventory System** - Items, weapons, artifacts, and currency management
- **World System** - Teleportation, world locations, and exploration
- **UI System** - Character stats, inventory, quest log, and menus
- **Weapon System** - Weapon management, upgrades, and refinements
- **Artifact System** - Artifact sets, stats, and bonuses
- **Constellation System** - Character constellation unlocks and abilities
- **Talent System** - Talent upgrades and skill improvements
- **Wish System** - Gacha/wish system with pity counters
- **Cooking System** - Recipe learning and food crafting
- **Domain System** - Instanced content and rewards
- **Crafting System** - Alchemy, forging, and item creation
- **Boss System** - Boss encounters with special mechanics
- **Save System** - Game save and load functionality
- **Spiral Abyss System** - Endgame challenge floors
- **Event System** - Temporary events and special content
- **Settings System** - Game configuration and preferences
- **Localization System** - Multi-language support
- **Achievement System** - Player achievements and rewards
- **Serenitea Pot System** - Housing and decoration system
- **Co-op System** - Multiplayer co-op functionality
- **Analytics System** - Game analytics and telemetry

### Character Features

- **Elements**: Pyro, Hydro, Electro, Cryo, Anemo, Geo, Dendro
- **Weapon Types**: Sword, Claymore, Polearm, Bow, Catalyst
- **Stats**: Health, Attack, Defense, Elemental Mastery, Critical Rate, Critical Damage
- **Abilities**: Normal Attack, Elemental Skill, Elemental Burst
- **Stamina System**: For sprinting and special abilities
- **Energy System**: For elemental bursts

### Combat Features

- **Elemental Reactions**: Overloaded, Superconduct, Electro-Charged, Swirl, Frozen, Melt, Vaporize, Burning, Bloom, Hyperbloom, Burgeon, Aggravate, Spread, Crystallize
- **Damage Calculation**: Base damage + elemental damage + critical hits
- **Status Effects**: Burning, Frozen, Electro-Charged, etc.
- **Combat Abilities**: Attack, Elemental Skill, Elemental Burst

### Quest Features

- **Quest Types**: Main, Side, Daily, Event, World
- **Quest Objectives**: Kill enemies, collect items, reach locations, etc.
- **Quest Rewards**: Experience, Mora, Primogems, Items
- **Quest Progress**: Track objectives and completion status

### Inventory Features

- **Item Types**: Weapons, Artifacts, Materials, Food, Potions, Quest Items
- **Rarity System**: Common, Uncommon, Rare, Epic, Legendary
- **Currency**: Mora, Primogems, Genesis Crystals
- **Stacking**: Stackable items with quantity limits

### Weapon Features

- **Weapon Types**: Sword, Claymore, Polearm, Bow, Catalyst
- **Weapon Rarities**: 1-5 Star weapons
- **Weapon Stats**: Base Attack, Critical Rate, Critical Damage, Elemental Mastery
- **Weapon Refinement**: Upgrade weapon passive effects
- **Weapon Leveling**: Level up weapons for better stats

### Artifact Features

- **Artifact Slots**: Flower, Plume, Sands, Goblet, Circlet
- **Artifact Sets**: Set bonuses for equipping multiple pieces
- **Artifact Stats**: Main stat and sub stats
- **Artifact Rarities**: 3-5 Star artifacts
- **Artifact Leveling**: Level up artifacts for better stats

### Constellation Features

- **Constellation Levels**: 6 levels per character
- **Stella Fortuna**: Currency for unlocking constellations
- **Constellation Abilities**: Passive and active abilities
- **Character Progression**: Unlock new abilities and improvements

### Talent Features

- **Talent Types**: Normal Attack, Elemental Skill, Elemental Burst, Passive Talents
- **Talent Leveling**: Level up talents for better effects
- **Talent Materials**: Required materials for upgrades
- **Talent Effects**: Damage multipliers, cooldown reductions, energy cost reductions

### Wish Features

- **Wish Types**: Character Event, Weapon Event, Standard, Beginner
- **Pity System**: Guaranteed 4-star and 5-star drops
- **Rate Up**: Increased drop rates for featured items
- **Wish History**: Track previous wishes and results

### Cooking Features

- **Recipe Learning**: Learn new cooking recipes
- **Cooking Level**: Progress through cooking levels
- **Food Effects**: Buffs and healing effects
- **Ingredient Management**: Collect and use ingredients

### Domain Features

- **Domain Types**: Artifact, Weapon, Talent, Boss, Ley Line
- **Difficulty Levels**: 5 difficulty levels
- **Resin Cost**: Spend resin to enter domains
- **Domain Rewards**: Materials and items
- **Domain Progress**: Track completion and rewards

### World Features

- **Teleportation**: Fast travel between locations
- **World Locations**: Different regions and cities
- **Exploration**: Unlock new areas and locations
- **Adventure Rank**: Progress through the game

## Project Structure

```
Source/Genshin/
├── Character/
│   ├── GSCharacterBase.h/cpp          # Base character class
│   ├── GSPlayerCharacter.h/cpp        # Player character
│   └── GSEnemyCharacter.h/cpp         # Enemy character
├── AttributeSet/
│   └── UGSAttributeSet.h/cpp          # Character attributes
├── GameplayAbilities/
│   ├── GSGameplayAbility.h/cpp        # Base ability class
│   ├── GSAttackAbility.h/cpp          # Attack ability
│   ├── GSElementalSkillAbility.h/cpp  # Elemental skill
│   └── GSElementalBurstAbility.h/cpp # Elemental burst
├── GameplayEffects/
│   └── GSDefaultAttributes.h/cpp     # Default attribute effects
├── Combat/
│   └── GSElementalSystem.h/cpp       # Elemental reactions
├── Quest/
│   └── GSQuestSystem.h/cpp           # Quest management
├── Inventory/
│   └── GSInventorySystem.h/cpp       # Inventory management
├── Weapons/
│   └── GSWeaponSystem.h/cpp          # Weapon management
├── Artifacts/
│   └── GSArtifactSystem.h/cpp       # Artifact management
├── Constellations/
│   └── GSConstellationSystem.h/cpp   # Constellation system
├── Talents/
│   └── GSTalentSystem.h/cpp          # Talent system
├── Wish/
│   └── GSWishSystem.h/cpp            # Wish/gacha system
├── Cooking/
│   └── GSCookingSystem.h/cpp         # Cooking system
├── Domains/
│   └── GSDomainSystem.h/cpp          # Domain system
├── Crafting/
│   └── GSCraftingSystem.h/cpp        # Crafting system
├── Boss/
│   └── GSBossSystem.h/cpp            # Boss system
├── Save/
│   └── GSSaveSystem.h/cpp            # Save system
├── SpiralAbyss/
│   └── GSSpiralAbyssSystem.h/cpp      # Spiral Abyss system
├── Events/
│   └── GSEventSystem.h/cpp          # Event system
├── Settings/
│   └── GSSettingsSystem.h/cpp       # Settings system
├── Localization/
│   └── GSLocalizationSystem.h/cpp   # Localization system
├── Achievements/
│   └── GSAchievementSystem.h/cpp    # Achievement system
├── SereniteaPot/
│   └── GSSereniteaPotSystem.h/cpp   # Serenitea Pot system
├── Coop/
│   └── GSCoopSystem.h/cpp           # Co-op system
├── Analytics/
│   └── GSAnalyticsSystem.h/cpp      # Analytics system
├── World/
│   └── GSWorldSystem.h/cpp           # World and teleportation
├── UI/
│   ├── GSCharacterStatsWidget.h/cpp  # Character stats UI
│   ├── GSInventoryWidget.h/cpp       # Inventory UI
│   └── GSQuestLogWidget.h/cpp       # Quest log UI
├── Data/
│   └── GSCharacterData.h/cpp         # Character data assets
├── GameMode/
│   └── GSGameMode.h/cpp              # Game mode
└── Enemy/
    └── GSEnemyCharacter.h/cpp        # Enemy character
```

## Getting Started

### Prerequisites

- Unreal Engine 5.0 or later
- Visual Studio 2019 or later (for C++ development)
- Windows 10 or later

### Installation

1. Clone the repository
2. Open the project in Unreal Engine 5
3. Compile the C++ code
4. Create Blueprint classes for the UI widgets
5. Set up input mappings for the player character
6. Configure the game mode and default character

### Setup Instructions

1. **Create Blueprint Classes**:
   - Create Blueprint classes for UI widgets (CharacterStatsWidget, InventoryWidget, QuestLogWidget)
   - Create Blueprint classes for gameplay abilities
   - Create Blueprint classes for character data assets

2. **Configure Input**:
   - Set up Enhanced Input actions for movement, attack, elemental skills, etc.
   - Configure input mapping contexts

3. **Set up Gameplay Tags**:
   - Create gameplay tags for elements, abilities, and status effects
   - Configure tag relationships

4. **Create Data Assets**:
   - Create character data assets for different characters
   - Create quest data assets
   - Create item data assets

5. **Configure Game Mode**:
   - Set the default game mode to GSGameMode
   - Set the default pawn class to GSPlayerCharacter

## Usage

### Character System

The character system is built on top of Unreal's Gameplay Ability System (GAS). Characters have:

- **Attributes**: Health, Attack, Defense, Elemental Mastery, etc.
- **Abilities**: Normal Attack, Elemental Skill, Elemental Burst
- **Elements**: Pyro, Hydro, Electro, Cryo, Anemo, Geo, Dendro
- **Weapon Types**: Sword, Claymore, Polearm, Bow, Catalyst

### Combat System

The combat system includes:

- **Elemental Reactions**: Different elements can react to create powerful effects
- **Damage Calculation**: Base damage + elemental damage + critical hits
- **Status Effects**: Various elemental status effects
- **Combat Abilities**: Different types of attacks and abilities

### Quest System

The quest system supports:

- **Quest Types**: Main, Side, Daily, Event, World
- **Quest Objectives**: Various objective types
- **Quest Rewards**: Experience, currency, items
- **Quest Progress**: Track completion status

### Inventory System

The inventory system includes:

- **Item Management**: Add, remove, and organize items
- **Currency System**: Mora, Primogems, Genesis Crystals
- **Item Types**: Weapons, Artifacts, Materials, Food, Potions
- **Rarity System**: Different item rarities with different properties

### World System

The world system provides:

- **Teleportation**: Fast travel between locations
- **World Locations**: Different regions and cities
- **Exploration**: Unlock new areas
- **Adventure Rank**: Progress through the game

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test thoroughly
5. Submit a pull request

## License

This project is for educational purposes only. Genshin Impact is a trademark of miHoYo Co., Ltd.

## Acknowledgments

- miHoYo for creating Genshin Impact
- Epic Games for Unreal Engine 5
- The Unreal Engine community for GAS documentation and examples

