#include <stdio.h>
#include <stdbool.h>

#include "SDL2/SDL.h"
#include "text.h"

void draw_rect(RECT* rect,uint32_t color,SDL_Surface* surface){
    SDL_FillRect(
    surface,&(SDL_Rect){ rect->x,rect->y,rect->w,rect->h},color);
}

int W_WIDTH = 900;
int W_HEIGHT = 600;

int main(int argc,char** argv){
    if(SDL_Init(SDL_INIT_VIDEO)!=0) return 1;
    
    SDL_Window* window = SDL_CreateWindow(
        "Window",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        W_WIDTH,W_HEIGHT,
        SDL_WINDOW_RESIZABLE
    );

    if(!window){ SDL_Quit();return 1;};

    SDL_Surface* surface = SDL_GetWindowSurface(window);

    FONT_DATA* font = GET_FONT_DATA("./assets/font.txt");

    TEXT text_a = (TEXT){
        .buffer = "Hello World!\nHOW ARE YOU DOING?!",
        .color = 0xFFCDD6F4,
        .font = font,
        .font_size = 30,
        .rect = (RECT){100,100,500,100},
        .FLAGS = WRAP | CLIP | CENTER_X | CENTER_Y
    };

    SET_TEXT_DIMENSIONS(&text_a);

    TEXT text_b = (TEXT){
        .buffer = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\n"
        "abcdefghijklmnopqrstuvwxyz",
        .color = 0xFF263238,
        .font = font,
        .font_size = 20,
        .rect = (RECT){200,320,500,180},
        .FLAGS = WRAP | CLIP | CENTER_X | CENTER_Y
    };

    TEXT text_c = (TEXT){
        .buffer = "GOOD LUCK!\n"
        "2026 12 16",
        .color = 0xFF22FF22,
        .font = font,
        .rect = (RECT){650,250,0,0},
        .font_size = 20
    };

    SET_TEXT_DIMENSIONS(&text_b);

    bool running = true;
    SDL_Event e;
    while(running){
        while(SDL_PollEvent(&e)){
            switch (e.type){
                case SDL_QUIT:
                    running = false;
                    break;
                case SDL_WINDOWEVENT:
                    if(e.window.event==SDL_WINDOWEVENT_RESIZED){
                        surface = SDL_GetWindowSurface(window);
                    }

                    break;
            }
        }

        draw_rect(&text_a.rect,0xFF263A5A,surface);
        DRAW_TEXT(&text_a,surface);

        draw_rect(&text_b.rect,0xFFE8EDF2,surface);
        DRAW_TEXT(&text_b,surface);

        DRAW_TEXT(&text_c,surface);

        SDL_UpdateWindowSurface(window);

        SDL_Delay(16);
    }

    DESTROY_FONT_DATA(font);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}