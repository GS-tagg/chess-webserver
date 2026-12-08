
// standard c & formatting
#include "common.h"

// file control & i/o
#include "config.h"
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

// networking
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/sendfile.h>
#include <sys/socket.h>

// database
#include <sqlite3.h>

#define DOMAIN AF_INET
#define TYPE SOCK_STREAM
#define PROTOCOL (0)
#define DB_CONFIG_FILEPATH "./app.db"

int db_init() {
  ServerConfig db_config;
  load_config(DB_CONFIG_FILEPATH, &db_config);
  // mkaing db tables VVV
  const char *sql_table =
      "CREATE TABLE IF NOT EXISTS users("
      "id INTEGER PRIMARY KEY,"
      "name TEXT NOT NULL CHECK (length(name) <= 32),"
      "rating INTEGER DEFAULT 400"
      ");"

      "CREATE TABLE IF NOT EXISTS games ("
      "id INTEGER PRIMARY KEY,"
      "white_player INTEGER,"
      "black_player INTEGER,"
      "startpos TEXT," // defaults to empty, when empty insert fen in-game
      "winner INTEGER CHECK(winner IN (0, 1, 2))," // 0draw 1white 2black
      "FOREIGN KEY (white_player) REFERENCES users(id),"
      "FOREIGN KEY (black_player) REFERENCES users(id)"
      ");"

      "CREATE TABLE IF NOT EXISTS moves ("
      "game_id INTEGER NOT NULL,"
      "move_number INTEGER NOT NULL,"
      "move INTEGER NOT NULL CHECK(move BETWEEN 0 AND 65535),"
      /*
    ever move is stored as a uint16_t with the
    following schema: b0-5: piece from (0-63) b6-11:
    piece to (0-63) b12-14: special moves
    (promotion/en passant/castling) b15 empty for now
   */
      "eval INTEGER CHECK(eval BETWEEN -100 AND 100),"
      // eval is devided by 10
      "PRIMARY KEY (game_id, move_number),"
      "FOREIGN KEY (game_id) REFERENCES games(id)"
      ");";
  sqlite3 *db = NULL;
  int rc = sqlite3_open(db_config.db_path, &db);
  if (rc != SQLITE_OK) {
    fprintf(stderr, "db failed to open: %s\n", sqlite3_errmsg(db));
    sqlite3_close(db);
    return 1;
  }

  char *errmsg = NULL;
  sqlite3_exec(db, "PRAGMA foreign_keys = ON;", NULL, NULL, NULL);
  int tables = sqlite3_exec(db, sql_table, NULL, NULL, &errmsg);
  if (tables != SQLITE_OK) {
    fprintf(stderr, "failed to create database: %s\n", sqlite3_errmsg(db));
    sqlite3_free(errmsg);
    sqlite3_close(db);
    return 1;
  }
  return 0;
}

char *query_json(sqlite3 *db, const char *sql, sqlite3_int64 id) {
  sqlite3_stmt *stmt;
  if (sqlite3_prepare_v2(db, sql, -1, &stmt, NULL) != SQLITE_OK) {
    fprintf(stderr, "prepare: %s\n", sqlite3_errmsg(db));
    return NULL;
  }

  sqlite3_bind_int64(stmt, 1, id);

  char *out = NULL;
  int rc = sqlite3_step(stmt);
  if (rc == SQLITE_ROW) {
    const unsigned char *text = sqlite3_column_text(stmt, 0);
    if (text)
      out = strdup((const char *)text);
  } else if (rc != SQLITE_DONE) {
    fprintf(stderr, "step: %s\n", sqlite3_errmsg(db));
  }

  sqlite3_finalize(stmt);
  return out;
}

char *get_user_json(sqlite3 *db, sqlite3_int64 id) {
  return query_json(
      db,
      "SELECT json_object('id', id, 'name', name, 'rating', rating) "
      "FROM users WHERE id = ?;",
      id);
}

char *get_players_games(sqlite3 *db, sqlite_int64 id) {
  return query_json(db,
                    "SELECT json_group_array(json_object('id', id, 'white', "
                    "white, 'black', black, 'winner', winner )) FROM games "
                    "WHERE white_player = ? OR black_player = ?;",
                    id);
}

char *get_recent_games(sqlite3 *db, sqlite_int64 id) {
  return query_json(
      db,
      "SELECT json_group_array(json_object('id', id, 'winner', winner)) FROM "
      "(SELECT id, winnder FROM games WHERE white_player =?1 OR black_player = "
      "?1 ORDER BY id DESC LIMIT ?2);",
      id);
}

int main() {

  db_init();

  return 0;
}
