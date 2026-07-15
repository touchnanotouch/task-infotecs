# Task Infotecs

Two programs communicating via sockets with a shared dynamic library for string processing

## Tech Stack

- **Language:** C++17
- **Build:** CMake 3.27+ / Make
- **Compiler:** GCC (g++)
- **Sockets:** Unix domain (Linux) / TCP (Windows)

## Structure

```
include/
  task/
    lib.h              # Library interface (3 functions)
  custom/
    message_queue.h    # Thread-safe queue (condition_variable)
    linux/
      socket_client.h  # Unix domain socket client
      socket_server.h  # Unix domain socket server
    windows/
      socket_client.h  # TCP socket client
      socket_server.h  # TCP socket server
src/
  task/
    lib.cpp            # Library implementation
    linux/
      program1.cpp     # Program 1 (Linux)
      program2.cpp     # Program 2 (Linux)
    windows/
      program1.cpp     # Program 1 (Windows)
      program2.cpp     # Program 2 (Windows)
```

## Build

```bash
# Linux
make build-linux

# Windows (MinGW)
make build-windows
```

## Run

```bash
# Linux
make run2-linux &   # Start Program 2 first
make run1-linux     # Then Program 1

# Windows
make run2-windows & # Start Program 2 first
make run1-windows   # Then Program 1
```

## Library Functions

| Function | Description |
|----------|-------------|
| `sort_and_replace(str)` | Sort descending, replace even digits with "KB" |
| `sum_digits(str)` | Return sum of numeric characters |
| `check_divisible(str)` | Return true if length > 2 AND value % 32 == 0 |

## Log Format

```
[tag] <function_name> { message }
```

| Tag | Description |
|-----|-------------|
| `[info]` | Connection, status |
| `[process]` | Function results |
| `[send]` | Data sent |
| `[recv]` | Data received |
| `[ok]` | Success |
| `[error]` | Errors |

Example:
```
[info] <wait_for_connection> { Connected }
> 12394
[process] <thread_input> { 12394 -> 9KB3KB1 }
[process] <thread_process> { 9KB3KB1 -> 13 }
[send] <send_with_reconnect> { -> 13 }
```
