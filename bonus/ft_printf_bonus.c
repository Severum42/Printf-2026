/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:09:01 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/28 14:44:55 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static	int	ft_putstr(char *str, int len)
{
	if (!str)
		return (write(1, "(null)", 6));
	if (len == 0)
		while (str[len])
			++len;
	return (write(1, str, len));
}

static	int	ft_putnbr_base(unsigned long nbr, char *base, char type)
{
	int	len;
	int	base_len;

	len = 0;
	if (type == 'p')
	{
		if (!nbr)
			return (ft_putstr("(nil)", 5));
		len = ft_putstr("0x", 2);
	}
	else if (type == 'd' && (long)nbr < 0)
	{
		len = ft_putstr("-", 1);
		nbr = (long)nbr * -1;
	}
	base_len = 0;
	while (base[base_len])
		++base_len;
	if (nbr >= (unsigned long)base_len)
		len += ft_putnbr_base(nbr / base_len, base, 0);
	len += ft_putstr(base + (nbr % base_len), 1);
	return (len);
}

static	int	ft_putarg(char type, va_list args)
{
	char	c;

	if (type == 'c')
	{
		c = va_arg(args, int);
		return (ft_putstr(&c, 1));
	}
	else if (type == 's')
		return (ft_putstr(va_arg(args, char *), 0));
	else if (type == 'd' || type == 'i')
		return (ft_putnbr_base(va_arg(args, int), "0123456789", 'd'));
	else if (type == 'u')
		return (ft_putnbr_base(va_arg(args, unsigned int), "0123456789", 0));
	else if (type == 'x')
		return (ft_putnbr_base(va_arg(args, unsigned int),
				"0123456789abcdef", 0));
	else if (type == 'X')
		return (ft_putnbr_base(va_arg(args, unsigned int),
				"0123456789ABCDEF", 0));
	else if (type == 'p')
		return (ft_putnbr_base(va_arg(args, unsigned long),
				"0123456789abcdef", 'p'));
	else if (type == '%')
		return (ft_putstr("%", 1));
	return (0);
}

int	ft_printf(const char *format, ...)
{
	int		i;
	int		len;
	va_list	args;

	i = -1;
	len = 0;
	va_start(args, format);
	while (format[++i])
	{
		if (format[i] == '%' && format[i + 1])
			len += ft_putarg(format[i++ + 1], args);
		else
			len += ft_putstr((char *)&format[i], 1);
	}
	va_end(args);
	return (len);
}
/*

Bonus:
- any combination of '-0.' and a minimum field width
- the flags '#' '+' ' '

minimum field width :
examples : %5s or %3d
the number is the number of characters printed out
if the output has less characters than the given widths:
	add spaces on the left untill it reaches the width
if the output has same or more characters
	do nothing, it's only the minimum

example ft_printf("%7d", 42);
should give us
	"     42"

'-' flag : 
examples %-6x
the added spaces are placed on the right instead of the left
example ft_printf("%7d", 42);
should give us
	"42     "

'0' flag :
the added spaces are instead 0s only for numerical so d i u x X and not c s p

NOTE : '-' overrides '0' so %-02d is treated as %-2d
for a string it is the number of characters printed
example : ft_printf("%.4s", "Bonjour"); gives us "Bonj"
%.0 or %. with no width prints nothing
for a NULL string only show (null)if width is unset or 6 or higher otherwise print nothing

cases to research: is order important example "%-05i" "0-5i" or "%-.09x" ".0-9x"
					what happens with duplicates example :

'.' flag :
examples %.4s %.i
when no width is specified, the precision is set at 0
for the numericals (d i u x X) it is just like 0
example : ft_printf("%.7d", 42); gives us "0000042"
for a string it is the number of characters printed
example : ft_printf("%.4s", "Bonjour"); gives us "Bonj"
%.0 or %. with no width prints nothing
for a NULL string only show (null)if width is unset or 6 or higher otherwise print nothing

cases to research: is order important example "%-05i" "0-5i" or "%-.09x" ".0-9x"
					what happens with duplicates example : "--5d" "0.05d"
					is width only single digits, for example can you have "%143s"

'#' flag :
example : %#x or %#X
adds 0x or 0X respectively in front of the print output
if the number is 0, it doesnt add 0x or 0X
NOTE: the 0x count for the width but the spaces/zeroes go after the 0x
for example : ft_printf("%#07x", 42); gives us "0x0002a"

cases to rearch : what does this do ft_printf("%#7x", 42); and what do multiple/dup flags do


' ' flag : 
prints a space in front of pos values, only for d and i
"% d", 42 gives " 42"


'+' flag :
prints + in front of pos values, only applies for d and i
overrides ' ' flag
"%+d", 42 gives +42

case to research : does the ' ' or + count for the width and where does the padding go

*/