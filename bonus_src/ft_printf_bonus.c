/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>          +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 16:40:40 by mtraichl          #+#    #+#             */
/*   Updated: 2026/11/18 17:28:20 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static void	print_one(int *count, va_list ap, const char **format)
{
	int	er;

	er = 0;
	if (*count < 0)
		return ;
	er = take_format(ap, format);
	if (er < 0)
	{
		*count = -1;
		return ;
	}
	*count += er;
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		count;

	if (!format)
		return (-1);
	count = 0;
	va_start(ap, format);
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			print_one(&count, ap, &format);
			if (!*format || count < 0)
				break ;
		}
		else
			put_len(&count, format, 1);
		format++;
	}
	va_end(ap);
	return (count);
}
