#pragma once
#include "UI.h"

#include <SDL.h>
#include <SDL_main.h>
#include <SDL_ttf.h>
#include <vector>
#include <cmath>
#include <algorithm>



// Shapes.h (no shapesList here anymore)
class Shapes {
public:
    void handleEvent(const SDL_Event& e, Slide& slide) {
        if (currentShape == ShapeType::None) return;

        if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT) {
            if (isInsideSlide(e.button.x, e.button.y)) {
                startPoint = { e.button.x, e.button.y };
                endPoint = startPoint;
                drawing = true;
            }
        }
        else if (e.type == SDL_MOUSEMOTION && drawing) {
            if (isInsideSlide(e.motion.x, e.motion.y)) {
                endPoint = { e.motion.x, e.motion.y };
            }
        }
        else if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT) {
            if (drawing && isInsideSlide(e.button.x, e.button.y)) {
                endPoint = { e.button.x, e.button.y };
                if(isitclicked)
                slide.addShape({ currentShape, color, thickness, startPoint, endPoint });
            }
            drawing = false;
        }
    }

    void render(const Slide& slide) {
        for (const auto& s : slide.shapes) {
            SDL_SetRenderDrawColor(renderer, s.color.r, s.color.g, s.color.b, s.color.a);

            switch (s.type) {
                case ShapeType::Rectangle: drawRectangle(s.start, s.end, s.thickness); break;
                case ShapeType::Circle:    drawCircle(s.start, s.end, s.thickness);    break;
                case ShapeType::Triangle:  drawTriangle(s.start, s.end, s.thickness);  break;
                case ShapeType::Arrow:     drawArrow(s.start, s.end, s.thickness);     break;
                default: break;
            }
        }

        if (drawing && currentShape != ShapeType::None) {
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);
            if(isitclicked){
            switch (currentShape) {
                case ShapeType::Rectangle: drawRectangle(startPoint, endPoint, thickness); break;
                case ShapeType::Circle:    drawCircle(startPoint, endPoint, thickness);    break;
                case ShapeType::Triangle:  drawTriangle(startPoint, endPoint, thickness);  break;
                case ShapeType::Arrow:     drawArrow(startPoint, endPoint, thickness);     break;
                default: break;
            }}
        }
    }
void setSlideBounds(int x,int y,int w,int h){
    slideX=x;
    slideY=y;
    slideW=w;
    slideH=h;

    }
    void setShape(ShapeType x){
        currentShape=x;
    }
void setColor(SDL_Color x){
        color=x;
    }
    void setThickness(int t){
        thickness=t;
    }
    Shapes (SDL_Renderer*y): renderer(y) {}
    void getmybool(bool x){
       isitclicked=x;
    }
private:
    SDL_Renderer* renderer;
    ShapeType currentShape;
    SDL_Color color;
    int thickness;
    bool isitclicked=false;

    SDL_Point startPoint;
    SDL_Point endPoint;
    bool drawing;

    int slideX, slideY, slideW, slideH;


    bool isInsideSlide(int x, int y) {
        return (x >= slideX && x <= slideX + slideW &&
                y >= slideY && y <= slideY + slideH);
    }

    // Drawing functions with parameters
    void drawRectangle(SDL_Point start, SDL_Point end, int thick) {

        int x = std::min(start.x, end.x);
        int y = std::min(start.y, end.y);
        int w = std::abs(end.x - start.x);
        int h = std::abs(end.y - start.y);

        for (int i = 0; i < thick; ++i) {
            SDL_Rect r = { x + i, y + i, w - 2*i, h - 2*i };
            SDL_RenderDrawRect(renderer, &r);
        }
    }

    void drawCircle(SDL_Point start, SDL_Point end, int thick) {
        int centerX = start.x;
        int centerY = start.y;
        int radius = static_cast<int>(std::hypot(end.x - centerX, end.y - centerY));

        // Clamp radius to stay inside slide
        int maxRadiusLeft   = centerX - slideX;
        int maxRadiusRight  = (slideX + slideW) - centerX;
        int maxRadiusTop    = centerY - slideY;
        int maxRadiusBottom = (slideY + slideH) - centerY;
        int maxAllowedRadius = std::min({ maxRadiusLeft, maxRadiusRight, maxRadiusTop, maxRadiusBottom });
        radius = std::min(radius, maxAllowedRadius);

        for (int t = 0; t < thick; ++t) {
            int r = radius - t;
            if (r < 0) break;

            int x = r;
            int y = 0;
            int err = 0;

            while (x >= y) {
                SDL_RenderDrawPoint(renderer, centerX + x, centerY + y);
                SDL_RenderDrawPoint(renderer, centerX + y, centerY + x);
                SDL_RenderDrawPoint(renderer, centerX - y, centerY + x);
                SDL_RenderDrawPoint(renderer, centerX - x, centerY + y);
                SDL_RenderDrawPoint(renderer, centerX - x, centerY - y);
                SDL_RenderDrawPoint(renderer, centerX - y, centerY - x);
                SDL_RenderDrawPoint(renderer, centerX + y, centerY - x);
                SDL_RenderDrawPoint(renderer, centerX + x, centerY - y);

                ++y;
                if (err <= 0) {
                    err += 2*y + 1;
                }
                if (err > 0) {
                    --x;
                    err -= 2*x + 1;
                }
            }
        }
    }

    void drawTriangle(SDL_Point start, SDL_Point end, int thick) {
        SDL_Point p1 = start;
        SDL_Point p2 = end;
        SDL_Point p3 = { (p1.x + p2.x) / 2, p1.y - std::abs(p2.x - p1.x) / 2 };

        // Clamp all points to slide bounds
        auto clampPoint = [&](SDL_Point &p) {
            p.x = std::max(slideX, std::min(slideX + slideW, p.x));
            p.y = std::max(slideY, std::min(slideY + slideH, p.y));
        };

        clampPoint(p1);
        clampPoint(p2);
        clampPoint(p3);

        auto drawLine = [&](SDL_Point a, SDL_Point b) {
            for (int i = -thick / 2; i <= thick / 2; ++i) {
                SDL_RenderDrawLine(renderer, a.x, a.y + i, b.x, b.y + i);
            }
        };

        drawLine(p1, p2);
        drawLine(p2, p3);
        drawLine(p3, p1);
    }


    void drawArrow(SDL_Point start, SDL_Point end, int thick) {
        for (int i = -thick/2; i <= thick/2; ++i) {
            SDL_RenderDrawLine(renderer, start.x, start.y + i, end.x, end.y + i);
        }

        const int arrowSize = 10;
        SDL_Point dir = { end.x - start.x, end.y - start.y };

        float length = std::hypot(dir.x, dir.y);
        if (length == 0) return;
        float dx = dir.x / length;
        float dy = dir.y / length;

        float px = -dy;
        float py = dx;

        SDL_Point p1 = end;
        SDL_Point p2 = { static_cast<int>(end.x - dx * arrowSize + px * arrowSize / 2),
                         static_cast<int>(end.y - dy * arrowSize + py * arrowSize / 2) };
        SDL_Point p3 = { static_cast<int>(end.x - dx * arrowSize - px * arrowSize / 2),
                         static_cast<int>(end.y - dy * arrowSize - py * arrowSize / 2) };

        SDL_RenderDrawLine(renderer, p1.x, p1.y, p2.x, p2.y);
        SDL_RenderDrawLine(renderer, p2.x, p2.y, p3.x, p3.y);
        SDL_RenderDrawLine(renderer, p3.x, p3.y, p1.x, p1.y);
    }
};
