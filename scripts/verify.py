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
    parser.add_argument("--cpp20", action="store_true", help="Also build C++20 headers, examples, tests, and task pipeline")
    args = parser.parse_args()
    if not shutil.which(args.compiler):
        parser.error(f"Compiler not found: {args.compiler}. Install GCC/Clang or pass --compiler.")
    build = ROOT / "build" / "verify"
    build.mkdir(parents=True, exist_ok=True)
    flags = ["-Wall", "-Wextra", "-Wpedantic", "-Werror", "-I", str(ROOT / "include")]
    flags += shlex.split(os.environ.get("CXXFLAGS", ""))
    if args.sanitize:
        flags += ["-g", "-O1", "-fsanitize=address,undefined", "-fno-omit-frame-pointer"]
    else:
        flags += ["-O2"]
    def compile_flags(standard):
        return [f"-std=c++{standard}", *flags, *(["-pthread"] if standard == 20 else [])]

    # (source, executable name, standard, requires a checked output fixture)
    sources = [(ROOT / "tests" / "test_main.cpp", "test_main", 17, False),
               (ROOT / "tests" / "test_projects.cpp", "test_projects", 17, False)]
    sources += [(p, p.stem, 17, True) for p in sorted((ROOT / "examples").glob("*.cpp"))]
    for name in ("document_search", "route_planner", "sales_analytics"):
        sources.append((ROOT / "projects" / name / "main.cpp", "project_" + name, 17, True))
    if args.cpp20:
        sources.append((ROOT / "tests" / "test_cpp20.cpp", "test_cpp20", 20, False))
        sources += [(p, "cpp20_" + p.stem, 20, True) for p in sorted((ROOT / "examples" / "cpp20").glob("*.cpp"))]
        sources.append((ROOT / "projects" / "task_pipeline" / "main.cpp", "project_task_pipeline", 20, True))
    if args.benchmark:
        sources += [(p, p.stem, 17, False) for p in sorted((ROOT / "benchmarks").glob("*.cpp"))]
    executables = {}
    for source, name, standard, check_output in sources:
        print(f"Build/run {source.relative_to(ROOT)} (C++{standard})", flush=True)
        executable = build / (name + (".exe" if os.name == "nt" else ""))
        executables[name] = executable
        run([args.compiler, *compile_flags(standard), str(source), "-o", str(executable)])
        result = run([str(executable)], capture=True)
        expected = ROOT / "tests" / "expected" / (name + ".txt")
        if check_output:
            if not expected.exists():
                raise RuntimeError(f"Missing output fixture: {expected}")
            if result.stdout != expected.read_text(encoding="utf-8"):
                raise RuntimeError(f"Output mismatch for {source.name}\nExpected:\n{expected.read_text(encoding='utf-8')}Actual:\n{result.stdout}")
        else:
            print(result.stdout, end="")
        if result.stderr:
            print(result.stderr, file=sys.stderr, end="")

    # Exercise non-default CLI inputs and error exits, as well as the default demonstrations.
    cli_cases = [
        ("project_document_search", ["--file", "projects/document_search/sample_documents.txt", "threads"], 0,
         "Query: threads\nMatches: 1\n- Concurrency\nSuggestions for qu: queues\n"),
        ("project_document_search", ["--file"], 1, None),
        ("project_route_planner", ["Home", "Island"], 0, "No route from Home to Island\n"),
        ("project_route_planner", ["Missing", "Office"], 1, None),
        ("project_sales_analytics", ["10", "20", "30"], 0, "Days: 3\nTotal: 60\nPeak: 30\n"),
        ("project_sales_analytics", ["-1"], 1, None),
        ("project_sales_analytics", ["12oops"], 1, None),
    ]
    if args.cpp20:
        cli_cases += [("project_task_pipeline", ["-3", "0", "7"], 0, "Processed: 3\nSquares: 9 0 49\n"),
                      ("project_task_pipeline", ["10001"], 1, None)]
    for name, arguments, code, output in cli_cases:
        result = subprocess.run([str(executables[name]), *arguments], cwd=ROOT, capture_output=True, text=True, timeout=30)
        if result.returncode != code or (output is not None and result.stdout != output):
            raise RuntimeError(f"CLI check failed: {name} {arguments}\n{result.stdout}{result.stderr}")
        if code != 0 and not result.stderr.startswith("Error:"):
            raise RuntimeError(f"Missing diagnostic for {name} {arguments}")
    print(f"All {len(cli_cases)} additional CLI cases passed.")

    def check_header(item):
        header, standard = item
        relative = header.relative_to(ROOT)
        unit = build / ("_".join(relative.parts).replace(".hpp", "_header.cpp"))
        unit.write_text(f'#include "{header.as_posix()}"\nint main() {{}}\n', encoding="utf-8")
        run([args.compiler, *compile_flags(standard), "-fsyntax-only", str(unit)], capture=True)

    headers = [(p, 17) for p in sorted((ROOT / "include" / "cppds").glob("*.hpp"))]
    headers += [(p, 17) for p in sorted((ROOT / "projects").glob("*/*.hpp")) if p.parent.name != "task_pipeline"]
    if args.cpp20:
        headers += [(p, 20) for p in sorted((ROOT / "include" / "cppds" / "cpp20").glob("*.hpp"))]
        headers += [(ROOT / "projects" / "task_pipeline" / "pipeline.hpp", 20)]
    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
        list(pool.map(check_header, headers))
    print(f"All {len(headers)} headers compile independently.")

    documents = [ROOT / "README.md", ROOT / "CONTRIBUTING.md"] + sorted((ROOT / "docs").rglob("*.md"))
    documents += sorted((ROOT / "projects").rglob("*.md"))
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
