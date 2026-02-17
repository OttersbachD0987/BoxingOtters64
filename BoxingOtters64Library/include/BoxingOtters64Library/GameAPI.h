#pragma once
#ifndef BOXING_OTTERS_64_LIBRARY__GAME_API_H
#define BOXING_OTTERS_64_LIBRARY__GAME_API_H
#include <string>
#include <string_view>
#include <unordered_map>
#include <filesystem>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_audio.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>

namespace BoxingOtters64Library {
    class GameAPI;
}

#include <BoxingOtters64Library/GameLibrary.h>
#include <BoxingOtters64Library/Game.h>
#include <BoxingOtters64Library/Assets/Assets.h>

namespace BoxingOtters64Library {
    class GameAPI {
    public:
        GameAPI(void);

        std::unordered_map<std::string, Game> games;
        std::filesystem::path gamesDirectory;

        std::string game;
        bool running;
        
        SDL_Window* window;
        SDL_Renderer* renderer;
        SDL_AudioDeviceID audioDevice;
        BoxingOtters64Library::Assets::Assets assets;

        void LoadGames(void);
        void DoGameLoading(void);
        void DoGameInitialization(void);
        void DoGameTick(void);
        void DoGameUninitialization(void);
        void DoGameUnloading(void);
        
        void Destroy(void);
    };
}
#endif
