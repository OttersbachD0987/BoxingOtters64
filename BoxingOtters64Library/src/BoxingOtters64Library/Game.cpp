#include <BoxingOtters64Library/Game.h>

std::string StringFromWString(std::wstring a_wstring) {
    size_t len = wcstombs(nullptr, a_wstring.c_str(), 0) + 1;
    char* buffer = new char[len];
    wcstombs(buffer, a_wstring.c_str(), len);
    std::string str(buffer);
    delete[] buffer;
    return str;
}

namespace BoxingOtters64Library {
    Game::Game(std::string a_gameName, std::wstring a_path) {
        this->name = a_gameName;
        this->library = GameLoadLibrary(a_path);
        this->gameLoadFnptr = (GameLoadFnptr)GameLoadFunction(library, "GameLoad");
        this->gameInitializeFnptr = (GameInitializeFnptr)GameLoadFunction(library, "GameInitialize");
        this->gameTickFnptr = (GameTickFnptr)GameLoadFunction(library, "GameTick");
        this->gameUninitializeFnptr = (GameUninitializeFnptr)GameLoadFunction(library, "GameUninitialize");
        this->gameUnloadFnptr = (GameUnloadFnptr)GameLoadFunction(library, "GameUnload");
    }

    void Game::Load(GameAPI* const a_gameAPI) {
        if (gameLoadFnptr != NULL) {
            gameLoadFnptr(a_gameAPI);
        }
    }

    void Game::Initialize(GameAPI* const a_gameAPI) {
        if (gameInitializeFnptr != NULL) {
            gameInitializeFnptr(a_gameAPI);
        }
    }

    void Game::Tick(GameAPI* const a_gameAPI) {
        if (gameTickFnptr != NULL) {
            gameTickFnptr(a_gameAPI);
        }
    }

    void Game::Uninitialize(GameAPI* const a_gameAPI) {
        if (gameUninitializeFnptr != NULL) {
            gameUninitializeFnptr(a_gameAPI);
        }   
    }

    void Game::Unload(GameAPI* const a_gameAPI) {
        if (gameUnloadFnptr != NULL) {
            gameUnloadFnptr(a_gameAPI);
        }
    }

    Game::~Game(void) {
        GameCloseLibrary(library);
    }
}