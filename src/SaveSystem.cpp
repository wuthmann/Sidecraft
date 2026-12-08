#include "headers/SaveSystem.h"
#include "headers/MiniBoss.h"
#include "headers/Slime.h"
#include "headers/Zombie.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <vector>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace SaveSystem {

    namespace {
        //save under save/world.json, only one save file for now
        constexpr const char* SAVE_DIRECTORY = "save";
        constexpr const char* SAVE_FILE = "save/world.json";
    }

	//create a mob based on the type, used for loading
	std::unique_ptr<Mob> CreateMob(MobID type) {
		switch (type) {
		case MobID::Slime:
			return std::make_unique<Slime>();
		case MobID::Zombie:
			return std::make_unique<Zombie>();
		case MobID::MiniBoss:
			return std::make_unique<MiniBoss>();
		//chickens and bunnies do not have a class, may have to change this
		case MobID::Chicken:
		case MobID::Bunny:
		default:
			return std::make_unique<Mob>();
		}
	}

	//wrote this before adding nlohmann library, can be cleaned up using that later on
    bool Save(const World& world, const Player& player, const Health& health, const std::vector<std::unique_ptr<Mob>>& mobs) {
		//create the directory (does nothing if it already exists)
        std::filesystem::create_directories(SAVE_DIRECTORY);


        std::ofstream saveFile(SAVE_FILE, std::ios::trunc);

		//ensure the file is open
        if (!saveFile.is_open()) {
            return false;
        }

        //get the players position
        const Rectangle playerRect = player.GetRect();

		//write data
        //write bools as true/false for readability
        saveFile << std::boolalpha;

        //write world object
        saveFile << "{\n";
        saveFile << "  \"world\": {\n";

        //world width and height
        saveFile << "    \"width\": " << WORLD_WIDTH << ",\n";
        saveFile << "    \"height\": " << WORLD_HEIGHT << ",\n";
        //get tiles and write them as 2d array
        saveFile << "    \"tiles\": [\n";
        for (int y = 0; y < WORLD_HEIGHT; y++) {
            saveFile << "      [";
            for (int x = 0; x < WORLD_WIDTH; x++) {
                saveFile << static_cast<int>(world.GetTile(x, y));
                if (x < WORLD_WIDTH - 1) {
                    saveFile << ", ";
                }
            }
            saveFile << "]";
            if (y < WORLD_HEIGHT - 1) {
                saveFile << ",";
            }
            saveFile << "\n";
        }
        saveFile << "    ]\n";
        saveFile << "  },\n";

		//write player object
        saveFile << "  \"player\": {\n";
        saveFile << std::fixed << std::setprecision(2);
        //cureent position x,y
        saveFile << "    \"position\": {\n";
        saveFile << "      \"x\": " << playerRect.x << ",\n";
        saveFile << "      \"y\": " << playerRect.y << "\n";
        saveFile << "    },\n";
		//selected inventory slot
        saveFile << "    \"selectedInventoryIndex\": " << player.currentInventoryIndex << ",\n";
		//write player health
		saveFile << "    \"health\": {\n";
		saveFile << "      \"current\": " << health.GetCurrentHealth() << ",\n";
		saveFile << "      \"max\": " << health.GetMaxHealth() << "\n";
		saveFile << "    },\n";

        //write inventory
        saveFile << "    \"inventory\": [\n";
        //inventory size
        const int inventorySize = player.inv.GetSlotCount();
        //items and quantities
        for (int i = 0; i < inventorySize; i++) {
            saveFile << "      {\n";
            saveFile << "        \"itemId\": " << player.inv.ItemAtIndex(i) << ",\n";
            saveFile << "        \"quantity\": " << player.inv.QuantityAtIndex(i) << "\n";
            saveFile << "      }";
            if (i < inventorySize - 1) {
                saveFile << ",";
            }
            saveFile << "\n";
        }
        saveFile << "    ]\n";
        saveFile << "  },\n";

		//write mobs
		saveFile << "  \"mobs\": [\n";
		for (std::size_t i = 0; i < mobs.size(); ++i) {
			const Mob& mob = *mobs[i];
			const Vector2 position = mob.GetPosition();
			saveFile << "    {\n";
			saveFile << "      \"type\": " << static_cast<int>(mob.GetType()) << ",\n";
			saveFile << "      \"position\": {\n";
			saveFile << "        \"x\": " << position.x << ",\n";
			saveFile << "        \"y\": " << position.y << "\n";
			saveFile << "      },\n";
			saveFile << "      \"health\": " << mob.GetHealth() << "\n";
			saveFile << "    }";
			if (i + 1 < mobs.size()) {
				saveFile << ",";
			}
			saveFile << "\n";
		}
		saveFile << "  ]\n";
        saveFile << "}\n";

        //check there werre no errors
        return saveFile.good();
    }

	//bugfix for player spawning inside tiles
	void MovePlayerOutOfTiles(World& world, Player& player) {
		Rectangle playerRect = player.GetRect();

		//if no collision, exit without moving
		if (!world.CollidesWith(playerRect)) {
			return;
		}

		//move up one tile, check collision, repeat until no collision
		for (int i = 0; i < WORLD_HEIGHT; i++) {
			playerRect.y -= static_cast<float>(TILE_SIZE);
			player.SetPosition({ playerRect.x,playerRect.y });
			if (!world.CollidesWith(player.GetRect())) {
				return;
			}
		}

		//if position doesnt work place player on surface
		int spawnX = WORLD_WIDTH / 2;
		int spawnY = world.FindSurfaceY(spawnX);
		player.SetPosition(Vector2(spawnX * TILE_SIZE, spawnY * TILE_SIZE - 64)); //spawn player 
	}

	bool Load(World& world, Player& player, Health& health, std::vector<std::unique_ptr<Mob>>& mobs) {
		//open the save file
		std::ifstream saveFile(SAVE_FILE);
		if (!saveFile.is_open()) {
			return false;
		}

		try {
			json saveData;
			saveFile >> saveData;

			//validate data first, throw exception if invalid
			//get world width and height, chekc they match
			const json& savedWorld = saveData.at("world");
			const int savedWidth = savedWorld.at("width").get<int>();
			const int savedHeight = savedWorld.at("height").get<int>();
			if (savedWidth != WORLD_WIDTH || savedHeight != WORLD_HEIGHT) {
				return false;
			}

			//get tiles
			const json& savedTiles = savedWorld.at("tiles");
			//check the rows of 2d array matches world height
			if (savedTiles.size() != WORLD_HEIGHT) {
				return false;
			}

			//write tiles to a 1d vector (same as world generation, should probably be changed, 2d vector is easier to work with)
			std::vector<int> tiles;
			tiles.reserve(WORLD_TOTAL_BLOCKS);

			for (int y = 0; y < WORLD_HEIGHT; y++) {
				const json& row = savedTiles.at(y);
				
				//check the columns of 2d array matches world width
				if (row.size() != WORLD_WIDTH) {
					return false;
				}

				for (int x = 0; x < WORLD_WIDTH; x++) {
					const int tile = row.at(x).get<int>();
					//check it is valid block ID
					if (tile < 0 || tile >= static_cast<int>(BlockID::BLOCK_COUNT)) {
						return false;
					}

					tiles.push_back(tile);
				}
			}

			//get player data
			const json& savedPlayer = saveData.at("player");
			const json& savedPosition = savedPlayer.at("position");
			const float playerX = savedPosition.at("x").get<float>();
			const float playerY = savedPosition.at("y").get<float>();
			const int selectedInventoryIndex = savedPlayer.at("selectedInventoryIndex").get<int>();
			const int currentHealth = savedPlayer.at("health").at("current").get<int>();

			//check selected inventory slot is in range
			if (selectedInventoryIndex < 0 || selectedInventoryIndex >= player.inv.GetSlotCount()) {
				return false;
			}

			//check health is in range
			if (currentHealth < 0 || currentHealth > health.GetMaxHealth()) {
				return false;
			}

			//check inventory is right size
			const json& savedInventory = savedPlayer.at("inventory");
			if (savedInventory.size() != player.inv.GetSlotCount()) {
				return false;
			}

			//get inventory data
			std::vector<InventorySlot> inventory;
			inventory.reserve(player.inv.GetSlotCount());
			for (const json& savedSlot : savedInventory) {
				InventorySlot slot;
				slot.itemId = savedSlot.at("itemId").get<int>();
				slot.quantity = savedSlot.at("quantity").get<int>();

				//check item id and quantity are correct
				if (slot.itemId < -1 || slot.quantity < 0) {
					return false;
				}

				inventory.push_back(slot);
			}

			//apply loaded world data
			//must be done before player data to check tile collisions
			for (int y = 0; y < WORLD_HEIGHT; y++) {
				for (int x = 0; x < WORLD_WIDTH; x++) {
					const int tile = tiles[y * WORLD_WIDTH + x];
					world.SetTile(x, y, static_cast<BlockID>(tile));
				}
			}

			//apply loaded player data
			player.SetPosition({ playerX, playerY });
			player.currentInventoryIndex = selectedInventoryIndex;
			health.SetHealth(currentHealth);
			//move player out of tiles if in one
			MovePlayerOutOfTiles(world, player);

			
			//clear inventory before adding saved ones to be safe
			player.inv.Clear();

			//apply loaded inventory data
			for (int i = 0; i < static_cast<int>(inventory.size()); i++) {
				const InventorySlot& slot = inventory[i];
				if (slot.itemId >= 0 && slot.quantity > 0) {
					//check items are added correctly
					if (!player.inv.AddItem(slot.itemId, slot.quantity, i)) {
						return false;
					}
				}
			}

			//load mobs (clear first to avoid duplicates)
			mobs.clear();
			const json& savedMobs = saveData.at("mobs");
			//iterate through saved mobs
			for (const json& savedMob : savedMobs) {
				//get type, check validity
				const int typeValue = savedMob.at("type").get<int>();
				if (typeValue < 0 || typeValue >= static_cast<int>(MobID::MOB_COUNT)) {
					return false;
				}
				const MobID type = static_cast<MobID>(typeValue);
				//get position
				const json& savedMobPosition = savedMob.at("position");
				const Vector2 position{
					savedMobPosition.at("x").get<float>(),
					savedMobPosition.at("y").get<float>()
				};
				//check position is within world bounds
				if (position.x < 0 || position.x >= WORLD_WIDTH * TILE_SIZE || position.y < 0 || position.y >= WORLD_HEIGHT * TILE_SIZE) {
					return false;
				}
				//get health, check validity
				const int healthValue = savedMob.at("health").get<int>();
				if (healthValue < 0 || healthValue > Mobs[typeValue].maxHealth) {
					return false;
				}
				//create, initialize, and add mob to the vector
				std::unique_ptr<Mob> mob = CreateMob(type);
				mob->Initialize(type, { position.x, position.y + Mobs[typeValue].height });
				mob->SetPosition(position);
				mob->SetHealth(healthValue);
				mobs.push_back(std::move(mob));
			}
			return true;
		}

		//catch any exceptions, print error, return false
		catch (const json::exception&) {
			std::cerr << "Loading save error" << std::endl;
			return false;
		}
	}
}