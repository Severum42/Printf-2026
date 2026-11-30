/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_args_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:18:57 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/30 15:34:14 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ft_putstr(char *str, int len)
{
	return (write(1, str, len));
}

int	ft_putnbr_base(unsigned long nbr, char *base)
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

int	ft_print_int(t_flags *flags, int nbr)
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

int	ft_print_hex(t_flags *flags, unsigned int nbr)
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

int	ft_print_ptr(t_flags *flags, unsigned long nbr)
{
	if (!nbr)
		return (ft_print_width(flags, "(nil)", 5));
	flags->point = 0;
	flags->zero = 0;
	return (ft_print_numerical(flags, nbr, "0123456789abcdef", "0x"));
}
