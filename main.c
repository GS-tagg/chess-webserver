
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
      "id INTEGER PRIMARY KEY"
      "name TEXT NOT NULL"
      "rating INTEGER DEFAULT 400"
      ");"

      "CREATE TABLE IF NOT EXISTS games ("
      "id INTEGER PRIMARY KEY,"
      "white_player INTEGER,"
      "black_player INTEGER,"
      "startpos TEXT" // defaults to empty, when empty insert fen in-game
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

int send_game() {
  const char *fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
  sqlite3_stmt *stmt;
  sqlite3_bind_text(stmt, 1, fen, -1, SQLITE_TRANSIENT);
}
int main() {

  db_init();

  sqlite3_bind_null(stmt, index);
  return 0;
}
