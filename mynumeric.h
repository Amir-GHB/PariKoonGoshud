//
// Created by Twisty058 on 8/9/2025.
//

#ifndef PROJECT3_MYNUMERIC_H
#define PROJECT3_MYNUMERIC_H


#include <SDL.h>
#include <SDL_main.h>
#include <SDL_ttf.h>
#include<ctime>
#include <cstdlib>
#include <sstream>
#include "mynumeric.h"
class NumericInput {
private:
    bool typing = false;
    std::string inputStr;
    SDL_Rect boxRect;
    TTF_Font* font;
    SDL_Color color = {0,0,0,255};
    bool inputFinished = false;
    int value = 24;

public:
    NumericInput(SDL_Rect rect, TTF_Font* f) : boxRect(rect), font(f) {}

    void startTyping() {
        typing =true;
        inputStr.clear();
        inputFinished = false;
    }

    bool isTyping() const { return typing; }
    bool finished() const { return inputFinished; }
    int getValue() const { return value; }

    void handleEvent(const SDL_Event& event) {
        if (!typing) return;

        if (event.type == SDL_TEXTINPUT) {
            if (isdigit(event.text.text[0]))
                inputStr += event.text.text;
        } else if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_BACKSPACE && !inputStr.empty())
                inputStr.pop_back();
            else if (event.key.keysym.sym == SDLK_RETURN) {
                if (!inputStr.empty()) {
                    int a
                    =stoi(inputStr);
                    if(a>2&&a<80){
                        value=a;
                    }
                    else
                        value=24;
                    inputFinished = true;
                }
                typing = false;
            }
        }
    }

    void render(SDL_Renderer* renderer) {
        // Draw the box
        SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
        SDL_RenderFillRect(renderer, &boxRect);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderDrawRect(renderer, &boxRect);

        // Draw the text input
        if (!inputStr.empty()) {
            SDL_Surface* surf = TTF_RenderText_Solid(font, inputStr.c_str(), color);
            SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
            SDL_Rect dst = {boxRect.x + 5, boxRect.y + (boxRect.h - surf->h) / 2, surf->w, surf->h};
            SDL_RenderCopy(renderer, tex, NULL, &dst);
            SDL_FreeSurface(surf);
            SDL_DestroyTexture(tex);
        }
    }
};
#endif //PROJECT3_MYNUMERIC_H