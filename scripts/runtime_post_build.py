#!/usr/bin/env python3

# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

import argparse
import shutil
from pathlib import Path

def main() -> None:
  parser = argparse.ArgumentParser()
  parser.add_argument("--source", type=Path, required=True)
  parser.add_argument("--output", type=Path, required=True)
  args = parser.parse_args()

  source = args.source.resolve()
  output = args.output.resolve()

  license_dir = output / "licenses"

  shutil.rmtree(license_dir, ignore_errors=True)
  shutil.copytree(source / "licenses", license_dir)

  shutil.copy2(source / "README.md", output / "README.md")
  shutil.copy2(source / "LICENSE.md", output / "LICENSE.md")
  shutil.copy2(source / "THIRD-PARTY-NOTICES.md", output / "THIRD-PARTY-NOTICES.md")

if __name__ == "__main__":
  main()
