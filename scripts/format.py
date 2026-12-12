#!/usr/bin/env python3

# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

"""
Format (or check) C/C++/ObjC/etc. source files with clang-format.

Always uses the nearest .clang-format (or _clang-format) file — one is
required. If any target file has no reachable config, the script aborts
without modifying anything.

Examples
--------
  ./format.py src/ include/          # format in place
  ./format.py --check src/           # CI: exit 1 if reformatting needed
  ./format.py --clang-format clang-format-17 src/
"""

from __future__ import annotations

import argparse
import concurrent.futures
import os
import shutil
import subprocess
import sys
from pathlib import Path

EXTENSIONS = {
  ".c", ".h",
  ".cc", ".cp", ".cpp", ".cxx", ".c++",
  ".hh", ".hpp", ".hxx", ".h++",
  ".m", ".mm",
  ".cu", ".cuh",
  ".proto",
}

SKIP_DIRS = {"build", "third_party"}
CONFIG_NAMES = (".clang-format", "_clang-format")

def find_clang_format(explicit: str | None) -> str:
  """Return path to a clang-format executable."""
  if explicit:
    path = shutil.which(explicit)
    if not path:
      sys.exit(f"error: '{explicit}' not found on PATH")
    return path

  candidates = ["clang-format"] + [f"clang-format-{v}" for v in range(20, 9, -1)]
  for name in candidates:
    path = shutil.which(name)
    if path:
      return path

  sys.exit("error: clang-format not found on PATH "
           "(install it, or pass --clang-format /path/to/clang-format)")


def find_config(start: Path) -> Path | None:
  """Walk up from `start` and return the nearest clang-format config."""
  for parent in (start, *start.parents):
    for name in CONFIG_NAMES:
      candidate = parent / name
      if candidate.is_file():
        return candidate
  return None


def collect_files(paths) -> list[Path]:
  """Expand files/dirs into a de-duplicated, sorted list of Paths."""
  found: dict[Path, None] = {}  # ordered set

  for entry in paths:
    p = Path(entry)
    if p.is_file():
      found[p.resolve()] = None
    elif p.is_dir():
      for root, dirs, files in os.walk(p):
        dirs[:] = [
          d for d in dirs
          if d not in SKIP_DIRS and not d.startswith(".")
        ]
        for name in files:
          if Path(name).suffix.lower() in EXTENSIONS:
            found[(Path(root) / name).resolve()] = None
    else:
      print(f"warning: '{p}' does not exist, skipping", file=sys.stderr)

  return sorted(found)


def format_one(binary, path: Path, check: bool):
  """Run clang-format on a single file. Returns (path, status, detail)."""
  cmd = [binary, "--style=file"]
  cmd.append("--output-replacements-xml" if check else "-i")
  cmd += ["--", str(path)]

  try:
    proc = subprocess.run(cmd, capture_output=True, text=True)
  except OSError as exc:
    return path, "error", str(exc)

  if proc.returncode != 0:
    detail = (proc.stderr or proc.stdout).strip().splitlines()
    return path, "error", detail[0] if detail else f"exit {proc.returncode}"

  if check:
    if "<replacement " in proc.stdout:
      return path, "needs-format", ""
    return path, "unchanged", ""

  return path, "formatted", ""

def main(argv=None) -> int:
  parser = argparse.ArgumentParser(
    description="Run clang-format over files and/or directories, "
                "using the nearest .clang-format file (required).",
  )
  parser.add_argument("paths", nargs="+", help="files and/or directories")
  parser.add_argument("--clang-format", dest="binary",
                      help="clang-format executable to use")
  parser.add_argument("--check", action="store_true",
                      help="don't modify files; exit 1 if any need formatting")
  parser.add_argument("--verbose", "-v", action="store_true",
                      help="print every file's result")
  args = parser.parse_args(argv)

  binary = find_clang_format(args.binary)
  files = collect_files(args.paths)

  if not files:
    print("No matching files found.", file=sys.stderr)
    return 0

  # every file must have a reachable .clang-format
  missing: list[Path] = []
  configs: set[Path] = set()
  for f in files:
    cfg = find_config(f.parent)
    if cfg is None:
      missing.append(f)
    else:
      configs.add(cfg)

  if missing:
    print("error: no .clang-format (or _clang-format) found for "
          f"{len(missing)} file(s):", file=sys.stderr)
    for f in missing[:20]:
      print(f"  {f}", file=sys.stderr)
    if len(missing) > 20:
      print(f"  ... and {len(missing) - 20} more", file=sys.stderr)
    return 2

  jobs = min(32, (os.cpu_count() or 4) * 4)

  if args.verbose:
    print(f"Using {binary}")
    for cfg in sorted(configs):
      print(f"Config: {cfg}")
    print(f"Processing {len(files)} file(s) with {jobs} worker(s)")

  statuses: dict[str, list[Path]] = {
    "formatted": [], "needs-format": [], "unchanged": [], "error": [],
  }

  with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
    futures = [pool.submit(format_one, binary, f, args.check) for f in files]
    for fut in concurrent.futures.as_completed(futures):
      path, status, detail = fut.result()
      statuses[status].append(path)
      if status == "error":
        print(f"ERROR  {path}: {detail}", file=sys.stderr)
      elif status == "needs-format":
        print(f"DIFF   {path}")
      elif args.verbose:
        print(f"{status.upper():<10} {path}")

  formatted = len(statuses["formatted"])
  changed = len(statuses["needs-format"])
  errors = len(statuses["error"])
  unchanged = len(statuses["unchanged"])

  print()
  if args.check:
    print(f"{changed} file(s) need formatting, "
          f"{unchanged} already clean, {errors} error(s).")
    return 1 if (changed or errors) else 0

  print(f"Formatted {formatted} file(s), {unchanged} unchanged, "
        f"{errors} error(s).")
  return 1 if errors else 0


if __name__ == "__main__":
  sys.exit(main())