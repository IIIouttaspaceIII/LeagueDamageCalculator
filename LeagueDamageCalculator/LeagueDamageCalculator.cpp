// LeagueDamageCalculator.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <functional>
#include <set>
#include <cassert>
#include <bitset>
#include <memory>

#include "Items.h"

#define MAX_LEVEL 18

template<typename T>
auto lerp(const T min, const T max, const T time) {
	assert(time >= 0 && time <= 1 && "Time for lerp must be between 0 and 1");
	return min + (max - min) * time;
}

struct CharacterLevel {
	int level;
	float calculateAtLevel(const float baseValue, const float maxValue) const {
		return lerp(baseValue, maxValue, (level - 1) / float(MAX_LEVEL - 1));
		//float perLevelValue = (maxValue - baseValue) / (MAX_LEVEL - 1);
		//return baseValue + perLevelValue * (level - 1);
	}
};

static CharacterLevel getCharacterLevel(float experience) {
	if (experience <= 280) return { 1 };
	if (experience < 660) return { 2 };
	if (experience < 1140) return { 3 };
	if (experience < 1720) return { 4 };
	if (experience < 2400) return { 5 };
	if (experience < 3180) return { 6 };
	if (experience < 4060) return { 7 };
	if (experience < 5040) return { 8 };
	if (experience < 6120) return { 9 };
	if (experience < 7300) return { 10 };
	if (experience < 8580) return { 11 };
	if (experience < 9960) return { 12 };
	if (experience < 11440) return { 13 };
	if (experience < 13020) return { 14 };
	if (experience < 14700) return { 15 };
	if (experience < 16480) return { 16 };
	if (experience < 18360) return { 17 };
	return { 18 };
}

enum class DamageType {
	Physical,
	Magic,
	True
};

struct Damage {
	DamageType type;
	float damage;
	float flatArmourPen;
	float percentArmourPen;
};


enum class AbilityType {
	Basic,
	Ultimate,
	CantLevel
};

struct AbilityLevel {
	int level;
	AbilityType type;
	bool canLevelUp(const CharacterLevel& characterLevel) const {
		if (type == AbilityType::CantLevel) return false;
		if (type == AbilityType::Ultimate) {
			if (level >= 3) return false;
			if (characterLevel.level >= 6 && level < 1) return true;
			if (characterLevel.level >= 11 && level < 2) return true;
			if (characterLevel.level >= 16 && level < 3) return true;
			return false;
		}
		else {
			if (level >= 5) return false;
			return ((characterLevel.level + 1) / 2) - level > 0;
		}
		assert(0);
	}
};

enum class DamageTags {
	basicDamage,
	passiveDamage,
	abilityDamage,
};

enum class UnitType {
	Ranged,
	Melee,
};

enum class AbilityKey {
	AutoAttack,
	Passive,
	Q,
	W,
	E,
	R
};

struct Combo{
	std::vector<AbilityKey> keys;
};

struct AbilityStats {

	DamageType damageType;

	float baseDamage;
	float damagePerCharacterLevel;

	float baseAdDamageScaling;
	float bonusScaling;

	float critScaling;
	float critDamageScaling;

	float damagePerLevel;
	float adScalingPerCharacterLevel;

	DamageTags tags;
};

struct Ability {
	std::string name;
	AbilityStats stats;

	// Constructor
	Ability(const std::string& name, AbilityStats stats)
		: name(name), stats(stats) {}

	void print() const {
		std::cout << name << " - " << stats.baseDamage << " + " << stats.baseAdDamageScaling << " * level + " << stats.bonusScaling << " * bonus AD\n";
	}
	virtual Damage calculateDamage(const Item& combinedItem, const AbilityLevel& abilityLevel, const CharacterLevel& characterLevel, float characterAd) const {
		assert(abilityLevel.level > 0 && "Ability level must be greater than 0");
		float damage = stats.baseDamage +
			stats.damagePerLevel * (abilityLevel.level - 1) +
			stats.baseAdDamageScaling * characterAd +
			stats.bonusScaling * combinedItem.attackDamage +
			stats.damagePerCharacterLevel * characterLevel.level +
			stats.adScalingPerCharacterLevel * characterLevel.level * (characterAd + combinedItem.attackDamage);
		float damageWithCrit = damage * (1 + (stats.critScaling + stats.critDamageScaling * combinedItem.critDamage) * combinedItem.critChance);
		return { stats.damageType, damageWithCrit, combinedItem.flatPen, combinedItem.percentPen};
	}
};

struct Abilities {
	std::vector<std::shared_ptr<Ability>> allAbilities;

	const Ability& getAbility(const AbilityKey& key) const {
		return *allAbilities.at(static_cast<int>(key));
	}
	const Ability& getAutoAttack() const {
		return getAbility(AbilityKey::AutoAttack);
	}
	const Ability& getPassive() const {
		return getAbility(AbilityKey::Passive);
	}
	const Ability& getQ() const {
		return getAbility(AbilityKey::Q);
	}
	const Ability& getW() const {
		return getAbility(AbilityKey::W);
	}
	const Ability& getE() const {
		return getAbility(AbilityKey::E);
	}
	const Ability& getR() const {
		return getAbility(AbilityKey::R);
	}
};


struct SamiraQ : Ability {
	SamiraQ(const std::string& name, AbilityStats stats)
		: Ability{ name, stats } {
	}

	virtual Damage calculateDamage(const Item& combinedItem, const AbilityLevel& abilityLevel, const CharacterLevel& characterLevel, float characterAd) const override {
		assert(abilityLevel.level > 0 && "Ability level must be greater than 0");
		float totalAd = characterAd + combinedItem.attackDamage;
		float damage = stats.baseDamage +
			stats.damagePerLevel * (abilityLevel.level - 1) +
			totalAd * 1.1f;
		//a crit adds 50%
		//float bonusCritDamage = damage * 0.5 * combinedItem.critChance;
		float damageWithCrit = lerp(damage, damage * 1.5f, combinedItem.critChance);
		//30% crit damage adds 10% to final damage if it crits
		float finalDamage = lerp(damageWithCrit, damageWithCrit * (1 + combinedItem.critDamage * (1.f / 3.f)), combinedItem.critChance);
		return { stats.damageType, finalDamage, combinedItem.flatPen, combinedItem.percentPen };
	}
};


struct Target {
	std::string name;
	float baseArmour;
	float baseMagicResist;

	float maxArmourAt18;
	float maxMagicResistAt18;

	float getResists(const CharacterLevel& level, DamageType type) const {
		if (type == DamageType::Physical) {
			return level.calculateAtLevel(baseArmour, maxArmourAt18);
		}
		else if (type == DamageType::Magic) {
			return level.calculateAtLevel(baseMagicResist, maxMagicResistAt18);
		}
		else if (type == DamageType::True) {
			return 0;
		}
		assert(0 && "Invalid damage type");
	}

	float calculateDamageTaken(const Damage& damage, const CharacterLevel& level) const {
		if (damage.type == DamageType::True) {
			return damage.damage;
		}
		const float resists = getResists(level, damage.type);
		float effectiveResists = damage.type == DamageType::Physical ? resists * (1 - damage.percentArmourPen) - damage.flatArmourPen : resists; 
		// when trying against dummy lethality couldn't bring resists can't be negative for damage calculation apparently
		effectiveResists = std::max(effectiveResists, 0.0f);
		float damageMultiplier = effectiveResists > 0 ? 100.0f / (100.0f + effectiveResists) : 2.0f - (100.0f / (100.0f - effectiveResists));
		return damage.damage * damageMultiplier;
	}
};
struct Character;

class Rune {
public:
	std::string name;
	virtual void reset() {
		// Reset runes to default values
	}
	virtual void onHit(const Character& character, const Ability& ability) {
		// Update rune stacks or effects based on the damage dealt
	}
	virtual float getAdIncrease(const Character& character, const std::vector<Item>& items) const {
		// Return the current AD increase provided by the rune based on its stacks or effects
		return 0;
	}
};

class CashbackRune : public Rune {
	public:
	CashbackRune() {
		name = "CashbackRune";
	}
};

class StatRune : public Rune {
public:
	StatRune() {
		name = "StatRune";
	}
	virtual float getAdIncrease(const Character& character, const std::vector<Item>& items) const {
		// Return the current AD increase provided by the rune based on its stacks or effects
		return 5.4f;
	}
};

struct LevelingPriority {
	std::vector<AbilityKey> abilityOrder = { AbilityKey::R, AbilityKey::Q, AbilityKey::E, AbilityKey::W };

	int getAbilityIndex(AbilityKey key) const {
		return static_cast<int>(key);
	}

	std::vector<AbilityLevel> getAbilityLevels(const CharacterLevel& characterLevel) const {
		int pointsToAllocate = std::min(characterLevel.level, MAX_LEVEL);
		CharacterLevel currentLevel{ 1 };
		std::vector<AbilityLevel> abilityLevels = { {1, AbilityType::CantLevel}, {1, AbilityType::CantLevel}, { 0, AbilityType::Basic }, {0, AbilityType::Basic}, {0, AbilityType::Basic}, {0, AbilityType::Ultimate} };
		//First try to put a level into everything that can be leveled up, then start again from the top of the priority list until we run out of points to allocate
		for (const auto ability : abilityOrder) {
			int abilityIndex = getAbilityIndex(AbilityKey(ability));
			if (abilityLevels[abilityIndex].canLevelUp(currentLevel)) {
				abilityLevels[abilityIndex].level++;
				pointsToAllocate--;
				currentLevel.level++;
				if (pointsToAllocate <= 0) return abilityLevels;
			}
		}
		//Finally we try to level up according to the priority list until we run out of points to allocate
		while (pointsToAllocate > 0) {
			bool foundAbilityToLevel = false;
			for (int abilityKeyIndex = 0; abilityKeyIndex < abilityOrder.size();) {
				auto abilityKey = abilityOrder[abilityKeyIndex];
				int abilityIndex = getAbilityIndex(AbilityKey(abilityKey));
				//std::cout << "Trying to level up " << abilityIndex << " at character level " << currentLevel.level << std::endl;
				if (abilityLevels[abilityIndex].canLevelUp(currentLevel)) {
					abilityLevels[abilityIndex].level++;
					pointsToAllocate--;
					if (pointsToAllocate <= 0) return abilityLevels;

					currentLevel.level++;
					abilityKeyIndex = 0;
					foundAbilityToLevel = true;
				}
				else {
					abilityKeyIndex++;
				}
			}
			if (!foundAbilityToLevel) {
				// No abilities can be leveled up, break to avoid infinite loop
				break;
			}
		}
		return abilityLevels;
	}
};

struct Character {
	std::string name;
	float baseAd;
	float maxAd;

	UnitType unitType;

	LevelingPriority levelingPriority;
	Abilities abilities;
	int levelToBuyBoots;
	Item boots;
private:
	float currentAd;
	CharacterLevel level;
	std::vector<AbilityLevel> abilityLevels;
	std::vector<std::unique_ptr<Rune>> runes;
public:

	// Constructor
	Character(std::string name, float baseAd, float maxAd, UnitType unitType,LevelingPriority levelingPriority, Abilities abilities, int levelToBuyBoots, Item boots)
		: name(std::move(name)), baseAd(baseAd), maxAd(maxAd), unitType(unitType),
		  levelingPriority(std::move(levelingPriority)), abilities(std::move(abilities)), levelToBuyBoots(levelToBuyBoots), boots(boots),
		  currentAd(0), level{1} {}

	void initCombat(const CharacterLevel& levelInNextCombat) {
		level = levelInNextCombat;
		for (auto& rune : runes) {
			rune->reset();
		}
		abilityLevels = levelingPriority.getAbilityLevels(levelInNextCombat);
		currentAd = level.calculateAtLevel(baseAd, maxAd);
	}

	template<typename RuneType, typename = std::enable_if_t<std::is_base_of<Rune, RuneType>::value>, typename... args>
	void addRune(args&&... arguments) {
		runes.push_back(std::make_unique<RuneType>(std::forward<args>(arguments)...));
	}

	template<typename RuneType, typename = std::enable_if_t<std::is_base_of<Rune, RuneType>::value>>
	bool searchForRune() {
		for (const auto& rune : runes) {
			if (dynamic_cast<RuneType*>(rune.get()) != nullptr) {
				return true;
			}
		}
		return false;
	}

	const CharacterLevel& getLevel() const {
		return level;
	}

	const Ability& getAbility(const AbilityKey& key) const {
		const auto& ab = abilities.getAbility(key);
		return ab;
	}
	const AbilityLevel& getAbilityLevel(const AbilityKey& key) const {
		return abilityLevels[static_cast<int>(key)];
	}
	const bool isWearingBoots() const {
		return level.level >= levelToBuyBoots;
	}
	Damage useAbility(const AbilityKey& ability, const std::vector<Item>& items) {
		const auto& abilityLevel = getAbilityLevel(ability);
		if (abilityLevel.level <= 0) {
			return { getAbility(ability).stats.damageType, 0, 0, 0};
		}
		std::vector <Item> itemsWithBoots = items;
		if (isWearingBoots()) {
			itemsWithBoots.push_back(boots);
		}

		float characterAd = currentAd;
		Item combinedItem = { "combined", 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
		combinedItem.damageAmplification = 1.f;
		for (const auto& item : itemsWithBoots) {
			combinedItem.attackDamage += item.attackDamage;
			combinedItem.flatPen += item.flatPen;
			combinedItem.critChance += item.critChance;
			combinedItem.critDamage += item.critDamage;
			combinedItem.percentPen += item.percentPen;
			combinedItem.damageAmplification *= item.damageAmplification;
		}
		const Ability& abilityRef = getAbility(ability);
		// Cap crit chance at 100%
		combinedItem.critChance = std::min(combinedItem.critChance, 1.0f);
		for (const auto& rune : runes) {
			//We want to make sure to include boots if they have them
			combinedItem.attackDamage += rune->getAdIncrease(*this, itemsWithBoots);
				
			rune->onHit(*this, abilityRef);
		}
		Damage damage = abilityRef.calculateDamage(combinedItem, abilityLevel, level, characterAd);
		damage.damage *= combinedItem.damageAmplification;
		return damage;
	}
};

class ConquerorRune : public Rune {
	int stacks;
	const int maxStacks = 12;

	float baseAd = 1.08f;
	float maxAd = 2.56f;
public:
	ConquerorRune() : stacks(0) { name = "ConquerorRune"; }
	void reset() override {
		stacks = 0;
	}
	int stacksPerHit(const Character& character, const Ability& ability) {
		if (ability.stats.tags == DamageTags::passiveDamage) return 0;
		if (ability.stats.tags == DamageTags::abilityDamage) return 2;
		if (character.unitType == UnitType::Melee && ability.stats.tags == DamageTags::basicDamage) {
			return 2;
		}
		else if (character.unitType == UnitType::Ranged && ability.stats.tags == DamageTags::basicDamage) {
			return 1;
		}
		assert(0 && "Unhandled case in conqueror rune stack increase");;
		return 0;
	}
	void onHit(const Character& character, const Ability& ability) override {
		stacks += stacksPerHit(character, ability);
		stacks = std::min(stacks, maxStacks);
	}
	float getAdIncrease(const Character& character, const std::vector<Item>& items) const override {
		return character.getLevel().calculateAtLevel(baseAd, maxAd) * stacks; // Example scaling, adjust as needed
	}
};


#define STATCOUNT 13
class JackOfAllTradesRune : public Rune {
public:
	JackOfAllTradesRune() {
		name = "JackOfAllTradesRune";
	}
	std::bitset<STATCOUNT> getBitsetForItem(const Item& item, const std::bitset<STATCOUNT>& current) const {
		std::bitset<STATCOUNT> bitset;
		bitset[0] = item.attackDamage > 0;
		bitset[1] = item.flatPen > 0;
		bitset[2] = item.critChance > 0;
		bitset[3] = item.critDamage > 0;
		bitset[4] = item.percentPen > 0;
		bitset[5] = item.health > 0;
		bitset[6] = item.omnivamp > 0;
		bitset[7] = item.lifesteal > 0;
		bitset[8] = item.movespeed > 0;
		bitset[9] = item.armour > 0;
		bitset[10] = item.magicResist > 0;
		bitset[11] = item.tenacity > 0;
		bitset[12] = item.abilityHaste > 0;
		return bitset | current;
	}

	float getAdIncrease(const Character& character, const std::vector<Item>& items) const override {
		//We need to calculate the total stats from items that contribute to the AD increase, then multiply by the adPerItemStat
		std::bitset<STATCOUNT> stats;
		for (const auto& item : items) {
			stats = getBitsetForItem(item, stats);
		}
		const auto count = stats.count();
		if (count >= 10) {
			return 9.f;
		}
		if (count >= 5) return 6.f;
		return 0.f;
	}
};

std::string getHash(const std::vector<Item>& items) {
	//Sort items by name to ensure consistent hashing regardless of order
	std::string hash;
	auto sortedItems = items; // make a mutable copy (previously 'const auto' prevented sorting)
	std::sort(sortedItems.begin(), sortedItems.end(), [](const Item& a, const Item& b) {
		return a.name < b.name;
		});
	for (const auto& item : sortedItems) {
		hash += item.name;
	}
	return hash;
}

float calculateComboDamage(Character& character, const Combo& combo, const std::vector<Item>& items, const Target& target, const CharacterLevel& level) {
	character.initCombat(level); // Reset runes before the combo
	float totalDamage = 0;
	for (const auto& abilityKey : combo.keys) {
		Damage damage = character.useAbility(abilityKey, items);
		float damageTaken = target.calculateDamageTaken(damage, character.getLevel());
		totalDamage += damageTaken;
	}
	return totalDamage;
}

template<typename Func>
void runOnEveryComboUpToGold(bool hasCashback,std::vector<Item> items, const int maxGold, const int maxItems, Func func) {
	std::vector<Item> currentCombo;
	std::set<std::string> seenCombos; // To avoid processing the same combination multiple times
	std::function<void(size_t, int)> backtrack = [&](size_t index, int currentGold) {
		if (currentGold > maxGold) return;
		if (currentCombo.size() > maxItems) return;
		std::string hash = getHash(currentCombo);
		if (seenCombos.find(hash) != seenCombos.end()) return;
		func(currentCombo);
		for (size_t i = index; i < items.size();i++) {
			seenCombos.insert(hash);
			//if item with an item group is already in the combo we skip all other items with the same item group (this is to handle items like the mythic items that have a unique passive that only applies once)
			if (!items[i].itemGroup.empty()) {
				bool skip = false;
				for (const auto& item : currentCombo) {
					if (item.itemGroup == items[i].itemGroup) {
						skip = true;
						break;
					}
				}
				if (skip) continue;
			}

			const int itemCost = items[i].cost;
			int newGoldSpent = currentGold + itemCost;
			if (newGoldSpent > maxGold) {
				continue;
			}
			if (hasCashback && items[i].isLegendary) {
				// If we have a cashback rune, we need to consider the gold we get back from purchasing this item
				newGoldSpent -= itemCost * 0.075f; // Assuming a 7.5% cashback, adjust as needed
			}

			currentCombo.push_back(items[i]);
			backtrack(i + !!items[i].isUnique, newGoldSpent);
			currentCombo.pop_back();
		}
	};
	backtrack(0, 0);
}
struct ComboResult {
	std::vector<Item> items;
	float damage;
	void sortByCost() {
		std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
			return a.cost > b.cost;
			});
	}
};

struct ComboResultTop {
	std::vector<ComboResult> results;
	void addResult(const ComboResult& result, size_t maxResults) {
		//if it has identical damage to an existing result we add the one with the least gold cost (if the new one has more gold cost we just ignore it, if it has less we remove the old one and add the new one)
		for (auto& existingResult : results) {
			if (existingResult.damage == result.damage) {
				int existingCost = 0;
				for (const auto& item : existingResult.items) {
					existingCost += item.cost;
				}
				int newCost = 0;
				for (const auto& item : result.items) {
					newCost += item.cost;
				}
				if (newCost < existingCost) {
					existingResult = result;
				}
				return;
			}
		}
		if (results.size() < maxResults) {
			results.push_back(result);
			std::sort(results.begin(), results.end(), [](const ComboResult& a, const ComboResult& b) {
				return a.damage > b.damage;
				});
			return;
		}
		//we keep it sorted so we can easily remove the lowest result when we have more than maxResults
		if (result.damage > results[results.size() - 1].damage) {
			results[results.size() - 1] = result;
			std::sort(results.begin(), results.end(), [](const ComboResult& a, const ComboResult& b) {
				 return a.damage > b.damage;
				});
		}
	}
	void sortByCost() {
		for (auto& result : results) {
			result.sortByCost();
		}
	}
};
ComboResultTop calculateHighestDamageWithMaxGold(Character& character, const Combo& combo, const Target& target, const int maxGold, CharacterLevel& level, const int maxResults) {
	ComboResultTop result = {};
	const auto maxItems = 6;
	bool hasCashback = character.searchForRune<CashbackRune>();
	runOnEveryComboUpToGold(hasCashback, allItems, maxGold, maxItems, [&](std::vector<Item> items) {
			float damage = calculateComboDamage(character, combo, items, target, level);
			result.addResult({items, damage}, maxResults);
		});
	return result;
}


ComboResult printHighestDamgeWithGoldAndLevel(Character& character, const Combo& combo, const Target& target, const int maxGold, CharacterLevel& level, const ComboResult& previousBest) {
	const auto maxResults = 10;
	ComboResultTop results = calculateHighestDamageWithMaxGold(character, combo, target, maxGold, level, maxResults);
	if (results.results.size() < maxResults) {
		//std::cout << "Not enough combinations found with max " << maxGold << " gold and level " << level.level << " against armour " << target.getResists(level, DamageType::Physical) << " to display top 5 results.\n";
		return results.results.size() > 0 ? results.results[0] : ComboResult{}; // Skip the result with no items, it's not useful information and just clutters the output
	}
	results.sortByCost();
	std::cout << "Top damage combinations with max " << maxGold << " gold and level " << level.level << " against armour " << target.getResists(level, DamageType::Physical) << ": (Previous was " << (previousBest.items.size() > 0 ? previousBest.damage : 0) << " with " << (previousBest.items.size() > 0 ? ((results.results.size() > 0 ? results.results[0].damage : 0) - previousBest.damage) / previousBest.damage * 100.f : 0) << "% increase)\n";
	const float maxDamage = results.results.size() > 0 ? results.results[0].damage : 0;
	for (const auto& result : results.results) {
		std::cout << "Damage: " << (int)result.damage << " (" << (int)((result.damage / maxDamage) * 100.f) << "% of max damage) ";
		int totalCost = 0;
		for (const auto& item : result.items) {
			totalCost += item.cost;
		}
		std::cout << "Cost: " << totalCost << " with items ";
		for (const auto& item : result.items) {
			std::cout << "(" << item.name << ") ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
	//We also return the highestDamage result so we can use it for other comparisons if needed
	return results.results.size() > 0 ? results.results[0] : ComboResult{};
}

void printCompareDamageWithItemSets(Character& character, const Combo& combo, const Target& target, const std::vector<std::vector<Item>>& itemSets, CharacterLevel& level) {
	std::cout << "Comparing damage with different item sets:\n";
	for (const auto& items : itemSets) {
		float damage = calculateComboDamage(character, combo, items, target, level);
		std::cout << "Damage with items: ";
		for (const auto& item : items) {
			std::cout << "(" << item.name << ") ";
		}
		int totalCost = 0;
		for (const auto& item : items) {
			totalCost += item.cost;
		}
		std::cout << "is " << damage << " total cost is " << totalCost << std::endl;
	}
}

void printComboDamage(Character& character, const Combo& combo, const Target& target, const std::vector<Item>& items, CharacterLevel& level) {
	character.initCombat(level); // Reset runes before the combo
	float totalDamage = 0;
	for (const auto& abilityKey : combo.keys) {
		std::cout << "Using ability " << static_cast<int>(abilityKey) << std::endl;
		Damage damage = character.useAbility(abilityKey, items);
		std::cout << "Dealt " << damage.damage << " " << (damage.type == DamageType::Physical ? "physical" : damage.type == DamageType::Magic ? "magic" : "true") << " damage before resist\n";
		float damageTaken = target.calculateDamageTaken(damage, character.getLevel());
		std::cout << "Target took " << damageTaken << " damage after resist\n";
		totalDamage += damageTaken;
	}
	std::cout << "Total damage dealt: " << totalDamage << std::endl;
}

int main()
{

	const float bugFires11ShotsNot10 = 1.1f;

	Combo testCombo{ {
			AbilityKey::AutoAttack,
			AbilityKey::Passive,
			AbilityKey::Q,
			AbilityKey::W,
			AbilityKey::E,
			AbilityKey::R,
	} };

	Combo fastCombo{ {
		AbilityKey::AutoAttack,
		AbilityKey::Passive,
		AbilityKey::Q,
		AbilityKey::Passive,
		AbilityKey::W,
		AbilityKey::Passive,
		AbilityKey::Passive,
		AbilityKey::E,
		AbilityKey::Passive,
		AbilityKey::R,
		AbilityKey::AutoAttack,
		AbilityKey::Passive,
	} };

	Combo rangedCombo{ {
		AbilityKey::AutoAttack,
		AbilityKey::Q,
		AbilityKey::AutoAttack,
		AbilityKey::E,
		AbilityKey::Passive,
		AbilityKey::Q,
		AbilityKey::Passive,
		AbilityKey::W,
		AbilityKey::Passive,
		AbilityKey::AutoAttack,
		AbilityKey::Passive,
		AbilityKey::R,
	} };

	Combo extended{ {
		AbilityKey::AutoAttack,
		AbilityKey::Q,
		AbilityKey::AutoAttack,
		AbilityKey::Q,
		AbilityKey::AutoAttack,
		AbilityKey::Q,
		AbilityKey::AutoAttack,
		AbilityKey::Q,
		AbilityKey::E,
		AbilityKey::Passive,
		AbilityKey::Q,
		AbilityKey::Passive,
		AbilityKey::W,
		AbilityKey::Passive,
		AbilityKey::AutoAttack,
		AbilityKey::Passive,
		AbilityKey::R,
	} };

	Combo allMissed{ {
		AbilityKey::AutoAttack,
		AbilityKey::Q,
	} };

	auto selectedCombo = rangedCombo; // Change to rangedCombo if you want to test the ranged combo instead

	Character samira{ "samira",
		57.0f,
		108.f,
		UnitType::Ranged,
		LevelingPriority(),
		Abilities{{
				// name,                                 damage type, base damage, damage per char level, base ad damage scaling, bonus ad scaling, crit scaling, crit damage scaling, damage per  level, bonus ad scaling per level
				std::make_shared<Ability>("auto attack", AbilityStats{DamageType::Physical,           0.0f,                0.0f,                      1.0f,                1.0f,            1.0f,                   1.0f,                        0.0f, 0.f,  DamageTags::basicDamage}),
				std::make_shared<Ability>("passive", AbilityStats{DamageType::Magic,                  4.0f,             34.0f / 19.0f,                   0.07f,             0.07f,            0.0f,                   0.0f,                0.0f,     (0.21f - 0.07f) / 19, DamageTags::passiveDamage}),
				std::make_shared<SamiraQ>("q", AbilityStats{DamageType::Physical          ,           0.0f,                0.0f,                    1.1f,              1.1f,     0.5f,         1.815f / 1.65f,                        5.0f, 0.f,  DamageTags::abilityDamage}),
				std::make_shared<Ability>("w", AbilityStats{DamageType::Physical          ,          40.0f,                0.0f,                      0.0f,              1.0f,            0.0f,                   0.0f,                       30.0f, 0.f,  DamageTags::abilityDamage}),
				std::make_shared<Ability>("e", AbilityStats{DamageType::Magic             ,          50.0f,                0.0f,                      0.0f,              0.2f,            0.0f,                   0.0f,                       10.0f, 0.f,  DamageTags::abilityDamage}),
				std::make_shared<Ability>("r", AbilityStats{DamageType::Physical          ,         200.0f * bugFires11ShotsNot10,                0.0f,                      3.0f * bugFires11ShotsNot10,                3.0f * bugFires11ShotsNot10,            1.0f,                   1.0f,                      200.0f, 0.f,  DamageTags::abilityDamage}) ,
			}},
		9,
		makeMercTreads()
	};
	samira.addRune<ConquerorRune>();
	samira.addRune<JackOfAllTradesRune>();
	samira.addRune<StatRune>();
	samira.addRune<StatRune>();
	samira.addRune<CashbackRune>();

	CharacterLevel level{ 6 };

	Target target = { "target", 26.0f, 30, 105.9, 52.1 };
	Target tankTarget = { "target", 26.0f + 30, 30 + 3, 105.9 * 2.5, 52.1 * 6 };

	const float maxGold = 30000;
	float experience = 420;
	ComboResult previousBest{};
	for (float i = 300; i <= maxGold; i *= 1.11f) {
		experience*= 1.099f;
		level = getCharacterLevel(experience);

		previousBest = printHighestDamgeWithGoldAndLevel(samira, selectedCombo, target, (const int)i, level, previousBest);
	}
	return 0;
};
