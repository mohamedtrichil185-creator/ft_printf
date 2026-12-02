*This project has been created as part of the 42 curriculum by mtraichl.*

# ft_printf

## Description

The `ft_printf` project is part of the 42 curriculum. Its goal is to recreate the behavior of the standard C `printf()` function by implementing a custom formatted output function.

The project introduces important concepts in C programming, including:

- Variadic functions and `stdarg.h`.
- Format string parsing.
- Type conversions.
- Memory management.
- Modular programming.
- Static libraries.
- Handling different formatting options.

The mandatory part supports the following conversions:

| Conversion | Description |
|---|---|
| `%c` | Prints a character. |
| `%s` | Prints a string. |
| `%p` | Prints a pointer address. |
| `%d` | Prints a signed decimal integer. |
| `%i` | Prints a signed integer. |
| `%u` | Prints an unsigned decimal integer. |
| `%x` | Prints a hexadecimal number in lowercase. |
| `%X` | Prints a hexadecimal number in uppercase. |
| `%%` | Prints the `%` character. |

The bonus part extends the mandatory functionality by supporting formatting flags and field width.

## Features

### Mandatory part

- Support for the required conversions.
- Handling of variadic arguments.
- Counting the number of printed characters.
- Reusing functions from the `libft` library.

### Bonus part

The bonus implementation supports combinations of formatting flags and field width:

| Flag | Description |
|---|---|
| `-` | Left-aligns the output. |
| `0` | Pads the output with zeros. |
| `.` | Sets the precision. |
| `#` | Adds an alternative prefix for hexadecimal conversions. |
| `+` | Displays the sign for positive signed numbers. |
| ` ` | Displays a leading space for positive signed numbers when applicable. |
| `width` | Sets the minimum field width. |

These options can be combined. For example:

- `%-10d`
- `%010d`
- `%10.5d`
- `%-10.5d`
- `%#x`
- `%+d`

## Algorithm and Data Structures

### 1. General architecture

The implementation follows a parsing and dispatching approach.

Instead of handling the entire format string in one operation, the program processes it character by character.

When it encounters a normal character, it prints it directly. When it encounters `%`, it starts processing a format specification.

The general execution flow is:

1. Read the format string.
2. Detect a format specification.
3. Parse its formatting options.
4. Store the parsed information.
5. Retrieve the corresponding argument.
6. Determine how the value should be formatted.
7. Print the result.
8. Update the total number of printed characters.

This separation makes the implementation easier to understand, maintain, and extend.

### 2. Bonus algorithm: parsing the format

The bonus part requires more than identifying a conversion character. A format specification can contain several options that affect the final output.

For example:

`%#-+010x`

This specification contains several formatting options:

- `#`: alternative hexadecimal prefix.
- `-`: left alignment.
- `+`: sign option.
- `0`: zero padding.
- `10`: minimum field width.
- `x`: hexadecimal conversion.

The general specification has this shape:

`%[flags][width][.precision][conversion]`

The parser reads the specification from left to right:

1. **Flags**: while the current character is one of `-`, `0`, `#`, `+` or space, the matching field is set in the structure. Flags can be repeated and appear in any order.
2. **Width**: the digits that follow are converted into a number and stored as the minimum field width.
3. **Precision**: if a `.` is found (`handl_dot`), `dot` is set to `1`, and the digits after it are read and converted with `ft_atoi` into `dot_number`. A `.` with no digits means a precision of `0`.
4. **Conversion**: the next character selects the conversion (`c`, `s`, `p`, `d`, `i`, `u`, `x`, `X`, `%`) and the matching printing function is called.

The information is stored in a structure so that the printing functions can access the formatting options without parsing the same specification again.

### 3. Data structures: `t_flags` and `t_man`

Two structures are used. Both are allocated with `malloc` at the start of `take_format()` and freed at its end.

**`t_flags` (the parsed format)** stores what the user wrote in the format string:

| Field | Meaning |
|---|---|
| `mines` | `-` flag (left alignment). |
| `zero` | `0` flag. |
| `hash` | `#` flag. |
| `dot` | `1` if a precision was written (even if it is `.` alone). |
| `dot_number` | The number written after the dot (the precision). |
| `width` | The minimum field width. |
| `plus` | `+` flag. |
| `space` | ` ` space flag.

**`t_man` (the "manager": the calculated layout)** stores what must be printed around the value:

| Field | Meaning |
|---|---|
| `perfix_type` | The prefix characters: the sign (`-`, `+`, space) for `%d` / `%i`, or `0x` / `0X` for hexadecimal. |
| `perfix_len` | Length of the prefix: `0`, `1` (sign) or `2` (`0x`). |
| `src_len` | Number of digits of the value. |
| `zeros` | Number of `0` characters to print before the digits. |
| `pad` | Number of space characters to print for the field width. |
| `left` | `1` if the padding goes on the right (left alignment). |

**Why two structures?**

`t_flags` is filled once by the parser and is never modified by the printing functions. `t_man` is filled by the calculation step for each value. This separates *what the user asked* from *what must be printed*, so the printing functions only have to follow the numbers in `t_man`.

Using structures also avoids passing many separate values between functions, and lets all conversion functions share the same formatting information.

### 4. Cleaning and resolving flag interactions

Not every flag can be applied independently.

Some flags have priority over others, depending on the formatting rules.

| Rule | Reason |
|---|---|
| `-` disables `0` | A left-aligned value cannot be padded with zeros on its left. |
| `+` disables space | Both control the sign position; `+` has priority. |
| A precision disables `0` (integer conversions) | When a precision is given, zeros come from the precision, not from the `0` flag. |

These rules are applied in `clean_flags()`, **before** any calculation. This is important: the calculation functions can then trust the flags and do not repeat the priority logic.

The function `take_format()` runs these steps in this order:

```
ini_flags -> set_flags (parse) -> clean_flags (resolve conflicts) -> ini_man -> get_conversion (print)
```

### 5. Calculating the output (padding, zeros, prefix)

After parsing and resolving the flags, the function `set_man()` calculates the layout of one value and stores it in `t_man`.

The final output is always built in this order:

```
[ spaces ][ prefix ][ zeros ][ digits ]          (right alignment)
[ prefix ][ zeros ][ digits ][ spaces ]          (left alignment, flag -)
```

Before `set_man()` is called, two values are known:

- `src_len`: the number of digits of the value (calculated with `get_len_of_number`).
- `perfix_len`: `1` if the value is negative or a sign flag applies, `2` if `#` is used on a non-zero hexadecimal value (this is why `get_perfix_hex_lower` and `get_perfix_hex_upper` check `hash && n`), otherwise `0`.

Then `set_man()` does three things:

```c
void set_man(t_flags *p, t_man **m)
{
    get_pad(m, p);      // step 1: width padding
    get_zeros(m, p);    // step 2: precision zeros and 0 flag
    if (p->mines)       // step 3: left alignment
        (*m)->left = 1;
}
```

#### Step 1: `get_pad()` calculates the basic padding

It adds the sizes of everything that is already printed, and gives the rest of the width to the padding:

```
total = perfix_len + src_len
if (width > total)  pad = width - total
else                pad = 0
```

At this moment `zeros` is still `0`, so this is the padding for a value without precision and without the `0` flag.

#### Step 2: `get_zeros()` corrects `zeros` and `pad`

This function handles the two sources of zeros.

**A) Precision (`.`).** The precision is the minimum number of digits, so the missing digits are zeros:

```
if (dot)
{
    if (dot_number > src_len)
    {
        zeros = dot_number - src_len
        if (width >= dot_number + perfix_len)
            pad = width - dot_number - perfix_len
    }
}
```

Here the padding is recalculated: the number now takes `perfix_len + dot_number` characters, and the padding is the rest of the width.

**B) The `0` flag.** The zeros replace the spaces, so the padding moves into `zeros`:

```
if (zero)
{
    zeros += pad
    pad = 0
}
```

Because `clean_flags()` already disabled `0` when there is a precision or a `-` flag, this case happens only for a simple right-aligned value.

**C) Safety check.** If the width is smaller than what the number already needs, there is no padding:

```
if (width < perfix_len + zeros + src_len)
    pad = 0
```

#### Step 3: the printing functions follow `t_man`

The functions `handl_left()` and `handl_right()` in `ft_print_d_i_bonus.c` only print what `t_man` says, using a helper `ft_pad(c, n)` that prints the character `c` exactly `n` times:

```
handl_right:  ft_pad(' ', pad) -> prefix -> ft_pad('0', zeros) -> number
handl_left:   prefix -> ft_pad('0', zeros) -> number -> ft_pad(' ', pad)
```

Every write is checked. If one of them fails, the count is set to `-1` and the function stops immediately.

#### Special case: value `0` with precision `0`

For `printf("%.0d", 0)`, the real `printf` prints **no digits**. The function `get_num()` handles this before the normal printing, because `src_len` would otherwise count the digit `0`:

- If there is a prefix: only the prefix is printed.
- If there is a width: only `width` spaces are printed.
- If there is neither: `print_d_i()` returns `0` immediately.

#### Worked examples (from the algorithm)

**`%10.5d` with `42`**: `src_len = 2`, `perfix_len = 0`

1. `get_pad`: `total = 2`, `pad = 10 - 2 = 8`
2. `get_zeros`: `zeros = 5 - 2 = 3`, `pad = 10 - 5 - 0 = 5`
3. Output (right): 5 spaces + 3 zeros + `42` = `     00042`

**`%-8.3d` with `7`**: `src_len = 1`, `perfix_len = 0`

1. `get_pad`: `pad = 8 - 1 = 7`
2. `get_zeros`: `zeros = 3 - 1 = 2`, `pad = 8 - 3 = 5`
3. `left = 1`. Output: `007` + 5 spaces = `007     `

**`%05d` with `-42`**: `src_len = 2`, `perfix_len = 1`

1. `get_pad`: `total = 3`, `pad = 5 - 3 = 2`
2. `get_zeros`: the `0` flag is set, so `zeros = 0 + 2 = 2`, `pad = 0`
3. Output: `-` + `00` + `42` = `-0042`

**`%#08x` with `255`**: `src_len = 2`, `perfix_len = 2`

1. `get_pad`: `total = 4`, `pad = 8 - 4 = 4`
2. `get_zeros`: `zeros = 4`, `pad = 0`
3. Output: `0x` + `0000` + `ff` = `0x0000ff`

**`%5.0d` with `0`**: special case, only 5 spaces are printed.

#### Other conversions

- **`%c`**: the length is always `1`. The padding is `width - 1` spaces, on the left, or on the right with `-`.
- **`%s`**: a `NULL` string is printed as `(null)`. A precision truncates the string, so its length is `min(strlen, precision)`. The padding is `width - length` spaces.
- **`%p`**: printed as `0x` followed by the hexadecimal address, with the same width and `-` rules.
- **`%u`, `%x`, `%X`**: use the same `t_man` calculation as `%d`, with no sign (hexadecimal can have the `0x` prefix).
- **`%%`**: prints a single `%`.

### 6. Printing and counting

After the calculation, the function `get_conversion()` dispatches to the right printing function according to the conversion character (`c`, `s`, `d`/`i`, `p`, `x`, `X`, `u`, `%`).

The implementation separates conversion-specific printing from the general parsing process. Each conversion function uses the layout prepared in `t_man`.

The total number of printed characters is updated during execution: every helper (`ft_pad`, `put_nbr_len`, `print_x1`, ...) writes and adds the number of characters it wrote to `count`, and `get_conversion()` returns the sum. If any `write` fails, `-1` is returned. This value is important because `ft_printf()` must return the number of characters printed.

## Technical Choices

### Variadic functions

The project uses the `stdarg.h` library to access a variable number of arguments.

The main variadic operations are:

- `va_start`: initializes access to the arguments.
- `va_arg`: retrieves the next argument.
- `va_copy`: copies a variadic argument list when needed.
- `va_end`: finishes access to the arguments.

### Modular design

The implementation separates different responsibilities into functions and source files.

This approach helps to:

- Reduce unnecessary complexity.
- Separate parsing from printing.
- Reuse common operations.
- Make debugging easier.
- Keep the mandatory and bonus implementations organized.

### Static library

The project produces a static library named `libftprintf.a`.

It also uses functions from the `libft` library developed during the 42 curriculum.

## Instructions

### Compilation

Clone the repository and enter the project directory.

Compile the mandatory part:

`make`

Compile the bonus part:

`make bonus`

Clean object files:

`make clean`

Remove object files and the generated library:

`make fclean`

Recompile the project:

`make re`

### Usage

Include the appropriate header in your C program and link the generated library during compilation.

The library provides the `ft_printf()` function, which can be used to print formatted output.

## Resources

The following resources were used to understand the concepts and behavior required by this project:

- [Linux manual: printf(3)](https://man7.org/linux/man-pages/man3/printf.3.html)
- [Linux manual: stdarg(3)](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [GNU C Library: Formatted Output](https://www.gnu.org/software/libc/manual/html_node/Formatted-Output.html)
- [C reference: Variadic functions](https://en.cppreference.com/w/c/variadic.html)
- The 42 `ft_printf` project subject.
- C language documentation and compiler diagnostics.

### AI Usage

AI tools were used as learning and debugging assistance during the development of this project.

They were used for:

- Understanding variadic functions and format specifications.
- Clarifying the behavior of formatting flags and their interactions.
- Investigating compilation errors and unexpected behavior.
- Discussing possible algorithmic approaches and code organization.
- Improving understanding of C documentation and standard library behavior.

The implementation decisions, code organization, testing, and final integration were handled by the project author. AI was used as a support tool for understanding and problem-solving, not as a replacement for learning or project development.

## Author

**mtraichl**

42 / 1337 Student
