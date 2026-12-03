#include "snake.h"
#include <stdio.h>
#include <stdlib.h>

#define DELAY_MS 100
#define MIN_WIDTH 40
#define MIN_HEIGHT 10

static void drawGame(const snake_t *snake, const food_t *food,
                     bool paused, bool finished, bool won)
{
    erase();
    mvprintw(0, 0, "Score %d | Arrows/WASD | P pause", (int)snake->tsize - START_TAIL_SIZE);
    mvprintw(1, 0, "R restart | Q/F10 exit");

    for (size_t i = 0; i < MAX_FOOD_SIZE; ++i)
        if (food[i].enable)
            mvaddch(food[i].y, food[i].x, (chtype)food[i].point);

    for (size_t i = 0; i < snake->tsize; ++i)
        mvaddch(snake->tail[i].y, snake->tail[i].x, '*');
    mvaddch(snake->y, snake->x, '@');

    if (finished)
        mvprintw(1, 0, "%s | R restart | Q/F10 exit", won ? "You won!" : "Game over!");
    else if (paused)
        mvprintw(1, 0, "Paused | P resume | R restart | Q exit");
    refresh();
}

int main(void)
{
    if (initscr() == NULL)
    {
        fprintf(stderr, "Cannot initialize terminal.\n");
        return EXIT_FAILURE;
    }

    keypad(stdscr, TRUE);
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    srand((unsigned int)time(NULL));

    bool quit = false;
    while (!quit)
    {
        int height, width;
        getmaxyx(stdscr, height, width);
        if (width < MIN_WIDTH || height < MIN_HEIGHT)
        {
            erase();
            mvprintw(0, 0, "Resize to at least %dx%d. Q exits.", MIN_WIDTH, MIN_HEIGHT);
            refresh();
            int key = getch();
            quit = key == 'q' || key == 'Q' || key == STOP_GAME;
            napms(DELAY_MS);
            continue;
        }

        snake_t snake;
        food_t food[MAX_FOOD_SIZE];
        initSnake(&snake, START_TAIL_SIZE, width / 2, MIN_Y + (height - MIN_Y) / 2);
        if (snake.tail == NULL)
        {
            endwin();
            fprintf(stderr, "Cannot allocate snake tail.\n");
            return EXIT_FAILURE;
        }
        initFood(food, MAX_FOOD_SIZE);
        bool won = !putSeed(food, MAX_FOOD_SIZE, &snake);
        bool finished = won;
        bool paused = false;
        bool restart = false;

        while (!quit && !restart)
        {
            getmaxyx(stdscr, height, width);
            bool fits = width >= snake.width && height >= snake.height;
            if (fits)
                drawGame(&snake, food, paused, finished, won);
            else
            {
                erase();
                mvprintw(0, 0, "Restore %dx%d or press R. Q exits.", snake.width, snake.height);
                refresh();
            }

            // Ожидание не расходует процессор на пустой цикл.
            napms(DELAY_MS);
            bool turned = false;
            int key;
            while ((key = getch()) != ERR)
            {
                if (key == 'q' || key == 'Q' || key == STOP_GAME)
                {
                    quit = true;
                    break;
                }
                if (key == 'r' || key == 'R')
                {
                    restart = true;
                    break;
                }
                if (key == 'p' || key == 'P')
                    paused = !paused;
                if (!turned && !paused && !finished && fits)
                {
                    int previous_direction = snake.direction;
                    changeDirection(&snake, key);
                    turned = snake.direction != previous_direction;
                }
            }

            // Размер мог измениться во время ожидания ввода.
            getmaxyx(stdscr, height, width);
            if (quit || restart || paused || finished ||
                width < snake.width || height < snake.height)
                continue;

            goTail(&snake);
            go(&snake);
            for (size_t i = 0; i < MAX_FOOD_SIZE; ++i)
                haveEat(&snake, &food[i]);

            if (isCrush(&snake))
                finished = true;
            else if (snake.tsize == MAX_TAIL_SIZE || !refreshSeed(food, MAX_FOOD_SIZE, &snake))
            {
                won = true;
                finished = true;
            }
        }
        free(snake.tail);
    }

    endwin();
    return EXIT_SUCCESS;
}
