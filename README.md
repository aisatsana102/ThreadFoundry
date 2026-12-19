# ThreadFoundry

ThreadFoundry runs jobs on a local C++ thread pool. Submit a single job or a batch
from the browser or over HTTP, then use each job ID to check progress and read
the result.

| Component | Default address | What it does |
| --- | --- | --- |
| Spring Boot API and job console | [http://127.0.0.1:8081](http://127.0.0.1:8081) | Serves the Thymeleaf page, forwards requests and dispatches batches |
| C++ scheduler | `http://127.0.0.1:8080` | Queues jobs, runs two workers and keeps statuses and results in memory |

Both services listen on the local machine. **Restarting the scheduler clears
all jobs and results and resets job IDs.** Save any output you need first.

## 1. Install prerequisites

These instructions use Bash on Linux. Start each terminal in the repository
root, the directory containing `api/` and `scheduler/`.

- **Scheduler** — a C++17 compiler with pthreads, nlohmann/json headers and
  zlib development files. The repository includes cpp-httplib.
- **API** — JDK 25, including `javac`. The Maven wrapper downloads Maven 3.9.11
  and project dependencies on first use, so allow internet access for that build.
- **Frontend** — a browser with JavaScript enabled. Spring serves the HTML, CSS
  and JavaScript directly. There is no separate frontend build.

On Debian or Ubuntu, install the build tools and libraries.

```sh
sudo apt update
sudo apt install build-essential nlohmann-json3-dev zlib1g-dev curl unzip
```

If your distribution provides OpenJDK 25, install it with the following command.
Otherwise use a JDK 25 distribution such as Amazon Corretto.

```sh
sudo apt install openjdk-25-jdk-headless
```

If you installed Java under your home directory, set these variables in the
terminal that will run Spring. Adjust the path to match your installation.

```sh
export JAVA_HOME="$HOME/.local/opt/corretto25"
export PATH="$JAVA_HOME/bin:$PATH"
```

Check the tools before building. Both Java commands should report version 25.

```sh
c++ --version
java -version
javac -version
```

## 2. Build and start both services

### Terminal 1 — scheduler

```sh
./scheduler/build.sh
./scheduler/build/scheduler
```

The script compiles `scheduler/src/*.cpp` into `scheduler/build/scheduler`.
It searches `scheduler/include`, `~/.local/include` and the compiler's system
include paths. To choose another compiler, run `CXX=clang++ ./scheduler/build.sh`.

Leave the scheduler running. You should see a message that two workers started.

### Terminal 2 — API and browser console

```sh
cd api
./mvnw verify
./mvnw spring-boot:run
```

`verify` compiles the API, runs the Spring tests and packages the application.
Once Spring starts, open **[the job console](http://127.0.0.1:8081/)**.
Keep both terminals open while using the app.

To run the packaged application instead of the Maven development command,
run this from `api/` after a successful build.

```sh
java -jar target/scheduler-0.0.1-SNAPSHOT.jar
```

Use **Ctrl+C** in each terminal to stop the services. After C++ changes,
rebuild and restart the scheduler. After Java or frontend changes, restart
Spring with the wrapper or rebuild the JAR before launching it again.

## 3. Try the browser console

1. Select **Reverse String** under **Operation**.
2. Click **Use example** or enter `Hello, world!` without quotes.
3. Click **Submit job**. The result panel shows the job ID and status.
4. When the job completes, look for `!dlrow ,olleH` and click **Copy result**.

For multiple jobs, choose **Batch**, click **Use example**, edit the JSON array
and click **Dispatch batch**. The panel tracks each entry and shows how many
have finished. A failed entry can appear alongside successful results.

### Supported operations

The table shows the JSON value for the API's `data` field. For a single text
job in the browser, enter plain text. For arrays, matrices and batches, enter
valid JSON. API operation names are case-sensitive.

| `type` | Example `data` | Output or constraint |
| --- | --- | --- |
| Reverse String | `"hello"` | `olleh`, reversed by Unicode code point |
| Hash | `"hello"` | Decimal C++ `std::hash` value. Implementation-dependent and noncryptographic |
| Sort | `[3,1,2]` | Ascending numeric array, returned as text |
| Compress | `"hello"` | Hex-encoded zlib stream |
| Simulate Delay | `2000` | Waits for the specified milliseconds, then returns `Delay completed`. Accepts integers from 0 to 60000 |
| Matrix Multiplication | `{"a":[[1,2]],"b":[[3],[4]]}` | Matrix product as JSON text. Each input must be rectangular with 1–512 rows and columns. The column count of `a` must equal the row count of `b` |

## 4. Use the HTTP API

Run these examples in a third terminal with both services running. The Spring
API supports all four operations below. The direct scheduler routes are useful
when working on the C++ service alone.

| Action | Spring on port 8081 | Scheduler on port 8080 |
| --- | --- | --- |
| Submit one job | `POST /api/jobs` | `POST /submit` |
| Dispatch a batch | `POST /api/jobs/batch` | Available through Spring only |
| Read status | `GET /api/jobs/{id}/status` | `GET /status/{id}` |
| Read result | `GET /api/jobs/{id}/result` | `GET /result/{id}` |

### Submit a job and retrieve its result

```sh
jobs=http://127.0.0.1:8081/api/jobs
curl -sS -H 'Content-Type: application/json' \
  -d '{"type":"Reverse String","data":"hello"}' "$jobs"
```

An example response is `{"jobId":0}`. Replace `0` below with the returned ID.

```sh
id=0
curl -sS "$jobs/$id/status"
```

Repeat the status request while the job is `Queued` or `Running`. Short jobs
may already be `Completed` on the first check. Once the status is `Completed`
or `Failed`, fetch the output or failure message.

```sh
curl -sS "$jobs/$id/result"
```

For this example, expect `{"jobId":0,"result":"olleh"}`. The `result` field is
always a string. Parse it as JSON if you need the numeric array or matrix.

### Dispatch a batch

```sh
curl -sS -H 'Content-Type: application/json' \
  http://127.0.0.1:8081/api/jobs/batch \
  -d '[
    {"type":"Reverse String","data":"Hello"},
    {"type":"Sort","data":[3,1,2]},
    {"type":"Simulate Delay","data":2000}
  ]'
```

Spring accepts **1–100 jobs**. It checks that each entry has a nonblank string
`type` and non-null `data` before dispatching any jobs. A malformed batch returns
HTTP 400. The scheduler checks operation names and processes job-specific inputs.

Spring submits jobs in order without waiting for execution. A successful
dispatch response might look like this.

```json
[{"jobId":1},{"jobId":2},{"jobId":3}]
```

Each response entry corresponds to the same position in the request. Check
each entry for `jobId` or `error`, even when HTTP status is 200. Poll accepted
IDs individually. Workers may finish jobs in a different order.

If the scheduler becomes unreachable, Spring marks the current dispatch as
unconfirmed and skips remaining entries. **Retrying the whole batch can
duplicate work.** Keep the IDs you received and review errors before retrying.

## Configuration and troubleshooting

| Setting | Default | How to change it |
| --- | --- | --- |
| Spring port | `8081` | From `api/`, run `SERVER_PORT=9090 ./mvnw spring-boot:run` and open port 9090 |
| Scheduler address used by Spring | `http://127.0.0.1:8080` | Set `SCHEDULER_URL` in the Spring terminal before launch |
| Scheduler port and worker count | `8080` and `2` | Edit `c_port` or `Scheduler(2)` in `scheduler/src/main.cpp`, rebuild and restart. If the port changes, update `SCHEDULER_URL` too |

- **Missing C++ headers or linker errors** — check that the JSON headers and
  zlib development package are installed. For a local JSON installation, check
  that `~/.local/include/nlohmann/json.hpp` exists.
- **Java release 25 unsupported** — run `./mvnw -version` from `api/` and
  check the Java version Maven actually uses. Set `JAVA_HOME` to the JDK root.
- **Console loads but submissions fail** — check that the scheduler is still
  running and that Spring points to its port. Test it directly with the command
  below. A JSON response containing a job ID confirms it accepted the request.
- **Port already in use** — run `ss -ltnp` on Linux to identify the listener.
  Stop the duplicate instance or change the affected port.
- **Result unavailable** — check the status first and confirm the ID belongs
  to the current scheduler process. A restart can reuse an old ID.

```sh
curl -sS -H 'Content-Type: application/json' \
  -d '{"type":"Reverse String","data":"test"}' http://127.0.0.1:8080/submit
```
