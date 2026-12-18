#!/usr/bin/env python3
"""Build/test without CMake. Requires Python 3.8+ and GCC or Clang in PATH."""
import argparse
import concurrent.futures
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]


def run(command, capture=False):
    return subprocess.run(command, cwd=ROOT, check=True, text=True,
                          stdout=subprocess.PIPE if capture else None,
                          stderr=subprocess.PIPE if capture else None, timeout=180)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default=os.environ.get("CXX", "g++"))
    parser.add_argument("--sanitize", action="store_true", help="GCC/Clang ASan + UBSan (requires runtime support)")
    parser.add_argument("--benchmark", action="store_true", help="Build and run the illustrative benchmark")
    args = parser.parse_args()
    if not shutil.which(args.compiler):
        parser.error(f"Compiler not found: {args.compiler}. Install GCC/Clang or pass --compiler.")
    build = ROOT / "build" / "verify"
    build.mkdir(parents=True, exist_ok=True)
    flags = ["-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-I", str(ROOT / "include")]
    flags += shlex.split(os.environ.get("CXXFLAGS", ""))
    if args.sanitize:
        flags += ["-g", "-O1", "-fsanitize=address,undefined", "-fno-omit-frame-pointer"]
    else:
        flags += ["-O2"]
    sources = [ROOT / "tests" / "test_main.cpp"] + sorted((ROOT / "examples").glob("*.cpp"))
    if args.benchmark:
        sources += sorted((ROOT / "benchmarks").glob("*.cpp"))
    for source in sources:
        print(f"Build/run {source.relative_to(ROOT)}", flush=True)
        executable = build / (source.stem + (".exe" if os.name == "nt" else ""))
        run([args.compiler, *flags, str(source), "-o", str(executable)])
        result = run([str(executable)], capture=True)
        expected = ROOT / "tests" / "expected" / (source.stem + ".txt")
        if source.parent.name == "examples":
            if not expected.exists():
                raise RuntimeError(f"Missing output fixture: {expected}")
            if result.stdout != expected.read_text(encoding="utf-8"):
                raise RuntimeError(f"Output mismatch for {source.name}\nExpected:\n{expected.read_text(encoding='utf-8')}Actual:\n{result.stdout}")
        else:
            print(result.stdout, end="")
        if result.stderr:
            print(result.stderr, file=sys.stderr, end="")

    def check_header(header):
        unit = build / (header.stem + "_header.cpp")
        unit.write_text(f"#include <cppds/{header.name}>\nint main() {{}}\n", encoding="utf-8")
        run([args.compiler, *flags, "-fsyntax-only", str(unit)], capture=True)

    headers = sorted((ROOT / "include" / "cppds").glob("*.hpp"))
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(check_header, headers))
    print(f"All {len(headers)} headers compile independently.")

    documents = [ROOT / "README.md", ROOT / "CONTRIBUTING.md"] + sorted((ROOT / "docs").rglob("*.md"))
    for document in documents:
        # Bracket examples inside code are not Markdown links (for example [c](d)).
        markdown = re.sub(r"```.*?```|`[^`\n]*`", "", document.read_text(encoding="utf-8"), flags=re.DOTALL)
        for target in re.findall(r"\]\(([^\s)]+)(?:\s+[^)]*)?\)", markdown):
            if "://" in target or target.startswith(("#", "mailto:")):
                continue
            target = target.split("#", 1)[0]
            if not (document.parent / target).exists():
                raise RuntimeError(f"Broken local link in {document.relative_to(ROOT)}: {target}")
    print(f"Local links checked in {len(documents)} documents.")
    print("Verification passed: tests, example output, standalone headers, documentation links.")


if __name__ == "__main__":
    try:
        main()
    except (subprocess.CalledProcessError, subprocess.TimeoutExpired, RuntimeError) as error:
        print(f"Verification failed: {error}", file=sys.stderr)
        if getattr(error, "stdout", None):
            print(error.stdout, file=sys.stderr)
        if getattr(error, "stderr", None):
            print(error.stderr, file=sys.stderr)
        sys.exit(1)
