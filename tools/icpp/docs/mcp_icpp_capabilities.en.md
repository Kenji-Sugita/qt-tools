# What you can do with the icpp MCP server

In addition to its existing interactive REPL, icpp can now run as a local Streamable HTTP MCP server.
An MCP client can control cling or qtcling over HTTP to evaluate C++ or Qt code, check session status, and reset the interpreter.

The standard way to start icpp and the behavior of the interactive REPL are unchanged. The MCP server starts only when you explicitly specify `--mcp-http`.

## Starting the server

Set an authentication token of at least 32 bytes in the environment.

```sh
export ICPP_MCP_TOKEN='replace-with-a-long-random-token'
```

To start the server with access to session status only:

```sh
./build/icpp --mcp-http --mcp-port 8766
```

To also allow evaluation of C++ or Qt code:

```sh
./build/icpp \
    --mcp-http \
    --mcp-port 8766 \
    --mcp-allow-execution
```

To explicitly select cling:

```sh
./build/icpp \
    --mcp-http \
    --mcp-port 8766 \
    --mcp-allow-execution \
    --engine cling \
    --cling /usr/local/src/cling/build/bin/cling
```

Connect to the following endpoint.

```text
http://127.0.0.1:8766/mcp
```

If you specify `--mcp-port 0`, icpp automatically selects an available port. It prints the actual endpoint to standard error at startup.

## Connecting from Codex

Set the same token in the environments used to start icpp and Codex. An environment variable you `export` after Codex starts does not reach the running process, so restart Codex after setting the token and registering the MCP server.

```sh
export ICPP_MCP_TOKEN='same-token-as-on-the-server-at-least-32-bytes'

codex mcp add icpp \
    --url http://127.0.0.1:8766/mcp \
    --bearer-token-env-var ICPP_MCP_TOKEN

codex mcp get icpp
codex mcp list
codex
```

The registration appears in `~/.codex/config.toml` in the following format. The configuration file stores only the environment variable name, with the token itself kept in the environment.

```toml
[mcp_servers.icpp]
url = "http://127.0.0.1:8766/mcp"
bearer_token_env_var = "ICPP_MCP_TOKEN"
```

Once connected, first ask Codex to run `icpp/session/status`. To use `icpp/code/evaluate` or `icpp/session/reset`, start icpp with `--mcp-allow-execution`.

## Authentication

Every HTTP request must include the following header.

```text
Authorization: Bearer <value of ICPP_MCP_TOKEN>
```

The MCP server refuses to start if the token is missing, shorter than 32 bytes, or longer than 4096 bytes.
It returns `401 Unauthorized` for HTTP requests whose token does not match.

The cling and qtcling processes that icpp starts do not inherit `ICPP_MCP_TOKEN`.

## Available MCP tools

### `icpp/session/status`

Returns the current MCP session status.

The response includes:

- The engine in use, either `cling` or `qtcling`
- Whether the interpreter process is running
- Whether code execution is allowed
- The icpp working directory
- The most recent interpreter startup error

This tool is available even when `--mcp-allow-execution` is omitted.

### `icpp/code/evaluate`

Evaluates C++ or Qt code in the interpreter associated with the MCP session.

Example input:

```json
{
  "source": "#include <iostream>\nstd::cout << 2 + 3 << std::endl;",
  "timeoutMs": 5000
}
```

The response includes:

- Whether evaluation completed
- Whether evaluation timed out
- Whether the interpreter is still running
- stdout
- stderr
- Whether the output was truncated at the size limit
- Evaluation time
- Errors related to process startup or timeouts

The same interpreter stays active throughout an MCP session. Functions and variables defined in one evaluation are available in subsequent evaluations.

```cpp
// First evaluation
int add(int a, int b) { return a + b; }

// Second evaluation
#include <iostream>
std::cout << add(2, 3) << std::endl;
```

The tool rejects source code with unbalanced braces (`{}`) before sending it to the interpreter.
If evaluation times out or the interpreter crashes, icpp terminates the child process and starts a new interpreter on the next evaluation.

To use this tool, start icpp with `--mcp-allow-execution`.

### `icpp/session/reset`

Restarts the interpreter for the current MCP session.
This clears all function and variable definitions from previous evaluations.

This tool also requires `--mcp-allow-execution`.

## HTTP sessions

- `POST /mcp` handles initialization, notifications, and tool requests.
- The `Mcp-Session-Id` header in the initialization response identifies the session.
- Requests after initialization require the same `Mcp-Session-Id` and `MCP-Protocol-Version`.
- `DELETE /mcp` ends the session and terminates its interpreter process.
- Idle sessions expire after 30 minutes.
- Only one MCP session can be active at a time.
- The server supports MCP protocol versions `2025-03-26` and `2025-06-18`.
- `GET /mcp` returns `405 Method Not Allowed` because the server does not provide a server-initiated SSE stream.

## Limits

- HTTP request body: up to 1 MiB
- Source code to evaluate: up to 1 MiB
- stdout: up to 1 MiB
- stderr: up to 1 MiB
- `timeoutMs`: 100 ms to 30000 ms
- Default evaluation timeout: 5000 ms
- Listen address: `127.0.0.1` only
- Allowed origins: `localhost`, `127.0.0.1`, `::1`

## Safety precautions

`icpp/code/evaluate` provides no sandboxing.
Evaluated C++ or Qt code runs with the same user privileges as the icpp process.

In principle, an authenticated MCP client can perform operations such as:

- Creating, modifying, or deleting files
- Starting processes
- Making network connections
- Reading environment variables other than the token
- Consuming large amounts of CPU time or memory
- Crashing the interpreter

Use `--mcp-allow-execution` only with trusted local MCP clients and trusted code.
Running untrusted code requires OS-level isolation, such as a separate user account, a container, or a VM.

## Verified behavior

The automated tests cover:

- Rejection of requests without a bearer token
- Rejection of external origins
- Initialization and issuance of a session ID
- Prevention of a second concurrent session
- Availability of all three tools
- Rejection of evaluation requests when `--mcp-allow-execution` is omitted
- Persistence of C++ definitions within a session
- Capture of stdout and stderr
- Absence of `ICPP_MCP_TOKEN` from the interpreter environment
- Rejection of incomplete source code
- Process termination on timeout
- Interpreter recovery on the first evaluation after a timeout
- Session reset and HTTP DELETE
- Regression testing for the existing interactive REPL
