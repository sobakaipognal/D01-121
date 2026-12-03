#ifndef SNAKE_H
#define SNAKE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <ncurses/ncurses.h>

#define MIN_Y 2

enum {LEFT, UP, RIGHT, DOWN, STOP_GAME = KEY_F(10)};
enum {MAX_TAIL_SIZE = 100, START_TAIL_SIZE = 3,
      MAX_FOOD_SIZE = 1, FOOD_EXPIRE_SECONDS = 10};

struct control_buttons
{
    int down;
    int up;
    int left;
    int right;
};

extern struct control_buttons default_controls[];

typedef struct tail_t
{
    int x;
    int y;
} tail_t;

typedef struct snake_t
{
    int x;
    int y;
    int direction;
    size_t tsize; // Количество сегментов хвоста без головы.
    tail_t *tail;
    struct control_buttons controls;
    int width;
    int height;
} snake_t;

typedef struct food
{
    int x;
    int y;
    time_t put_time;
    char point;
    uint8_t enable;
} food_t;

void initTail(tail_t t[], size_t size);
void initHead(snake_t *head, int x, int y);
void initSnake(snake_t *head, size_t size, int x, int y);

void initFood(food_t f[], size_t size);
bool putFoodSeed(food_t *seed, const snake_t *snake,
                 const food_t *food, size_t number_seeds);
bool putSeed(food_t *food, size_t number_seeds, const snake_t *snake);
bool refreshSeed(food_t *food, size_t number_seeds, const snake_t *snake);
bool haveEat(snake_t *head, food_t *food);

void go(snake_t *head);
int checkDirection(snake_t *snake, int32_t key);
void changeDirection(snake_t *snake, int32_t key);
void goTail(snake_t *head);
int isCrush(snake_t *snake);

#endif
