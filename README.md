# Http-Server

The goal with this project is to use what I have learned about C to build an HTTP server compliant with HTTP/1.1.

## Status

The project is still in early development. Currently the server binds to port 8080 and prints `Listening on port 8080` to the terminal, then exits.

The next steps are to implement the `accept()` function call so a client is able to create a connection with the server.

## Requirements

- GCC
- Make
- Linux

## Build

```sh
make
```

This produces the `httpd` executable. The build uses strict C11 with POSIX enabled, extra warnings (`-Wall -Wextra`), debug symbols (`-g`), and AddressSanitizer/UBSan for catching memory errors at runtime.

To remove build files:

```sh
make clean
```

## Run

```sh
./httpd
```
