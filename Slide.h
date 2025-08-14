//
// Created by Twisty058 on 8/3/2025.
//

#ifndef PROJECT3_SLIDE_H
#define PROJECT3_SLIDE_H

#include <SDL_ttf.h>
#include <SDL.h>
#include <vector>
#include <utility>
#include <string>
#include <algorithm>
#include <cstring>
#include<SDL_image.h>
#include<iostream>



using namespace std;
struct StoredShape {
    ShapeType type;
    SDL_Color color;
    int thickness;
    SDL_Point start;
    SDL_Point end;
};
struct Photo {
    SDL_Texture* texture = nullptr;
    SDL_Rect rect; // position and size
};

struct Diagram {
    SDL_Rect rect;
    std::vector<int> values;
    int howmany=0;
    int remainingValues = 0;
    bool waitingForValueCount = true;
    bool waitingForValues = true;
};
class Slide {
private:



    int selectedPhotoIndex=-1;
    int selectedDiagramIndex=-1;
    struct WrappedLine {
        string text;     // visible part
        int collm;       // start column in logical line
        int logicalRow;  // index in lines[]
    };
    struct triple{
        SDL_Point first;
        SDL_Color second;
        int third;
    };
    int ThickNess=4;

    vector<string> lines = {""}; // logical lines
    vector<WrappedLine> wrapped; // visual lines from wrapping

    int charW = 0, charH = 0;

    bool typing = false;
    TTF_Font* font = nullptr;

    SDL_Color color = {255, 0, 0, 255};

    bool drawingEnabled = false;
    bool isDrawing = false;

    vector<triple> points;
    vector<vector<triple>> strokes;
    std::vector<Photo> photos;

    int slidew = 0, slideh = 0, slidex = 0, slidey = 0;

    // Cursor in visual coordinates
    int visualRow = 0;
    int visualCol = 0;

    // Helper: Clamp cursor inside wrapped lines boundaries
    void clampCursor() {
        if (visualRow < 0) visualRow = 0;
        if (visualRow >= (int)wrapped.size()) visualRow = max(0, (int)wrapped.size() - 1);
        if (visualCol < 0) visualCol = 0;
        if (visualRow < (int)wrapped.size() && visualCol > (int)wrapped[visualRow].text.size())
            visualCol = wrapped[visualRow].text.size();
    }

    // Find visual row & column for given logical row and logical column
    // This fixes cursor jumping issue after typing / line breaks
    void updateCursorFromLogical(int logicalRow, int logicalCol) {
        // Find which wrapped line contains logicalCol in logicalRow
        for (int i = 0; i < (int)wrapped.size(); i++) {
            if (wrapped[i].logicalRow == logicalRow) {
                int startCol = wrapped[i].collm;
                int endCol = startCol + (int)wrapped[i].text.size();
                if (logicalCol >= startCol && logicalCol <= endCol) {
                    visualRow = i;
                    visualCol = logicalCol - startCol;
                    return;
                }
            }
        }
        // fallback if not found
        visualRow = 0;
        visualCol = 0;
    }

public:

    vector<Diagram> diagrams;
   int getselected(){
        return selectedDiagramIndex;
    }
    void onAddDiagram() {
        Diagram d;
        d.rect = {100, 100, 300, 200};
        d.waitingForValueCount = true;
        diagrams.push_back(d);

        selectedDiagramIndex = diagrams.size() - 1;

        //numeric.startTyping(); // ask for number of values
    }


    void renderDiagram(SDL_Renderer* renderer, const Diagram& d) {
       if(d.waitingForValues==true||d.waitingForValueCount==true)
           return;
        if (d.values.empty()) return;

        int barWidth = d.rect.w / d.values.size();
        int maxVal = *std::max_element(d.values.begin(), d.values.end());

        for (int i = 0; i < d.values.size(); ++i) {
            int barHeight = (d.values[i] * d.rect.h) / maxVal;
            SDL_Rect bar = { d.rect.x + i * barWidth,
                             d.rect.y + (d.rect.h - barHeight),
                             barWidth - 5, barHeight }; // -5 for spacing

            SDL_SetRenderDrawColor(renderer, 100, 200, 255, 255);
            SDL_RenderFillRect(renderer, &bar);
        }
    }


    void addPhoto(SDL_Renderer* renderer, const std::string& path, int x, int y, int w, int h){
        SDL_Surface* surf = IMG_Load(path.c_str());
        if (!surf) {
            printf("Failed to load image: %s\n", IMG_GetError());
            return;
        }

        Photo photo;
        photo.texture = SDL_CreateTextureFromSurface(renderer, surf);
        SDL_FreeSurface(surf);

        // Clamp inside slide bounds
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x + w > slidew) x = slidew - w;
        if (y + h > slideh) y = slideh - h;

        photo.rect = {x, y, w, h};

        photos.push_back(photo);
    }


    void renderPhotos(SDL_Renderer* renderer, int slideX, int slideY, int slideW, int slideH){
        for (auto& photo : photos) {
            SDL_Rect dest = { slideX + photo.rect.x, slideY + photo.rect.y, photo.rect.w, photo.rect.h };
            SDL_RenderCopy(renderer, photo.texture, NULL, &dest);
        }
        }

    std::vector<StoredShape> shapes;
    void addShape(const StoredShape& s) {
        shapes.push_back(s);
    }
    void getthickness(int a){
        if(a>1&&a<15)
        ThickNess=a;
    }
    void setFont(TTF_Font* f) {
        font = f;
        if (font) {
            TTF_SizeText(font, "A", &charW, &charH);
        }
    }

    void getslidewandh(int w, int h, int x, int y) {
        slidew = w;
        slideh = h;
        slidex = x;
        slidey = y;
    }

    void chngeColor(Uint8 r, Uint8 g, Uint8 b) {
        color = {r, g, b, 255};
    }

    void setDrawingEnabled(bool enabled) { drawingEnabled = enabled; }

    // Re-wrap text into visual lines
    void rebuildWrap() {
        wrapped.clear();
        if (!font) return;

        for (int i = 0; i < (int)lines.size(); i++) {
            string properline = lines[i];

            if (properline.empty()) { // empty line case
                WrappedLine wl;
                wl.text = "";
                wl.collm = 0;
                wl.logicalRow = i;
                wrapped.push_back(wl);
                continue;
            }

            int start = 0;
            while (start < (int)properline.size()) {
                int lastFit = start;
                for (int j = start; j < (int)properline.size(); j++) {
                    int w;
                    TTF_SizeText(font, properline.substr(start, j - start + 1).c_str(), &w, NULL);
                    if (w > slidew - 20) break;
                    lastFit = j + 1;
                }

                WrappedLine wl;
                wl.text = properline.substr(start, lastFit - start);
                wl.collm = start;
                wl.logicalRow = i;
                wrapped.push_back(wl);

                start = lastFit;
            }
        }

        clampCursor();
    }

    void handleEvent(SDL_Event &event) {
        if (event.type == SDL_MOUSEBUTTONDOWN) {

            int mx = event.button.x;
            int my = event.button.y;
            SDL_Point p = { event.button.x - slidex, event.button.y - slidey };

            selectedPhotoIndex = -1;
            for (int i = (int)photos.size() - 1; i >= 0; --i) {
                SDL_Rect& r = photos[i].rect;
                if (SDL_PointInRect(&p, &r)) {

                    selectedPhotoIndex = i;
                    break;
                }
                else{
                    selectedPhotoIndex = -1;
                }
            }
            if (selectedPhotoIndex == -1) {

                for (int i = (int)diagrams.size() - 1; i >= 0; --i) {
                    if (SDL_PointInRect(&p, &diagrams[i].rect)) {
                        selectedDiagramIndex = i;
                        break;
                    }
                    
                }}
        }
        else if (event.type == SDL_KEYDOWN) {
            if (selectedPhotoIndex != -1) {
                const int moveStep = 5;
                if (event.key.keysym.sym == SDLK_LEFT)  photos[selectedPhotoIndex].rect.x -= moveStep;
                if (event.key.keysym.sym == SDLK_RIGHT) photos[selectedPhotoIndex].rect.x += moveStep;
                if (event.key.keysym.sym == SDLK_UP)    photos[selectedPhotoIndex].rect.y -= moveStep;
                if (event.key.keysym.sym == SDLK_DOWN)  photos[selectedPhotoIndex].rect.y += moveStep;

                auto& r = photos[selectedPhotoIndex].rect;
                if (r.x < 0) r.x = 0;
                if (r.y < 0) r.y = 0;
                if (r.x + r.w > slidew) r.x = slidew - r.w;
                if (r.y + r.h > slideh) r.y = slideh - r.h;
            }
            if (selectedDiagramIndex != -1) {
                const int moveStep = 5;
                auto& r = diagrams[selectedDiagramIndex].rect;

                if (event.key.keysym.sym == SDLK_LEFT)  r.x -= moveStep;
                if (event.key.keysym.sym == SDLK_RIGHT) r.x += moveStep;
                if (event.key.keysym.sym == SDLK_UP)    r.y -= moveStep;
                if (event.key.keysym.sym == SDLK_DOWN)  r.y += moveStep;

                if (event.type == SDL_MOUSEWHEEL) {
                    int change = event.wheel.y * 10;
                    r.w = std::max(10, r.w + change);
                    r.h = std::max(10, r.h + change);
                }
            }

        }
        else if (event.type == SDL_MOUSEWHEEL) {
            if (selectedPhotoIndex != -1) {
                SDL_Rect& r = photos[selectedPhotoIndex].rect;
                int change = event.wheel.y * 10;
                float aspect = float(r.w) / r.h;

                int new_w = std::max(10, r.w + change);
                int new_h = std::max(10, int(new_w / aspect));

                r.w = new_w;
                r.h = new_h;
            }
        }

        if (drawingEnabled) {
            SDL_Rect slideRect = {slidex, slidey, slidew, slideh};
            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                SDL_Point po = {event.button.x, event.button.y};
                if (SDL_PointInRect(&po, &slideRect)) {
                    isDrawing = true;
                    points.clear();
                    points.push_back({{event.button.x, event.button.y}, color,ThickNess});
                }
            } else if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT) {
                if (isDrawing) {
                    isDrawing = false;
                    if (!points.empty()) {

                        strokes.push_back(points);
                        points.clear();
                    }
                }
            } else if (event.type == SDL_MOUSEMOTION && isDrawing) {
                SDL_Point po = {event.motion.x, event.motion.y};
                if (SDL_PointInRect(&po, &slideRect)) {
                    points.push_back({{event.motion.x, event.motion.y}, color,ThickNess});
                }
            }
        }

        // Mouse click to place cursor
        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
            SDL_Point mousePos = {event.button.x, event.button.y};
            SDL_Rect slideRect = {slidex, slidey, slidew, slideh};
            if (SDL_PointInRect(&mousePos, &slideRect)) {
                typing = true;
                rebuildWrap();

                int relativeY = mousePos.y - (slidey + 10);
                int clickedRow = relativeY / charH;
                if (clickedRow >= (int)wrapped.size()) clickedRow = wrapped.size() - 1;
                if (clickedRow < 0) clickedRow = 0;
                visualRow = clickedRow;

                // Find closest column
                int relativeX = mousePos.x - (slidex + 10);
                int width = 0;
                visualCol = 0;
                for (int i = 0; i <= (int)wrapped[visualRow].text.size(); i++) {
                    int w;
                    TTF_SizeText(font, wrapped[visualRow].text.substr(0, i).c_str(), &w, NULL);
                    if (w > relativeX) break;
                    visualCol = i;
                }
            } else {
                typing = false;
            }
        }

        // Typing characters
        if (typing && event.type == SDL_TEXTINPUT) {
            int logicalRow = wrapped[visualRow].logicalRow;
            int logicalCol = wrapped[visualRow].collm + visualCol;
            lines[logicalRow].insert(logicalCol, event.text.text);
            logicalCol += (int)strlen(event.text.text); // Move cursor forward by input length
            rebuildWrap();
            updateCursorFromLogical(logicalRow, logicalCol);
        }

        // Backspace
        if (typing && event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_BACKSPACE) {
            int logicalRow = wrapped[visualRow].logicalRow;
            int logicalCol = wrapped[visualRow].collm + visualCol;
            if (logicalCol > 0) {
                lines[logicalRow].erase(logicalCol - 1, 1);
                logicalCol--;
                rebuildWrap();
                updateCursorFromLogical(logicalRow, logicalCol);
            } else if (logicalRow > 0) {
                int prevLen = lines[logicalRow - 1].size();
                lines[logicalRow - 1] += lines[logicalRow];
                lines.erase(lines.begin() + logicalRow);
                rebuildWrap();
                updateCursorFromLogical(logicalRow - 1, prevLen);
            }
        }

        // Enter key
        if (typing && event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_RETURN) {
            int logicalRow = wrapped[visualRow].logicalRow;
            int logicalCol = wrapped[visualRow].collm + visualCol;
            string rightPart = lines[logicalRow].substr(logicalCol);
            lines[logicalRow] = lines[logicalRow].substr(0, logicalCol);
            lines.insert(lines.begin() + logicalRow + 1, rightPart);
            logicalRow++;
            logicalCol = 0;
            rebuildWrap();
            updateCursorFromLogical(logicalRow, logicalCol);
        }

        // Arrow keys
        if (typing && event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_LEFT) {
                if (visualCol > 0) {
                    visualCol--;
                } else if (visualRow > 0) {
                    visualRow--;
                    visualCol = wrapped[visualRow].text.size();
                }
            } else if (event.key.keysym.sym == SDLK_RIGHT) {
                if (visualCol < (int)wrapped[visualRow].text.size()) {
                    visualCol++;
                } else if (visualRow < (int)wrapped.size() - 1) {
                    visualRow++;
                    visualCol = 0;
                }
            } else if (event.key.keysym.sym == SDLK_UP) {
                if (visualRow > 0) {
                    visualRow--;
                    if (visualCol > (int)wrapped[visualRow].text.size())
                        visualCol = wrapped[visualRow].text.size();
                }
            } else if (event.key.keysym.sym == SDLK_DOWN) {
                if (visualRow < (int)wrapped.size() - 1) {
                    visualRow++;
                    if (visualCol > (int)wrapped[visualRow].text.size())
                        visualCol = wrapped[visualRow].text.size();
                }
            }
            clampCursor();
        }
    }

    void render(SDL_Renderer* renderer) {
        // background
        SDL_Rect slideRect = {slidex, slidey, slidew, slideh};
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &slideRect);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderDrawRect(renderer, &slideRect);


        int thickness = ThickNess; // your desired pen size

// old strokes
        for ( auto &stroke: strokes) {
            for (size_t i = 1; i < stroke.size(); i++) {
                SDL_SetRenderDrawColor(renderer, stroke[i].second.r, stroke[i].second.g, stroke[i].second.b, stroke[i].second.a);

                for (int w = -stroke[i].third / 2; w <= stroke[i].third / 2; w++) {
                    for (int h = -stroke[i].third  / 2; h <= stroke[i].third  / 2; h++) {
                        SDL_RenderDrawLine(renderer,
                                           stroke[i - 1].first.x + w, stroke[i - 1].first.y + h,
                                           stroke[i].first.x + w, stroke[i].first.y + h);
                    }
                }
            }
        }

// current stroke
        for (size_t i = 1; i < points.size(); i++) {
            SDL_SetRenderDrawColor(renderer, points[i].second.r, points[i].second.g, points[i].second.b, points[i].second.a);
            for (int w = -points[i].third / 2; w <= points[i].third / 2; w++) {
                for (int h = -points[i].third/ 2; h <= points[i].third/ 2; h++) {
                    SDL_RenderDrawLine(renderer,
                                       points[i - 1].first.x + w, points[i - 1].first.y + h,
                                       points[i].first.x + w, points[i].first.y + h);
                }
            }
        }


        // wrap text
        rebuildWrap();

        // Calculate max number of lines that fit inside slide height (with 10px padding)
        int maxVisibleLines = (slideh - 20) / charH;

        // render only lines fitting inside the slide
        for (int i = 0; i < (int)wrapped.size() && i < maxVisibleLines; i++) {
            SDL_Color textColor = {0, 0, 0, 255};
            SDL_Surface *surf = TTF_RenderText_Blended(font, wrapped[i].text.c_str(), textColor);
            if (!surf) continue;
            SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
            SDL_Rect textRect = {slidex + 10, slidey + 10 + i * charH, surf->w, surf->h};
            SDL_RenderCopy(renderer, tex, NULL, &textRect);
            SDL_FreeSurface(surf);
            SDL_DestroyTexture(tex);
        }

        // draw cursor only if visible inside slide
        if (visualRow >= 0 && visualRow < (int)wrapped.size() && visualRow < maxVisibleLines) {
            int textW = 0;
            if (visualCol > 0) {
                TTF_SizeText(font, wrapped[visualRow].text.substr(0, visualCol).c_str(), &textW, NULL);
            }
            int cursorX = slidex + 10 + textW;
            int cursorY = slidey + 10 + visualRow * charH;
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderDrawLine(renderer, cursorX, cursorY, cursorX, cursorY + charH);
        }
        renderPhotos(renderer, slidex, slidey, slidew, slideh);
        for (auto& d : diagrams) {
            renderDiagram(renderer, d);
        }

    }
};

#endif //PROJECT3_SLIDE_H
