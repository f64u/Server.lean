import Lake
open System Lake DSL

package "Server-lean"

lean_lib "Server"

target socket.o pkg : FilePath := do
  let oFile := pkg.buildDir / "c" / "socket.o"
  let cFile := pkg.dir / "Server" / "Socket.c"
  buildFileAfterDep oFile (<- inputFile cFile True) fun native_src => do
    let lean_dir := (<- getLeanIncludeDir).toString
    compileO oFile native_src #["-I", lean_dir, "-fPIC"]

@[default_target]
lean_exe "server-lean" where
  root := `Main
  moreLinkArgs := #[".lake/build/c/socket.o"]
  extraDepTargets := #[`socket.o]
