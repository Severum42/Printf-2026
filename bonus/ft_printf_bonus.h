/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:08:54 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/30 15:37:21 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <unistd.h>
# include <stdarg.h>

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

int		ft_printf(const char *format, ...);
int		ft_print_numerical(t_flags *flags, unsigned long nbr, char *base,
			char *prefix);
int		ft_putstr(char *str, int len);
int		ft_putnbr_base(unsigned long nbr, char *base);
int		ft_print_int(t_flags *flags, int nbr);
int		ft_print_hex(t_flags *flags, unsigned int nbr);
int		ft_print_ptr(t_flags *flags, unsigned long nbr);
int		ft_strlen(char *str);
void	assign_args(t_flags *flags, char c);
int		ft_add_padding(char c, int n);
int		ft_digits_count(unsigned long nbr, char *base);
int		ft_print_width(t_flags *flags, char *str, int len);

#endif