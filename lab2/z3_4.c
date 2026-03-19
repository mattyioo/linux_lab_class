#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	pid_t pid;
	pid_t pid_potomka;
	int zmienna = 10;
	int nowa_zmienna;
	printf("[Rodzic] PID: %d\n", getpid());
	pid = fork();
	if (pid == -1)
	{
		perror("Blad fork\n");
		return 1;
	}
	else if (pid == 0)
	{
		pid_potomka = getpid();
		nowa_zmienna = 5;
		if (kill(pid_potomka, 0) == 0) // sprawdzenie czy proces potomny istnieje
			printf("[Potomek] Proces istnieje\n");
		else
			printf("[Potomek] Proces nie istnieje\n");
		printf("[Potomek] PID: %d\n", pid_potomka);
		printf("[Potomek] Wartosc zmiennej przed inkrementacja: %d\n", zmienna);
		zmienna++;
		printf("[Potomek] Wartosc zmiennej po inkrementacji: %d\n", zmienna);
	}
	else
	{
		nowa_zmienna = 20;
		if (kill(getpid(), 0) == 0) // sprawdznie czy proces o podanym pid istnieje
			printf("[Rodzic] Proces istnieje\n");
		else
			printf("[Rodzic] Proces nie istnieje\n");

		printf("[Rodzic] Wartosc zmiennej przed inkrementacja: %d\n", zmienna);
		printf("[Rodzic] Wartosc zmiennej po inkrementacji: %d\n", zmienna);
	}

	printf("[%s] Nowa zmienna: %d\n", (pid > 0 ? "Rodzic" : "Potomek"), nowa_zmienna); // Dziecko i Rodzic wydrukuja swoja zmienna

	if (pid > 0)
	{
		wait(NULL); // poczekaj na zakonczenie procesu potomnego
		printf("[Rodzic] Koncze proces\n");
		exit(3);
	}
	else
	{
		printf("[Potomek] Koncze proces\n");
		exit(2);
	}
}
