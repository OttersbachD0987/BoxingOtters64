#pragma once
#ifndef FONT_ASSET_H
#define FONT_ASSET_H
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <BoxingOtters64Library/Assets/Asset.h>
#include <cstdint>

namespace BoxingOtters64Library::Assets {
    /// @brief 
    class FontAsset: public Asset {
    public:
        /// @brief 
        /// @param  
        /// @param  
        /// @param  
        FontAsset(std::string, std::string, float);

        /// @brief 
        TTF_Font* font;
        /// @brief 
        float ptsize;

        /// @brief 
        /// @param  
        void Load(std::string);
        /// @brief 
        void Unload() override;
    };
}
#endif