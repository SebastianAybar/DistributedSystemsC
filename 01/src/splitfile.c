#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

// #define MAX_FILE_SIZE 100000 // Puffergröße für Dateiinhalt

int main(int argc, char *argv[])
{
    /* Check command line arguments */
    if (argc != 2)
    {
        printf("Usage:  %s <path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // char file_name[] = "/home/saybar/projects/DistributedSystems/distributed-systems-aybar/01/concatenatedfile.txt";
    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        perror("Fehler beim Öffnen der Datei");
        return 1;
    }

    // 1. Dateigröße ermitteln 
    fseek(file, 0, SEEK_END); // Springt ans Ende der Datei
    long file_size = ftell(file); // Liefert die Größe in Bytes
    printf("file_size = %ld\n", file_size);
    rewind(file); // Zurück zum Dateianfang

    // Den gesamten Inhalt der Datei lesen
    char *buffer = malloc(file_size + 1);
    if (buffer == NULL) 
    {
        perror("Speicherallokierung für Buffer fehlgeschlagen");
        fclose(file);
        return EXIT_FAILURE;
    }

    size_t bytesRead = fread(buffer, 1, file_size - 1, file); // Datei lesen
    buffer[bytesRead] = '\0'; // Null-Terminierung für den Puffer, um ihn als String zu behandeln
    printf("Inhalt der Datei '%s':\n%s\n", argv[1], buffer);

    // Erstellen der neuen Zeichenkette
    int new_buffer_size = file_size + file_size / 8 + 1; // +1 für Null-Terminator
    char *new_buffer = malloc(new_buffer_size);
    if (buffer == NULL) 
    {
        perror("Speicherallokierung für new Buffer fehlgeschlagen");
        fclose(file);
        return EXIT_FAILURE;
    }
    //Hinzufügen der Leerzeichen
    int j = 0;
    for (int i = 0; i < file_size; i++) 
    {
        new_buffer[j++] = buffer[i];
        if ((i + 1) % 8 == 0) 
        {
            new_buffer[j++] = ' ';
        }
    } 
    new_buffer[j] = '\0';
    printf("\nInhalt der neuen Datei: %s\n", new_buffer);



    free(new_buffer);
    free(buffer);
    fclose(file);

    return EXIT_SUCCESS;
}
