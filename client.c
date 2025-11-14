/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: burozdem <burozdem@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 02:26:18 by burozdem          #+#    #+#             */
/*   Updated: 2025/11/14 08:12:51 by burozdem         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>

static volatile sig_atomic_t	g_acked = 0;

static void	caught_ack(int a)
{
	(void)a;
	g_acked = 1;
}

static void	send_bit(pid_t srv, int b)
{
	g_acked = 0;
	if (b == 1)
		kill(srv, SIGUSR2);
	else
		kill(srv, SIGUSR1);
	while (g_acked == 0)
		pause();
}

static void	send_char(pid_t srv, unsigned char c)
{
	int				bits[8];
	int				i;
	int				j;
	unsigned char	temp;

	temp = c;
	i = 0;
	while (i < 8)
	{
		bits[i] = temp % 2;
		temp = temp / 2;
		i = i + 1;
	}
	j = 7;
	while (j >= 0)
	{
		send_bit(srv, bits[j]);
		j = j - 1;
	}
}

static int	ft_atoi(char *str)
{
	unsigned int	i;
	int				sign;
	long int		number;

	i = 0;
	number = 0;
	sign = 1;
	if (str[i] == '-')
	{
		sign = -1;
		i++;
	}
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		number = (str[i] - '0') + (number * 10);
		i++;
	}
	return (number * sign);
}

int	main(int ac, char **av)
{
	struct sigaction	sa;
	pid_t				srv;
	unsigned char		*p;

	if (ac != 3 || ft_atoi(av[1]) == -1)
	{
		write(1, "Usage: ./client <PID> <message>\n", 33);
		return (1);
	}
	srv = (pid_t)ft_atoi(av[1]);
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = caught_ack;
	sigaction(SIGUSR1, &sa, 0);
	p = (unsigned char *)av[2];
	while (*p)
	{
		send_char(srv, *p);
		p++;
	}
	send_char(srv, '\0');
	return (0);
}
