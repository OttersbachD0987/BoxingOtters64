#include <BoxingOtters64Library/GameAPI.h>


namespace BoxingOtters64Library {
    GameAPI::GameAPI(void) {
        this->games = std::unordered_map<std::string, Game>();
        this->gamesDirectory = std::filesystem::current_path().append("Games");
    }

    void GameAPI::LoadGames(void) {
        for (std::filesystem::directory_entry const& dirEntry : std::filesystem::directory_iterator(gamesDirectory)) {
            if (dirEntry.is_regular_file() && dirEntry.path().extension().string() == GAME_FILE_EXTENSION) {
                //std::println("{} {} {}", dirEntry.path().stem().string(), dirEntry.path().extension().string(), dirEntry.path().string());
                games.emplace(std::piecewise_construct, std::forward_as_tuple(dirEntry.path().stem().string()), std::forward_as_tuple(dirEntry.path().stem().string(), dirEntry.path().wstring()));
            }
        }
    }
    
    void GameAPI::DoGameLoading(void) {
        games.at(game).Load(this);
    }

    void GameAPI::DoGameInitialization(void) {
        games.at(game).Initialize(this);
    }

    void GameAPI::DoGameTick(void) {
        games.at(game).Tick(this);
    }

    void GameAPI::DoGameUninitialization(void) {
        games.at(game).Uninitialize(this);
    }

    void GameAPI::DoGameUnloading(void) {
        games.at(game).Unload(this);
    }

    void GameAPI::Destroy(void) {
        games.clear();
    }
}