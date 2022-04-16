#include <arpa/inet.h>
#include <json.h>
#include <netdb.h>
#include <netinet/tcp.h>
#include <stdio.h>
#include <bsd/string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdint.h>

int listen_unix(const char* unix_socket_path)
{
  int sock = socket(AF_UNIX, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("listen_unix: socket");
    return -1;
  }
  int reuseaddr = 1;
  if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &reuseaddr, sizeof(reuseaddr))
      == -1) {
    perror("listen_unix: setockopt");
    goto fail;
  }
  struct sockaddr_un addr = { 0 };
  addr.sun_family = AF_UNIX;
  strlcpy(addr.sun_path, unix_socket_path, sizeof(addr.sun_path) - 1);
  unlink(unix_socket_path);
  if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
    perror("listen_unox: bind");
    goto fail;
  }
  if (listen(sock, 5) == -1) {
    perror("listen_unix: listen");
    goto fail;
  }
  return sock;
fail:
  close(sock);
  return -1;
}

int listen_tcp(uint16_t port) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock == -1) {
    perror("listen_tcp: socket");
    return -1;
  }
  int reuseaddr = 1;
  if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &resuseaddr, sizeof(reuseaddr))
      == -1) {
    perror("listen_tcp: setsockopt");
  }
  struct sockaddr_in6
}

int listen_udp(uint16_t port) {

}

int main() { }
