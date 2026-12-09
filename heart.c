// 2026-12-09  heart.c

#ifdef _MSC_VER
    #define _CRT_SECURE_NO_WARNINGS
#endif

#ifdef _WIN32
    #include <windows.h>
#else
    #include <time.h>
    #include <errno.h>
#endif

void sleep_ms(int milliseconds)
{
    if (milliseconds <= 0) {
        return;
    }

#ifdef _WIN32
    Sleep(milliseconds);
#else
    struct timespec ts;
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000L;
    while (nanosleep(&ts, &ts) == -1 && errno == EINTR) {
        /* void */;
    }
#endif
}

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// -------- parameters, modifiable --------

#define COL_SIZE  RECOMMENDED_COL_SIZE   // odd number would be better
#define FPS  100

#define HEART_SIZE_BASE  0.25
#define HEART_SIZE_INTERNAL  0.4
#define HEART_SIZE_EXTERNAL  0.2

#define WAVE_SPEED  1.25
#define WAVE_WIDTH  0.3

#define BEAT_FREQ  5.0
#define BEAT_SIZE_INCRESE_RATE  0.3

#define PLAY_SECONDS  30

// -------- parameters, not modifiable --------

#define SIX_SEVEN  67
#define RECOMMENDED_COL_SIZE  ((size_t) SIX_SEVEN + SIX_SEVEN / 2 / 2)
#define ROW_SIZE  (COL_SIZE / 2)
#define BUFFER_SIZE  (50 * COL_SIZE * ROW_SIZE)

// -------- buffer --------

char buffer[BUFFER_SIZE];
size_t buffer_i;

void buffer_reset(void)
{
    buffer_i = 0;
}

void buffer_append_string(const char * s)
{
    const size_t n = strlen(s);
    memcpy(buffer + buffer_i, s, n);
    buffer_i += n;
}

void buffer_append_char(char c)
{
    buffer[buffer_i++] = c;
}

void buffer_draw(void)
{
    fwrite(buffer, sizeof(char), buffer_i, stdout);
}

typedef enum {
    COLOR_BLACK,
    COLOR_WHITE,
    COLOR_MAUVE_PINK,
    COLOR_MAUVE_BORDER
} block_color_e;

void buffer_add_block(block_color_e color)
{
    const char * bg_code = "";

    switch (color) {
    case COLOR_BLACK:
        bg_code = "\033[40m";
        break;
    case COLOR_WHITE:
        bg_code = "\033[47m";
        break;
    case COLOR_MAUVE_PINK:
        bg_code = "\033[48;2;190;72;138m";
        break;
    case COLOR_MAUVE_BORDER:
        bg_code = "\033[48;2;115;36;82m";
        break;
    }

    buffer_append_string(bg_code);
    buffer_append_char(' ');
    buffer_append_string("\033[0m");
}

// -------- control --------

void go_left_top(void)
{
    fputs("\x1b[H", stdout);
}

void draw(double seconds)
{
    /*
     * x in [-1, 1], y in [-1, 1].
     *     if x > 0:
     *         x = -x
     *     k = size;
     *     v = (x / k)**2 + (x / k)(y / k) + (y / k)**2;
     *     if v in [0, 1 - HEART_SIZE_INTERNAL): internal;
     *     if v in [1 - HEART_SIZE_INTERNAL, 1): border line 1;
     *     if v in [1, 1 + HEART_SIZE_EXTERNAL): border line 2;
     *     else: draw background.
     */
    buffer_reset();
    const double size_factor = 1.0 + fabs(sin(seconds * BEAT_FREQ)) * BEAT_SIZE_INCRESE_RATE;
    for (size_t i = 0; i < ROW_SIZE; ++i) {
        for (size_t j = 0; j < COL_SIZE; ++j) {
            const double x = j * 2.0 / (double) (int) COL_SIZE - 1;
            const double y = 1 - i * 4.0 / (double) (int) COL_SIZE;
            const double x_q = -fabs(x / HEART_SIZE_BASE / size_factor);
            const double y_q = y / HEART_SIZE_BASE / size_factor;
            const double v = x_q * x_q + x_q * y_q + y_q * y_q;
            if (v < 1 - HEART_SIZE_INTERNAL) {
                buffer_add_block(COLOR_WHITE);
            } else if (v < 1) {
                buffer_add_block(COLOR_MAUVE_PINK);
            } else if (v < 1 + HEART_SIZE_EXTERNAL) {
                buffer_add_block(COLOR_MAUVE_BORDER);
            } else {
                // draw background
                const double sqdist = x * x + y * y;
                if (remainder(sqdist - seconds * WAVE_SPEED, WAVE_WIDTH) < 0) {
                    buffer_add_block(COLOR_WHITE);
                }
                else {
                    buffer_add_block(COLOR_MAUVE_PINK);
                }
            }
        }
        buffer_append_char('\n');
    }
    go_left_top();
    buffer_draw();
    fflush(stdout);
}

// -------- main --------

int main(void)
{
    // `i` is frame count
    for (unsigned i = 0; i < PLAY_SECONDS * FPS; ++i) {
        draw(i * 1.0 / FPS);
        fflush(stdout);
        sleep_ms(1000 / FPS);
    }
}
