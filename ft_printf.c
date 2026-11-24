/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:43:36 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/24 18:57:03 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr(char *str, int len)
{
	if (!str)
		return (write(1, "(null)", 6));
	if (len < 0)
	{
		len = 0;
		while (str[len])
			++len;
	}
	return (write(1, str, len));
}

int	ft_putnbr(int n)
{
	int		i;
	char	c;

	i = 0;
	if (n == -2147483648)
		return (ft_putstr("-2147483648", 11));
	else if (n < 0)
	{
		i += ft_putstr("-", 1);
		i += ft_putnbr(n * -1);
	}
	else
	{
		if (n > 9)
			i += ft_putnbr(n / 10);
		c = '0' + n % 10;
		i += ft_putstr(&c, 1);
	}
	return (i);
}

int	ft_putnbr_base(unsigned long nbr, char *base, int p)
{
	int	len;
	int	base_len;

	if (p)
	{
		if (nbr)
		{
			ft_putstr("0x", 2);
			return (ft_putnbr_base(nbr, "0123456789abcdef", 0) + 2);
		}
		else
			return (ft_putstr("(nil)", 5));
	}
	len = 0;
	base_len = 0;
	while (base[base_len])
		++base_len;
	if (nbr >= (unsigned long)base_len)
		len += ft_putnbr_base(nbr / base_len, base, 0);
	len += ft_putstr(base + (nbr % base_len), 1);
	return (len);
}

int	ft_putarg(char type, va_list args)
{
	char c;

	if (type == 'c')
	{
		c = va_arg(args, int);
		return (ft_putstr(&c, 1));
	}
	else if (type == 's')
		return (ft_putstr(va_arg(args, char *), -1));
	else if (type == 'd' || type == 'i')
		return (ft_putnbr(va_arg(args, int)));
	else if (type == 'u')
		return (ft_putnbr_base(va_arg(args, unsigned int),
			"0123456789", 0));
	else if (type == 'x')
		return (ft_putnbr_base(va_arg(args, unsigned int),
			"0123456789abcdef", 0));
	else if (type == 'X')
		return (ft_putnbr_base(va_arg(args, unsigned int),
			"0123456789ABCDEF", 0));
	else if (type == 'p')
		return (ft_putnbr_base(va_arg(args, unsigned long),
			"0123456789abcdef", 1));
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
	len  = 0;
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

// int	main()
// {
// 	int	i = 42;
// 	int	*p = &i;

// 	ft_printf("a character : %c\na string : %s\na decimal : %d\n"
// 		"an int : %i\nan unsigned int : %u\na lowercase hexadecimal : %x\n"
// 		"an uppercase hexadecimal : %X\na pointer : %p\na percent sign : %%",
// 		'F', "Hello", 42, -42, 4242, 42, 42, p);
// }