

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

#define MAX_LINE (2048)
#define MAX_BODY (2 << 20) // 1MIB

#define RESPONSE_408                                                           \
  "HTTP/1.1 408 Request Timeout\r\n"                                           \
  "Content-Length: 0\r\n"                                                      \
  "Connection: close\r\n"                                                      \
  "\r\n"

#define RESPONSE_400                                                           \
  "HTTP/1.1 400 Bad Request\r\n"                                               \
  "Content-Length: 0\r\n"                                                      \
  "Connection: close\r\n"                                                      \
  "\r\n"

int init_listener(u16 port, const char *ip) {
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
  size_t total = 0;

  while (total < size - 1) {
    ssize_t n = recv(client_fd, buffer + total, size - total - 1, 0);

    if (n < 0) {
      if (errno == EINTR)
        continue;
      if (errno == EAGAIN || errno == EWOULDBLOCK)
        send(client_fd, RESPONSE_408, sizeof RESPONSE_408 - 1, 0);
      else
        perror("recv");
      return -1; // caller closes client_fd
    }
    if (n == 0)
      return -1; // client disconnected

    size_t scan_from = total >= 3 ? total - 3 : 0;
    total += (size_t)n;
    buffer[total] = '\0';

    if (strstr(buffer + scan_from, "\r\n\r\n") != NULL)
      return (ssize_t)total;
  }
  return -1; // buffer full without end of headers (431)
}

int parse_request(const char *buffer, HttpRequest *req, int client_fd) {

  memset(req, 0, sizeof *req);
  const char *hdr_end = strstr(buffer, "\r\n\r\n");
  const char *eol = strstr(buffer, "\r\n");
  int n = 0;

  // has ended, was not expected
  if (!hdr_end ||
      // does packet have three tokens?
      sscanf(buffer, "%15s %1023s %15s%n", req->method, req->path, req->version,
             &n) != 3 ||
      // anything extra on starting line?
      buffer + n != eol ||
      // does path start with /?
      req->path[0] != '/' ||
      // are the headers valid? and is the http version right?
      strncmp(req->version, "HTTP/1.", 7) != 0 ||
      (strcmp(req->method, "GET") && strcmp(req->method, "HEAD") &&
       strcmp(req->method, "POST"))) {
    send(client_fd, RESPONSE_400, sizeof RESPONSE_400 - 1, 0);
    return 1;
  }

  for (const char *p = eol + 2; p < hdr_end; p = strstr(p, "\r\n") + 2) {
    if (strncasecmp(p, "content-length", 15) == 0) {
      char *end;
      unsigned long v = strtoul(p + 15, &end, 10);
      if (end == p + 15 || v > MAX_BODY) {
        send(client_fd, RESPONSE_400, sizeof RESPONSE_400 - 1, 0);
        return 1;
      }
      req->content_length = v;
    }
    req->body = hdr_end + 4;
    return 0;
  }
  send(client_fd, RESPONSE_400, sizeof RESPONSE_400 - 1, 0);
  return 1;
}
int handle_request() {}

int send_respons() {}

int send_file() {}
