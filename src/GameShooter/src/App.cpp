//
// Created by YangKai.Lin on 2026/10/29.
//

#include "App.h"
#include "SDL2/SDL.h"
#include "SDL_image.h"
#include "SDL_mixer.h"
#include "SDL_ttf.h"
#include <iostream>

namespace GameShooter {
    void App::run() {
        if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
            std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
            return;
        }
        SDL_Window *window = SDL_CreateWindow("Shooter", 100, 100, 800, 600, SDL_WINDOW_SHOWN);
        SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

        if (IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) != (IMG_INIT_PNG | IMG_INIT_JPG)) {
            std::cerr << "IMG_Init Error: " << IMG_GetError() << std::endl;
            return;
        }

        SDL_Texture *texture = IMG_LoadTexture(renderer, "src/GameShooter/assets/image/bg.png");

        if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
            std::cerr << "Mix_OpenAudio Error: " << Mix_GetError() << std::endl;
            return;
        }

        Mix_Music *music = Mix_LoadMUS("src/GameShooter/assets/music/03_Racing_Through_Asteroids_Loop.ogg");
        Mix_PlayMusic(music, -1);

        if (TTF_Init() != 0) {
            std::cerr << "TTF_Init Error: " << TTF_GetError() << std::endl;
            return;
        }
        TTF_Font *font = TTF_OpenFont("src/GameShooter/assets/font/VonwaonBitmap-16px.ttf", 24);
        SDL_Color color = {255, 255, 255, 255};
        SDL_Surface *surface = TTF_RenderUTF8_Solid(font, "Hello, SDL! 中文也可以", color);
        SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, surface);


        while (true) {
            SDL_Event event;
            if (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT) {
                    break;
                }
            }
            SDL_RenderClear(renderer);
            SDL_Rect rect = {100, 100, 200, 200};
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            SDL_RenderFillRect(renderer, &rect);

            SDL_Rect dstrect = {200, 200, 200, 200};
            SDL_RenderCopy(renderer, texture, nullptr, &dstrect);

            SDL_Rect textRect = {300, 300, surface->w, surface->h};
            SDL_RenderCopy(renderer, textTexture, nullptr, &textRect);
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderPresent(renderer);
        }

        SDL_DestroyTexture(texture);
        IMG_Quit();

        Mix_FreeMusic(music);
        Mix_CloseAudio();
        Mix_Quit();

        SDL_FreeSurface(surface);
        SDL_DestroyTexture(textTexture);
        TTF_CloseFont(font);
        TTF_Quit();

        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
}
