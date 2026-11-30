/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:10:37 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/30 15:30:40 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i])
		++i;
	return (i);
}

void	assign_args(t_flags *flags, char c)
{
	if (c == 'x')
	{
		flags->minus = 0;
		flags->zero = 0;
		flags->point = 0;
		flags->hash = 0;
		flags->space = 0;
		flags->plus = 0;
		flags->width = 0;
		flags->precision = 0;
	}
	if (c == '-')
		flags->minus = 1;
	if (c == '0')
		flags->zero = 1;
	if (c == '#')
		flags->hash = 1;
	if (c == ' ')
		flags->space = 1;
	if (c == '+')
		flags->plus = 1;
}

int	ft_add_padding(char c, int n)
{
	int	len;

	len = 0;
	while (len < n)
		len += ft_putstr(&c, 1);
	return (len);
}

int	ft_digits_count(unsigned long nbr, char *base)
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

int	ft_print_width(t_flags *flags, char *str, int len)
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
