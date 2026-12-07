SIDECRAFT

A 2D sandbox game focused on simplicity to reach an audience that is intimidated by established sandbox games.

Aether Albert
Colin Wuthmann
Ethan Maiolo
Miguel Domingues

Game Concept
Our game is going to be a 2D sandbox side-scroller with a procedurally generated block based environment that the player can modify and explore to gather new materials.

Target Audience
We hope to capture a younger and more casual fanbase that is intimidated by the complexity of established crafting games but still wants to engage with a creative sandbox.

Platform
The game will be released for PC and published as a public repository on GitHub & Itch.io

Gameplay Objectives
The player will explore the world, battling enemies and gathering different resources, to be able to create a base and equipment, to enable further exploration of the world.

Progression
The player starts off with no items in their inventory and progresses by exploring the world, gathering resources, and crafting. As the player obtains more blocks, they’ll be able to build more interesting things and defeat enemies. We want the player to set their own goals and do not offer a designated “End Game”, however spawning and defeating the mini-boss provides the player with a longer term goal.

Mechanics
Movement: The player can walk left and right, and can jump.

Destruction: The player can destroy blocks near them, after a block is destroyed the player receives a copy of that block in their inventory.

Building: The player can place blocks from their inventory into any spaces that do not currently have a block in it.

Save/Load: The player can save their progress. Current inventory and world data will be written to a comma separated JSON file. Players can choose to start a new game or load an existing save.

Inventory: Destroyed resources will be added to the next free slot in the players inventory. Players can open their inventory and add items to a hotbar to be selected for use. Players can also remove items from their inventory.

Hotbar: Items added to the hotbar can be selected with 1-8 to be utilized.

Health: Players have a fixed amount of health. Being hit by enemies or falling a significant amount causes players to lose health.

Healing: Eat an item and heal a preset amount according to said item.

Death: Health reaches zero, you die.

Respawning: When the player dies they respawn at the world origin unless otherwise specified.

Attack: Players can perform a basic attack, swinging a weapon in the direction they are facing and dealing damage to any enemies in range.

Procedural World: World will have a fixed length and width (256 tiles high, 1024 tiles wide). Trees, blocks, and caves will all be placed using public Noise Libraries ( https://github.com/Auburn/FastNoiseLite )

Crafting: The player will be able to craft equipment using items from their inventory. To keep with the goal of simplicity this will be a menu the player can bring up that shows all available recipes and the type and quantity of items required to complete the recipe. Upon clicking “Craft” on a recipe the required inputs will be removed from the player's inventory and the crafted item will be added to the first available inventory slot.

Resources
Blocks: Destroyed blocks appear in the player's inventory as a block and can be placed in the world by the player to build structures or navigate difficult terrain. They are also used to craft equipment.

Ore: Ore spawns underground surrounded by stone. Destroyed ore blocks appear in the inventory as ore, and cannot be placed as a block by the player. These are used to craft equipment.

Equipment

Pickaxe: The player can craft a pickaxe using 5 wood. This allows the player to mine stone and ore. When players are hitting stone or ore blocks a check will be made and will not damage the block unless a pickaxe is currently equipped.

Armour: The player can craft armour using 4 iron ore. When crafted this will automatically be equipped to the player, increasing their base health amount and changing their character model.

Sword: The player can craft a sword using 2 ore and 1 wood. The sword increases the damage dealt by the player when attacking NPCs.

Entities

Zombie: A basic enemy that chases the player and attacks when within range. Spawns underground in the caves.

Armored Zombie: A higher health version of the basic Zombie. Small chance to drop armour on defeat.

Chicken: A basic mob that spawns on the ground and does not attack the player. Drops food.

Mini-Boss: A TBD enemy that marks a significant long term challenge for the player. Can be summoned by crafting an item that requires large amounts of rare materials.


Setting
The game will take place both above and below ground. Above ground will be sunny and covered with grass, a typical meadow biome. Below ground will be populated by a series of caves and ore veins. The player character will be unnamed and ambiguous to allow the player to project whatever image they prefer. There will be no explicit story elements as the player should develop their own goals and story from emergent gameplay.

Assets
The environment will be populated by a series of block based pixel art tiles inspired by Minecraft. The player character and enemies will also be pixel art. Our inspiration for this choice was Terraria, seen below.

UI
HUD: The game will show the players 8 item hotbar across the bottom of the screen and the players health at the top of the screen.

Pause Menu: The pause menu will stop all actions in the game and give the player the choice to save their game or exit the game.

Startup Screen: Upon launching the player will be shown a menu giving them the choice to start a new game (replacing any existing saves), load a saved game, or exit the application.

Audio
On the main menu screen there will be a basic slider to set audio volume. The main menu will feature upbeat but minimalist instrumental music. We will not have background music in the game as we feel many players of sandbox games create their own journey, including playing their own music in the background. There will be audio queues for hitting blocks and enemies, and NPCs will make ambient noise to alert the player to their presence.

Team Roles and Responsibilities
Aether: Enemies, Interactables, Health system (for players and enemies)

Colin: Inventory and progression tracking, save/load file system, scene and manager system

Ethan: Collisions, player movement, and UI

Miguel: World generation, camera, and tile art