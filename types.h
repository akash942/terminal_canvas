#include <stdint.h>
#include <termios.h>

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
  u8 *str;
  u64 size;
} string8;

typedef struct {
  u32 x, y;
} vec2;

#define STR8_LIT(s) (string8){(u8 *)(s), sizeof((s)) - 1}
#define STR8_FMT(s8) (int)(s8).size, (s8).str
#define MIN(a, b) (a) < (b) ? (a) : (b)

typedef struct {
  struct termios orig_termios;
  u32 buf_capacity;
  u32 buf_size;
  u8 *buf;
} term_context;

typedef struct {
  u8 r, g, b;
} win_col;

typedef struct {
  string8 cell;
  win_col fg_col;
  win_col bg_col;
} win_tile;

typedef struct {
  u32 width, height;
  win_tile *data;
} win_buf;

typedef struct {
  u32 mouse_key;
  u32 x, y;
  u8 pressed;
} mouse_evt;

typedef struct node {
  vec2 pos;
  f32 g, h, f;
  struct node *parent;
} node;

typedef struct {
  node *data;
  u32 size;
  u32 capacity;
} node_heap;

// heap functions
void heapify(node_heap *heap);
void heap_push(node_heap *heap, node new_node);
node heap_pop(node_heap *heap);

// a-star helpers
node *create_node(vec2 pos, f32 g, f32 h, node *parent);
f32 calc_heuristic(vec2 pos1, vec2 pos2);

term_context *term_create(u32 capacity);
void term_quit(term_context *term);
u32 term_read(term_context *term, u8 *keys, u32 capacity);
void term_write(term_context *term, string8 str);
void term_write_c(term_context *term, u8 c);
void term_flush(term_context *term);

// some color helpers:
void set_col(term_context *term, win_col c, b32 fg);
b32 col_eq(win_col a, win_col b);

// err logger
void die(const char *s);
