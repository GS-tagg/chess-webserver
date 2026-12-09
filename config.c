#include "config.h"
#include "common.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// loads default config if none found
static void config_defaults(ServerConfig *cfg) {
  cfg->port = 8080;
  snprintf(cfg->bind_addr, sizeof(cfg->bind_addr), "0.0.0.0");
  snprintf(cfg->doc_root, sizeof(cfg->doc_root), "./www");
  snprintf(cfg->db_path, sizeof(cfg->db_path), "./app.db");
  cfg->backlog = 128;
}

// removes human readability elements
static char *trim(char *s) {
  while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') {
    s++;
  }
  size_t len = strlen(s);
  while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t' ||
                     s[len - 1] == '\r' || s[len - 1] == '\n')) {
    s[--len] = '\0';
  }
  return s;
}

// cheks if a port is valid, takes bytes and the outward pointing port
static bool validate_port(const char *val, uint16_t *port_out) {
  if (val == NULL)
    return false;
  char *end = NULL;
  int64_t n = strtol(val, &end, 10);
  if (n < 1 || n > (2 << 15) ||
      *end != '\0') // \0 here and not NULL bc clang is stoopid
    return false;
  *port_out = (uint16_t)n;
  return true;
}

bool load_config(const char *path, ServerConfig *cfg) {
  config_defaults(cfg);

  FILE *fp = fopen(path, "r"); // R is readonly
  if (!fp)
    return false;

  // longest line you can use is 511, -1 for null terminator
  char line[512];
  int line_no = 0;

  while (fgets(line, sizeof(line), fp) != NULL) {
    line_no++;
    char *trimmed = trim(line);
    if (*trimmed == '\0' || *trimmed == '#')
      continue; // # allows for comments

    // seperates key and value onto two seperate lines, and checks for error
    char *equals = strchr(trimmed, '=');
    if (!equals) {
      fprintf(stderr, "malformed config: line %d in %s\n", line_no, path);
      continue;
    }
    *equals = '\0';

    char *key = trim(trimmed);
    char *val = trim(equals + 1);

    if (strcmp(key, "port") == 0) {
      uint16_t p;
      if (validate_port(val, &p)) {
        cfg->port = p;
      } else {
        fprintf(stderr, "invalid port '%s' at line: %d\n", val, line_no);
      }
    } else if (strcmp(key, "bind_addr") == 0) {
      snprintf(cfg->bind_addr, sizeof(cfg->bind_addr), "%s", val);
    } else if (strcmp(key, "doc_root") == 0) {
      snprintf(cfg->doc_root, sizeof(cfg->doc_root), "%s", val);
    } else if (strcmp(key, "db_path") == 0) {
      snprintf(cfg->db_path, sizeof(cfg->db_path), "%s", val);
    } else if (strcmp(key, "backlog") == 0) {
      long b = strtol(val, NULL, 10);
      if (b > 0 && b < 100000) // no way thisll ever need more that like 5 but i
                               // mean ill stress test this later
        cfg->backlog = (int)b;
    } else {
      fprintf(stderr, "unknown key: '%s' at line %d\n", key, line_no);
    }
  }
  fclose(fp);
  return true;
}
