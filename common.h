#ifndef TYPES_H
#define TYPES_H

#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

// config

typedef struct {
  uint16_t port;
  char bind_addr[64];
  char doc_root[256];
  char db_path[256];
  int backlog;

} ServerConfig;

#endif
