#include <ncurses.h>

#include "objects.h"

const Tetromino TETROMINOES[7] = {
    /*
        0000
        1111
        0000
    */
    {.shape = {{0, 0, 0, 0}, {1, 1, 1, 1}, {0, 0, 0, 0}},
     .width = 4,
     .height = 3,
     .color = COLOR_MY_RED},
    /*
     100
     111
     000
 */
    {.shape = {{1, 0, 0}, {1, 1, 1}, {0, 0, 0}},
     .width = 3,
     .height = 3,
     .color = COLOR_ORANGE},
    /*
     001
     111
     000
 */
    {.shape = {{0, 0, 1}, {1, 1, 1}, {0, 0, 0}},
     .width = 3,
     .height = 3,
     .color = COLOR_YELLOW},
    /*
     11
     11
 */
    {.shape = {{1, 1}, {1, 1}}, .width = 2, .height = 2, .color = COLOR_PINK},
    /*
     011
     110
 */
    {.shape = {{0, 1, 1}, {1, 1, 0}},
     .width = 3,
     .height = 2,
     .color = COLOR_GREEN},
    /*
     010
     111
     000
 */
    {.shape = {{0, 1, 0}, {1, 1, 1}, {0, 0, 0}},
     .width = 3,
     .height = 3,
     .color = COLOR_BLUE},
    /*
     110
     011
 */
    {.shape = {{1, 1, 0}, {0, 1, 1}},
     .width = 3,
     .height = 2,
     .color = COLOR_MAGENTA}};