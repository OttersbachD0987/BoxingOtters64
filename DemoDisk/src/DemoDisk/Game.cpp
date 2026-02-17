#include <BoxingOtters64Library/GameAPI.h>
#include <print>

extern "C" void GAME_API GameLoad(BoxingOtters64Library::GameAPI* const a_gameAPI) {
    std::println("Game loaded.");
}

extern "C" void GAME_API GameInitialize(BoxingOtters64Library::GameAPI* const a_gameAPI) {
    std::println("Game initialize.");
}

extern "C" void GAME_API GameTick(BoxingOtters64Library::GameAPI* const a_gameAPI) {
    std::println("Game uninitialize.");
}

extern "C" void GAME_API GameUninitialize(BoxingOtters64Library::GameAPI* const a_gameAPI) {
    std::println("Game uninitialize.");
}

extern "C" void GAME_API GameUnload(BoxingOtters64Library::GameAPI* const a_gameAPI) {
    std::println("Game unloaded.");
}
