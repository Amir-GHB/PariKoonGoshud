//
// Created by Twisty058 on 8/3/2025.
//

#ifndef PROJECT3_UI_H
#define PROJECT3_UI_H

#endif //PROJECT3_UI_H
#ifndef UI_H
#define UI_H

#include <SDL.h>
#include <SDL_ttf.h>
enum class ShapeType {
    None,
    Rectangle,
    Circle,
    Triangle,
    Arrow,

};
enum class UIButton {
    NONE,
    NEXT,
    PREV,
    DRAW,
    DRAWRAN, FONT, THICKNESS, THICKNESSF, DRAWSHAPE,ERASE,ADDPHOTO,DIAGRAM,BAR
    ,TYPEFORVAL

};
class UI {
private:
    SDL_Rect nextBtn, prevBtn, drawBtn,drandombtn,fontbutt, thicknessbutt,thickneestype,drawshape;
    SDL_Rect circlebutt,rectanglebutt,arrowbutt,triangularbutt,erasebutt,slidebounds,addphoto,digrambutt,barbutt,typeforvalbutt;
    TTF_Font* font;
    bool leftclick=false;
    bool onthickness= false;
    bool shape= false;
    bool digrambuttp=false;
    int slidex,slidey,slidew,slideh;

    void drawButton(SDL_Renderer* renderer, SDL_Rect rect, const char* text,int r=128,int g=128,int b=255) {
        // Fill background
        SDL_SetRenderDrawColor(renderer, r, g, b, 255);
        SDL_RenderFillRect(renderer, &rect);



        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // black
        SDL_RenderDrawRect(renderer, &rect);


        SDL_Color textColor = {255, 255, 255, 255};
        SDL_Surface* surf = TTF_RenderText_Blended(font, text, textColor);
        SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_Rect textRect = {
                rect.x + (rect.w - surf->w) / 2,
                rect.y + (rect.h - surf->h) / 2,
                surf->w,
                surf->h
        };
        SDL_RenderCopy(renderer, tex, NULL, &textRect);
        SDL_FreeSurface(surf);
        SDL_DestroyTexture(tex);
    }


public:
    void booldigram(bool x){
        digrambuttp=x;
    }
    void setSLdie(int x,int y, int w ,int h){
        slidey=y;
        slidew=w;
        slidex=x;
        slideh=h;
    }
    void changeboolshape(bool x){
        shape=x;
    }
    void chngebool(bool x){
        leftclick=x;

    }
    UI(TTF_Font* f) {
        font = f;
        nextBtn = {100, 10, 50, 50};
        prevBtn = {45, 10, 50, 50};
        drawBtn = {155, 10, 70, 50};
        drandombtn={155, 65, 480, 50};
        thicknessbutt={635, 65 , 220,50};
       fontbutt= {250, 10, 100, 50};
       drawshape={370, 10, 140, 50};
       thickneestype={855, 65 , 220,50};
       erasebutt={550, 10, 140, 50};
       addphoto={700, 10, 140, 50};
       digrambutt={870, 10, 140, 50};
        barbutt={870, 60, 140, 50};
        typeforvalbutt={1080, 60, 50, 50};

       //*/*
       circlebutt={370, 60, 140, 20};
               rectanglebutt={370, 80, 140, 20};
                       arrowbutt={370, 100, 140, 20};
                               triangularbutt={370, 120, 140, 20};
       //*/*


    }

    void render(SDL_Renderer* renderer) {
        drawButton(renderer, prevBtn, "<-");
        drawButton(renderer, nextBtn, "->");
        drawButton(renderer, drawBtn, "Draw");
        drawButton(renderer, drawshape, "Draw Shape",140,150,160);
        drawButton(renderer,erasebutt,"Eraser",50,50,50);
        if(leftclick) {
            drawButton(renderer, drandombtn, "Change Color to a Random one");
            drawButton(renderer,thicknessbutt,"change Thickness");
        }
        if(shape){
            drawButton(renderer,circlebutt,"Circle");
            drawButton(renderer,rectanglebutt,"Rectangle");
            drawButton(renderer,arrowbutt,"Arrow");
            drawButton(renderer,triangularbutt,"Triangular");
        }
        if(digrambuttp){
            drawButton(renderer,barbutt,"Bar",30,130,200);
        }
        drawButton(renderer,addphoto,"Add Photo");
        drawButton(renderer,digrambutt,"Diagram");

    }

    UIButton handleClick(int mouseX, int mouseY) {
        SDL_Point p = {mouseX, mouseY};
        if (SDL_PointInRect(&p, &fontbutt)) return UIButton::FONT;
        if (SDL_PointInRect(&p, &nextBtn)) return UIButton::NEXT;
        if (SDL_PointInRect(&p, &prevBtn)) return UIButton::PREV;
        if (SDL_PointInRect(&p, &drawBtn)) return UIButton::DRAW;
        if (SDL_PointInRect(&p, &drandombtn)&&leftclick) return UIButton::DRAWRAN;
        if (SDL_PointInRect(&p, &thicknessbutt)&&leftclick) return UIButton::THICKNESS;
        if (SDL_PointInRect(&p, &thickneestype)&&leftclick) return UIButton::THICKNESSF;
        if (SDL_PointInRect(&p, &drawshape)) return UIButton::DRAWSHAPE;
        if (SDL_PointInRect(&p, &erasebutt)) return UIButton::ERASE;
        if (SDL_PointInRect(&p, &addphoto)) return UIButton::ADDPHOTO;
        if (SDL_PointInRect(&p, &digrambutt)) return UIButton::DIAGRAM;
        if (SDL_PointInRect(&p, &barbutt)&&digrambuttp) return UIButton::BAR;
        if (SDL_PointInRect(&p, &typeforvalbutt)) return UIButton::TYPEFORVAL;
        return UIButton::NONE;
    }
    ShapeType handleClick2(int mouseX,int mouseY){
    SDL_Point p = {mouseX, mouseY};
        if(shape){
            if (SDL_PointInRect(&p, &circlebutt)) return ShapeType::Circle ;
            if (SDL_PointInRect(&p, &rectanglebutt)) return ShapeType::Rectangle ;
            if (SDL_PointInRect(&p, &arrowbutt)) return ShapeType::Arrow ;
            if (SDL_PointInRect(&p, &triangularbutt)) return ShapeType::Triangle ;
            return ShapeType::None;



        }




    }
};

#endif
