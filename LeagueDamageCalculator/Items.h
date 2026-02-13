#pragma once

struct Item {
	std::string name;
	int cost = 0;
	float attackDamage = 0;
	float flatPen = 0;
	float critChance = 0;
	float critDamage = 0;
	float percentPen = 0;
	float damageAmplification = 1;
	bool isUnique = false;

	float health = 0;
	float omnivamp = 0;
	float abilityHaste = 0;
	float lifesteal = 0;

	float movespeed = 0;
	float armour = 0;
	float magicResist = 0;
	float tenacity = 0;

	bool isLegendary = false;

	std::string itemGroup = "";
};
//Boots
constexpr Item makeMercTreads() {
	Item item{};
	item.name = "Mercury's Treads";
	item.cost = 1100;
	item.movespeed = 45.0f;
	item.tenacity = 0.3f;
	item.magicResist = 0.0f;
	return item;
}

constexpr Item makePlatedSteelcaps() {
	Item item{};
	item.name = "Plated Steelcaps";
	item.cost = 1100;
	item.movespeed = 45.0f;
	item.tenacity = 0.0f;
	item.armour = 20.0f;
	return item;
}

//LegendaryItems
constexpr Item makeInfinityEdge() {
	Item item{};
	item.name = "Infinity Edge";
	item.cost = 3500;
	item.attackDamage = 75.0f;
	item.critChance = 0.25f;
	item.critDamage = 0.3f;
	item.isUnique = true;
	item.isLegendary = true;
	return item;
}

constexpr Item makeBloodThirster() {
	Item item{};
	item.name = "Blood Thirster";
	item.cost = 3400;
	item.attackDamage = 80.0f;
	item.lifesteal = 0.15f;
	item.isUnique = true;
	item.isLegendary = true;
	return item;
}

constexpr Item makeEndlessHunger() {
	Item item{};
	item.name = "Endless Hunger";
	item.cost = 3100;

	item.attackDamage = 65.0f;
	item.omnivamp = 0.05f;
	item.tenacity = 0.2f;

	item.isUnique = true;
	item.isLegendary = true;
	return item;
}

constexpr Item makeBastionBreaker() {
	Item item{};
	item.name = "Bastion Breaker";
	item.cost = 3200;

	item.attackDamage = 55.0f;
	item.flatPen = 22.f;
	item.abilityHaste = 15.f;

	item.isUnique = true;
	item.isLegendary = true;
	return item;
}

constexpr Item makeLordDominiksRegards() {
	Item item{};
	item.name = "Lord Dominik's Regards";
	item.cost = 3300;

	item.attackDamage = 35.0f;
	item.percentPen = 0.35f;
	item.critChance = 0.25f;

	//item.damageAmplification = 1.15f;

	item.isUnique = true;
	item.itemGroup = "Fatality";
	item.isLegendary = true;
	return item;
}

constexpr Item makeHubrisWithKill() {
	Item item{};
	item.name = "HubrisWithKill";
	item.cost = 3000;

	item.attackDamage = 77.0f;
	item.flatPen = 18.0f;
	item.abilityHaste = 10.0f;


	item.itemGroup = "Hubris";
	item.isUnique = true;
	item.isLegendary = true;
	return item;
}

constexpr Item makeImmortalSheildbow() {
	Item item{};
	item.name = "Immortal Sheildbow";
	item.cost = 3000;

	item.attackDamage = 55.0f;
	item.critChance = 0.25f;
	item.isUnique = true;

	item.isLegendary = true;
	return item;
}

constexpr Item makeStormrazer() {
	Item item{};
	item.name = "Stormrazer";
	item.cost = 3000;
	item.attackDamage = 50.0f;
	item.critChance = 0.25f;
	item.isUnique = true;
	item.isLegendary = true;
	return item;
}

constexpr Item makeHubris() {
	Item item{};
	item.name = "Hubris";
	item.cost = 3000;

	item.attackDamage = 60.0f;
	item.flatPen = 18.0f;
	item.abilityHaste = 10.0f;

	item.isUnique = true;

	item.itemGroup = "Hubris";
	item.isLegendary = true;
	return item;
}

constexpr Item makeCollector() {
	Item item{};
	item.name = "Collector";
	item.cost = 3000;

	item.attackDamage = 50.0f;
	item.flatPen = 10.0f;
	item.critChance = 0.25f;
	item.damageAmplification = 1.f / 0.95f;

	item.isUnique = true;
	item.isLegendary = true;
	return item;
}

constexpr Item makeEssenceReaver() {
	Item item{};
	item.name = "Essence Reaver";
	item.cost = 3000;
	item.attackDamage = 50.0f;
	item.critChance = 0.25f;
	item.abilityHaste = 20.0f;
	item.isUnique = true;
	item.isLegendary = true;
	return item;
}

//EpicItem
constexpr Item makeSerratedDirk() {
	Item item{};
	item.name = "Serrated Dirk";
	item.cost = 1000;
	item.attackDamage = 20.0f;
	item.flatPen = 10.0f;
	item.isUnique = true;
	return item;
}

constexpr Item makeNoonquiver() {
	Item item{};
	item.name = "Noonquiver";
	item.cost = 1300;

	item.attackDamage = 15.0f;
	item.critChance = 0.2f;
	return item;
}
constexpr Item makeCaufieldsWarhammer() {
	Item item{};
	item.name = "Caufield's Warhammer";
	item.cost = 1050;

	item.attackDamage = 20.0f;
	item.abilityHaste = 10.0f;
	return item;
}

constexpr Item makeLastWhisper() {
	Item item{};
	item.name = "Last Whisper";
	item.cost = 1450;

	item.attackDamage = 20.0f;
	item.percentPen = 0.18f;

	item.isUnique = true;
	item.itemGroup = "Fatality";
	return item;
}

//BasicItem
constexpr Item makeBFSword() {
	Item item{};
	item.name = "BF Sword";
	item.cost = 1300;

	item.attackDamage = 40.0f;
	return item;
}

constexpr Item makePickaxe() {
	Item item{};
	item.name = "Pickaxe";
	item.cost = 875;

	item.attackDamage = 25.0f;
	return item;
}

constexpr Item makeLongSword() {
	Item item{};
	item.name = "Long Sword";
	item.cost = 350;

	item.attackDamage = 10.0f;
	return item;
}

constexpr Item makeCritCloak() {
	Item item{};
	item.name = "Crit Cloak";
	item.cost = 600;

	item.critChance = 0.15f;
	return item;
}

constexpr Item makeGlowingMote() {
	Item item{};
	item.name = "Glowing Mote";
	item.cost = 250;

	item.abilityHaste = 5;
	item.isUnique = true;//(it's not but there's no reason to have more than 1 of them in a build and it simplifies the code to just make it unique)
	return item;
}
constexpr Item makeDoransBlade() {
	Item item{};
	item.name = "Doran's Blade";
	item.cost = 0;

	item.attackDamage = 10.0f;
	item.health = 80.0f;
	item.omnivamp = 0.05f;

	item.isUnique = true;
	return item;
}

std::vector<Item> allItems = {
		makeInfinityEdge(),
		makeCollector(),
		makeLordDominiksRegards(),
		makeHubrisWithKill(),
		makeBloodThirster(),
		makeImmortalSheildbow(),

		makeEssenceReaver(),
		makeEndlessHunger(),
		makeBastionBreaker(),
		makeStormrazer(),
		makeHubris(),

		makeSerratedDirk(),
		makeNoonquiver(),
		makeLastWhisper(),
		makeCaufieldsWarhammer(),

		makeDoransBlade(), //Since you effectively start with dorans blade it's free
		makeBFSword(),
		makeLongSword(),
		makePickaxe(),
		makeCritCloak(),
		makeGlowingMote()
};