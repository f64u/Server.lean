@[extern "lean_socket_create"]
opaque socketCreate : IO UInt32

@[extern "lean_socket_bind"]
opaque socketBind (fd : @& UInt32) (port : @& UInt32) : IO Unit

@[extern "lean_socket_listen"]
opaque socketListen (fd : @& UInt32) (backlog : @& UInt32) : IO Unit

@[extern "lean_socket_accept"]
opaque socketAccept (fd : @& UInt32) : IO UInt32

@[extern "lean_socket_recv"]
opaque socketRecv (fd : @& UInt32) (maxLen : @& UInt32) : IO String

@[extern "lean_socket_send"]
opaque socketSend (fd : @& UInt32) (data : @& String) : IO UInt32

@[extern "lean_socket_close"]
opaque socketClose (fd : @& UInt32) : IO Unit
