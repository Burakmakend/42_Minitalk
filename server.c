/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: burozdem <burozdem@student.42kocaeli.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/13 02:26:06 by burozdem          #+#    #+#             */
/*   Updated: 2025/11/14 20:51:32 by burozdem         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>

struct s_mntlk_buf
{
	volatile sig_atomic_t	bit_count;
	volatile sig_atomic_t	byte;
};

static struct s_mntlk_buf	g_glbl_buf = {0, 0};

static	void	ft_putnum(int n)
{
	char	buf[12];
	int		i;

	if (n == 0)
	{
		write(1, "0", 1);
		return ;
	}
	if (n < 0)
	{
		write(1, "-", 1);
		n = -n;
	}
	i = 0;
	while (n > 0)
	{
		buf[i++] = (n % 10) + '0';
		n /= 10;
	}
	while (--i >= 0)
		write(1, &buf[i], 1);
}

static void	signal_handler(int sig, siginfo_t *info, void *context)
{
	int				bit;
	unsigned char	c;

	(void)context;
	bit = 0;
	if (sig == SIGUSR2)
		bit = 1;
	g_glbl_buf.byte = g_glbl_buf.byte * 2 + bit;
	g_glbl_buf.bit_count = g_glbl_buf.bit_count + 1;
	if (g_glbl_buf.bit_count == 8)
	{
		if (g_glbl_buf.byte == 0)
			write(1, "\n", 1);
		else
		{
			c = (unsigned char)g_glbl_buf.byte;
			write(1, &c, 1);
		}
		g_glbl_buf.bit_count = 0;
		g_glbl_buf.byte = 0;
	}
	if (info && info->si_pid > 0)
		kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;

	write(1, "Server PID: ", 12);
	ft_putnum(getpid());
	write(1, "\n", 1);
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sa.sa_sigaction = signal_handler;
	sigaction(SIGUSR1, &sa, 0);
	sigaction(SIGUSR2, &sa, 0);
	while (1)
		pause();
	return (0);
}
