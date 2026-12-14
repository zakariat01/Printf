#include <unistd.h>
#include <stdarg.h>
#include <stdio.h>

int ft_print_char(unsigned char c)
{
	return (write (1, &c, 1));
}

int ft_print_str(char   *str)
{
	int bytes;

	if (!str)
		return(write(1, "(null)", 6));
	bytes = 0;
	while(str[bytes])
	{
		if(ft_print_char(str[bytes]) < 0)
			return(-1);
		bytes++;
	}
	return (bytes);
}

int	ft_print_nbr(int n)
{
	long			nl;
	unsigned char	c;
	int				bytes;

	bytes = 0;
	nl = n;
	if(nl < 0)
	{	
		nl *= -1;
		ft_print_char('-');
		bytes++;
	}
	bytes++;
	if(nl > 9)
		bytes += ft_print_nbr(nl / 10);
	c = (nl % 10) + '0'; 
	ft_print_char(c);
	return (bytes);
}

int ft_print_unsigned(unsigned int n)
{
	int		bytes;
	char	c;

	bytes = 0;
	bytes++;
	if(n > 9)
		bytes += ft_print_nbr(n / 10);
	c = (n % 10) + '0'; 
	ft_print_char(c);
	return (bytes);
}

int ft_conversion(const char **format, va_list *args)
{
	(*format)++;
	if(**format == '%')
		return(ft_print_char('%'));
	else if(**format == 'c')
		return(ft_print_char(va_arg(*args, int)));
	else if(**format == 's')
		return(ft_print_str(va_arg(*args, char *)));
	else if(**format == 'd' || **format == 'i')
		return(ft_print_nbr(va_arg(*args, int)));
	else if(**format == 'u')
		return(ft_print_unsigned(va_arg(*args, unsigned int)));
	return (-1);
}

int ft_printf(const char *format, ...)
{
	va_list	args;
	int		bytes;
	int		count;

	va_start(args, format);
	count = 0;
	while (*format)
	{
		if (*format == '%')
			bytes = ft_conversion(&format, &args);
		else
			bytes = write(1, format, 1);
		if (bytes < 0)
		{
			va_end(args);
			return(-1);
		}
		count += bytes;
		format++;
	}
	va_end(args);
	return (count);
}

int main()
{
	ft_printf("%% %c %% %s %% %d %u\n", 'A', "CR7", 123, -1);
}
