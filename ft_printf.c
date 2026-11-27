/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 11:43:36 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/27 13:17:05 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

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
