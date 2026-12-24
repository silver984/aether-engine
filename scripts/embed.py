
#!/usr/bin/env python3

# Copyright (c) 2026 silver984 (https://github.com/silver984)
# SPDX-License-Identifier: GPL-3.0

import argparse
import re
from pathlib import Path

def makeid(filename: str) -> str:
  name = re.sub(r"[^a-zA-Z0-9_]", "_", filename)
  if not name or name[0].isdigit():
    name = "_" + name
  return name

def embedfile(input_path: Path, output_dir: Path) -> None:
  data = input_path.read_bytes()
  name = makeid(input_path.name)
  nameupper = name.upper()
  output_dir.mkdir(parents=True, exist_ok=True)
  output_path = output_dir / f"{name}.h"
  lines = [
    ", ".join(f"0x{byte:02X}" for byte in data[i:i + 16])
    for i in range(0, len(data), 16)
  ]
  array = ",\n  ".join(lines)
  header = f"""\
#ifndef __AETHER_EMBED_{nameupper}_HPP__
#define __AETHER_EMBED_{nameupper}_HPP__

#include <cstdint>

namespace aether {{

inline constexpr uint8_t embed_{name}[] = {{
  {array}
}};

}}

#endif
"""
  output_path.write_text(header, encoding="utf-8")
  print(f"Embedded {input_path} -> {output_path} ({len(data)} bytes)")

def main():
  parser = argparse.ArgumentParser(description="Embed a file into a C++ header.")
  parser.add_argument("input", type=Path, help="Input file")
  parser.add_argument("output_dir", type=Path, help="Output directory")
  args = parser.parse_args()
  embedfile(args.input, args.output_dir)

if __name__ == "__main__":
  main()
