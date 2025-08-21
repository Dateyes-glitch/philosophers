/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_norm.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kforfoli <kforfoli@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/23 15:59:59 by kforfoli          #+#    #+#             */
/*   Updated: 2024/12/26 20:30:43 by kforfoli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <unistd.h>

int	ft_atoi(const char *str)
{
	int	res;
	int	sign;

	res = 0;
	sign = 1;
	while (*str == ' ' || (*str >= 9 && *str <= 13))
		str++;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign *= -1;
		str++;
	}
	while (*str >= '0' && *str <= '9')
	{
		res = res * 10 + (*str - '0');
		str++;
	}
	if (*str != '\0')
		return (0);
	return (res * sign);
}

void	ft_put_str(const char *str, int *len)
{
	if (!str)
		str = "(null)";
	while (*str)
		*len += write(1, str++, 1);
}

void	ft_put_digit(long long int num, int b, int *len)
{
	char	*hex;

	hex = "0123456789abcdef";
	if (num < 0)
	{
		num *= -1;
		*len += write(1, "-", 1);
	}
	if (num >= b)
		ft_put_digit((num / b), b, len);
	*len += write(1, &hex[num % b], 1);
}

void	ft_decision(const char *f, va_list p, int *len)
{
	while (*f)
	{
		if ((*f == '%') && ((*(f + 1) == 's') || (*(f + 1) == 'd') || (*(f
						+ 1) == 'x') || (*(f + 1) == 'l')))
		{
			f++;
			if (*f == 's')
				ft_put_str(va_arg(p, char *), len);
			else if (*f == 'd')
				ft_put_digit((long long int)va_arg(p, int), 10, len);
			else if (*f == 'x')
				ft_put_digit((long long int)va_arg(p, unsigned int), 16, len);
			else if (*f == 'l' && (*(f + 1) == 'd'))
			{
				f++;
				ft_put_digit((long long int)va_arg(p, long), 10, len);
			}
		}
		else
			*len += write(1, f, 1);
		f++;
	}
}

int	ft_printf(const char *f, ...)
{
	int		len;
	va_list	p;

	len = 0;
	va_start(p, f);
	ft_decision(f, p, &len);
	return (va_end(p), len);
}
