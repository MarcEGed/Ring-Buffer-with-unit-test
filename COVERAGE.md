# Code Coverage with lcov

## What is lcov?

`lcov` is a tool that measures **which lines of your code are actually executed by your tests**. It tells you what percentage of your code is covered, and generates an HTML report showing exactly which lines were hit and which were missed.

---

## Basics

Install lcov:

```bash
sudo apt install lcov -y
```

Add coverage flags to  root `CMakeLists.txt`:

```cmake
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} --coverage")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
```

---

## Use

### 1. Clean build

Start from a clean build when measuring coverage:

```bash
rm -rf build
mkdir build && cd build
cmake ..
make
```

### 2. Run  tests

Coverage data is only generated when the binary executes:

```bash
./tests/test_ring_buffer
```

### 3. Verify coverage data generation
```bash
find . -name "*.gcda"
```

`.gcda` files for each compiled source file should exist.
 If there's nothing, coverage flags aren't being applied.

### 4. Capture coverage data

```bash
lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch
```

### 5. Filter out system and GTest code

Else, your percentages won't be accurate, they'll be way down:

```bash
lcov --remove coverage.info '/usr/*' '*/googletest/*' '*/gtest/*' \
     --output-file coverage.info --ignore-errors empty,mismatch
```

### 6. Generate the HTML report

```bash
genhtml coverage.info --output-directory coverage_report
```

### 7. Open the report

On WSL:

```bash
explorer.exe coverage_report/index.html
```

---

## Reading the Report

The report shows three levels:

- **Directory view** — overall coverage per folder
- **File view** — coverage per file
- **Line view** — each line highlighted green (covered) or red (not covered)

| Colour | Meaning |
|--------|---------|
| Green  | This line was executed by at least one test |
| Red    | This line was never executed |
| Orange | A branch was only partially covered |

---

## Full Command Sequence
```bash
# From inside build directory, after running tests:
lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch
lcov --remove coverage.info '/usr/*' '*/googletest/*' '*/gtest/*' --output-file coverage.info --ignore-errors empty,mismatch
genhtml coverage.info --output-directory coverage_report
explorer.exe coverage_report/index.html
```

---
