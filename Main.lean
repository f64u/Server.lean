import Server.Socket

partial def handleClient (clientFd : UInt32) : IO Unit := do
  IO.println "Client connected"
  try
    let rec loop : IO Unit := do
      let data ← socketRecv clientFd 4096
      if data.isEmpty then
        IO.println "Client disconnected"
        return ()
      IO.println s!"Received: {data.trim}"
      let _ ← socketSend clientFd data
      loop
    loop
  finally
    socketClose clientFd

partial def main : IO Unit := do
  let port : UInt32 := 8080
  IO.println s!"Starting echo server on port {port}..."

  let serverFd ← socketCreate
  IO.println s!"Socket created: {serverFd}"

  socketBind serverFd port
  IO.println "Socket bound"

  socketListen serverFd 5
  IO.println s!"Echo server listening on port {port}"

  let rec acceptLoop : IO Unit := do
    IO.println "Waiting for connection..."
    let clientFd ← socketAccept serverFd
    IO.println s!"Accepted connection: {clientFd}"

    let _ ← IO.asTask do
      try
        handleClient clientFd
      catch e =>
        IO.eprintln s!"Error handling client: {e}"
        socketClose clientFd

    acceptLoop

  acceptLoop
