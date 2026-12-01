*This project has been created as part of the 42 curriculum by moabdess.*

## Description

**ft_printf** is a project that requires us to recode the `printf` function of the C library.\
It is prototyped as follows : `int ft_printf(const char *format, ...);`\
It returns the number of characters printed and handles the following conversions : `%c` `%s` `%d` `%i` `%u` `%x` `%X` `%p` `%%`.\
**Bonus** : the bonus version handles the flags `-` `0` `.` `#` `+` and `space` as well as the field width.

*This project recieved **outstanding project** during the 42 evaluation from all 3 evaluators*

## Personal Challenge
As a personal challenge, i aimed to write the whole madatory part of `ft_printf` with the least amount of functions possible.\
The whole mandatory part fits in a **single file** under **100 lines of code** (including the 42 header) with only **4 functions**.

To achieve this, i had to use some tricks and basically 2 functions handle all the conversions :
- `ft_putstr` handles both `%c` and `%s`
- `ft_putnbr_base` handles all the numerical values (`%d` `%i` `%u` `%x` `%X` `%p`)

## Instructions

In order to compile this project, use the provided `Makefile` :

```bash
make
```
or
```bash
make all
```
creates the `libftprintf.a` static library at the root of the repository.

```bash
make bonus
```
creates the `libftprintf.a` static library with the bonus part included.

```bash
make clean
```
deletes all created object files.

```bash
make fclean
```
deletes all created object files as well as the libftprintf.a library.

```bash
make re
```
deletes all created object files and the libftprintf.a library then recompiles the project.

Compile your own `main` with the library like this :
```bash
cc -Wall -Werror -Wextra main.c libftprintf.a -I.
```

## Chosen Algorithm

For this project, we recieve the `format` string and have to parse it one character at a time using `va_list`, `va_start`, `va_arg` and `va_end` to print the given arguments.

When `ft_printf` is called :
- if the character is not a `%`, it is written with `write`.
- if it is a `%`, the next character is the type and `ft_putarg` is called to assign the right function to print the corresponding argument.
- For numbers `ft_putnbr_base` is called and for `%c` and `%s` we call `ft_putstr`
- every `write` returns the number of characters printed, which are added together to get the final return value of `ft_printf`.

### Bonus
For the bonus part, the format is parsed before the print : `ft_parse_flags` reads the flags, then the width, then the precision (after the `.`) then the type, and stores everything in a structure `t_flags`.\
Depending on the type :
- `ft_print_numerical` handles numbers : it counts the number of digits, chooses the prefix (`-`, `+`, ` `, `0x`) depending on the flag and the given argument and how many zeros are needed, then prints the padding, the prefix, the zeros and the number in the right order (or with the padding after if `-` flag is present).
- `ft_print_width` handles `%c` and `%s` padding.

## Data Structure

The mandatory part does not use any structure, only the `va_list` used to go through the arguments.

The bonus part uses a structure to store everything found while parsing the format string :

```c
typedef struct s_flags
{
	int		minus;
	int		zero;
	int		point;
	int		hash;
	int		space;
	int		plus;
	int		width;
	int		precision;
	char	type;
}	t_flags;
```
Every flag is a boolean, `width` and `precision` store the numbers read in the format and `type` stores the type character after the %. The structure is reset with `assign_args` at the start of every call of `ft_parse_flags` for every new argument.

## Resources

- Manual page of the printf function

- The 42 Printf subject pdf

- documentation of format identifiers *(was especially used when researching for the bonus part)* : https://www.lix.polytechnique.fr/~liberti/public/computing/prog/c/C/FUNCTIONS/format.html

- printf wikipedia page *(detailed explanation of the flag outputs and the width field, very useful for the bonus part)* : https://en.wikipedia.org/wiki/Printf

- an online printf tester *(was useful to test the project specifically for the bonus part with it containing more than 750 tests for the bonus flags)* : https://github.com/Tripouille/printfTester

- *Claude* was used to generate a list of all possible cases that need to be handled for the bonus flags.

- **AI was not used in any part of this project except for the previously mentioned task which was for research only**