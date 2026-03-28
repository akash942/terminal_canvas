// code of a-star_visualizer up until i have a drawing board
#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include <string.h>
#include<unistd.h>
#include<termios.h>
#include<ctype.h>
#include<errno.h>
#include<sys/ioctl.h>
#include<fcntl.h>


typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef i32 b32; // good for cpu cache alignment

typedef float f32;
typedef double f64;

typedef struct {
    u8* str;
    u64 size;
} string8;

#define STR8_LIT(s) (string8){(u8*)(s), sizeof((s)) - 1}
#define STR8_FMT(s8) (int)(s8).size, (s8).str
#define MIN(a,b) (a) < (b) ? (a) : (b)
// #define HEIGHT 16
// #define WIDTH 16 

// string8 substr(string8 str, u64 start, u64 end);
// void enableRawMode();
// void disableRawMode();
// void die(const char *s);

typedef struct {
    struct termios orig_termios;
    u32 buf_capacity;
    u32 buf_size;
    u8* buf;
} term_context;

typedef struct {
    u8 r, g, b;
} win_col;

typedef struct {
    // u8 c;// why do i need a char if all i want to draw is a space
    string8 cell;
    win_col fg_col;
    win_col bg_col;
} win_tile;

typedef struct{
    u32 width, height;
    win_tile* data;
} win_buf;

typedef struct {
    u32 mouse_key;
    u32 x,y;
    u8 pressed;

} mouse_evt;

term_context* term_create(u32 capacity);
void term_quit(term_context* term);
u32 term_read(term_context* term, u8* keys, u32 capacity);
void term_write(term_context* term, string8 str);
void term_write_c(term_context* term, u8 c);
void term_flush(term_context* term);

//some color helpers:
void set_col(term_context* term, win_col c, b32 fg);
b32 col_eq(win_col a, win_col b);

void die(const char *s) {
  perror(s);
  exit(1);
}

//NOTE: we have to write "\r\n" everytime for a newline since we have disabled carriage return('\r') on newlines('\n')
//)
//)

int main(void){

    term_context* term = term_create(1 << 20);
    struct winsize w;

    if(ioctl(STDIN_FILENO, TIOCGWINSZ, &w) == -1) die("ioctl");

    win_buf win = {.width = w.ws_col/2 , .height = w.ws_row, .data = (win_tile*)malloc(sizeof(win_tile)*w.ws_col*w.ws_row)};
    i32 term_fd = open("/dev/pts/0", O_WRONLY);
    if(term_fd == -1) die("open");

    u8 buf[100];
    set_col(term, (win_col){255, 0, 0}, 0);

    for(u32 i = 0; i < win.width * win.height; i++){
        // win.data[i] = {.c = ' ', .bg_col = {255, 0, 0}, .fg_col = {0, 0, 0}};
        // color:


        win.data[i].cell = STR8_LIT("  ");
        win.data[i].bg_col = (win_col){255, 0, 0};
        win.data[i].fg_col = (win_col){0, 0, 0};
    }

    while(1) {
        u8 c = 0;
        if(read(STDIN_FILENO, &c, 1) == -1 && errno != EAGAIN) die("read");

        snprintf(buf, sizeof(buf), "input %c\n", c);
        write(term_fd, buf, sizeof(buf));

        if(c == 'q'){break;}

        //UPDATE:
        //process input:

        if(c == 0X1B){
            u32 idx = 0;
            u8 mouse_event[20];
            mouse_event[idx++] = c;
            mouse_evt mouse_input;

            while(read(STDIN_FILENO, &mouse_event[idx], 1) != -1 && mouse_event[idx] != 'M' && mouse_event[idx] != 'm'){
                idx++;
            }

            // snprintf(mouse_event, sizeof(mouse_event), "input %c\n", c);
            // write(term_fd, mouse_event, sizeof(mouse_event));
            sscanf(mouse_event, "\x1b[<%d;%d;%d%c", &mouse_input.mouse_key, &mouse_input.x, &mouse_input.y, &mouse_input.pressed);

            u8 mouse_input_msg[50];
            snprintf(mouse_input_msg, sizeof(mouse_input_msg), "x: %d, y: %d, pressed: %c, key: %d\n", mouse_input.x, mouse_input.y, mouse_input.pressed, mouse_input.mouse_key);
            write(term_fd, mouse_input_msg, sizeof(mouse_input_msg));

            // format of the mouse input: \x1b[<B;C;RM // B -> button code, C -> column coordinate, R -> row coordinate, M -> mouse press / m -> mouse release
            if(mouse_input.pressed == 'M'){
                switch (mouse_input.mouse_key) {
                    case 32:
                    case 0:

                        u32 cell_idx = mouse_input.x/2 + mouse_input.y * win.width;
                        string8 msg = STR8_LIT("click happened\n");
                        write(term_fd, msg.str, msg.size);

                        // u8 mouse_input_msg[50];
                        // snprintf(mouse_input_msg, sizeof(mouse_input_msg), "x: %d, y: %d, pressed: %c, key: %d", mouse_input.x, mouse_input.y, mouse_input.pressed, mouse_input.mouse_key);
                        // write(term_fd, mouse_input_msg, sizeof(mouse_input_msg));


                        win.data[cell_idx].bg_col = (win_col){.r = 255, .g = 255, .b = 0};
                        break;

                    default:
                        break;
                        
                }
            }


            
           
        }

        // for(u32 i = 0; i < win.width * win.height; i++){
        //     // win.data[i] = {.c = ' ', .bg_col = {255, 0, 0}, .fg_col = {0, 0, 0}};
        //     // color:
        //
        //
        //     win.data[i].cell = STR8_LIT("  ");
        //     win.data[i].bg_col = (win_col){255, 0, 0};
        //     win.data[i].fg_col = (win_col){0, 0, 0};
        // }



        //DRAW:

        term_write(term, STR8_LIT("\x1b[2J\x1b[H"));
        term_write(term, STR8_LIT("\x1b[1;101m")); //enable red color in background
        for(u32 y = 0; y < win.height; y++){
            for(u32 x = 0; x < win.width; x++){

                u32 idx = x + y * win.width;

                // drawing a chess board:
                
                // win_col curr_col = ( ( x%2==0 && y%2==1 ) || ( x%2==1 && y%2==0 ) ) ? (win_col){.r = 255, .g = 255, .b = 255} : (win_col){.r = 0, .g = 0, .b = 0};
                //
                // set_col(term, curr_col, 0);

                // if(x%2==0 && y%2==1){
                //     set_col(term, (win_col){.r = 0, .g = 0, .b = 0}, 0);
                // }

                // term_write(term, STR8_LIT("\x1b[1;101m"));
                // term_write(term, STR8_LIT("\x1b[1;101m"));
                set_col(term, win.data[idx].bg_col, 0);
                term_write(term, win.data[idx].cell);
                // term_write(term, STR8_LIT("  "));
            }
            term_write(term, STR8_LIT("\x1b[1E"));
        }

        term_write(term, STR8_LIT("\x1b[0m\x1b[5m"));
        term_flush(term);

        // usleep(100000); // this takes in microseconds btw
        usleep(10000);


    }

    term_quit(term);

    return EXIT_SUCCESS;
}

term_context* term_create(u32 capacity){

    term_context* term = (term_context*)malloc(sizeof(term_context));

    if (tcgetattr(STDIN_FILENO, &term->orig_termios) == -1) die("tcgetattr");

    // turning on raw mode
    struct termios raw = term->orig_termios;

    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 3; // since we want "read()" to return immediately if we don't have user input

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("tcsetattr");

    term->buf_capacity = capacity;
    term->buf_size = 0;
    term->buf = (u8*)malloc(capacity);
    memset(term->buf, 0, capacity);

    string8 to_write = STR8_LIT("\x1b[?1049h\x1b[2J\x1b[?1002h\x1b[?1006h"); // the first escape sequence enables alternate buffer and second clears the screen
    // term_write(term, STR8_LIT("\x1b[?1002h"));  // only mouse click motion with drag
    // term_write(term, STR8_LIT("\x1b[?1006h"));  // sgr extended
    write(STDOUT_FILENO, to_write.str, to_write.size);

    return term;
}

void term_quit(term_context* term){

    // disable the alternate buffer
    string8 to_write = STR8_LIT("\x1b[?1049l\033[?1003l\033[?1006l");
    // disable reading mouse events
    // printf("\033[?1003l");
    // printf("\033[?1006l");
    write(STDOUT_FILENO, to_write.str, to_write.size);

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &term->orig_termios) == -1)
        die("tcsetattr");

    free(term);
}

u32 term_read(term_context* term, u8* keys, u32 capacity){
    return read(STDIN_FILENO, keys, capacity);
}

void term_write(term_context* term, string8 str){
    while(str.size > 0){
        u32 to_write = MIN(term->buf_capacity - term->buf_size, str.size);
        memcpy(term->buf + term->buf_size, str.str, to_write);

        term->buf_size += to_write;

        str.str += to_write;
        str.size -= to_write;

        if(term->buf_size >= term->buf_capacity){
            term_flush(term);
        }
    }
}

void term_write_c(term_context* term, u8 c){
    term->buf[term->buf_size++] = c;

    if(term->buf_size >= term->buf_capacity){
        term_flush(term);
    }
}

void term_flush(term_context* term){
    write(STDOUT_FILENO, term->buf, term->buf_size);
    term->buf_size = 0;
}

void set_col(term_context* term, win_col c, b32 fg){
    u8 chars[21] = {0};
    u32 size = snprintf(
        (char*)chars, sizeof(chars),
        "\x1b[%d8;2;%d;%d;%dm",
        fg ? 3 : 4, c.r, c.g, c.b
    );

    term_write(term, (string8){ chars, size });
}

b32 col_eq(win_col a, win_col b){
    return a.r == b.r && a.g == b.g && a.b == b.b;
}

//NOTE: helper function which uses length based string to create a substring out of a given string
string8 substr(string8 str, u64 start, u64 end){

    u8* substr = str.str + start;
    u64 subsize = end - start;

    return (string8){substr, subsize};

}
