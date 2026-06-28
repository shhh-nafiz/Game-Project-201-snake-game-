#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define GRID_SIZE 20
#define MAX_SNAKE_LENGTH 100

typedef enum {
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef struct {
    float x, y;
} Position;

typedef struct {
    Position segments[MAX_SNAKE_LENGTH];
    int length;
    Direction dir;
} Snake;

Position food;
int score = 0;

void init_snake(Snake* snake) {
    snake->length = 3; 
    snake->dir = DIR_RIGHT;
    snake->segments[0].x = 400; snake->segments[0].y = 300; 
    snake->segments[1].x = 380; snake->segments[1].y = 300; 
    snake->segments[2].x = 360; snake->segments[2].y = 300; 
}

void spawn_food(Snake* snake) {
    int cols = WINDOW_WIDTH / GRID_SIZE;
    int rows = WINDOW_HEIGHT / GRID_SIZE;
    food.x = (rand() % cols) * GRID_SIZE;
    food.y = (rand() % rows) * GRID_SIZE;
}

bool check_collision(Position p1, Position p2) {
    return (p1.x == p2.x && p1.y == p2.y);
}

void update_snake(Snake* snake) {
    for (int i = snake->length - 1; i > 0; i--) {
        snake->segments[i] = snake->segments[i - 1];
    }

    switch (snake->dir) {
        case DIR_UP:    snake->segments[0].y -= GRID_SIZE; break;
        case DIR_DOWN:  snake->segments[0].y += GRID_SIZE; break;
        case DIR_LEFT:  snake->segments[0].x -= GRID_SIZE; break;
        case DIR_RIGHT: snake->segments[0].x += GRID_SIZE; break;
    }
}

int main(int argc, char* argv[]) {
    srand((unsigned int)time(NULL));

    if (SDL_Init(SDL_INIT_VIDEO) == false) {
        SDL_Log("SDL Initialization failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;
    if (SDL_CreateWindowAndRenderer("Snake Game", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer) == false) {
        SDL_Log("Window/Renderer creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    bool is_running = true;
    SDL_Event event;
    
    Snake snake;
    init_snake(&snake);
    spawn_food(&snake);
    
    uint64_t last_move_time = SDL_GetTicks();
    uint64_t move_delay = 150;

    while (is_running) {       
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                is_running = false;
            }
            else if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.key) { 
                    case SDLK_UP:    if (snake.dir != DIR_DOWN) snake.dir = DIR_UP; break;
                    case SDLK_DOWN:  if (snake.dir != DIR_UP)   snake.dir = DIR_DOWN; break;
                    case SDLK_LEFT:  if (snake.dir != DIR_RIGHT)snake.dir = DIR_LEFT; break;
                    case SDLK_RIGHT: if (snake.dir != DIR_LEFT) snake.dir = DIR_RIGHT; break;
                }
            }
        }

        uint64_t current_time = SDL_GetTicks();
        if (current_time - last_move_time >= move_delay) {
            update_snake(&snake);

            if (check_collision(snake.segments[0], food)) {
                if (snake.length < MAX_SNAKE_LENGTH) {
                    snake.length++;
                }
                score += 10;
                SDL_Log("Score: %d", score);
                spawn_food(&snake);
            }

            last_move_time = current_time;
        }

        SDL_SetRenderDrawColor(renderer, 0.08f, 0.08f, 0.08f, 1.0f); 
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 1.0f, 0.23f, 0.23f, 1.0f);
        SDL_FRect food_rect = { food.x, food.y, GRID_SIZE, GRID_SIZE };
        SDL_RenderFillRect(renderer, &food_rect);

        SDL_SetRenderDrawColor(renderer, 0.0f, 1.0f, 0.0f, 1.0f);
        for (int i = 0; i < snake.length; i++) {
            SDL_FRect segment_rect = { 
                snake.segments[i].x + 1, 
                snake.segments[i].y + 1, 
                GRID_SIZE - 2, 
                GRID_SIZE - 2 
            };
            SDL_RenderFillRect(renderer, &segment_rect);
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}