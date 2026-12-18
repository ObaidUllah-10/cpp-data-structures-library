# Parallel task pipeline (C++20)

[All projects](../README.md) · [Logic](pipeline.hpp) · [CLI](main.cpp) · [Expected demo output](../../tests/expected/project_task_pipeline.txt) · [Advanced contracts](../../docs/cpp20.md)

Process jobs with several workers while bounding queued work. The demonstration squares integers and preserves input order in the final results. The workload is intentionally simple so queue lifetime and shutdown remain easy to inspect; threading is not expected to speed up integer multiplication.

## Run

```sh
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread -I include projects/task_pipeline/main.cpp -o task_pipeline
./task_pipeline
./task_pipeline -3 0 7
```

Run from the repository root; use `.\task_pipeline.exe` in PowerShell. CMake target: `project_task_pipeline`, enabled with `CPPDS_BUILD_CPP20=ON` and `CPPDS_BUILD_PROJECTS=ON`. MSVC uses `/std:c++20 /EHsc /I include`.

Default output:

```text
Processed: 5
Squares: 4 9 16 25 36
```

Input integers must be within `[-10000,10000]`. Invalid input prints an error and exits with code 1. The reusable `squares(span,worker_count)` accepts an empty input, rejects zero requested workers, and caps workers at the smaller of the request, input size, and 32.

## Pipeline design

```text
input span -> producer -> bounded queue (4 jobs) -> jthread workers
                                                   |
                                                   v
                                      preallocated result slots by index
```

`BlockingQueue<Job>` synchronizes the custom circular queue with a mutex and stop-aware condition variables. A full queue blocks the producer, providing backpressure. Each job carries an input index, so workers write different result slots without changing vector size. Output is printed only after every worker is joined, making the result deterministic even though execution order is not.

The span borrows the caller's input only for this synchronous function call. Workers process copied jobs. The result vector and queue outlive all workers, including when thread creation fails and stack unwinding begins.

## Close versus cancellation

After submission, `close()` rejects new pushes but lets consumers drain existing jobs. The pipeline explicitly joins workers after closure. Letting `jthread` destructors request stop before draining could leave accepted jobs unfinished, so normal completion does not use that shortcut.

On exceptional exit, `jthread` destruction requests stop and joins each worker. A worker's token is passed into `pop`, so an empty-queue wait can be interrupted. The public queue also supports cancelling a producer blocked on a full queue.

This is a blocking queue, not a lock-free queue. It guarantees no fairness among waiters, has no priority scheduling, and cannot forcibly interrupt arbitrary computation inside a job. Shutdown safety requires callers to stop/close and join all users before destroying the queue.

## Extend it

Replace the arithmetic with file hashing, parsing, or another independent bounded task. Decide how to report per-job exceptions before changing the worker body: an uncaught exception escaping a thread function terminates the process. Add result/error records and cancellation propagation, then test partial completion and early shutdown explicitly.
