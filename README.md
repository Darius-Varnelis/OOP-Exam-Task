# OOP-Exam-Task

A small C++17 command-line tool that analyzes a text file to produce a word cross-reference table and extract URLs.

## Features

- Reads `text.txt` line by line and normalizes tokens by stripping leading/trailing punctuation (`.,!?;:/-&"'()[]{}#`) and lowercasing.
- Counts occurrences and records the unique 1-based line numbers for each word using `std::map<std::string, WordInfo>`.
- Writes a formatted table of words appearing more than once (`Word`, `Count`, `Lines`) to `result.txt`.
- Extracts URLs matching `http://`, `https://`, `www.`, or a valid TLD from `iana_tld_list.txt` (before any `/`) and writes them one per line to `url.txt` (preserving duplicates).

## Project Structure

- `main.cpp` – Entry point; reads `../text.txt`, aggregates word statistics, writes `../url.txt`, and outputs `../result.txt`.
- `utils.h` / `utils.cpp` – `WordInfo` struct and helper functions (`clean_word`, `is_url`, `load_tlds`, `print_table`).
- `CMakeLists.txt` – CMake build configuration (CMake 3.16+, C++17).
- `iana_tld_list.txt` – IANA top-level domain list used for URL detection.
- `text.txt` – Input text file.
- `url.txt` – Output file containing detected URLs.
- `result.txt` – Output table of repeated words and their line numbers.

## Build and Run

The program uses relative paths (`../text.txt`, `../iana_tld_list.txt`, `../url.txt`, `../result.txt`), so run the executable from a first-level build directory (such as `build/` or CLion's `cmake-build-debug/`):

```bash
cmake -S . -B build
cmake --build build
cd build
./OOP_Exam_Task
```

Outputs are written to `result.txt` and `url.txt` in the repository root.

## License

Licensed under the [GNU General Public License v3.0](LICENSE).
