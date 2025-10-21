#include <arpa/inet.h>
#include <errno.h>
#include <lean/lean.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

// Create a TCP socket
lean_obj_res lean_socket_create() {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) {
    return lean_io_result_mk_error(
        lean_mk_io_user_error(lean_mk_string("Failed to create socket")));
  }

  // Set SO_REUSEADDR to avoid "Address already in use" errors
  int opt = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  return lean_io_result_mk_ok(lean_box_uint32(fd));
}

// Bind socket to port
lean_obj_res lean_socket_bind(uint32_t fd, uint32_t port) {
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons((uint16_t)port);

  if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    return lean_io_result_mk_error(
        lean_mk_io_user_error(lean_mk_string("Failed to bind socket")));
  }

  return lean_io_result_mk_ok(lean_box(0));
}

// Listen for connections
lean_obj_res lean_socket_listen(uint32_t fd, uint32_t backlog) {
  if (listen(fd, backlog) < 0) {
    return lean_io_result_mk_error(
        lean_mk_io_user_error(lean_mk_string("Failed to listen")));
  }
  return lean_io_result_mk_ok(lean_box(0));
}

// Accept a connection
lean_obj_res lean_socket_accept(uint32_t fd) {
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);

  int client_fd = accept(fd, (struct sockaddr *)&client_addr, &client_len);
  if (client_fd < 0) {
    return lean_io_result_mk_error(
        lean_mk_io_user_error(lean_mk_string("Failed to accept connection")));
  }

  return lean_io_result_mk_ok(lean_box_uint32(client_fd));
}

// Receive data
lean_obj_res lean_socket_recv(uint32_t fd, uint32_t max_len) {
  char *buffer = malloc(max_len);
  if (!buffer) {
    return lean_io_result_mk_error(
        lean_mk_io_user_error(lean_mk_string("Failed to allocate buffer")));
  }

  ssize_t n = recv(fd, buffer, max_len, 0);
  if (n < 0) {
    free(buffer);
    return lean_io_result_mk_error(
        lean_mk_io_user_error(lean_mk_string("Failed to receive data")));
  }

  lean_obj_res result = lean_alloc_string(n, n, 1);
  memcpy(lean_string_cstr(result), buffer, n);
  free(buffer);

  return lean_io_result_mk_ok(result);
}

// Send data
lean_obj_res lean_socket_send(uint32_t fd, b_lean_obj_arg data) {
  const char *str = lean_string_cstr(data);
  size_t len = lean_string_size(data);

  ssize_t n = send(fd, str, len, 0);
  if (n < 0) {
    return lean_io_result_mk_error(
        lean_mk_io_user_error(lean_mk_string("Failed to send data")));
  }

  return lean_io_result_mk_ok(lean_box_uint32(n));
}

// Close socket
lean_obj_res lean_socket_close(uint32_t fd) {
  close(fd);
  return lean_io_result_mk_ok(lean_box(0));
}
