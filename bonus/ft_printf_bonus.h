/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moabdess <moabdess@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 14:08:54 by moabdess          #+#    #+#             */
/*   Updated: 2026/11/28 17:27:54 by moabdess         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <unistd.h>
# include <stdarg.h>

typedef struct	s_flags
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

int	ft_printf(const char *format, ...);

#endif