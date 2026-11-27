/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_s_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>          +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 18:15:29 by mtraichl          #+#    #+#             */
/*   Updated: 2026/11/18 17:28:56 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static void	hanld_null(t_flags *p, t_man *m, int *count)
{
	ssize_t	er;

	m->src_len = 6;
	if (p->dot && p->doth_number < 6)
		m->src_len = 0;
	get_pad(&m, p);
	if (p->mines)
		m->left = 1;
	if (!m->left && null_pad(p, m, count) < 0)
	{
		*count = -1;
		return ;
	}
	er = write(1, "(null)", m->src_len);
	if (er != m->src_len)
	{
		*count = -1;
		return ;
	}
	*count += er;
	if (m->left && null_pad(p, m, count) < 0)
		*count = -1;
}

static int	handl_left(const char *s, t_man *m)
{
	ssize_t	er;
	int		count;

	count = 0;
	er = 0;
	er = write(1, s, m->src_len);
	if (er != m->src_len)
		return (-1);
	count += er;
	er = ft_pad(' ', m->pad);
	if (er < 0)
		return (-1);
	count += er;
	return (count);
}

static void	handl_case_per_sep_of_length(ssize_t er, int *count, t_man *m,
		const char *s)
{
	er = write(1, s, m->src_len);
	if (er != m->src_len)
	{
		*count = -1;
		return ;
	}
	*count += er;
}

static int	handl_right(t_man *m, const char *s, int count, t_flags *p)
{
	ssize_t	er;

	er = ft_pad(' ', m->pad);
	if (er < 0)
		return (-1);
	count += er;
	if (p->width && p->doth_number)
	{
		er = ft_pad(' ', m->zeros);
		if (er < 0)
			return (-1);
		count += er;
	}
	if (p->doth_number > (ssize_t)ft_strlen(s))
		handl_case_per_sep_of_length(er, &count, m, s);
	else
	{
		er = write(1, s, m->src_len);
		if (er != m->src_len)
			return (-1);
		count += er;
	}
	return (count);
}

int	print_s(t_flags *p, const char *s, t_man *m)
{
	int	count;
	int	er;

	er = 0;
	count = 0;
	if (!s)
	{
		hanld_null(p, m, &count);
		return (count);
	}
	get_src_len(m, s, p);
	get_pad(&m, p);
	if (p->mines)
		m->left = 1;
	if (m->left)
		count = handl_left(s, m);
	else
		count = handl_right(m, s, count, p);
	return (count);
}
