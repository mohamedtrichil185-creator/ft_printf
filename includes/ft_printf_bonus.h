/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 17:51:48 by mtraichl          #+#    #+#             */
/*   Updated: 2026/11/21 11:21:25 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include "libft.h"
# include <stdarg.h>
# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_flags
{
	ssize_t	plus;
	ssize_t	mines;
	ssize_t	hash;
	ssize_t	zero;
	ssize_t	space;
	ssize_t	doth_number;
	ssize_t	dot;
	ssize_t	width;
}			t_flags;

typedef struct s_man
{
	ssize_t	zeros;
	ssize_t	perfix_len;
	char	perfix_type[3];
	ssize_t	pad;
	ssize_t	src_len;
	ssize_t	left;
}			t_man;

int			null_pad(t_flags *p, t_man *m, int *count);
void		get_pad(t_man **m, t_flags *p);
void		handl_dot(const char **format, t_flags *p);
int			get_len_of_number_hex(unsigned long n);
void		put_nbr_len_u(int *count, unsigned int n);
void		put_len(int *count, const char *s, ssize_t size);
void		put_nbr_len(int *count, long long n);
void		get_src_len(t_man *m, const char *s, t_flags *p);

int			ft_printf(const char *format, ...);

int			take_format(va_list ap, const char **format);

int			get_conversion(va_list ap, const char *format, t_flags *p,
				t_man *m);

int			print_c(t_flags *p, char c, t_man *m);
int			print_hex_lower(t_flags *p, unsigned int n, t_man *m);
int			print_hex_upper(t_flags *p, unsigned int n, t_man *m);
int			print_d_i(t_flags *p, int n, t_man *m);
int			print_p(t_flags *p, void *n, t_man *m);
int			print_u(t_flags *p, unsigned int n, t_man *m);
int			print_s(t_flags *p, const char *s, t_man *m);

void		set_man(t_flags *p, t_man **m);
void		get_perfix_signe_and_p_len(t_flags *p, t_man **m, int n);
void		get_perfix_hex_lower(t_flags *p, t_man **m, unsigned int n);
void		get_perfix_hex_upper(t_flags *p, t_man **m, unsigned long n);
bool		is_flags(char c);

t_flags		*set_flags(const char **format, t_flags *p);
t_flags		*get_flags(const char *c, t_flags *p);
t_man		*ini_man(t_man *p);
t_flags		*ini_flags(t_flags *p);

int			ft_pad(int c, int size);
int			get_len_of_number(int n);
t_flags		*clean_flags(t_flags *f);
int			print_x_hex(unsigned int n);
int			print_x1(unsigned long n);

#endif
