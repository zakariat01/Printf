/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoura <ztoura@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 21:40:25 by ztoura            #+#    #+#             */
/*   Updated: 2026/12/15 15:33:43 by ztoura           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_ptr(void *ptr)
{
	unsigned long	address;
	int				bytes;

	bytes = 0;
	if (!ptr)
		return (ft_print_str("(nil)"));
	address = (unsigned long)ptr;
	if (ft_print_str("0x") < 0)
		return (-1);
	bytes = ft_print_hex(address, 'x');
	if (bytes < 0)
		return (-1);
	return (bytes + 2);
}

int	ft_conversion(const char **format, va_list *args)
{
	(*format)++;
	if (**format == '%')
		return (ft_print_char('%'));
	else if (**format == 'c')
		return (ft_print_char(va_arg(*args, int)));
	else if (**format == 's')
		return (ft_print_str(va_arg(*args, char *)));
	else if (**format == 'd' || **format == 'i')
		return (ft_print_nbr(va_arg(*args, int)));
	else if (**format == 'u')
		return (ft_print_unsigned(va_arg(*args, unsigned int)));
	else if (**format == 'X' || **format == 'x')
		return (ft_print_hex(va_arg(*args, unsigned int), **format));
	else if (**format == 'p')
		return (ft_print_ptr(va_arg(*args, void *)));
	return (-1);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		bytes;
	int		count;

	if (!format || write(1, "", 0) < 0)
		return (-1);
	va_start(args, format);
	count = 0;
	while (*format)
	{
		if (*format == '%')
			bytes = ft_conversion(&format, &args);
		else
			bytes = ft_print_char(*format);
		if (bytes < 0)
		{
			va_end(args);
			return (-1);
		}
		count += bytes;
		format++;
	}
	va_end(args);
	return (count);
}

// #include <stdio.h>

// int main(void)
// {
//     int n = 42;
//     int *ptr = &n;
//     int a;
//     int b;
//     a = ft_printf("%c %% %s %% %d %% %x %% %p\n", 'A', "CR7", 123, 465, ptr);
//     b = printf("%c %% %s %% %d %% %x %% %p\n", 'A', "CR7", 123, 465, ptr);
//     printf("ft_printf return a: %d\n", a);
//     printf("printf return b:    %d\n", b);
// }
