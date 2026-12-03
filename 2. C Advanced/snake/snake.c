#include "snake.h"
#include <stdlib.h>

#define CONTROLS_ARR_SIZE (sizeof(default_controls) / sizeof(default_controls[0]))

struct control_buttons default_controls[] = {
    {KEY_DOWN, KEY_UP, KEY_LEFT, KEY_RIGHT},
    {'S', 'W', 'A', 'D'},
    {'s', 'w', 'a', 'd'}
};

void initTail(tail_t t[], size_t size)
{
    for (size_t i = 0; i < size; ++i)
        t[i] = (tail_t){-1, -1};
}

void initHead(snake_t *head, int x, int y)
{
    head->x = x;
    head->y = y;
    head->direction = RIGHT;
}

void initSnake(snake_t *head, size_t size, int x, int y)
{
    *head = (snake_t){0};
    getmaxyx(stdscr, head->height, head->width);
    initHead(head, x, y);
    head->controls = default_controls[0];
    head->tail = malloc(MAX_TAIL_SIZE * sizeof(*head->tail));
    if (head->tail == NULL)
        return;

    initTail(head->tail, MAX_TAIL_SIZE);
    head->tsize = size > MAX_TAIL_SIZE ? MAX_TAIL_SIZE : size;
    for (size_t i = 0; i < head->tsize; ++i)
    {
        int tail_x = (x - (int)i - 1) % head->width;
        if (tail_x < 0)
            tail_x += head->width;
        head->tail[i] = (tail_t){tail_x, y};
    }
}

void initFood(food_t food[], size_t size)
{
    for (size_t i = 0; i < size; ++i)
        food[i] = (food_t){0};
}

static bool occupied(int x, int y, const snake_t *snake,
                     const food_t *food, size_t number_seeds)
{
    if (snake->x == x && snake->y == y)
        return true;

    for (size_t i = 0; i < snake->tsize; ++i)
        if (snake->tail[i].x == x && snake->tail[i].y == y)
            return true;

    for (size_t i = 0; i < number_seeds; ++i)
        if (food[i].enable && food[i].x == x && food[i].y == y)
            return true;

    return false;
}

bool putFoodSeed(food_t *seed, const snake_t *snake,
                 const food_t *food, size_t number_seeds)
{
    seed->enable = 0;
    size_t free_cells = 0;
    for (int y = MIN_Y; y < snake->height; ++y)
        for (int x = 0; x < snake->width; ++x)
            if (!occupied(x, y, snake, food, number_seeds))
                ++free_cells;

    if (free_cells == 0)
        return false;

    size_t target = (size_t)rand() % free_cells;
    for (int y = MIN_Y; y < snake->height; ++y)
    {
        for (int x = 0; x < snake->width; ++x)
        {
            if (occupied(x, y, snake, food, number_seeds))
                continue;
            if (target == 0)
            {
                *seed = (food_t){x, y, time(NULL), '$', 1};
                return true;
            }
            --target;
        }
    }
    return false;
}

bool putSeed(food_t *food, size_t number_seeds, const snake_t *snake)
{
    for (size_t i = 0; i < number_seeds; ++i)
        if (!putFoodSeed(&food[i], snake, food, number_seeds))
            return false;
    return true;
}

bool refreshSeed(food_t *food, size_t number_seeds, const snake_t *snake)
{
    time_t now = time(NULL);
    for (size_t i = 0; i < number_seeds; ++i)
    {
        if (!food[i].enable || difftime(now, food[i].put_time) >= FOOD_EXPIRE_SECONDS)
            if (!putFoodSeed(&food[i], snake, food, number_seeds))
                return false;
    }
    return true;
}

bool haveEat(snake_t *head, food_t *food)
{
    if (!food->enable || head->x != food->x || head->y != food->y)
        return false;

    food->enable = 0;
    if (head->tsize < MAX_TAIL_SIZE)
        ++head->tsize;
    return true;
}

void go(snake_t *head)
{
    switch (head->direction)
    {
    case LEFT:
        --head->x;
        break;
    case RIGHT:
        ++head->x;
        break;
    case UP:
        --head->y;
        break;
    case DOWN:
        ++head->y;
        break;
    }

    if (head->x < 0)
        head->x = head->width - 1;
    else if (head->x >= head->width)
        head->x = 0;

    if (head->y < MIN_Y)
        head->y = head->height - 1;
    else if (head->y >= head->height)
        head->y = MIN_Y;
}

int checkDirection(snake_t *snake, int32_t key)
{
    for (size_t i = 0; i < CONTROLS_ARR_SIZE; ++i)
    {
        if ((key == default_controls[i].down && snake->direction == UP) ||
            (key == default_controls[i].up && snake->direction == DOWN) ||
            (key == default_controls[i].right && snake->direction == LEFT) ||
            (key == default_controls[i].left && snake->direction == RIGHT))
            return 0;
    }
    return 1;
}

void changeDirection(snake_t *snake, int32_t key)
{
    if (!checkDirection(snake, key))
        return;

    for (size_t i = 0; i < CONTROLS_ARR_SIZE; ++i)
    {
        if (key == default_controls[i].down)
            snake->direction = DOWN;
        else if (key == default_controls[i].up)
            snake->direction = UP;
        else if (key == default_controls[i].right)
            snake->direction = RIGHT;
        else if (key == default_controls[i].left)
            snake->direction = LEFT;
    }
}

void goTail(snake_t *head)
{
    // Сохраняем освободившийся кончик для роста при поедании еды.
    size_t last = head->tsize < MAX_TAIL_SIZE ? head->tsize : MAX_TAIL_SIZE - 1;
    for (size_t i = last; i > 0; --i)
        head->tail[i] = head->tail[i - 1];
    head->tail[0] = (tail_t){head->x, head->y};
}

int isCrush(snake_t *snake)
{
    for (size_t i = 0; i < snake->tsize; ++i)
        if (snake->x == snake->tail[i].x && snake->y == snake->tail[i].y)
            return 1;
    return 0;
}
