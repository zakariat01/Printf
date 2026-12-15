*This project has been created as part of the 42 curriculum by ztoura.*

# ft_printf

## Description

ft_printf is a reimplementation of the standard C `printf()` function. The goal is to understand variadic functions, format conversion and low-level output using `write()`.

The project implements all nine mandatory conversions: `%c`, `%s`, `%p`, `%d`, `%i`, `%u`, `%x`, `%X` and `%%`. The function returns the number of bytes written, or a negative value on error.

## Instructions

Compile the static library:

```sh
make
```

This creates `libftprintf.a`. To use it, include `ft_printf.h` in your program:

```c
#include "ft_printf.h"

int main(void)
{
    ft_printf("Hello %s! Number: %d\n", "42", 1337);
    return (0);
}
```

Save the example as `main.c` and compile it:

```sh
cc -Wall -Wextra -Werror main.c libftprintf.a -o demo
./demo
```

Other Makefile rules: `make clean` removes object files, `make fclean` also removes the library, and `make re` rebuilds it.

## Algorithm and Data Structures

The format string is parsed from left to right. Ordinary characters are written directly, while a percent sign triggers a conversion helper. A `va_list` tracks the variadic arguments, and `va_arg` retrieves each argument using the correct type. The format pointer and byte counter track the current position and total output.

Decimal and hexadecimal numbers are printed recursively using division and modulo by 10 or 16. Recursion prints the most significant digit first, while a string of hexadecimal digits handles lowercase and uppercase output. Signed numbers reuse the unsigned printing function, and pointer addresses reuse the hexadecimal function.

This approach keeps the conversion logic simple and avoids dynamic memory allocation or temporary number buffers. Recursion uses only O(log n) stack space for a number n, and each digit is printed once.

## Testing

The mandatory conversions were tested with [Tripouille's printfTester](https://github.com/Tripouille/printfTester) and additional independent tests covering output, return values, integer limits, variadic arguments and write errors.

## Resources

- [printf(3)](https://man7.org/linux/man-pages/man3/printf.3.html) - formatted output
- [stdarg(3)](https://man7.org/linux/man-pages/man3/stdarg.3.html) - variadic functions
- [write(2)](https://man7.org/linux/man-pages/man2/write.2.html) - low-level output
- [printfTester](https://github.com/Tripouille/printfTester) - project testing

AI (ChatGPT) was used as a learning aid to understand variadic arguments, CPU registers, memory, recursion and error handling. It helped review and debug the code, suggest improvements to the conversion helpers, run independent tests and write this README.
