/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:09:01 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/30 15:34:20 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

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

int	ft_print_numerical(t_flags *flags, unsigned long nbr, char *base,
		char *prefix)
{
	int	digit_count;
	int	prefix_len;
	int	nb_zeros;
	int	total;

	digit_count = ft_digits_count(nbr, base);
	if (nbr == 0 && flags->point && flags->precision == 0)
		digit_count = 0;
	prefix_len = ft_strlen(prefix);
	nb_zeros = flags->precision - digit_count;
	if (flags->zero && !flags->minus && !flags->point)
		nb_zeros = flags->width - prefix_len - digit_count;
	if (nb_zeros < 0)
		nb_zeros = 0;
	total = 0;
	if (!flags->minus)
		total += ft_add_padding(' ', flags->width - prefix_len - nb_zeros
				- digit_count);
	total += ft_putstr(prefix, prefix_len) + ft_add_padding('0', nb_zeros);
	if (digit_count)
		total += ft_putnbr_base(nbr, base);
	if (flags->minus)
		total += ft_add_padding(' ', flags->width - prefix_len - nb_zeros
				- digit_count);
	return (total);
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
		return (ft_print_numerical(flags, va_arg(args, unsigned int),
				"0123456789", ""));
	else if (flags->type == 'x' || flags->type == 'X')
		return (ft_print_hex(flags, va_arg(args, unsigned int)));
	else if (flags->type == 'p')
		return (ft_print_ptr(flags, va_arg(args, unsigned long)));
	else if (flags->type == '%')
		return (ft_putstr("%", 1));
	return (0);
}

static	int	ft_parse_flags(t_flags *flags, const char *format, int i)
{
	assign_args(flags, 'x');
	while (format[++i] && (format[i] == '-' || format[i] == '0'
			|| format[i] == '#' || format[i] == '+' || format[i] == ' '))
		assign_args(flags, format[i]);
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
