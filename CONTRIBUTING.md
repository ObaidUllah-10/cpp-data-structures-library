# Contributing

Thank you for helping make the examples clear and the implementations easier to reason about. Start with an issue or a focused change that names the problem and intended behavior.

## Development

Keep the core compatible with C++17 and portable standard headers. Optional C++20 code belongs under `include/cppds/cpp20/` in namespace `cppds::modern`; do not add it to the core umbrella. Follow the existing four-space C++ indentation and descriptive naming. Avoid global `using namespace std`, compiler-specific builtins, and unnecessary dependencies.

```sh
python scripts/verify.py
python scripts/verify.py --cpp20
```

For MSVC, use the CMake/CTest instructions in [getting started](docs/getting-started.md). Run relevant sanitizers when changing ownership, indexing, or pointer/link manipulation.

## A complete change

- State the operation's input, result, failure behavior, and complexity.
- Keep ownership and copy/move behavior explicit.
- Add meaningful tests against a simple independent model where possible.
- Cover empty/singleton/boundary cases and any duplicate policy.
- Add or update the runnable example, expected output, and relevant API/learning guide.
- Keep headers self-contained and examples deterministic.

Do not update output fixtures until you have checked the intended result. Do not add a data structure to the README's implementation list until its code, tests, and explanation exist.

## Pull requests and issue reports

Explain the concrete bug or learning gap and the resulting behavior. Include compiler/platform and verification commands. Bug reports should contain a minimal reproducer, expected result, actual result, and any sanitizer output. Performance claims should include a reproducible workload and measurement conditions.

## License status

This repository currently has no license file. Clarify licensing with the maintainer before contributing third-party code. External references retain their own licenses; no third-party source is vendored here.
