// /*** includes ***/
//
// #include <ctype.h>
// #include <errno.h>
// #include <stdint.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <termios.h>
// #include <unistd.h>
//
// /*** data ***/
//
// struct termios orig_termios;
//
// typedef uint8_t u8;
//
// // #define STR8_LIT(s) (string8){(u8*)(s), sizeof((s)) - 1}
// #define STR8_LIT(s)  (u8*)(s), (sizeof((s)) - 1)
//
//
// /*** terminal ***/
//
// void die(const char *s) {
//     perror(s);
//     exit(1);
// }
//
// void disableRawMode() {
//     if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1)
//     die("tcsetattr");
// }
//
// void enableRawMode() {
//     if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) die("tcgetattr");
//     atexit(disableRawMode);
//
//     struct termios raw = orig_termios;
//     raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
//     raw.c_oflag &= ~(OPOST);
//     raw.c_cflag |= (CS8);
//     raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
//     raw.c_cc[VMIN] = 0;
//     raw.c_cc[VTIME] = 1;
//
//     if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("tcsetattr");
// }
//
// /*** init ***/
//
// int main() {
//     enableRawMode();
//
//     // term_write(term, STR8_LIT("\x1b[2J\x1b[H"));
//     write(STDOUT_FILENO, STR8_LIT("\x1b[2J\x1b[H"));
//     while (1) {
//         char c = '\0';
//         if (read(STDIN_FILENO, &c, 1) == -1 && errno != EAGAIN) die("read");
//         if (iscntrl(c)) {
//             printf("%d\r\n", c);
//         } else {
//             printf("%d ('%c')\r\n", c, c);
//         }
//         if (c == 'q') break;
//     }
//
//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <termios.h>

struct termios orig_termios;

void die(const char *s) {
  perror(s);
  exit(1);
}

void disable_raw_mode() {
    printf("\033[?1003l");
    printf("\033[?1006l");
    fflush(stdout);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enable_raw_mode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disable_raw_mode);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_iflag &= ~(IXON | ICRNL);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    // printf("\033[?1003h");  // all motion
    // printf("\033[?1006h");  // sgr extended
    printf("\x1b[?1002h");  // only mouse click motion with drag
    printf("\x1b[?1006h");  // sgr extended
    fflush(stdout);
}

int main() {
    enable_raw_mode();

    char c;
    char seq[64];

    struct winsize w;

    if(ioctl(STDIN_FILENO, TIOCGWINSZ, &w) == -1) die("ioctl");
    printf ("lines %d\n", w.ws_row);
    printf ("columns %d\n", w.ws_col);
    while (read(STDIN_FILENO, &c, 1) == 1) {

        if (c == '\033') {
            int i = 0;
            seq[i++] = c;

            while (i < 63 && read(STDIN_FILENO, &seq[i], 1) == 1) {
                if (seq[i] == 'M' || seq[i] == 'm') {
                    seq[i+1] = '\0';
                    break;
                }
                i++;
            }

            int button, x, y;
            char type;

            if (sscanf(seq, "\033[<%d;%d;%d%c", &button, &x, &y, &type) == 4) {

                const char *event = "UNKNOWN";

                if (type == 'm') {
                    event = "RELEASE";
                } else {
                    if (button == 0) event = "LEFT PRESS";
                    else if (button == 1) event = "MIDDLE PRESS";
                    else if (button == 2) event = "RIGHT PRESS";
                    else if (button == 64) event = "SCROLL UP";
                    else if (button == 65) event = "SCROLL DOWN";
                    else if (button >= 32 && button <= 34) event = "DRAG";
                    else if (button == 35) event = "MOVE";
                }

                printf("\r%-15s X:%-4d Y:%-4d Btn:%-3d     ",
                       event, x, y, button);
                fflush(stdout);
            }
        }

        if (c == 'q') break;  // quit on 'q'
    }

    return 0;
}
