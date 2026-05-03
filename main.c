#include <SDL2/SDL.h>
#include <stdbool.h>
#include <math.h>

#define MAX_UNITS 10
#define UNIT_RADIUS 16
#define WINDOW_W 800
#define WINDOW_H 600

typedef struct { float x, y; } Vec2;

typedef struct {
    Vec2 pos;
    Vec2 target;
    float speed;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int unit_count;
    Unit *selected;
    bool running;
} GameState;

void spawn_units(GameState *game) {
    game->running = true;
    game->unit_count = 5;
    for (int i = 0; i < game->unit_count; i++) {
        game->units[i].pos    = (Vec2){ 100.0f + i * 120.0f, 300.0f };
        game->units[i].target = game->units[i].pos;
        game->units[i].speed  = 2.0f;
    }
}

void try_select_unit(GameState *game, int mx, int my) {
    game->selected = NULL;
    for (int i = 0; i < game->unit_count; i++) {
        Unit *u = &game->units[i];
        float dx = u->pos.x - mx;
        float dy = u->pos.y - my;
        if (dx*dx + dy*dy < UNIT_RADIUS*UNIT_RADIUS)
            game->selected = u;
    }
}

void handle_input(GameState *game) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) game->running = false;

        if (e.type == SDL_MOUSEBUTTONDOWN) {
            if (e.button.button == SDL_BUTTON_LEFT)
                try_select_unit(game, e.button.x, e.button.y);

            if (e.button.button == SDL_BUTTON_RIGHT && game->selected != NULL)
                game->selected->target = (Vec2){ (float)e.button.x, (float)e.button.y };
        }
    }
}

void update(GameState *game) {
    for (int i = 0; i < game->unit_count; i++) {
        Unit *u = &game->units[i];
        float dx = u->target.x - u->pos.x;
        float dy = u->target.y - u->pos.y;
        float dist = sqrtf(dx*dx + dy*dy);
        if (dist > 1.0f) {
            u->pos.x += (dx / dist) * u->speed;
            u->pos.y += (dy / dist) * u->speed;
        }
    }
}

void render(SDL_Renderer *r, GameState *game) {
    SDL_SetRenderDrawColor(r, 30, 30, 30, 255);
    SDL_RenderClear(r);

    for (int i = 0; i < game->unit_count; i++) {
        Unit *u = &game->units[i];
        SDL_SetRenderDrawColor(r,
            u == game->selected ?   0 : 200,
            u == game->selected ? 255 : 200,
            0, 255);
        SDL_Rect rect = {
            (int)(u->pos.x - UNIT_RADIUS), (int)(u->pos.y - UNIT_RADIUS),
            UNIT_RADIUS*2, UNIT_RADIUS*2
        };
        SDL_RenderFillRect(r, &rect);
    }

    SDL_RenderPresent(r);
}

int main(void) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window   *window   = SDL_CreateWindow("Game",
                                 SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                 WINDOW_W, WINDOW_H, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    GameState game = {0};
    spawn_units(&game);

    while (game.running) {
        handle_input(&game);
        update(&game);
        render(renderer, &game);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
