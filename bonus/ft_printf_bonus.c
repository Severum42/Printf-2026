/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:09:01 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/28 18:27:51 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static	int	ft_putstr(char *str, int len)
{
	if (len == 0)
		while (str[len])
			++len;
	return (write(1, str, len));
}

static	int	ft_add_padding(char c, int n)
{
	int	len;

	len = 0;
	while (len < n)
		len += ft_putstr(&c, 1);
	return (len);
}

static	int	ft_putnbr_base(unsigned long nbr, char *base)
{
	int	len;
	int	base_len;

	len = 0;
	base_len = 0;
	while (base[base_len])
		++base_len;
	if (nbr >= (unsigned long)base_len)
		len += ft_putnbr_base(nbr / base_len, base);
	len += ft_putstr(base + (nbr % base_len), 1);
	return (len);
}

static	int	ft_digits_count(unsigned long nbr, char *base)
{
	int	len;
	int	base_len;

	len = 1;
	base_len = 0;
	while (base[base_len])
		++base_len;
	while (nbr >= (unsigned long)base_len)
	{
		nbr /= base_len;
		++len;
	}
	return (len);
}

static	int	ft_print_width(t_flags *flags, char *str, int len)
{
	int	total;

	total = 0;
	if (!flags->minus)
		total += ft_add_padding(' ', flags->width - len);
	total += ft_putstr(str, len);
	if (flags->minus)
		total += ft_add_padding(' ', flags->width - len);
	return (total);
}

static	int	ft_putstr_width(t_flags *flags, char *str)
{
	int	len;

	if (!str)
	{
		if (flags->point && flags->precision < 6)
			return (ft_print_width(flags, "", 0));
		return (ft_print_width(flags, "(null)", 6));
	}
	len = 0;
	while (str[len])
		++len;
	if (flags->point && flags->precision < len)
		len = flags->precision;
	return (ft_print_width(flags, str, len));
}

static	int	ft_print_numerical(t_flags *flags, unsigned long nbr, char *base, char *prefix)
{
	int	digit_count;
	int	prefix_len;
	int	nb_zeros;
	int	total;

	digit_count = ft_digits_count(nbr, base);
	if (nbr == 0 && flags->point && flags->precision == 0)
		digit_count = 0;
	prefix_len = 0;
	while (prefix[prefix_len])
		++prefix_len;
	nb_zeros = flags->precision - digit_count;
	if (flags->zero && !flags->minus && !flags->point)
		nb_zeros = flags->width - prefix_len - digit_count;
	if (nb_zeros < 0)
		nb_zeros = 0;
	total = 0;
	if (!flags->minus)
		total += ft_add_padding(' ', flags->width - prefix_len - nb_zeros - digit_count);
	total += ft_putstr(prefix, prefix_len) + ft_add_padding('0', nb_zeros);
	if (digit_count)
		total += ft_putnbr_base(nbr, base);
	if (flags->minus)
		total += ft_add_padding(' ', flags->width - prefix_len - nb_zeros - digit_count);
	return (total);		
}

static	int	ft_print_int(t_flags *flags, int nbr)
{
	char	*prefix;

	prefix = "";
	if (nbr < 0)
		prefix = "-";
	else if (flags->plus)
		prefix = "+";
	else if (flags->space)
		prefix = " ";
	if (nbr < 0)
		return (ft_print_numerical(flags, -(long)nbr, "0123456789", prefix));
	return (ft_print_numerical(flags, nbr, "0123456789", prefix));
}

static	int	ft_print_hex(t_flags *flags, unsigned int nbr)
{
	char	*prefix;

	prefix = "";
	if (flags->hash && nbr && flags->type == 'x')
		prefix = "0x";
	else if (flags->hash && nbr)
		prefix = "0X";
	if (flags->type == 'x')
		return (ft_print_numerical(flags, nbr, "0123456789abcdef", prefix));
	return (ft_print_numerical(flags, nbr, "0123456789ABCDEF", prefix));
}

static	int	ft_print_ptr(t_flags *flags, unsigned long nbr)
{
	if (!nbr)
		return (ft_print_width(flags, "(nil)", 5));
	flags->point = 0;
	flags->zero = 0;
	return (ft_print_numerical(flags, nbr, "0123456789abcdef", "0x"));
}

static	int	ft_putarg(t_flags *flags, va_list args)
{
	char	c;

	if (flags->type == 'c')
	{
		c = va_arg(args, int);
		return (ft_print_width(flags, &c, 1));
	}
	else if (flags->type == 's')
		return (ft_putstr_width(flags, va_arg(args, char *)));
	else if (flags->type == 'd' || flags->type == 'i')
		return (ft_print_int(flags, va_arg(args, int)));
	else if (flags->type == 'u')
		return (ft_print_numerical(flags, va_arg(args, unsigned int), "0123456789", ""));
	else if (flags->type == 'x' || flags->type == 'X')
		return (ft_print_hex(flags, va_arg(args, unsigned int)));
	else if (flags->type == 'p')
		return (ft_print_ptr(flags, va_arg(args, unsigned long)));
	else if (flags->type == '%')
		return (ft_putstr("%", 1));
	return (0);
}

static	int	ft_parse_flags(t_flags *flags, char *format, int i)
{
	flags->minus = 0;
	flags->zero = 0;
	flags->point = 0;
	flags->hash = 0;
	flags->space = 0;
	flags->plus = 0;
	flags->width = 0;
	flags->precision = 0;
	while (format[++i] && (format[i] == '-' || format[i] == '0'
			|| format[i] == '#' || format[i] == '+' || format[i] == ' '))
	{
		if (format[i] == '-')
			flags->minus = 0;
		if (format[i] == '0')
			flags->zero = 0;
		if (format[i] == '#')
			flags->hash = 0;
		if (format[i] == '+')
			flags->space = 0;
		if (format[i] == ' ')
			flags->plus = 0;
	}
	while (format[i] >= '0' && format[i] <= '9')
		flags->width = flags->width * 10 + format[i++] - '0';
	if (format[i] == '.')
	{
		flags->point = 1;
		++i;
		while (format[i] >= '0' && format[i] <= '9')
		flags->precision = flags->precision * 10 + format[i++] - '0';
	}
	flags->type = format[i];
	if (flags->minus)
		flags->zero = 0;
	if (flags->plus)
		flags->space = 0;
	return (i);
}

int	ft_printf(const char *format, ...)
{
	int		i;
	int		len;
	va_list	args;
	t_flags	flags;

	i = -1;
	len = 0;
	va_start(args, format);
	while (format[++i])
	{
		if (format[i] == '%' && format[i + 1])
		{
			i = ft_parse_flags(&flags, format, i);
			len += ft_putarg(&flags, args);
		}
		else
			len += ft_putstr((char *)&format[i], 1);
		if (!format[i])
			break ;
	}
	va_end(args);
	return (len);
}
