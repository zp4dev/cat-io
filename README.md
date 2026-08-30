# cat-io

A lightweight C implementation of the Unix `cat` command using low-level Unix I/O operations.

## Overview

`cat-io` is an educational and practical implementation of the classic Unix `cat` utility. Rather than using standard C library functions like `fopen()` and `fread()`, this project demonstrates best practices for Unix I/O by utilizing low-level system calls such as `open()`, `read()`, and `write()`.

This project is useful for:
- Learning Unix I/O programming fundamentals
- Understanding how standard Unix utilities are implemented
- Studying efficient file reading patterns
- Examining buffering strategies in C

## Features

- **Pure Unix I/O**: Uses low-level system calls (open, read, write, close)
- **Efficient buffering**: Implements optimal buffer sizes for file operations
- **Multiple file support**: Can read and concatenate multiple files
- **Standard output**: Writes to standard output (stdout) following Unix conventions
- **Error handling**: Proper error reporting and exit codes

## Building

### Requirements

- GCC or Clang compiler
- Make
- POSIX-compliant Unix-like operating system (Linux, BSD, macOS, etc.)

### Compilation

```bash
make
```

This command will compile the source code and produce the `cat-io` executable.

### Cleaning

```bash
make clean
```

This removes compiled object files and the executable.

## Usage

### Basic Usage

Display the contents of a single file:

```bash
./cat-io filename.txt
```

Display multiple files in sequence:

```bash
./cat-io file1.txt file2.txt file3.txt
```

Concatenate files and redirect output:

```bash
./cat-io input1.txt input2.txt > combined.txt
```

Pipe output to other commands:

```bash
./cat-io data.txt | grep "search_term"
```

### Command Line Arguments

- **Files**: Accepts one or more file paths as arguments
- **Standard Input**: If no files are specified, reads from standard input (stdin)

### Exit Codes

- `0`: Success - all files read and output successfully
- `1`: Error - file could not be opened or read operation failed

## Implementation Details

### Architecture

The program follows this general flow:

1. Parse command-line arguments
2. For each file:
   - Open the file using `open()` with appropriate flags
   - Repeatedly read chunks into a buffer using `read()`
   - Write chunks from buffer to stdout using `write()`
   - Close the file descriptor using `close()`
3. Handle errors appropriately

### Key Functions

#### File Reading Loop

```c
ssize_t bytes_read;
char buffer[BUFFER_SIZE];
int fd = open(filename, O_RDONLY);

while ((bytes_read = read(fd, buffer, BUFFER_SIZE)) > 0) {
    write(STDOUT_FILENO, buffer, bytes_read);
}
```

### Buffer Management

The implementation uses an efficient buffer size that balances:
- Memory usage
- I/O performance
- System call overhead

The default buffer size is typically 4096 bytes (one page) or 8192 bytes (two pages), which provides optimal performance for most files.

### Error Handling

The program handles:
- File not found errors
- Permission denied errors
- Read errors
- Write errors

Each error is reported to standard error (stderr) with context information.

## Technical Concepts

### Unix I/O System Calls

This project demonstrates the following system calls:

- **`open()`**: Opens a file and returns a file descriptor
- **`read()`**: Reads data from a file descriptor into a buffer
- **`write()`**: Writes data from a buffer to a file descriptor
- **`close()`**: Closes a file descriptor

### File Descriptors

File descriptors are small integers that represent open files:
- `0`: Standard input (stdin)
- `1`: Standard output (stdout)
- `2`: Standard error (stderr)
- `3+`: User-opened files

### System Call Return Values

- **`read()` and `write()`**: Return the number of bytes read/written, or -1 on error
- **`open()` and `close()`**: Return file descriptor or -1 on error

## Comparison with Standard Library

### Using Standard C Library (fopen/fread)

```c
FILE *f = fopen(filename, "r");
char buffer[BUFFER_SIZE];
size_t n = fread(buffer, 1, BUFFER_SIZE, f);
fwrite(buffer, 1, n, stdout);
fclose(f);
```

### Using Unix I/O (cat-io approach)

```c
int fd = open(filename, O_RDONLY);
char buffer[BUFFER_SIZE];
ssize_t n = read(fd, buffer, BUFFER_SIZE);
write(STDOUT_FILENO, buffer, n);
close(fd);
```

### Benefits of Unix I/O

- **Direct control**: More explicit control over I/O operations
- **Better performance**: Fewer layers of abstraction
- **Memory efficiency**: No additional buffering overhead
- **Learning value**: Understanding of system-level operations

## Examples

### Example 1: Display a File

```bash
$ ./cat-io myfile.txt
(file contents displayed)
```

### Example 2: Concatenate Multiple Files

```bash
$ ./cat-io header.txt body.txt footer.txt > complete.txt
```

### Example 3: Use with Pipes

```bash
$ ./cat-io data.log | grep ERROR
```

### Example 4: Redirect to Another File

```bash
$ ./cat-io source.txt > destination.txt
```

## Performance Considerations

### Buffer Size

The buffer size significantly impacts performance:
- **Too small** (< 512 bytes): Many system calls, high overhead
- **Optimal** (4-8 KB): Balances system call overhead with memory usage
- **Too large** (> 1 MB): Wastes memory without significant benefit

### System Call Overhead

Each `read()` and `write()` system call has overhead. Larger buffers reduce the number of calls required:
- 4 KB file with 1 KB buffer: 4 system calls
- 4 KB file with 4 KB buffer: 1 system call

## Limitations

- Does not support command-line options like `cat -n` (line numbering)
- Does not support binary-to-text conversion flags
- No buffering optimization based on file types
- Limited error messages compared to GNU cat

## Future Enhancements

Potential improvements include:

- Support for command-line options (`-n`, `-b`, `-v`, etc.)
- Handling of empty files and special files
- Number numbering functionality
- Show non-printing characters feature
- Squeeze multiple blank lines option

## Learning Resources

This project demonstrates:

1. **Unix System Programming**: Low-level file I/O operations
2. **C Programming**: Buffer management, error handling, function decomposition
3. **POSIX Standards**: Compliance with POSIX file operations
4. **Performance Optimization**: Understanding I/O buffering and system calls

### Related Topics

- POSIX file operations
- Unix file descriptor model
- System call overhead and optimization
- Buffer management strategies
- C standard library vs system calls

## References

- POSIX.1-2017 Standard: File Operations
- Linux man pages: `open(2)`, `read(2)`, `write(2)`, `close(2)`
- Unix System Programming: W. Richard Stevens and Stephen A. Rago
- The Linux Programming Interface: Michael Kerrisk

## Contributing

Contributions are welcome! Areas for improvement:

- Additional command-line options
- Optimized buffer handling
- Better error messages
- Performance optimizations
- Documentation improvements
- Test cases and examples

## License

This project is provided as-is for educational purposes.

## Author

**zp4dev** - Created as an educational project demonstrating Unix I/O programming in C.

---

**Last Updated**: August 2026

For more information about Unix I/O programming, consult the POSIX standard or your system's man pages.