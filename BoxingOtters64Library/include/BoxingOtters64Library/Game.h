#pragma once
#ifndef BOXING_OTTERS_64_LIBRARY__GAME_H
#define BOXING_OTTERS_64_LIBRARY__GAME_H
#include <string>
#include <vector>
#include <cstdlib>
#include <cstdint>

std::string StringFromWString(std::wstring a_wstring);

namespace BoxingOtters64Library {
    class Game;
}

#include <BoxingOtters64Library/GameAPI.h>

namespace BoxingOtters64Library {
    typedef void (GameCallPrefix *GameLoadFnptr)(GameAPI* const);
    typedef void (GameCallPrefix *GameInitializeFnptr)(GameAPI* const);
    typedef void (GameCallPrefix *GameTickFnptr)(GameAPI* const);
    typedef void (GameCallPrefix *GameUninitializeFnptr)(GameAPI* const);
    typedef void (GameCallPrefix *GameUnloadFnptr)(GameAPI* const);

    class Game {
    public:
        Game(std::string a_modName, std::wstring a_path);

        std::string name;
        GameLibraryHandle library;

        GameLoadFnptr gameLoadFnptr = nullptr;
        GameInitializeFnptr gameInitializeFnptr = nullptr;
        GameTickFnptr gameTickFnptr = nullptr;
        GameUninitializeFnptr gameUninitializeFnptr = nullptr;
        GameUnloadFnptr gameUnloadFnptr = nullptr;

        void Load(GameAPI* const a_gameAPI);
        void Initialize(GameAPI* const a_gameAPI);
        void Tick(GameAPI* const a_gameAPI);
        void Uninitialize(GameAPI* const a_gameAPI);
        void Unload(GameAPI* const a_gameAPI);

        ~Game(void);
    };
}
#endif