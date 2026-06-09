#include<SDL3/SDL.h>
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include <stdbool.h>

#define Width 1000
#define Height 1000

#define White 255, 255, 255 ,255
#define Black 0, 0, 0, 255
#define length 40

int ScreenWidth, ScreenHeight;

int cols = Width / length;
int rows = Height / length;
int* cell_state = NULL;
int* next_state = NULL;

typedef struct
{
    int x;
    int y;
} cellindxm;

void windowcolor(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, Black);
    SDL_RenderClear(renderer);
}


//Conways Game Of Life Simulation
void simulate(SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(renderer, White);
    int grid_width = cols * length;
    int grid_height = rows * length;

    int offset_x =
        (ScreenWidth - grid_width) / 2;

    int offset_y =
        (ScreenHeight - grid_height) / 2;
    for (int j = 0; j < rows; j++)
    {
        for (int i = 0; i < cols; i++)
        {
            int index = j * cols + i;

            int x = offset_x + i * length;
            int y = offset_y + j * length;

            SDL_FRect rect = { x, y, length, length };

            /* Fill cell if active */
            if (cell_state[index] == 1)
            {
                SDL_RenderFillRect(renderer, &rect);
            }

            /* Grid outline */
            SDL_RenderRect(renderer, &rect);
        }
    }
}

int Neighbour_Counting(int x, int y) {
    int count = 0;
    for(int j = -1; j <= 1; j++) {
        for(int i = -1; i <= 1; i++) {
            if(i == 0 && j == 0) {
                continue;
            }
            int a = x + i;
            int b = y + j;
            if (a >= 0 && a < cols &&
               b >= 0 && b < rows ){
                count = count + cell_state[b * cols + a];
               } 
        }
    }
    return count;
}

void update_game() {
    for(int y = 0; y < rows;y++) {
        for(int x = 0; x < cols;x++) {
            int index = y * cols + x;
            int count = Neighbour_Counting(x, y);
            bool alive = cell_state[index];
            if(alive) {
                if(count < 2 || count > 3){
                    next_state[index] = 0;
                }else{
                    next_state[index] = 1;
                }
            }else {
                if(count == 3) {
                    next_state[index] = 1;
                }else {
                    next_state[index] = 0;
                }
            }
        }
    }
    int* temp = cell_state;
    cell_state = next_state;
    next_state = temp;
}

bool check_empty_grid() {
    int count = 0;
    for(int y = 0; y < rows; y++) {
        for (int x = 0; x < cols;x++) {
            if(cell_state[y * cols + x] == 1) {
                return false;
            }
        }
    }
    return true;
}

void game_of_life(SDL_Renderer* renderer, SDL_Event event) {
     //state's of cells - Alive or Dead
    cell_state = calloc(rows * cols, sizeof(int));
    next_state = calloc(rows * cols, sizeof(int));


    windowcolor(renderer);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    bool running = true;
    bool playing = false;
    int delay = 100;
    while(running) {
        
        while(SDL_PollEvent(&event)) {
            //Stop program
            if(event.type == SDL_EVENT_KEY_DOWN){
                    if(event.key.key == SDLK_K){
                    running = false;
                    }
                }
            //keyboard
            if(event.type == SDL_EVENT_KEY_DOWN){
                if(event.key.key == SDLK_RETURN){
                  playing = !playing;
                }
                if(event.key.key == SDLK_UP) {
                    if(delay > 100) {
                        delay -= 100;
                        printf("%d\n", delay);
                    }else continue;
                }
                if(event.key.key == SDLK_DOWN) {
                    if(delay <= 2000) {
                        delay += 100;
                        printf("%d\n", delay);
                    }else continue;
                }
            }
            //Mouse
            if(event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && !playing)
                {
                    int grid_width = cols * length;
                    int grid_height = rows * length;

                    int offset_x =
                    (ScreenWidth - grid_width) / 2;

                    int offset_y =
                    (ScreenHeight - grid_height) / 2;

                    int x =
                    (event.button.x - offset_x) / length;

                    int y =
                    (event.button.y - offset_y) / length;

                    if(x >= 0 && x < cols && y >= 0 && y < rows)
                    {
                        int index = y * cols + x;
                        cell_state[index] = !cell_state[index];
                    }
                }    
        }
        SDL_SetRenderDrawColor(renderer, 0,0,0,255);
        SDL_RenderClear(renderer);
        
        if(playing) {
            update_game();
            if(check_empty_grid()) {
                playing = false;
            }
        }
        
        
        simulate(renderer);
        SDL_RenderPresent(renderer);
        SDL_Delay(delay);      
    }
}


int main() {
    
    SDL_Init(SDL_INIT_VIDEO);
    
    SDL_Window* window = SDL_CreateWindow("Game Of Life!", 0, 0, SDL_WINDOW_FULLSCREEN);
    SDL_GetWindowSize(window, &ScreenWidth, &ScreenHeight);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    SDL_Event event;

    game_of_life(renderer, event);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
   
    return 0;
}