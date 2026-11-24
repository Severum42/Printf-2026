/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:43:36 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/24 17:36:24 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		++i;
	return (i);
}

int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr(char *str)
{
	int	i;

	if (!str)
		return (write(1, "(null)", 6));
	i = -1;
	while (str[++i])
		ft_putchar(str[i]);
	return (i);
}

int	ft_putnbr(int n)
{
	int	i;

	i = 0;
	if (n == -2147483648)
	{
		i += ft_putchar('-');
		i += ft_putchar('2');
		i += ft_putnbr(147483648);
	}
	else if (n < 0)
	{
		i += ft_putchar('-');
		i += ft_putnbr(n * -1);
	}
	else if (n > 9)
	{
		i += ft_putnbr(n / 10);
		i += ft_putnbr(n % 10);
	}
	else if (n <= 9 && n >= 0)
		i += ft_putchar('0' + n);
	return (i);
}

int	ft_putunsigned(unsigned int n)
{
	int	i;

	i = 0;
	if (n > 9)
	{
		i += ft_putunsigned(n / 10);
		i += ft_putunsigned(n % 10);
	}
	else if (n <= 9 && n >= 0)
		i += ft_putchar('0' + n);
	return (i);
}

int	ft_putnbr_base(unsigned int nbr, char *base)
{
	int	len;

	len = 0;
	if (nbr >= (unsigned int)ft_strlen(base))
	{
		len += ft_putnbr_base(nbr / (unsigned int)ft_strlen(base), base);
		len += ft_putnbr_base(nbr % (unsigned int)ft_strlen(base), base);
	}
	if (nbr >= 0 && nbr < (unsigned int)ft_strlen(base))
		len += ft_putchar(base[nbr]);
	return (len);
}

int	ft_putpointer(unsigned long nbr, char *base)
{
	int	len;

	len = 0;
	if (nbr >= (unsigned long)ft_strlen(base))
	{
		len += ft_putpointer(nbr / (unsigned long)ft_strlen(base), base);
		len += ft_putpointer(nbr % (unsigned long)ft_strlen(base), base);
	}
	if (nbr >= 0 && nbr < (unsigned long)ft_strlen(base))
		len += ft_putchar(base[nbr]);
	return (len);
}

int	ft_printpointer(unsigned long p)
{
	if (p)
	{
		ft_putstr("0x");
		return (ft_putpointer(p, "0123456789abcdef") + 2);
	}
	else
		return (ft_putstr("(nil)"));
}

int	ft_putarg(char type, va_list args)
{
	if (type == 'c')
		return (ft_putchar(va_arg(args, int)));
	else if (type == 's')
		return (ft_putstr(va_arg(args, char *)));
	else if (type == 'd' || type == 'i')
		return (ft_putnbr(va_arg(args, int)));
	else if (type == 'u')
		return (ft_putunsigned(va_arg(args, unsigned int)));
	else if (type == 'x')
		return (ft_putnbr_base(va_arg(args, unsigned int),
			"0123456789abcdef"));
	else if (type == 'X')
		return (ft_putnbr_base(va_arg(args, unsigned int),
			"0123456789ABCDEF"));
	else if (type == 'p')
		return (ft_printpointer(va_arg(args, unsigned long)));
	else if (type == '%')
		return (ft_putchar('%'));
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
		if (format[i] == '%')
			len += ft_putarg(format[i++ + 1], args);
		else
			len += ft_putchar(format[i]);
	}
	va_end(args);
	return (len);
}

int	main()
{
	int	i = 42;
	int	*p = &i;

	ft_printf("a character : %c\na string : %s\na decimal : %d\n"
		"an int : %i\nan unsigned int : %u\na lowercase hexadecimal : %x\n"
		"an uppercase hexadecimal : %X\na pointer : %p\na percent sign : %%",
		'F', "Hello", 42, -42, 4242, 42, 42, p);
}
