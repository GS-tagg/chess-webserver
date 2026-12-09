#ifndef TYPES_H
#define TYPES_H

#include <inttypes.h>
#include <sqlite3.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// config

typedef struct {
  uint16_t port;
  char bind_addr[64];
  char doc_root[256];
  char db_path[256];
  int backlog;

} ServerConfig;

typedef struct {
  char method[16];
  char path[1024];
  char version[16];
  size_t content_length;
} HttpRequest;

#define DEFAULT_FEN "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"

#endif
