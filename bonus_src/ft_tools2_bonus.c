/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_tools2_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 17:30:24 by mtraichl          #+#    #+#             */
/*   Updated: 2026/11/21 10:57:55 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

bool	is_flags(char c)
{
	return (c == '-' || c == '+' || c == '0' || c == '#' || c == ' ');
}

static bool	is_width(char c)
{
	return (ft_isdigit(c));
}

static bool	is_doth(char c)
{
	return (c == '.');
}

t_flags	*set_flags(const char **format, t_flags *p)
{
	int		d;

	d = 0;
	while (**format && (is_flags(**format)
			|| is_width(**format) || is_doth(**format)))
	{
		if (is_flags(**format))
		{
			p = get_flags(*format, p);
			(*format)++;
		}
		if (is_width(**format))
		{
			d += ft_atoi(*format);
			while (ft_isdigit(**format))
				(*format)++;
			p->width = d;
		}
		if (is_doth(**format) && **format)
			handl_dot(format, p);
	}
	return (p);
}
