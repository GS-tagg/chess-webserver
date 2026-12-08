const char *sql =

    "CREATE TABLE IF NOT EXISTS users("
    "id INTEGER PRIMARY KEY"
    "name TEXT NOT NULL"
    "rating INTEGER DEFAULT 400"
    ");"

    "CREATE TABLE IF NOT EXISTS games("
    "id INTEGER PRIMARY KEY"
    "white_player INTEGER"
    "black_player INTEGER"
    "winner INTEGER" // i want this to be a bool :(
    "FOREIGN KEY (white_player) REFERENCES users(id)"
    "FOREIGN KEY (black_player) REFERENCES users(id)"
    ");"

    "CREATE TABLE IF NOT EXISTS moves"
    "move INTEGER"
    "player INTEGER"
    "eval INTEGER CHECK(score BETWEEN -100 AND 100)"
    "FOREIGN KEY (player) REFERENCES users(id)"
