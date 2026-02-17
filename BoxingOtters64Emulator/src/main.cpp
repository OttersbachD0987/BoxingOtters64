#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_audio.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <iostream>
#include <BoxingOtters64Library/GameAPI.h>
#include <BoxingOtters64Emulator/Constants.h>
#include <print>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

int main(int charc, char **argv) {
    uint64_t setSeed = static_cast<uint64_t>(time(0));
    srand(setSeed);
    std::println("Seed: {}", setSeed);

    SDL_SetAppMetadata("Boxing Otters 64 Emulator", "0.1.0.0", "com.darthsae.boxingotters64");
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_CREATOR_STRING, "Darthsae");
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_TYPE_STRING, "game");
    SDL_SetAppMetadataProperty(SDL_PROP_APP_METADATA_URL_STRING, "https://github.com/OttersbachD0987/BoxingOtters64");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        std::cout << "Error: " << SDL_GetError() << std::endl;
    }

    if (!TTF_Init()) {
        std::cout << "Error: " << SDL_GetError() << std::endl;
    }

    BoxingOtters64Library::GameAPI gameAPI = BoxingOtters64Library::GameAPI();

    if (!SDL_CreateWindowAndRenderer(BoxingOtters64Emulator::APPLICATION_TITLE, BoxingOtters64Emulator::WINDOW_WIDTH, BoxingOtters64Emulator::WINDOW_HEIGHT, SDL_WINDOW_VULKAN, &gameAPI.window, &gameAPI.renderer)) {
        std::cout << "Error: " << SDL_GetError() << std::endl;
    }

    gameAPI.audioDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
    
    std::println("Pre Assets");
    gameAPI.assets = BoxingOtters64Library::Assets::Assets();

    #pragma region Loading Mods and Assets
    std::println("Pre Games");
    std::println("Games {}", std::filesystem::current_path().append("Games").string());
    gameAPI.LoadGames();

    std::println("Pre Images");
    for (std::filesystem::directory_entry const& dir_entry : std::filesystem::recursive_directory_iterator(std::filesystem::current_path().append("Assets"))) {
        if (dir_entry.path().has_extension()) {
            if (dir_entry.path().extension().string() == ".png") {
                gameAPI.assets.AddTexture(gameAPI.renderer, dir_entry.path().string(), dir_entry.path().stem().string());
            } else if (dir_entry.path().extension().string() == ".ttf") {
                gameAPI.assets.AddFont(dir_entry.path().string(), std::format("{}-{}", dir_entry.path().stem().string(), 12), 12);
                gameAPI.assets.AddFont(dir_entry.path().string(), std::format("{}-{}", dir_entry.path().stem().string(), 16), 16);
                gameAPI.assets.AddFont(dir_entry.path().string(), std::format("{}-{}", dir_entry.path().stem().string(), 18), 18);
                gameAPI.assets.AddFont(dir_entry.path().string(), std::format("{}-{}", dir_entry.path().stem().string(), 20), 20);
                gameAPI.assets.AddFont(dir_entry.path().string(), std::format("{}-{}", dir_entry.path().stem().string(), 24), 24);
                gameAPI.assets.AddFont(dir_entry.path().string(), std::format("{}-{}", dir_entry.path().stem().string(), 30), 30);
                gameAPI.assets.AddFont(dir_entry.path().string(), std::format("{}-{}", dir_entry.path().stem().string(), 36), 36);
            } else if (dir_entry.path().extension().string() == ".wav") {
                gameAPI.assets.AddSound(gameAPI.audioDevice, dir_entry.path().string(), dir_entry.path().stem().string());
            }
        }
    }
    #pragma endregion

    
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(1.0);

    ImGui_ImplSDL3_InitForSDLRenderer(gameAPI.window, gameAPI.renderer);
    ImGui_ImplSDLRenderer3_Init(gameAPI.renderer);

    SDL_FPoint point = {0, 0};
    uint64_t deltaTime;
    SDL_Event event;
    uint64_t lastTime = SDL_GetTicks();
    bool running = true;
    while (running) {
        deltaTime = SDL_GetTicks() - lastTime;
        lastTime = SDL_GetTicks();
        while (SDL_PollEvent(&event)) {
            ImGui_ImplSDL3_ProcessEvent(&event);
            SDL_GetMouseState(&point.x, &point.y);
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    switch (event.key.key) {
                        case SDLK_ESCAPE:
                            std::println("");
                            break;
                    }
                    break;
            }
        }
        
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        if (ImGui::Begin("Bonk", (bool*)0, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar)) {
            ImGui::Button("Le Button", {100, 100});
            ImGui::End();
        }

        ImGui::Render();
        SDL_SetRenderDrawColor(gameAPI.renderer, 5, 5, 25, SDL_ALPHA_OPAQUE);
        SDL_SetRenderDrawBlendMode(gameAPI.renderer, SDL_BLENDMODE_BLEND);
        SDL_RenderClear(gameAPI.renderer);


        /*
        #pragma region Load Game
        std::println("Pre Game Load");
        gameAPI.DoGameLoading();

        std::println("Pre Game Initialize");
        gameAPI.DoGameInitialization();

        std::cout << "All thyne armies. Or whatever.\n";
        while (gameAPI.running) {
            gameAPI.DoGameTick();
        }

        std::println("Pre Game Uninitialize");
        gameAPI.DoGameUninitialization();

        std::println("Pre Game Unload");
        gameAPI.DoGameUnloading();
        #pragma endregion
        */
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), gameAPI.renderer);
        SDL_RenderPresent(gameAPI.renderer);
        SDL_Delay(8);
    }

    gameAPI.Destroy();

    SDL_CloseAudioDevice(gameAPI.audioDevice);
    SDL_DestroyRenderer(gameAPI.renderer);
    SDL_DestroyWindow(gameAPI.window);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
