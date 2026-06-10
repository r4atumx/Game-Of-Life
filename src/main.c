#include<SDL3/SDL.h>
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include <stdbool.h>

//For grid
#define Width 1000
#define Height 1000

#define White 255, 255, 255 ,255
#define Black 0, 0, 0, 255
//Lenght of every cell. Every cell is a Square
#define length 40

//Later will be used -- Storing the screen size
int ScreenWidth, ScreenHeight;

//Cell Alive or Dead. Also column and row numbers
int cols = Width / length;
int rows = Height / length;
int* cell_state = NULL;
int* next_state = NULL;

//Cell Crodinates
typedef struct
{
    int x;
    int y;
} cellindxm;

//window setup
void windowcolor(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, Black);
    SDL_RenderClear(renderer);
}

//Conways Game Of Life Simulation

// This function Renders the Main grid
void simulate(SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(renderer, White);
    int grid_width = cols * length;
    int grid_height = rows * length;

    int offset_x =
        (ScreenWidth - grid_width) / 2;//For centering the grid acrros the screen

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

            //Fill cell if active
            if (cell_state[index] == 1)
            {
                SDL_RenderFillRect(renderer, &rect);
            }

            //Grid outline
            SDL_RenderRect(renderer, &rect);
        }
    }
}

// This function counts the Total alive cells near the target cell
int Neighbour_Counting(int x, int y) {
    int count = 0;
    for(int j = -1; j <= 1; j++) {
        for(int i = -1; i <= 1; i++) {//This 2 nested loops will generate the neighbouring cordiante of a target cell
            if(i == 0 && j == 0) {
                continue;
            }
            int a = x + i;
            int b = y + j;
            if (a >= 0 && a < cols &&
               b >= 0 && b < rows ){
                count = count + cell_state[b * cols + a];//If neighbouring cells are all 1s and have 2 neighbouring cells then the count would be 2 and so on!
               } 
        }
    }
    return count;
}

// This funciton update's the State of a cell by checking the count and applying The rules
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
    //Converting the future state of the cell to present state
    int* temp = cell_state;
    cell_state = next_state;
    next_state = temp;
}

// This a Feature I added so that If every cell is dead then the simulation stops automatically
bool check_empty_grid() {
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
    int delay = 100;//For changing the speed of the simulation
    while(running) {
        
        while(SDL_PollEvent(&event)) {
            switch (event.type){
            case SDL_EVENT_KEY_DOWN :
                //keyboard input handling
                switch(event.key.key){
                    case SDLK_K :// Killing the program
                        running = false;
                        break;
                case SDLK_RETURN: // Stopping the program
                  playing = !playing;
                break;
                //Changing the simulation speed
                case SDLK_UP://Speeding up
                    if(delay > 100) {
                        delay -= 100;
                        printf("%d\n", delay);
                    } else continue;
                    break;
                
                case SDLK_DOWN://Speeding down
                    if(delay < 2000) {
                        delay += 100;
                        printf("%d\n", delay);
                    } else continue;
                    break;
                
            }break;
            
            //Mouse input handling
            case SDL_EVENT_MOUSE_BUTTON_DOWN:// This will fill a cell a cell is pressed using mouse
        {
            if (!playing)//when the program is not running
            {
                int grid_width = cols * length;
                int grid_height = rows * length;

                int offset_x = (ScreenWidth - grid_width) / 2;
                int offset_y = (ScreenHeight - grid_height) / 2;

                int x = (event.button.x - offset_x) / length;
                int y = (event.button.y - offset_y) / length;

                if (x >= 0 && x < cols && y >= 0 && y < rows)
                {
                    int index = y * cols + x;
                    cell_state[index] = !cell_state[index];
                }
            }
        }
            break;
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
    //Initializing SDL
    SDL_Init(SDL_INIT_VIDEO);
    //Creating SDL window , renderer, event Handler.
    SDL_Window* window = SDL_CreateWindow("Game Of Life!", 0, 0, SDL_WINDOW_FULLSCREEN);
    SDL_GetWindowSize(window, &ScreenWidth, &ScreenHeight);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    SDL_Event event;
    //calling the game funcion
    game_of_life(renderer, event);
    //Quiting SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
   
    return 0;
}