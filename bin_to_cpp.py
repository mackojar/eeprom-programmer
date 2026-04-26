#!/usr/bin/env python3
"""
Convert binary files to Arduino C++ format (header + source files).
Usage: python3 bin_to_cpp.py <input_file(s)> <base_name>
Example: python3 bin_to_cpp.py game_data.bin game1
         python3 bin_to_cpp.py file1.bin file2.bin combined_game
"""

import sys
import os


def read_binary_files(file_paths):
    """Read and concatenate binary files."""
    data = bytearray()
    for file_path in file_paths:
        try:
            with open(file_path, 'rb') as f:
                data.extend(f.read())
                print(f"Read {len(f.read())} bytes from {file_path}")
        except FileNotFoundError:
            print(f"Error: File '{file_path}' not found.", file=sys.stderr)
            sys.exit(1)
    return data


def bytes_to_hex_string(data, bytes_per_line=16):
    """Convert bytes to formatted hex string with specified bytes per line."""
    hex_lines = []
    for i in range(0, len(data), bytes_per_line):
        chunk = data[i:i + bytes_per_line]
        hex_values = ', '.join(f'0x{byte:02x}' for byte in chunk)
        
        # Add address offset comment every 4096 bytes (except at start)
        if i > 0 and i % 4096 == 0:
            hex_lines.append(f"    // 0x{i:04x}")
        
        hex_lines.append('    ' + hex_values)
    
    return ',\n'.join(hex_lines)


def generate_header(base_name, size):
    """Generate header file content."""
    guard = f"{base_name.upper()}_H"
    return f"""#pragma once
#include <avr/pgmspace.h>

extern const uint8_t {base_name}[{size}] PROGMEM;
"""


def generate_source(base_name, hex_data, size):
    """Generate source file content."""
    return f"""#include "{base_name}.h"

const uint8_t {base_name}[{size}] PROGMEM = {{
{hex_data}
}};
"""


def main():
    if len(sys.argv) < 3:
        print("Usage: python3 bin_to_cpp.py <input_file(s)> <base_name>")
        print("Example: python3 bin_to_cpp.py game.bin game1")
        print("Example: python3 bin_to_cpp.py file1.bin file2.bin combined")
        sys.exit(1)

    # Last argument is the base name, all others are input files
    base_name = sys.argv[-1]
    input_files = sys.argv[1:-1]

    # Read binary data
    print(f"Reading {len(input_files)} file(s)...")
    binary_data = read_binary_files(input_files)
    data_size = len(binary_data)

    print(f"Total size: {data_size} bytes")

    # Convert to hex
    print("Converting to hex format...")
    hex_string = bytes_to_hex_string(binary_data)

    # Generate files
    header_content = generate_header(base_name, data_size)
    source_content = generate_source(base_name, hex_string, data_size)

    # Write header file
    header_file = f"{base_name}.h"
    with open(header_file, 'w') as f:
        f.write(header_content)
    print(f"Generated: {header_file}")

    # Write source file
    source_file = f"{base_name}.cpp"
    with open(source_file, 'w') as f:
        f.write(source_content)
    print(f"Generated: {source_file}")

    print(f"\nSuccess! Created {header_file} and {source_file}")


if __name__ == "__main__":
    main()
