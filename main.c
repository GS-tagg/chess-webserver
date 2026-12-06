// standard c & formatting
#include "common.h"

// file control & i/o
#include "config.h"
#include <fcntl.h>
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
