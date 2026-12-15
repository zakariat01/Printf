/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ztoura <ztoura@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 21:40:22 by ztoura            #+#    #+#             */
/*   Updated: 2026/12/14 22:48:53 by ztoura           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_char(unsigned char c)
{
	if (write(1, &c, 1) != 1)
		return (-1);
	return (1);
}

int	ft_print_str(char	*str)
{
	int	bytes;

	if (!str)
		str = "(null)";
	bytes = 0;
	while (str[bytes])
	{
		if (ft_print_char(str[bytes]) < 0)
			return (-1);
		bytes++;
	}
	return (bytes);
}

int	ft_print_unsigned(unsigned int n)
{
	int		byte;

	byte = 0;
	if (n > 9)
	{
		byte = ft_print_unsigned(n / 10);
		if (byte < 0)
			return (-1);
	}
	if (ft_print_char((n % 10) + '0') < 0)
		return (-1);
	return (byte + 1);
}

int	ft_print_nbr(int n)
{
	long			nl;
	int				bytes;

	bytes = 0;
	nl = n;
	if (nl < 0)
	{
		nl *= -1;
		if (ft_print_char('-') < 0)
			return (-1);
	}
	bytes += ft_print_unsigned(nl);
	if (bytes < 0)
		return (-1);
	return (bytes + (n < 0));
}

int	ft_print_hex(unsigned long n, char specifier)
{
	int			byte;
	int			result;
	const char	*base;

	byte = 0;
	result = 0;
	if (specifier == 'X')
		base = "0123456789ABCDEF";
	else
		base = "0123456789abcdef";
	result++;
	if (n >= 16)
	{
		byte = ft_print_hex(n / 16, specifier);
		if (byte < 0)
			return (-1);
		result += byte;
	}
	if (ft_print_char(base[n % 16]) < 0)
		return (-1);
	return (result);
}
