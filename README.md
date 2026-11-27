# Stellaria - Imperium - C$

**Stellaria** is the company.
**Imperium** is the platform.
**C$** is the language. Pronounced C Cash. Code is cash.

C$ looks like C# without the ceremony, and Python without the slowness. Same types as C#, same ease as Python, no .NET, no `csproj`, no runtime to install. It compiles to a tiny native binary.

## What C$ Looks Like

```c$
fn main() {
  print("Hello, Imperium")
}
```

```c$
fn add(a: int, b: int) -> int {
  return a + b
}

fn main() {
  let total: int = add(5, 5)
  print(total)
  let tasks: List<string> = ["Buy milk", "Build Imperium"]
  for t in tasks {
    print(t)
  }
}
```

```c$
fn main() {
  let note: string = "Build Imperium in Termux"
  file.write("notes.txt", note)
  let back: string = file.read("notes.txt")
  print(back)
}
```

## Install

You need `clang++` with C++20. In Termux:

```bash
pkg install clang
```

No Visual Studio. No .NET SDK. No `dotnet`.

## Build

One command:

```bash
./build.sh
```

That builds the compiler, builds `app.c$` to `out_app.cpp`, builds `out_app.cpp` to `app`, and runs `app`.

Your app is `app.c$`. Change it, run `./build.sh` again.

## How It Works

- `compiler.c$` is the compiler, written in C$. It reads `app.c$` and writes `out_app.cpp`.
- `runtime.h` is the runtime, written in C++. It provides `file`, `str`, `sys`, `List`, `Dict`.
- `impp.cpp` is the bootstrap. It builds `compiler.c$` the first time.

V4 split: runtime stays in C++, compiler lives in C$. Self-hosting from V4 on.

## Features in V1.0

- `let`, `print`, `fn`, `return`
- `if`, `else`, `else if`, `while`, `for`
- `string`, `int`, `bool`, `List`, `Dict`
- `file.write`, `file.read`, `file.append`, `file.exists`, `file.lines`, `file.line`
- `str.trim`, `str.upper`, `str.lower`, `str.contains`, `str.split`, `str.find`, `str.len`, `str.substr`
- `sys.time`, `sys.exec`
- `List` push to `push_back`, `Dict` get and set
- One binary out, no runtime to install

## Examples

- `hello.c$` - print hello
- `notes.c$` - write and read a file, list tasks
- `todo.c$` - `List`, `Dict`, `if`, `while`, `fn`

## The Empire

Stellaria builds one stack, all Imperium:

- IMPOS - Imperium Operating System
- IMPDB - Imperium Database
- IMPCLD - Imperium Cloud
- IMPP/C$ - Imperium Program
- IMPE - Imperium Engine, Game Engine
- IMPAI - Imperium Artificial Intelligence

One prefix, one promise: the whole stack works together.

## Why C$

C# is the old weapon of the modern enterprise. Heavy, needs .NET, slow to start.

C$ is the new weapon. Same C# types, Python ease, tiny native binary, no runtime. C# code becomes C$ code without a rewrite. Maximum C# backward compatibility as a layer on a clean core.

Small is the point. Built in Termux on a phone. If it works there, it works anywhere.

## License

Stellaria. Imperium. C$. All rights reserved for now. Launch V1.0.
