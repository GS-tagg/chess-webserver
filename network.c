#define _POSIX_C_SOURCE 200809L

#include "common.h"

// networking
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/sendfile.h>
#include <sys/socket.h>

#define DOMAIN AF_INET // ipv4
#define TYPE SOCK_STREAM
#define PROTOCOL (0)
#define IP_ADDRESS "127.0.0.1"
#define BACKLOG (512)

#define RESPONSE_408                                                           \
  "HTTP/1.1 408 Request Timeout\r\n"                                           \
  "Content-Length: 0\r\n"                                                      \
  "Connection: close\r\n"                                                      \
  "\r\n"

#define RESPONSE_400 "HTTP/1.1 400 Bad Request\r\n"

int init_listener(uint16_t port, const char *ip) {
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr)); // clears strcut
  addr.sin_family = DOMAIN;
  addr.sin_port = htons(port);           // convert to network format
  inet_pton(DOMAIN, ip, &addr.sin_addr); // convert ip to network format
  int open_socket = socket(DOMAIN, TYPE, PROTOCOL);
  if (open_socket < 0) {
    perror("socket");
  }
  int res = bind(open_socket, (struct sockaddr *)&addr, sizeof(addr));
  if (res < 0) {
    perror("bind failed");
  }
  listen(open_socket, BACKLOG);
  return open_socket;
}
// opens connection with client
int accept_client(int server_fd, struct sockaddr addr) {
  struct sockaddr_in client_addr;
  socklen_t addr_len = sizeof(client_addr);
  int client = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
  if (client < 0)
    perror("connection");
  return client;
}

ssize_t receive_request(int client_fd, char *buffer, size_t size) {
  size_t total_received = 0;
  bool finished = false;

  while (!finished) {
    ssize_t received =
        recv(client_fd, buffer + total_received, size - total_received - 1, 0);

    if (received < 0) {
      perror("recv");
      return -1;
    }
    // client dc VVV
    if (received < 0) {
      if (errno == EINTR)
        continue;                                    // interrupted, retry
      if (errno == EAGAIN || errno == EWOULDBLOCK) { // timed out

        send(client_fd, RESPONSE_408, sizeof RESPONSE_408 - 1, 0);
        close(client_fd);
      }
      perror("recv");
      return -1;
    }

    total_received += (size_t)received;
    buffer[total_received] = '\0';

    char *header = strstr(buffer, "\r\n\r\n");
    if (header != NULL) {
      finished = true;
    }

    if (total_received >= size - 1) {
      // Buffer full
      return -1;
    }
  }

  return (ssize_t)total_received;
}

int parse_request(const char *buffer, HttpRequest *request, int client_fd) {

  char *header_end = strstr(buffer, "\r\n\r\n");
  if (header_end == NULL) {
    send(client_fd, RESPONSE_400, sizeof RESPONSE_400 - 1, 0);
    return 1;
  }
  char *body_start = header_end + 4;

  char *line_end = strstr(buffer, "\r\n");

  /* - strstr() – Locate \r\n. */
  /* - strchr() – Find spaces separating method/path/version. */
  /* - strncmp() – Compare HTTP methods. */
  /* - strtol() – Parse Content-Length. */
}

int handle_request() {}

int send_respons() {}

int send_file() {}
