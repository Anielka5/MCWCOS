#ifndef kurczak
#define kurczak

#include <windows.h>
#include <cstdlib>


    const char* NameFinder(const char* link) {
        HANDLE plik;
        DWORD przeczytano = 0;
        static char tekst[32] = {0}; // static sprawia, że tablica nie znika po return!
        tekst[0] = '\0';             // Czyścimy bufor przed każdym nowym odczytem

        plik = CreateFileA(link, GENERIC_READ, FILE_SHARE_READ, NULL,
                        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

        if (plik != INVALID_HANDLE_VALUE) {
            if (ReadFile(plik, tekst, sizeof(tekst) - 1, &przeczytano, NULL) && przeczytano > 0) {
                tekst[przeczytano] = '\0';

                // Usuwamy ewentualny Enter (\r lub \n) z końca pliku
                for (DWORD i = 0; i < przeczytano; i++) {
                    if (tekst[i] == '\r' || tekst[i] == '\n') {
                        tekst[i] = '\0';
                        break;
                    }
                }
            }
            CloseHandle(plik);
        }
        // Jeśli plik był pusty lub nie istnieje, zwracamy pusty napis ""
        return tekst;
    }
 // Koniec namespace read
#endif