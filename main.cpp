#include "UI.h"
#include "Slide.h"
#include <SDL.h>
#include <SDL_main.h>
#include <SDL_ttf.h>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include "mynumeric.h"
#include "Shapes.h"
#include "tinyfiledialogs.h"
#include <iostream>

std::string openImageFileDialog() {
    const char* filterPatterns[3] = { "*.png", "*.jpg", "*.bmp" };
    const char* filePath = tinyfd_openFileDialog(
            "Select an image",
            "",
            3,
            filterPatterns,
            "Image files",
            0
    );

    if (filePath) return std::string(filePath);
    return "";
}

void drawButton(SDL_Renderer* renderer, SDL_Rect rect, const char* text, TTF_Font* font,
                int r=128, int g=128, int b=255, int a=255) {
    if (!renderer || !font) return;
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_RenderFillRect(renderer, &rect);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderDrawRect(renderer, &rect);

    SDL_Color textColor = {255, 255, 255, 255};
    SDL_Surface* surf = TTF_RenderText_Blended(font, text, textColor);
    if (!surf) {
        SDL_Log("TTF_RenderText_Blended Error: %s", TTF_GetError());
        return;
    }
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect textRect = {
            rect.x + (rect.w - surf->w) / 2,
            rect.y + (rect.h - surf->h) / 2,
            surf->w,
            surf->h
    };
    SDL_FreeSurface(surf);
    if (!tex) {
        SDL_Log("SDL_CreateTextureFromSurface Error: %s", SDL_GetError());
        return;
    }
    SDL_RenderCopy(renderer, tex, NULL, &textRect);
    SDL_DestroyTexture(tex);
}

void drawButton1(SDL_Renderer* renderer, SDL_Rect rect, const char* text, TTF_Font* font,
                 int r=128, int g=128, int b=255, int a=255) {
    if (!renderer || !font) return;
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_RenderFillRect(renderer, &rect);

    SDL_Color textColor = {255, 255, 255, 255};
    SDL_Surface* surf = TTF_RenderText_Blended(font, text, textColor);
    if (!surf) {
        SDL_Log("TTF_RenderText_Blended Error: %s", TTF_GetError());
        return;
    }
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_Rect textRect = {
            rect.x + (rect.w - surf->w) / 2,
            rect.y + (rect.h - surf->h) / 2,
            surf->w,
            surf->h
    };
    SDL_FreeSurface(surf);
    if (!tex) {
        SDL_Log("SDL_CreateTextureFromSurface Error: %s", SDL_GetError());
        return;
    }
    SDL_RenderCopy(renderer, tex, NULL, &textRect);
    SDL_DestroyTexture(tex);
}

int main(int argc, char* args[]) {
    Uint8 mainb = 110, maing = 130, mainr = 140;
    srand(time(0));

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL_Init Error: %s", SDL_GetError());
        return 1;
    }

    if (TTF_Init() != 0) {
        SDL_Log("TTF_Init Error: %s", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    int wf = 24;
    TTF_Font* font = TTF_OpenFont("C:/Windows/Fonts/Arial.ttf", wf);
    if (!font) {
        SDL_Log("TTF_OpenFont Error: %s", TTF_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }
    TTF_Font* fontt = TTF_OpenFont("C:/Windows/Fonts/Arial.ttf", wf);
    if (!fontt) fontt = font;

    SDL_Window* win = SDL_CreateWindow("PowerLine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                       1792, 1008, SDL_WINDOW_RESIZABLE);
    if (!win) {
        SDL_Log("SDL_CreateWindow Error: %s", SDL_GetError());
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_Log("SDL_CreateRenderer Error: %s", SDL_GetError());
        SDL_DestroyWindow(win);
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    UI ui(font);
    std::vector<Slide> slides(100);
    int slideIndex = 0;
    for (auto& a : slides) a.setFont(fontt);

    bool drawing = false, running = true, left = false, startScreen = true;
    SDL_Event event;
    int slideWidth = 800, slideHeight = 600, slidex, slidey;

    SDL_Rect smallBtn = {100, 100, 200, 50};
    SDL_Rect mediumBtn = {100, 200, 200, 50};
    SDL_Rect largeBtn = {100, 300, 300, 50};
    SDL_Rect thmeBtn = {1300, 300, 300, 50};
    SDL_Rect thmeBtn1 = {1300, 355, 300, 50};
    SDL_Rect thmeBtn2 = {1300, 410, 300, 50};
    SDL_Rect strt = {100, 605, 300, 50};
    SDL_Rect slidenumber = {45,65,180,50};
    SDL_Rect slidenumber1 = {203,81,20,20};

    bool theme = false, thicknes = false, drawshape = false, erase = false, digrambutt = false, bar = false, helpme = true;

    // Start screen loop
    while (startScreen) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                startScreen = false;
                running = false;
            }

            if (e.type == SDL_MOUSEBUTTONDOWN) {
                SDL_Point p={e.button.x,e.button.y};
                if (SDL_PointInRect(&p, &smallBtn)) { slideWidth=800; slideHeight=600; slidex=(1792-slideWidth)/2; slidey=120; }
                if (SDL_PointInRect(&p, &mediumBtn)) { slideWidth=1280; slideHeight=720; slidex=(1792-slideWidth)/2; slidey=120; }
                if (SDL_PointInRect(&p, &largeBtn)) { slideWidth=1920; slideHeight=1080; slidex=(1792-slideWidth)/2; slidey=120; }
                if (SDL_PointInRect(&p,&thmeBtn)) theme=!theme;
                if(theme && SDL_PointInRect(&p,&thmeBtn1)) { mainb=19; maing=16; mainr=20; }
                else if(theme && SDL_PointInRect(&p,&thmeBtn2)) { mainb=110; maing=130; mainr=140; }
                if (SDL_PointInRect(&p,&strt)) startScreen = false;
            }
        }

        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
        SDL_RenderClear(renderer);
        drawButton(renderer, smallBtn, "small", font);
        drawButton(renderer, mediumBtn, "medium", font);
        drawButton(renderer, largeBtn, "Large(not recommended!)", font);
        drawButton(renderer, strt, "Start", font);
        drawButton(renderer, thmeBtn, "Theme", font, 60, 80, 90, 255);
        if(theme) {
            drawButton(renderer, thmeBtn1, "Dark", font, 19, 16, 20, 255);
            drawButton(renderer, thmeBtn2, "Light", font, 110, 130, 140, 255);
        }
        SDL_RenderPresent(renderer);
    }

    for(auto &a:slides) a.getslidewandh(slideWidth, slideHeight, slidex, slidey);

    NumericInput fontSizeInput({250,10,100,50}, font);
    NumericInput thicknessbutton({855,65,220,50}, font);
    NumericInput numberofbars({1020,60,50,50}, font);
    NumericInput valueofbars({1080,60,50,50}, font);
    Shapes shape(renderer);
    shape.setSlideBounds(slidex, slidey, slideWidth, slideHeight);
    SDL_Color mycolor={100,126,190,255};
    shape.setColor(mycolor);
    shape.setThickness(5);
    SDL_StartTextInput();
    Uint8 rr=255, gg=0, bb=0;
    ui.setSLdie(slidex, slidey, slideWidth, slideHeight);

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;

            if (event.type == SDL_MOUSEBUTTONDOWN) {
                UIButton clicked = ui.handleClick(event.button.x, event.button.y);
                ShapeType clicked2 = ui.handleClick2(event.button.x, event.button.y);
                if(clicked2 != ShapeType::None) shape.setShape(clicked2);

                if(event.button.button == SDL_BUTTON_LEFT){
                    if(clicked == UIButton::NEXT && slideIndex < slides.size()-1) slideIndex++;
                    else if(clicked == UIButton::PREV && slideIndex > 0) slideIndex--;
                    else if(clicked == UIButton::DRAWRAN) {
                        rr=rand()%255; gg=rand()%255; bb=rand()%255;
                        slides[slideIndex].chngeColor(rr,gg,bb);
                    } else if(clicked == UIButton::THICKNESS) thicknes = !thicknes;
                    else if(clicked == UIButton::THICKNESSF) thicknessbutton.startTyping();
                    else if(clicked == UIButton::DRAW) drawing = !drawing;
                    else if(clicked == UIButton::FONT) fontSizeInput.startTyping();
                    else if(clicked == UIButton::DRAWSHAPE) { drawshape = !drawshape; ui.changeboolshape(drawshape); shape.getmybool(drawshape); }
                    else if(clicked == UIButton::ERASE) {
                        erase = !erase;
                        slides[slideIndex].chngeColor(erase?255:rr, erase?255:gg, erase?255:bb);
                    } else if(clicked == UIButton::ADDPHOTO) {
                        std::string path = openImageFileDialog();
                        if(!path.empty()) slides[slideIndex].addPhoto(renderer, path, 50, 50, 200, 150);
                    } else if(clicked == UIButton::DIAGRAM){ digrambutt=!digrambutt; ui.booldigram(digrambutt); }
                    else if(clicked == UIButton::BAR){ slides[slideIndex].onAddDiagram(); bar=!bar; numberofbars.startTyping(); helpme=true; }
                    else if(clicked == UIButton::TYPEFORVAL && bar) valueofbars.startTyping();
                } else if(event.button.button == SDL_BUTTON_RIGHT && clicked == UIButton::DRAW) {
                    left = !left; ui.chngebool(left);
                }
            }

            fontSizeInput.handleEvent(event);
            if(bar) numberofbars.handleEvent(event);
            if(numberofbars.finished()) valueofbars.handleEvent(event);
            if(thicknes) thicknessbutton.handleEvent(event);

            slides[slideIndex].setDrawingEnabled(drawing);
            slides[slideIndex].handleEvent(event);
            shape.handleEvent(event, slides[slideIndex]);
        }

        SDL_SetRenderDrawColor(renderer, mainb, maing, mainr, 255);
        SDL_RenderClear(renderer);

        slides[slideIndex].render(renderer);
        shape.render(slides[slideIndex]);
        ui.render(renderer);

        fontSizeInput.render(renderer);
        if(bar) numberofbars.render(renderer);
        if(numberofbars.finished()) valueofbars.render(renderer);
        if(thicknes && left) {
            thicknessbutton.render(renderer);
            if(thicknessbutton.finished())
                slides[slideIndex].getthickness(thicknessbutton.getValue());
        }

        drawButton(renderer, slidenumber, "Slide number: ", font, 120, 110, 150, 255);
        drawButton1(renderer, slidenumber1, std::to_string(slideIndex).c_str(), font, 120, 110, 150, 255);

        SDL_RenderPresent(renderer);

        if(fontSizeInput.finished()) {
            int newSize = fontSizeInput.getValue();
            if(newSize>0) {
                TTF_Font* newFont = TTF_OpenFont("C:/Windows/Fonts/Arial.ttf", newSize);
                if(newFont) {
                    slides[slideIndex].setFont(newFont);
                } else SDL_Log("Failed to open font: %s", TTF_GetError());
            }
        }

        if(numberofbars.finished()) {
            int a = slides[slideIndex].getselected();
            if(helpme && a >= 0 && a < (int)slides[slideIndex].diagrams.size()) {
                slides[slideIndex].diagrams[a].howmany = numberofbars.getValue();
                helpme=false;
            }
        }

        if(valueofbars.finished()) {
            int a = slides[slideIndex].getselected();
            if(a>=0 && a<(int)slides[slideIndex].diagrams.size()) {
                slides[slideIndex].diagrams[a].waitingForValueCount=false;
                slides[slideIndex].diagrams[a].values.push_back(valueofbars.getValue());
                valueofbars.startTyping();
                if(slides[slideIndex].diagrams[a].howmany>0) slides[slideIndex].diagrams[a].howmany--;
                if(slides[slideIndex].diagrams[a].howmany==0) slides[slideIndex].diagrams[a].waitingForValues=false;
            }
        }

        SDL_Delay(15);
    }

    SDL_StopTextInput();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(win);
    TTF_CloseFont(font);
    TTF_CloseFont(fontt);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
