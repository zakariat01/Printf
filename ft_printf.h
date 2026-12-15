/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoura <ztoura@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 21:40:18 by ztoura            #+#    #+#             */
/*   Updated: 2026/12/14 22:06:58 by ztoura           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
//**************************************************
# include <unistd.h>
# include <stdarg.h>
//**************************************************
int	ft_conversion(const char **format, va_list *args);
int	ft_printf(const char *format, ...);
int	ft_print_char(unsigned char c);
int	ft_print_unsigned(unsigned int n);
int	ft_print_nbr(int n);
int	ft_print_hex(unsigned long n, char specifier);
int	ft_print_ptr(void *ptr);
int	ft_print_str(char	*str);
#endif