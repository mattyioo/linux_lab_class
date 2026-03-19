#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

#define BUF_SIZE 50
#define READ_END 0
#define WRITE_END 1

int main(void)
{

	int pipefd[2]; // Tablica przechowujac dwa deskryptory plikow
	pid_t pid;
	char buffer[BUF_SIZE];
	char wiadomosc[BUF_SIZE];
	if (pipe(pipefd) == -1)
	{ // tworzenie potoku
		perror("Blad tworzenia potoku\n");
		return 1;
	}

	pid = fork();
	if (pid == -1)
	{
		perror("Blad fork()\n");
		return 2;
	}
	if (pid == 0)
	{ // proces potomny
		close(pipefd[READ_END]);
		char tekst[BUF_SIZE];
		printf("[Potomek] Wypisz tekst to przekazania procesowi macierzystemu: ");
		fgets(tekst, BUF_SIZE, stdin);		// odczyt tekstu od uzytkownika
		tekst[strcspn(tekst, "\n")] = '\0'; // usuwanie znak nowej linii i przypisujemy do stringa null terminator
		snprintf(wiadomosc, BUF_SIZE, "%s", tekst);
		printf("[Potomek] Wysylam wiadomosc: %s\n", wiadomosc);
		write(pipefd[WRITE_END], wiadomosc, strlen(wiadomosc) + 1); // zapisujemy wiadomosc do potoku
		close(pipefd[WRITE_END]);
		exit(0);
	}
	else
	{
		close(pipefd[WRITE_END]);
		wait(NULL); // czekamy az proces potomny sie zakonczy
		printf("[Rodzic] Proces potomny zakonczony.\n");
		printf("[Rodzic] Oczekuje na dane z potoku...\n");
		ssize_t bytes_read = read(pipefd[READ_END], buffer, BUF_SIZE); // odczyt danych z potoku
		if (bytes_read > 0)
			printf("[Rodzic] Odebrano %ld bajtow: %s\n", bytes_read, buffer); // wyswietlenie danych podanych przez uzytkownika
		else
			printf("[Rodzic] Blad odczytu\n");
		close(pipefd[READ_END]);
		printf("[Rodzic] Koncze dzialanie\n");
		exit(1);
	}
}
