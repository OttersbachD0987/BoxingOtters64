#pragma once
#ifndef ASSET_H
#define ASSET_H
#include <SDL3/SDL.h>
#include <string>

namespace BoxingOtters64Library::Assets {
    /// @brief The asset base class.
    class Asset {
    public:
        /// @brief The id of the asset.
        std::string id;
        /// @brief The name of the asset.
        std::string name;

        /// @brief 
        virtual void Unload() = 0;
    };
}
#endif